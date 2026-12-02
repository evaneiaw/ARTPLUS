#pragma once

#include <QIcon>
#include <QPixmap>
#include <QString>

namespace ArtPlus {
namespace ArtProIcons {

// Icon factory for the ArtPro+ v24 reconstruction. Icons are drawn as vector
// line art so they stay crisp at 24 px (toolbar) and 16 px (panel chrome).
QIcon icon(const QString& name);
QIcon appIcon();

// Panel state icons.
QIcon eye(bool visible);
QIcon lock(bool locked);

// Small square used by the Separations "Setup" column.
QPixmap setupBox(bool checked);

} // namespace ArtProIcons
} // namespace ArtPlus
