#pragma once

#include "MoleculeData.h"

#include <QColor>
#include <QOpenGLBuffer>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLWidget>

#include <memory>

class ShaderProgram;

class QXtalWidget : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
{
    Q_OBJECT

public:
    explicit QXtalWidget(QWidget* parent = nullptr);
    ~QXtalWidget() override;

    // Data
    void         setMolecule(const MoleculeData& mol);
    MoleculeData getMolecule() const;
    void         clear();

    // Rendering
    void         setBackgroundColor(const QColor& color);

    // Layout
    QSize        sizeHint() const override;
    QSize        minimumSizeHint() const override;

signals:
    void moleculeChanged();

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private:
    void initTestTriangle();
    void drawTestTriangle();
    void releaseGLResources();

    MoleculeData m_molecule;
    QColor       m_backgroundColor;
    bool         m_glReady = false;   // false if OpenGL 3.3 Core is unavailable

    // Step 3 test triangle (to be replaced by the molecule renderer, Step 5)
    std::unique_ptr<ShaderProgram> m_triangleShader;
    QOpenGLVertexArrayObject       m_triangleVAO;
    QOpenGLBuffer                  m_triangleVBO{QOpenGLBuffer::VertexBuffer};
};
