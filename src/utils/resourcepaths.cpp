#include "utils/resourcepaths.h"

#include <QCoreApplication>
#include <QDir>

QString sceneDirectory() {
    QDir bundled(QCoreApplication::applicationDirPath() + "/../Resources/scenefiles");
    if (bundled.exists()) return bundled.absolutePath();
    return QStringLiteral(PROJECT_ROOT) + "/scenefiles";
}
