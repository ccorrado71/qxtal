#pragma once

#include "MoleculeData.h"

#include <QColor>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLWidget>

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

signals:
    void moleculeChanged();

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private:
    MoleculeData m_molecule;
    QColor       m_backgroundColor;
};
