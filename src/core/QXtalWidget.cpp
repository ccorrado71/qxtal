#include "QXtalWidget.h"

#include "ShaderProgram.h"

#include <QDebug>
#include <QOpenGLContext>
#include <QSurfaceFormat>

QXtalWidget::QXtalWidget(QWidget* parent)
    : QOpenGLWidget(parent)
    , m_backgroundColor(Qt::black)
{
    // Request OpenGL 3.3 Core on this widget, so it does not depend on the
    // host application having set QSurfaceFormat::setDefaultFormat().
    QSurfaceFormat fmt = format();
    fmt.setVersion(3, 3);
    fmt.setProfile(QSurfaceFormat::CoreProfile);
    fmt.setDepthBufferSize(24);
    if (fmt.samples() < 4)
        fmt.setSamples(4);
    setFormat(fmt);
}

QXtalWidget::~QXtalWidget()
{
    // OpenGL objects must be deleted with the widget's context current
    makeCurrent();
    releaseGLResources();
    doneCurrent();
}

void QXtalWidget::releaseGLResources()
{
    m_triangleShader.reset();
    if (m_triangleVBO.isCreated())
        m_triangleVBO.destroy();
    if (m_triangleVAO.isCreated())
        m_triangleVAO.destroy();
}

void QXtalWidget::setMolecule(const MoleculeData& mol)
{
    m_molecule = mol;
    update();
    emit moleculeChanged();
}

MoleculeData QXtalWidget::getMolecule() const
{
    return m_molecule;
}

void QXtalWidget::clear()
{
    m_molecule = MoleculeData();
    update();
    emit moleculeChanged();
}

void QXtalWidget::setBackgroundColor(const QColor& color)
{
    m_backgroundColor = color;
    update();
}

QSize QXtalWidget::sizeHint() const
{
    return QSize(640, 480);
}

QSize QXtalWidget::minimumSizeHint() const
{
    return QSize(200, 150);
}

void QXtalWidget::initializeGL()
{
    m_glReady = initializeOpenGLFunctions();
    if (!m_glReady) {
        const QSurfaceFormat f = context()->format();
        qWarning("QXtalWidget: OpenGL 3.3 Core Profile not available "
                 "(got %d.%d); rendering disabled",
                 f.majorVersion(), f.minorVersion());
        return;
    }

    // The context can be destroyed and recreated (e.g. when the widget is
    // reparented, as when a QDockWidget is floated): release our objects then.
    // initializeGL() runs once per context, so this connects once per context.
    connect(context(), &QOpenGLContext::aboutToBeDestroyed, this, [this] {
        makeCurrent();
        releaseGLResources();
        doneCurrent();
    });

    glEnable(GL_DEPTH_TEST);
    initTestTriangle();
}

void QXtalWidget::initTestTriangle()
{
    // learnopengl "Hello Triangle", one color per vertex
    static const float vertices[] = {
        // positions          // colors
        -0.5f, -0.5f, 0.0f,   1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,
         0.0f,  0.5f, 0.0f,   0.0f, 0.0f, 1.0f,
    };

    m_triangleShader = std::make_unique<ShaderProgram>(":/qxtal/shaders/triangle.vert",
                                                       ":/qxtal/shaders/triangle.frag");

    // 1. Create  2. Bind VAO first
    m_triangleVAO.create();
    QOpenGLVertexArrayObject::Binder vaoBinder(&m_triangleVAO);

    // 3. Buffer data
    m_triangleVBO.create();
    m_triangleVBO.bind();
    m_triangleVBO.setUsagePattern(QOpenGLBuffer::StaticDraw);
    m_triangleVBO.allocate(vertices, sizeof(vertices));

    // 4. Attributes
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // 5. Unbind (VAO released by the Binder)
    m_triangleVBO.release();
}

void QXtalWidget::drawTestTriangle()
{
    if (!m_triangleShader || !m_triangleShader->isValid())
        return;

    m_triangleShader->use();
    m_triangleShader->setFloat("brightness", 1.0f);
    QOpenGLVertexArrayObject::Binder vaoBinder(&m_triangleVAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void QXtalWidget::resizeGL(int w, int h)
{
    Q_UNUSED(w);
    Q_UNUSED(h);
}

void QXtalWidget::paintGL()
{
    if (!m_glReady)
        return;
    glClearColor(m_backgroundColor.redF(), m_backgroundColor.greenF(),
                 m_backgroundColor.blueF(), 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    drawTestTriangle();   // Step 3 test; molecule rendering: Step 5+
}
