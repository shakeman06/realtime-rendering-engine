#include "utils/resourcepaths.h"

#include <QCoreApplication>
#include <QDir>

QString sceneDirectory() {
#ifdef Q_OS_WIN
    QDir bundled(QCoreApplication::applicationDirPath() + "/scenefiles");
#else
    QDir bundled(QCoreApplication::applicationDirPath() + "/../Resources/scenefiles");
#endif
    if (bundled.exists()) return bundled.absolutePath();
    return QStringLiteral(PROJECT_ROOT) + "/scenefiles";
}
