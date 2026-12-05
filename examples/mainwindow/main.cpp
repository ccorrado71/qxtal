#include "MainWindow.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QSurfaceFormat>

int main(int argc, char* argv[])
{
    // Core Profile must be requested before QApplication (required on macOS)
    QSurfaceFormat format;
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    format.setSamples(4);
    QSurfaceFormat::setDefaultFormat(format);

    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("qxtal_viewer"));

    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("qxtal test viewer"));
    parser.addHelpOption();
    parser.addPositionalArgument(QStringLiteral("file"),
                                 QStringLiteral("Structure file to open (.mol, .xyz, .pdb, .cif, ...)"),
                                 QStringLiteral("[file]"));
    parser.process(app);

    MainWindow window;
    window.show();

    const QStringList args = parser.positionalArguments();
    if (!args.isEmpty())
        window.loadFile(args.first());

    return app.exec();
}
