#pragma once

#include "MoleculeData.h"

#include <QString>
#include <QStringList>

// OpenBabel wrapper. Only for applications and tests: the core widget
// does not depend on it.
class MoleculeLoader {
public:
    // On failure an empty MoleculeData is returned and *errorMessage is set.
    static MoleculeData fromFile(const QString& path,
                                 QString* errorMessage = nullptr);
    static MoleculeData fromString(const QString& data,
                                   const QString& format,
                                   QString* errorMessage = nullptr);

    // Input formats, e.g. "xyz -- XYZ cartesian coordinates format"
    static QStringList  supportedFormats();
    // Filter string for QFileDialog built from supportedFormats()
    static QString      fileDialogFilter();
};
