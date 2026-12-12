# qxtal — Qt6/OpenGL 3D Molecule & Crystal Structure Viewer

## Obiettivo
Widget Qt6 riutilizzabile per la visualizzazione 3D di molecole e strutture
inorganiche. Inseribile senza modifiche in QMainWindow, QDialog, QDockWidget.
Il widget è formato-agnostico: riceve strutture dati già popolate, non gestisce
file o parser.

- Nome progetto / repository: `qxtal` (github.com/ccorrado71/qxtal)
- Classe principale del widget: `QXtalWidget` (sottoclasse di QOpenGLWidget)
- Destinazione: sostituire `crystalviewwidget` nei progetti EXPO2 (GPL-3) e SIR
- Licenza: BSD-3-Clause

---

## Stack tecnico
- Qt 6.5+ (QtWidgets, QtOpenGL, QtOpenGLWidgets)
- OpenGL 3.3 Core Profile
- CMake 3.20+
- OpenBabel 3.x (opzionale, solo layer I/O — abilitare con -DWITH_OPENBABEL=ON)

### Matematica: Qt6 al posto di GLM
Qt6 fornisce tutte le classi necessarie — NON usare GLM:
- `QVector2D`, `QVector3D`, `QVector4D` — vettori
- `QMatrix4x4` — matrici di trasformazione (model, view, projection)
- `QQuaternion` — rotazioni (arcball camera)
- `QGenericMatrix<N,M,T>` — matrici generiche se necessario

---

## Struttura cartelle
```
qxtal/
├── CMakeLists.txt
├── CLAUDE.md
├── src/
│   ├── core/                      # widget puro, zero dipendenze esterne
│   │   ├── QXtalWidget.h/.cpp     # QOpenGLWidget principale
│   │   ├── MoleculeData.h         # strutture dati condivise (Atom, Bond, ...)
│   │   ├── Renderer.h/.cpp        # logica rendering (stili intercambiabili)
│   │   ├── ShaderProgram.h/.cpp   # wrapper shader (stile learnopengl)
│   │   ├── Camera.h/.cpp          # arcball camera (stile learnopengl)
│   │   └── ElectronDensity.h/.cpp # mappe densità elettronica
│   └── io/                        # parser, dipende da OpenBabel
│       └── MoleculeLoader.h/.cpp
├── shaders/
│   ├── triangle.vert / .frag      # test Step 3 (da rimuovere a Step 5)
│   ├── sphere.vert / .frag
│   ├── cylinder.vert / .frag
│   ├── wireframe.vert / .frag
│   ├── polyhedron.vert / .frag
│   └── isosurface.vert / .frag
├── data/                          # molecole di test
└── examples/
    ├── standalone/
    ├── mainwindow/
    └── dockwidget/
```

---

## Strutture dati (MoleculeData.h)
Schema orientativo — la decisione struct vs classe è rimandata a Step 4a.

```cpp
// Atom e Bond potranno diventare classi in Step 4a
struct Atom {
    int      index;
    QString  symbol;       // "C", "Fe", "O" ...
    QVector3D position;    // Angstrom
    float    covRadius;    // raggio covalente
    float    vdwRadius;    // raggio Van der Waals
    QColor   color;        // CPK default, sovrascrivibile
    int      formalCharge;
};

struct Bond {
    int atomA, atomB;
    int order;             // 1=singolo, 2=doppio, 3=triplo
};

struct Triangle {
    int i, j, k;           // indici vertici
};

struct Edge {
    int i, j;              // indici vertici
};

struct Polyhedron {
    int           centralAtomIndex;
    QList<int>    ligandIndices;
    QList<QVector3D> vertices;
    QList<Triangle>  faces;
    QList<Edge>      edges;
    QColor        faceColor;
    float         opacity;
};

struct MoleculeData {
    QString          name;
    QList<Atom>      atoms;
    QList<Bond>      bonds;
    QList<Polyhedron> polyhedra;  // calcolati on-demand
    // estendibile: celle unitarie, simmetrie, ecc.
};
```

---

## Stili di rendering
```cpp
enum class RenderStyle {
    Wireframe,      // solo legami come linee
    Sticks,         // legami come cilindri, atomi piccoli
    BallAndStick,   // sfere + cilindri (default)
    VanDerWaals,    // sfere raggio VdW
    Spacefill,      // variante VdW solida
    Polyhedral      // poliedri di coordinazione (inorganica)
};
```

---

## Impostazioni poliedri
```cpp
struct PolyhedronSettings {
    bool        showFaces           = true;
    bool        showEdges           = true;
    float       opacity             = 0.5f;
    bool        showCentralAtom     = true;
    bool        showLigands         = false;
    QStringList activeCentralSpecies;   // es. ["Si", "Al", "Fe"]
    float       bondCutoffOverride  = -1.0f; // -1 = usa legami esistenti
};
```

---

## API pubblica del widget
```cpp
// Dati
void            setMolecule(const MoleculeData& mol);
MoleculeData    getMolecule() const;
void            clear();

// Rendering
void            setRenderStyle(RenderStyle style);
RenderStyle     getRenderStyle() const;
void            setBackgroundColor(const QColor& color);
void            setPolyhedronSettings(const PolyhedronSettings& s);

// Densità elettronica
void            loadElectronDensity(const QString& path); // .cube / .dx
void            setIsovalue(float value);
void            showElectronDensity(bool visible);

// Vista
void            resetView();
void            fitToMolecule();
QImage          exportImage(int width = 0, int height = 0);

// Segnali
signals:
    void moleculeChanged();
    void atomSelected(int atomIndex);
    void polyhedronClicked(int centralAtomIndex);
    void styleChanged(RenderStyle style);
```

---

## MoleculeLoader (OpenBabel wrapper — src/io/)
```cpp
// Solo per applicazioni e test. Il widget core non ne dipende.
class MoleculeLoader {
public:
    static MoleculeData     fromFile(const QString& path);
    static MoleculeData     fromString(const QString& data,
                                       const QString& format);
    static QStringList      supportedFormats();
};
```
CMake: abilitare con `-DWITH_OPENBABEL=ON`

---

## Stile OpenGL — learnopengl.com (Joey de Vries)
Il codice OpenGL segue lo stile del libro "Learn OpenGL" come riferimento
architetturale e per le convenzioni di nomenclatura.

### Raw OpenGL vs wrapper Qt6
Quando i wrapper Qt6 rendono il codice più semplice e leggibile, preferirli
al raw OpenGL:
- `QOpenGLShaderProgram` al posto di gestione manuale degli shader ID
- `QOpenGLBuffer` al posto di `glGenBuffers` / `glBindBuffer` / `glBufferData`
- `QOpenGLVertexArrayObject` al posto di `glGenVertexArrays` / `glBindVertexArray`
- `QOpenGLTexture` al posto di `glGenTextures` / `glBindTexture`

Usare raw OpenGL quando si ha bisogno di controllo esplicito non disponibile
nei wrapper, o quando il codice learnopengl è più chiaro da leggere e mantenere.

### Convenzioni shader
```glsl
// Attributi vertice: prefisso 'a'
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

// Varyings vertex→fragment: prefisso 'v'
out vec3 vNormal;
out vec3 vFragPos;

// Uniform: nomi descrittivi
uniform vec3  lightPos;
uniform vec3  lightColor;
uniform vec3  objectColor;
uniform vec3  viewPos;

// Output fragment
out vec4 FragColor;

// Struct materiale e luce
struct Material {
    vec3  ambient;
    vec3  diffuse;
    vec3  specular;
    float shininess;
};
struct Light {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};
```

### Classe Shader (identica a learnopengl, tipi Qt6)
```cpp
// ShaderProgram.h — solo dichiarazioni
class ShaderProgram {
public:
    unsigned int ID;
    ShaderProgram(const char* vertexPath, const char* fragmentPath);
    void use();
    void setBool   (const std::string& name, bool value)            const;
    void setInt    (const std::string& name, int value)             const;
    void setFloat  (const std::string& name, float value)           const;
    void setVector2D(const std::string& name, const QVector2D& v)   const;
    void setVector3D(const std::string& name, const QVector3D& v)   const;
    void setVector4D(const std::string& name, const QVector4D& v)   const;
    void setMatrix4x4(const std::string& name, const QMatrix4x4& m) const;
};
// Implementazione in ShaderProgram.cpp
```

### Struttura VAO/VBO canonica
```cpp
// 1. Genera
glGenVertexArrays(1, &VAO);
glGenBuffers(1, &VBO);
// 2. Bind VAO prima
glBindVertexArray(VAO);
// 3. Buffer dati
glBindBuffer(GL_ARRAY_BUFFER, VBO);
glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
// 4. Attributi
glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
glEnableVertexAttribArray(0);
// 5. Unbind
glBindVertexArray(0);
```

### Classe Camera (learnopengl — adattata ad arcball, tipi Qt6)
```cpp
// Camera.h — solo dichiarazioni
class Camera {
public:
    QMatrix4x4 GetViewMatrix() const;
    void       ProcessMouseMovement(float xoffset, float yoffset);
    void       ProcessMouseScroll(float yoffset);
    void       Reset();
    void       FitToMolecule(const MoleculeData& mol);
private:
    QQuaternion m_rotation;
    QVector3D   m_target;
    float       m_distance;
};
// Implementazione in Camera.cpp
```

---

## Convenzioni C++

### Separazione header / implementazione
- Ogni classe ha il proprio `.h` (dichiarazione) e `.cpp` (implementazione)
- Gli header contengono SOLO dichiarazioni: nessun corpo di metodo inline
  (eccetto metodi triviali getter di una riga, a discrezione)
- I file `.cpp` contengono tutta l'implementazione
- Questo vale per tutte le classi: ShaderProgram, Camera, Renderer, ecc.

### Struct vs Classe
- `Atom` e `Bond` sono attualmente struct — la conversione a classe è una
  decisione aperta, da valutare in Step 4a
- `Triangle`, `Edge`, `PolyhedronSettings`, `MoleculeData` rimangono struct

### Trasparenza poliedri
- Rendering in due pass: opachi prima, trasparenti dopo
- Facce: back face prima, front face dopo (per trasparenza corretta)
- Spigoli condivisi: deduplicare prima del rendering

### Sphere impostors
- Preferire sphere impostors (fragment shader) a sfere teselate
- Più efficienti, qualità superiore a qualsiasi risoluzione

### macOS
- Richiedere Core Profile esplicitamente in QSurfaceFormat
  ```cpp
  QSurfaceFormat format;
  format.setVersion(3, 3);
  format.setProfile(QSurfaceFormat::CoreProfile);
  QSurfaceFormat::setDefaultFormat(format);
  ```

### Windows
- Verificare disponibilità driver OpenGL 3.3+

---

## Dipendenze

| Dipendenza | Tipo | Note |
|---|---|---|
| Qt 6.5+ | obbligatoria | QtWidgets, QtOpenGL, QtOpenGLWidgets |
| CMake 3.20+ | obbligatoria | |
| OpenBabel 3.x | opzionale | solo src/io/, flag WITH_OPENBABEL=ON |

---

## Codice esterno da integrare
- [ ] Algoritmo ricerca atomo centrale e costruzione poliedri
      → Fase 3b, Step 13-14 — fornito dall'utente al momento opportuno

---

## Stato progetto

### Fase 1 — Fondamenta
- [x] Step 1  — Scaffolding: CMake, struttura cartelle, app Qt minimale compilabile
- [x] Step 2  — QXtalWidget: QOpenGLWidget standalone, inseribile in qualsiasi layout
- [x] Step 3  — Shader pipeline base + triangolo di test

### Fase 2 — Rendering molecola
- [ ] Step 4a — Strutture dati pure (MoleculeData.h): Atom, Bond, tabella CPK
- [ ] Step 4b — MoleculeLoader con OpenBabel (src/io/)
- [ ] Step 5  — Rendering atomi: sphere impostors con illuminazione Phong
- [ ] Step 6  — Calcolo legami + rendering cilindri
- [ ] Step 7  — Colori CPK + tabella elementi (raggio cov., VdW, colore)

### Fase 3 — Stili di rendering
- [ ] Step 8  — Enum RenderStyle + architettura renderer intercambiabili
- [ ] Step 9  — Stile Wireframe
- [ ] Step 10 — Stile Sticks
- [ ] Step 11 — Stile Ball & Stick (default)
- [ ] Step 12 — Stile Van der Waals / Spacefill

### Fase 3b — Poliedri di coordinazione (inorganica/cristallografia)
- [ ] Step 13 — Integrazione algoritmo esterno: rilevamento ligandi e costruzione poliedri
- [ ] Step 14 — Convex hull 3D (QuickHull C++ header-only)
- [ ] Step 15 — Rendering facce semitrasparenti (alpha blending, two-pass)
- [ ] Step 16 — Rendering spigoli poliedro
- [ ] Step 17 — Stile Polyhedral completo
- [ ] Step 18 — Colorazione configurabile: per specie centrale, per geometria, custom
- [ ] Step 19 — API: PolyhedronSettings, selezione specie, toggle facce/spigoli/opacità

### Fase 4 — Interazione
- [ ] Step 20 — Rotazione arcball con mouse drag
- [ ] Step 21 — Zoom con scroll wheel + Pan con tasto centrale
- [ ] Step 22 — Picking: click su atomo → signal atomSelected(int)
- [ ] Step 23 — Reset view, fit-to-molecule, orientazioni predefinite

### Fase 5 — API pubblica
- [ ] Step 24 — Segnali/slot Qt: atomSelected, styleChanged, moleculeChanged
- [ ] Step 25 — Metodi pubblici completi + exportImage()
- [ ] Step 26 — Esempi di integrazione: MainWindow, QDialog, QDockWidget

### Fase 6 — Densità elettronica
- [ ] Step 27 — Parser formato .cube (Gaussian) e .dx (APBS)
- [ ] Step 28 — Algoritmo Marching Cubes per isosuperfici
- [ ] Step 29 — Rendering isosuperficie con isovalue regolabile
- [ ] Step 30 — Colorazione per potenziale elettrostatico (mappa colore su isosuperficie)
- [ ] Step 31 — Volume rendering (opzionale, avanzato)

### Fase 7 — Rifinitura
- [ ] Step 32 — Selezione multipla atomi, highlight
- [ ] Step 33 — Labels atomi (testo OpenGL)
- [ ] Step 34 — Stile Ribbon/Cartoon per proteine (opzionale)
- [ ] Step 35 — Documentazione API, esempio widget standalone redistribuibile
