#include "MoleculeLoader.h"

#include <QFileInfo>

#include <openbabel/atom.h>
#include <openbabel/bond.h>
#include <openbabel/elements.h>
#include <openbabel/mol.h>
#include <openbabel/obconversion.h>
#include <openbabel/obiter.h>

#include <sstream>

namespace {

void setError(QString* errorMessage, const QString& msg)
{
    if (errorMessage)
        *errorMessage = msg;
}

MoleculeData convert(OpenBabel::OBMol& obMol)
{
    using namespace OpenBabel;

    MoleculeData mol;
    mol.name = QString::fromStdString(obMol.GetTitle()).trimmed();

    mol.atoms.reserve(static_cast<qsizetype>(obMol.NumAtoms()));
    FOR_ATOMS_OF_MOL(a, obMol) {
        const unsigned int z = a->GetAtomicNum();
        double r = 0.0, g = 0.0, b = 0.0;
        OBElements::GetRGB(z, &r, &g, &b);

        Atom atom;
        atom.index        = static_cast<int>(a->GetIdx()) - 1;   // OB is 1-based
        atom.symbol       = QString::fromLatin1(OBElements::GetSymbol(z));
        atom.position     = QVector3D(float(a->GetX()), float(a->GetY()), float(a->GetZ()));
        atom.covRadius    = float(OBElements::GetCovalentRad(z));
        atom.vdwRadius    = float(OBElements::GetVdwRad(z));
        atom.color        = QColor::fromRgbF(float(r), float(g), float(b));
        atom.formalCharge = a->GetFormalCharge();
        mol.atoms.append(atom);
    }

    mol.bonds.reserve(static_cast<qsizetype>(obMol.NumBonds()));
    FOR_BONDS_OF_MOL(bd, obMol) {
        Bond bond;
        bond.atomA = static_cast<int>(bd->GetBeginAtomIdx()) - 1;
        bond.atomB = static_cast<int>(bd->GetEndAtomIdx()) - 1;
        bond.order = static_cast<int>(bd->GetBondOrder());
        mol.bonds.append(bond);
    }

    return mol;
}

} // namespace

MoleculeData MoleculeLoader::fromFile(const QString& path, QString* errorMessage)
{
    using namespace OpenBabel;

    const QFileInfo info(path);
    if (!info.isFile() || !info.isReadable()) {
        setError(errorMessage, QStringLiteral("Cannot read file: %1").arg(path));
        return {};
    }

    OBConversion conv;
    OBFormat* format = conv.FormatFromExt(path.toStdString());
    if (!format || !conv.SetInFormat(format)) {
        setError(errorMessage,
                 QStringLiteral("Unsupported file format: %1").arg(info.suffix()));
        return {};
    }

    // Only the first structure of multi-structure files is read.
    OBMol obMol;
    if (!conv.ReadFile(&obMol, path.toStdString()) || obMol.NumAtoms() == 0) {
        setError(errorMessage, QStringLiteral("No atoms read from: %1").arg(path));
        return {};
    }

    MoleculeData mol = convert(obMol);
    if (mol.name.isEmpty())
        mol.name = info.completeBaseName();
    return mol;
}

MoleculeData MoleculeLoader::fromString(const QString& data, const QString& format,
                                        QString* errorMessage)
{
    using namespace OpenBabel;

    OBConversion conv;
    if (!conv.SetInFormat(format.toStdString().c_str())) {
        setError(errorMessage, QStringLiteral("Unsupported format: %1").arg(format));
        return {};
    }

    OBMol obMol;
    if (!conv.ReadString(&obMol, data.toStdString()) || obMol.NumAtoms() == 0) {
        setError(errorMessage, QStringLiteral("No atoms read from string"));
        return {};
    }
    return convert(obMol);
}

QStringList MoleculeLoader::supportedFormats()
{
    OpenBabel::OBConversion conv;
    QStringList formats;
    for (const std::string& f : conv.GetSupportedInputFormat())
        formats.append(QString::fromStdString(f));
    return formats;
}

QString MoleculeLoader::fileDialogFilter()
{
    QStringList patterns;
    QStringList filters;
    for (const QString& f : supportedFormats()) {
        // "xyz -- XYZ cartesian coordinates format"
        const QString ext  = f.section(QStringLiteral(" -- "), 0, 0).trimmed();
        const QString desc = f.section(QStringLiteral(" -- "), 1).trimmed();
        if (ext.isEmpty())
            continue;
        patterns.append(QStringLiteral("*.") + ext);
        filters.append(QStringLiteral("%1 (*.%2)").arg(desc, ext));
    }

    const QString common = QStringLiteral(
        "Common structures (*.mol *.sdf *.mol2 *.pdb *.xyz *.cif *.res *.ins *.cml)");
    return QStringList{common,
                       QStringLiteral("All supported (%1)").arg(patterns.join(' ')),
                       QStringLiteral("All files (*)")}.join(QStringLiteral(";;"))
           + QStringLiteral(";;") + filters.join(QStringLiteral(";;"));
}
