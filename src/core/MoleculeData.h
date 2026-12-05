#pragma once

#include <QColor>
#include <QList>
#include <QString>
#include <QVector3D>

// Preliminary data structures. Atom/Bond struct-vs-class decision: Step 4a.

struct Atom {
    int       index        = 0;
    QString   symbol;               // "C", "Fe", "O" ...
    QVector3D position;             // Angstrom
    float     covRadius    = 0.0f;  // covalent radius
    float     vdwRadius    = 0.0f;  // Van der Waals radius
    QColor    color;                // CPK default, overridable
    int       formalCharge = 0;
};

struct Bond {
    int atomA = 0;
    int atomB = 0;
    int order = 1;                  // 1=single, 2=double, 3=triple
};

struct Triangle {
    int i, j, k;
};

struct Edge {
    int i, j;
};

struct Polyhedron {
    int              centralAtomIndex = -1;
    QList<int>       ligandIndices;
    QList<QVector3D> vertices;
    QList<Triangle>  faces;
    QList<Edge>      edges;
    QColor           faceColor;
    float            opacity = 0.5f;
};

struct MoleculeData {
    QString           name;
    QList<Atom>       atoms;
    QList<Bond>       bonds;
    QList<Polyhedron> polyhedra;    // computed on demand
};
