#pragma once

#include <QMainWindow>
#include <QString>

class QXtalWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

    bool loadFile(const QString& path);

private slots:
    void openFile();
    void reloadFile();
    void updateStatus();

private:
    void createMenus();

    QXtalWidget* m_viewer = nullptr;
    QString      m_currentFile;
    QString      m_lastDir;
};
