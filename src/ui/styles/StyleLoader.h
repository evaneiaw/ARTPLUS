#pragma once

#include <QString>
#include <QFile>
#include <QApplication>

namespace ArtPlus {

/**
 * @brief Carrega e aplica o QSS centralizado do Design System.
 *
 * Carrega `:/styles/styles.qss` do recurso compilado, ou como fallback
 * `src/ui/styles/styles.qss` relativo ao diretório de trabalho.
 *
 * Deve ser chamado uma única vez no `main()` após criar o QApplication.
 */
class StyleLoader {
public:
    static bool loadApplicationStyle(QApplication& app);

private:
    static QString readQssFromFile(const QString& path);
    static QString readQssFromResource(const QString& path);
};

} // namespace ArtPlus