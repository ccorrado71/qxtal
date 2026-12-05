#include "MainWindow.h"

#include "MoleculeLoader.h"
#include "QXtalWidget.h"

#include <QAction>
#include <QApplication>
#include <QFileDialog>
#include <QFileInfo>
#include <QKeySequence>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_viewer(new QXtalWidget(this))
{
    setCentralWidget(m_viewer);
    createMenus();
    connect(m_viewer, &QXtalWidget::moleculeChanged, this, &MainWindow::updateStatus);
    resize(1024, 768);
    updateStatus();
}

void MainWindow::createMenus()
{
    QMenu* fileMenu = menuBar()->addMenu(tr("&File"));

    QAction* openAct = fileMenu->addAction(tr("&Open..."), this, &MainWindow::openFile);
    openAct->setShortcut(QKeySequence::Open);

    QAction* reloadAct = fileMenu->addAction(tr("&Reload"), this, &MainWindow::reloadFile);
    reloadAct->setShortcut(QKeySequence::Refresh);

    fileMenu->addAction(tr("&Clear"), m_viewer, &QXtalWidget::clear);
    fileMenu->addSeparator();

    QAction* quitAct = fileMenu->addAction(tr("&Quit"), qApp, &QApplication::quit);
    quitAct->setShortcut(QKeySequence::Quit);
}

bool MainWindow::loadFile(const QString& path)
{
    QString error;
    const MoleculeData mol = MoleculeLoader::fromFile(path, &error);
    if (mol.atoms.isEmpty()) {
        QMessageBox::warning(this, tr("Load error"), error);
        return false;
    }

    m_currentFile = QFileInfo(path).absoluteFilePath();
    m_lastDir     = QFileInfo(path).absolutePath();
    m_viewer->setMolecule(mol);
    return true;
}

void MainWindow::openFile()
{
    const QString path = QFileDialog::getOpenFileName(
        this, tr("Open structure"), m_lastDir, MoleculeLoader::fileDialogFilter());
    if (!path.isEmpty())
        loadFile(path);
}

void MainWindow::reloadFile()
{
    if (!m_currentFile.isEmpty())
        loadFile(m_currentFile);
}

void MainWindow::updateStatus()
{
    const MoleculeData mol = m_viewer->getMolecule();
    if (mol.atoms.isEmpty()) {
        setWindowTitle(QStringLiteral("qxtal viewer"));
        statusBar()->showMessage(tr("No structure loaded"));
        return;
    }

    setWindowTitle(QStringLiteral("qxtal viewer — %1").arg(QFileInfo(m_currentFile).fileName()));
    statusBar()->showMessage(tr("%1 — %2 atoms, %3 bonds")
                                 .arg(mol.name)
                                 .arg(mol.atoms.size())
                                 .arg(mol.bonds.size()));
}
