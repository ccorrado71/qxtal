#include "QXtalWidget.h"

QXtalWidget::QXtalWidget(QWidget* parent)
    : QOpenGLWidget(parent)
    , m_backgroundColor(Qt::black)
{
}

QXtalWidget::~QXtalWidget() = default;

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

void QXtalWidget::initializeGL()
{
    initializeOpenGLFunctions();
}

void QXtalWidget::resizeGL(int w, int h)
{
    Q_UNUSED(w);
    Q_UNUSED(h);
}

void QXtalWidget::paintGL()
{
    glClearColor(m_backgroundColor.redF(), m_backgroundColor.greenF(),
                 m_backgroundColor.blueF(), 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // Molecule rendering: Step 5+
}
