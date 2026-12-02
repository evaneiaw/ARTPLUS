#include "StyleLoader.h"

#include <QFile>
#include <QDir>
#include <QCoreApplication>
#include <QDebug>

namespace ArtPlus {

bool StyleLoader::loadApplicationStyle(QApplication& app) {
    // 1. Tentar carregar do resource compilado (preferencial)
    QString qss = readQssFromResource(":/styles/styles.qss");
    if (!qss.isEmpty()) {
        app.setStyleSheet(qss);
        qDebug() << "[StyleLoader] QSS carregado do resource: :/styles/styles.qss";
        return true;
    }

    // 2. Fallback: carregar do sistema de arquivos (desenvolvimento)
    QString devPath = QCoreApplication::applicationDirPath() + "/../../src/ui/styles/styles.qss";
    qss = readQssFromFile(devPath);
    if (!qss.isEmpty()) {
        app.setStyleSheet(qss);
        qDebug() << "[StyleLoader] QSS carregado do arquivo:" << devPath;
        return true;
    }

    // 3. Fallback adicional: caminho absoluto do source tree
    QString absPath = QDir::cleanPath(QCoreApplication::applicationDirPath() + "/../src/ui/styles/styles.qss");
    qss = readQssFromFile(absPath);
    if (!qss.isEmpty()) {
        app.setStyleSheet(qss);
        qDebug() << "[StyleLoader] QSS carregado do arquivo:" << absPath;
        return true;
    }

    qWarning() << "[StyleLoader] ERRO: Não foi possível carregar QSS. Tentados:"
               << "\n  Resource: :/styles/styles.qss"
               << "\n  Dev path:" << devPath
               << "\n  Abs path:" << absPath;
    return false;
}

QString StyleLoader::readQssFromResource(const QString& path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QString();
    }
    return QString::fromUtf8(file.readAll());
}

QString StyleLoader::readQssFromFile(const QString& path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QString();
    }
    return QString::fromUtf8(file.readAll());
}

} // namespace ArtPlus