#include "ArtProIcons.h"

#include <QPainter>
#include <QPainterPath>
#include <QPolygonF>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QHash>
#include <QFont>
#include <QRadialGradient>
#include <cmath>

namespace ArtPlus {
namespace ArtProIcons {
namespace {

const QColor kInk(58, 58, 58);
const QColor kBlue(26, 118, 182);
const QColor kCyan(0, 174, 239);
const QColor kMagenta(230, 0, 126);
const QColor kYellow(255, 222, 0);
const QColor kGreen(60, 160, 90);

void setupPainter(QPainter& p) {
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);
    p.setPen(QPen(kInk, 2.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
}

void gear(QPainter& p, const QPointF& c, double rOuter, double rInner) {
    QPainterPath path;
    const int teeth = 8;
    for (int i = 0; i < teeth * 2; ++i) {
        double r = (i % 2 == 0) ? rOuter : rInner;
        double a = M_PI * i / teeth - M_PI / 2.0;
        QPointF pt(c.x() + r * std::cos(a), c.y() + r * std::sin(a));
        if (i == 0) path.moveTo(pt); else path.lineTo(pt);
    }
    path.closeSubpath();
    p.drawPath(path);
    p.drawEllipse(c, rInner * 0.42, rInner * 0.42);
}

QPixmap render(const QString& name, int size) {
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    setupPainter(p);
    p.scale(size / 48.0, size / 48.0);

    if (name == "objectBrowser") {
        for (int i = 0; i < 3; ++i) {
            double y = 13 + i * 11;
            p.setPen(Qt::NoPen);
            p.setBrush(kBlue);
            p.drawEllipse(QPointF(11, y), 2.2, 2.2);
            p.setPen(QPen(kInk, 2.4, Qt::SolidLine, Qt::RoundCap));
            p.drawLine(QPointF(18, y), QPointF(38, y));
        }
    } else if (name == "colors") {
        QColor cols[4] = {kCyan, kMagenta, kYellow, QColor(20, 20, 20)};
        for (int i = 0; i < 4; ++i) {
            QRectF r(8 + (i % 2) * 16, 9 + (i / 2) * 16, 14, 14);
            p.setPen(QPen(kInk, 1.6));
            p.setBrush(cols[i]);
            p.drawRect(r);
        }
    } else if (name == "images") {
        p.setPen(QPen(kBlue, 2.4));
        p.setBrush(QColor(236, 246, 252));
        p.drawRoundedRect(QRectF(7, 10, 34, 28), 2, 2);
        p.setBrush(kBlue);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(31, 18), 3.2, 3.2);
        QPainterPath m;
        m.moveTo(10, 34);
        m.lineTo(20, 22);
        m.lineTo(27, 30);
        m.lineTo(32, 25);
        m.lineTo(38, 34);
        m.closeSubpath();
        p.setBrush(QColor(120, 180, 215));
        p.drawPath(m);
    } else if (name == "placedArt") {
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(Qt::white);
        QPainterPath page;
        page.moveTo(11, 7);
        page.lineTo(29, 7);
        page.lineTo(37, 15);
        page.lineTo(37, 40);
        page.lineTo(11, 40);
        page.closeSubpath();
        p.drawPath(page);
        p.drawLine(QPointF(29, 7), QPointF(29, 15));
        p.drawLine(QPointF(29, 15), QPointF(37, 15));
        p.setPen(QPen(kBlue, 2.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawLine(QPointF(18, 28), QPointF(30, 20));
        p.drawLine(QPointF(30, 20), QPointF(30, 27));
        p.drawLine(QPointF(30, 20), QPointF(23, 20));
    } else if (name == "messages") {
        p.setPen(Qt::NoPen);
        p.setBrush(kBlue);
        p.drawEllipse(QPointF(24, 24), 15, 15);
        p.setPen(QPen(Qt::white, 3.4, Qt::SolidLine, Qt::RoundCap));
        p.drawPoint(QPointF(24, 15.5));
        p.drawLine(QPointF(24, 21), QPointF(24, 33));
    } else if (name == "actionLists") {
        gear(p, QPointF(24, 24), 16, 12);
    } else if (name == "shareApprove") {
        QPainterPath cloud;
        cloud.addEllipse(QRectF(9, 19, 16, 13));
        cloud.addEllipse(QRectF(19, 12, 17, 16));
        cloud.addEllipse(QRectF(28, 21, 12, 11));
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(Qt::NoBrush);
        p.drawPath(cloud.simplified());
        p.setPen(QPen(kGreen, 3.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawLine(QPointF(18, 30), QPointF(23, 35));
        p.drawLine(QPointF(23, 35), QPointF(32, 24));
    } else if (name == "clean") {
        p.setPen(QPen(kInk, 2.3, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(9, 39), QPointF(28, 20));
        p.setBrush(kYellow);
        p.setPen(QPen(QColor(160, 140, 0), 1.4));
        QPolygonF star;
        star << QPointF(32, 8) << QPointF(34.5, 14) << QPointF(40, 16.5)
             << QPointF(34.5, 19) << QPointF(32, 25) << QPointF(29.5, 19)
             << QPointF(24, 16.5) << QPointF(29.5, 14);
        p.drawPolygon(star);
        p.setPen(QPen(kBlue, 2.0, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(15, 11), QPointF(15, 17));
        p.drawLine(QPointF(12, 14), QPointF(18, 14));
    } else if (name == "select" || name == "selectTool") {
        QPolygonF arrow;
        arrow << QPointF(15, 8) << QPointF(33, 25) << QPointF(24.5, 26.5)
              << QPointF(29, 38) << QPointF(24, 40) << QPointF(19.5, 28.5)
              << QPointF(13, 34);
        p.setPen(QPen(kInk, 1.6));
        p.setBrush(Qt::white);
        p.drawPolygon(arrow);
    } else if (name == "recolor") {
        QPainterPath drop;
        drop.moveTo(24, 7);
        drop.cubicTo(38, 23, 37, 31, 34, 35);
        drop.cubicTo(30, 41, 18, 41, 14, 35);
        drop.cubicTo(11, 31, 10, 23, 24, 7);
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(QColor(200, 230, 245));
        p.drawPath(drop);
        p.setPen(Qt::NoPen);
        p.setBrush(kBlue);
        QPainterPath half;
        half.moveTo(24, 12);
        half.cubicTo(33, 24, 33, 30, 31, 33);
        half.cubicTo(28, 37, 24, 38, 24, 38);
        half.closeSubpath();
        p.drawPath(half);
    } else if (name == "shaper") {
        QPolygonF nib;
        nib << QPointF(24, 6) << QPointF(34, 24) << QPointF(30, 38)
            << QPointF(24, 42) << QPointF(18, 38) << QPointF(14, 24);
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(Qt::NoBrush);
        p.drawPolygon(nib);
        p.drawLine(QPointF(24, 20), QPointF(24, 33));
        p.setBrush(kBlue);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(24, 26), 3.0, 3.0);
    } else if (name == "barcode") {
        int widths[7] = {3, 2, 4, 2, 3, 2, 4};
        double x = 9;
        for (int i = 0; i < 7; ++i) {
            p.fillRect(QRectF(x, 11, widths[i], 26), kInk);
            x += widths[i] + 2.6;
        }
    } else if (name == "screening") {
        for (int y = 0; y < 3; ++y) {
            for (int x = 0; x < 3; ++x) {
                double r = 3.4 - (x + y) * 0.55;
                p.setPen(Qt::NoPen);
                p.setBrush((x + y) % 2 == 0 ? kInk : QColor(130, 130, 130));
                p.drawEllipse(QPointF(14 + x * 10, 14 + y * 10), r, r);
            }
        }
    } else if (name == "trapping") {
        QPolygonF trap;
        trap << QPointF(10, 7) << QPointF(38, 7) << QPointF(31, 41) << QPointF(17, 41);
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(Qt::NoBrush);
        p.drawPolygon(trap);
        p.drawLine(QPointF(15, 15), QPointF(33, 15));
        p.drawLine(QPointF(18, 22), QPointF(30, 22));
    } else if (name == "warp") {
        p.setPen(QPen(kInk, 2.2));
        QPainterPath wave;
        wave.moveTo(7, 30);
        wave.cubicTo(14, 20, 18, 20, 24, 27);
        wave.cubicTo(30, 34, 34, 34, 41, 24);
        p.drawPath(wave);
        p.setPen(QPen(kBlue, 1.8, Qt::DashLine));
        p.drawLine(QPointF(11, 14), QPointF(37, 14));
        p.drawLine(QPointF(9, 38), QPointF(39, 38));
    } else if (name == "3d" || name == "cube") {
        QPolygonF top; top << QPointF(24, 5) << QPointF(40, 14) << QPointF(24, 23) << QPointF(8, 14);
        QPolygonF left; left << QPointF(8, 14) << QPointF(24, 23) << QPointF(24, 42) << QPointF(8, 33);
        QPolygonF right; right << QPointF(40, 14) << QPointF(40, 33) << QPointF(24, 42) << QPointF(24, 23);
        p.setPen(QPen(kInk, 2.0));
        p.setBrush(Qt::NoBrush);
        p.drawPolygon(top);
        p.drawPolygon(left);
        p.drawPolygon(right);
        p.drawLine(QPointF(24, 23), QPointF(24, 42));
    } else if (name == "preview") {
        QPainterPath eye;
        eye.moveTo(6, 24);
        eye.cubicTo(14, 12, 34, 12, 42, 24);
        eye.cubicTo(34, 36, 14, 36, 6, 24);
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(Qt::NoBrush);
        p.drawPath(eye);
        p.setBrush(kBlue);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(24, 24), 5.6, 5.6);
    } else if (name == "zoomTool") {
        p.setPen(QPen(kInk, 3.0, Qt::SolidLine, Qt::RoundCap));
        p.drawEllipse(QPointF(21, 20), 10, 10);
        p.drawLine(QPointF(28.5, 28), QPointF(38, 38));
        p.drawLine(QPointF(17, 20), QPointF(25, 20));
        p.drawLine(QPointF(21, 16), QPointF(21, 24));
    } else if (name == "handTool") {
        p.setPen(QPen(kInk, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        QPainterPath hand;
        hand.moveTo(14, 27);
        hand.lineTo(14, 16);
        hand.cubicTo(14, 12, 19, 12, 19, 16);
        hand.lineTo(19, 12);
        hand.cubicTo(19, 8, 24, 8, 24, 12);
        hand.lineTo(24, 15);
        hand.cubicTo(24, 11, 29, 11, 29, 15);
        hand.lineTo(29, 18);
        hand.cubicTo(29, 14, 34, 14, 34, 18);
        hand.lineTo(34, 30);
        hand.cubicTo(34, 39, 27, 42, 22, 42);
        hand.cubicTo(17, 42, 14, 37, 11, 32);
        hand.cubicTo(9, 29, 12, 26, 14, 27);
        p.drawPath(hand);
    } else if (name == "eye" || name == "eyeOpen") {
        QPainterPath eye;
        eye.moveTo(6, 24);
        eye.cubicTo(14, 12, 34, 12, 42, 24);
        eye.cubicTo(34, 36, 14, 36, 6, 24);
        p.setPen(QPen(kInk, 2.4));
        p.setBrush(Qt::white);
        p.drawPath(eye);
        p.setBrush(kBlue);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(24, 24), 6, 6);
    } else if (name == "eyeClosed") {
        QPainterPath eye;
        eye.moveTo(7, 24);
        eye.cubicTo(14, 14, 34, 14, 41, 24);
        eye.cubicTo(34, 34, 14, 34, 7, 24);
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(Qt::white);
        p.drawPath(eye);
        p.setBrush(kBlue);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(24, 24), 5.4, 5.4);
        p.setPen(QPen(QColor(180, 60, 60), 2.8, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(10, 38), QPointF(38, 10));
    } else if (name == "lock" || name == "lockClosed") {
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(Qt::white);
        p.drawRoundedRect(QRectF(12, 22, 24, 19), 2, 2);
        p.setBrush(Qt::NoBrush);
        QPainterPath sh;
        sh.moveTo(17, 22);
        sh.lineTo(17, 16);
        sh.cubicTo(17, 8, 31, 8, 31, 16);
        sh.lineTo(31, 22);
        p.drawPath(sh);
        p.setBrush(kInk);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(24, 30), 2.4, 2.4);
        p.fillRect(QRectF(22.8, 30, 2.4, 5), kInk);
    } else if (name == "lockOpen") {
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(Qt::white);
        p.drawRoundedRect(QRectF(12, 22, 24, 19), 2, 2);
        p.setBrush(Qt::NoBrush);
        QPainterPath sh;
        sh.moveTo(17, 22);
        sh.lineTo(17, 16);
        sh.cubicTo(17, 8, 31, 8, 31, 16);
        p.drawPath(sh);
    } else if (name == "layerStack") {
        p.setPen(QPen(kInk, 2.0));
        p.setBrush(Qt::white);
        QPolygonF a; a << QPointF(24, 8) << QPointF(39, 17) << QPointF(24, 26) << QPointF(9, 17);
        QPolygonF b; b << QPointF(9, 25) << QPointF(24, 34) << QPointF(39, 25);
        QPolygonF c; c << QPointF(9, 32) << QPointF(24, 41) << QPointF(39, 32);
        p.drawPolygon(a);
        p.setBrush(Qt::NoBrush);
        p.drawPolyline(b);
        p.drawPolyline(c);
    } else if (name == "printer") {
        p.setPen(QPen(kInk, 2.0));
        p.setBrush(Qt::white);
        p.drawRect(QRectF(12, 10, 24, 9));
        p.drawRoundedRect(QRectF(7, 20, 34, 14), 2, 2);
        p.drawRect(QRectF(12, 31, 24, 9));
        p.setBrush(kBlue);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(35, 25), 1.8, 1.8);
    } else if (name == "plus") {
        p.setPen(QPen(kInk, 3.2, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(24, 13), QPointF(24, 35));
        p.drawLine(QPointF(13, 24), QPointF(35, 24));
    } else if (name == "minus") {
        p.setPen(QPen(kInk, 3.2, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(13, 24), QPointF(35, 24));
    } else if (name == "reorder") {
        p.setPen(QPen(kInk, 2.2, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(10, 15), QPointF(28, 15));
        p.drawLine(QPointF(10, 24), QPointF(28, 24));
        p.drawLine(QPointF(10, 33), QPointF(28, 33));
        p.setBrush(kInk);
        p.setPen(Qt::NoPen);
        QPolygonF up; up << QPointF(34, 11) << QPointF(40, 19) << QPointF(28, 19);
        QPolygonF dn; dn << QPointF(34, 37) << QPointF(40, 29) << QPointF(28, 29);
        p.drawPolygon(up);
        p.drawPolygon(dn);
    } else if (name == "gear") {
        gear(p, QPointF(24, 24), 15, 11);
    } else if (name == "folder") {
        QPainterPath f;
        f.moveTo(7, 34); f.lineTo(7, 12); f.lineTo(18, 12); f.lineTo(22, 17);
        f.lineTo(39, 17); f.lineTo(39, 34); f.closeSubpath();
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(QColor(245, 205, 80));
        p.drawPath(f);
    } else if (name == "folderOpen") {
        p.setPen(QPen(kInk, 2.0));
        p.setBrush(QColor(245, 205, 80));
        QPolygonF f; f << QPointF(7, 34) << QPointF(10, 16) << QPointF(28, 16)
                       << QPointF(32, 20) << QPointF(42, 20) << QPointF(39, 34);
        p.drawPolygon(f);
    } else if (name == "refresh") {
        p.setPen(QPen(kInk, 2.6, Qt::SolidLine, Qt::RoundCap));
        p.drawArc(QRectF(9, 9, 30, 30), 40 * 16, 285 * 16);
        p.setBrush(kInk);
        p.setPen(Qt::NoPen);
        QPolygonF tip; tip << QPointF(24, 4) << QPointF(33, 11) << QPointF(23, 15);
        p.drawPolygon(tip);
    } else if (name == "save") {
        p.setPen(QPen(kInk, 2.0));
        p.setBrush(QColor(226, 232, 238));
        p.drawRoundedRect(QRectF(9, 8, 30, 32), 2, 2);
        p.setBrush(Qt::white);
        p.drawRect(QRectF(16, 10, 16, 10));
        p.setBrush(QColor(150, 190, 220));
        p.drawRect(QRectF(15, 27, 18, 13));
        p.setBrush(kInk);
        p.setPen(Qt::NoPen);
        p.drawRect(QRectF(30, 12, 4, 7));
    } else if (name == "registration") {
        p.setPen(QPen(kInk, 2.0));
        p.drawEllipse(QPointF(24, 24), 9, 9);
        p.drawLine(QPointF(24, 5), QPointF(24, 16));
        p.drawLine(QPointF(24, 32), QPointF(24, 43));
        p.drawLine(QPointF(5, 24), QPointF(16, 24));
        p.drawLine(QPointF(32, 24), QPointF(43, 24));
    } else if (name == "closeX") {
        p.setPen(QPen(kInk, 2.8, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(16, 16), QPointF(32, 32));
        p.drawLine(QPointF(32, 16), QPointF(16, 32));
    } else if (name == "arrowDown") {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(235, 235, 235));
        QPolygonF t; t << QPointF(17, 20) << QPointF(31, 20) << QPointF(24, 29);
        p.drawPolygon(t);
    } else if (name == "arrowRight") {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(235, 235, 235));
        QPolygonF t; t << QPointF(19, 17) << QPointF(28, 24) << QPointF(19, 31);
        p.drawPolygon(t);
    } else if (name == "checkboxOn") {
        p.setPen(QPen(kInk, 2.0));
        p.setBrush(Qt::white);
        p.drawRect(QRectF(10, 10, 28, 28));
        p.setPen(QPen(kBlue, 3.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawLine(QPointF(16, 25), QPointF(22, 31));
        p.drawLine(QPointF(22, 31), QPointF(33, 17));
    } else if (name == "checkboxOff") {
        p.setPen(QPen(QColor(140, 140, 140), 2.0));
        p.setBrush(Qt::white);
        p.drawRect(QRectF(10, 10, 28, 28));
    } else if (name == "repeatGrid") {
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(Qt::white);
        p.drawRect(QRectF(9, 9, 12, 12));
        p.drawRect(QRectF(27, 9, 12, 12));
        p.drawRect(QRectF(9, 27, 12, 12));
        p.drawRect(QRectF(27, 27, 12, 12));
    } else if (name == "cutMark") {
        p.setPen(QPen(kInk, 2.6, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(9, 39), QPointF(9, 9));
        p.drawLine(QPointF(9, 9), QPointF(39, 9));
        p.drawLine(QPointF(30, 39), QPointF(30, 28));
        p.drawLine(QPointF(39, 28), QPointF(30, 28));
    } else if (name == "bearerBar") {
        p.setPen(QPen(kInk, 2.0));
        p.setBrush(QColor(240, 240, 240));
        p.drawRect(QRectF(6, 14, 36, 20));
        p.setPen(QPen(kInk, 2.6));
        p.drawLine(QPointF(6, 24), QPointF(42, 24));
    } else if (name == "file") {
        p.setPen(QPen(kInk, 2.0));
        p.setBrush(Qt::white);
        QPainterPath f;
        f.moveTo(12, 6); f.lineTo(29, 6); f.lineTo(37, 14); f.lineTo(37, 42); f.lineTo(12, 42);
        f.closeSubpath();
        p.drawPath(f);
        p.drawLine(QPointF(29, 6), QPointF(29, 14));
        p.drawLine(QPointF(29, 14), QPointF(37, 14));
    } else if (name == "dimensions") {
        p.setPen(QPen(kInk, 2.2, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(8, 16), QPointF(40, 16));
        p.drawLine(QPointF(8, 16), QPointF(8, 32));
        p.drawLine(QPointF(8, 32), QPointF(40, 32));
        p.drawLine(QPointF(40, 16), QPointF(40, 32));
        p.drawLine(QPointF(12, 12), QPointF(12, 20));
        p.drawLine(QPointF(36, 12), QPointF(36, 20));
    } else if (name == "position") {
        p.setPen(QPen(kInk, 2.0));
        p.drawLine(QPointF(24, 6), QPointF(24, 42));
        p.drawLine(QPointF(6, 24), QPointF(42, 24));
        p.setBrush(kInk);
        p.setPen(Qt::NoPen);
        QPolygonF a; a << QPointF(24, 4) << QPointF(28, 11) << QPointF(20, 11);
        QPolygonF b; b << QPointF(24, 44) << QPointF(28, 37) << QPointF(20, 37);
        QPolygonF c; c << QPointF(4, 24) << QPointF(11, 20) << QPointF(11, 28);
        QPolygonF d; d << QPointF(44, 24) << QPointF(37, 20) << QPointF(37, 28);
        p.drawPolygon(a); p.drawPolygon(b); p.drawPolygon(c); p.drawPolygon(d);
    } else if (name == "inputFile") {
        p.setPen(QPen(kInk, 2.0));
        p.setBrush(Qt::white);
        p.drawRect(QRectF(8, 9, 22, 30));
        p.setPen(QPen(kBlue, 2.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawLine(QPointF(28, 24), QPointF(40, 24));
        p.drawLine(QPointF(35, 19), QPointF(40, 24));
        p.drawLine(QPointF(35, 29), QPointF(40, 24));
    } else {
        p.setPen(QPen(kInk, 2.2));
        p.setBrush(Qt::NoBrush);
        p.drawRect(QRectF(12, 12, 24, 24));
    }

    p.end();
    return pm;
}

} // namespace

QIcon icon(const QString& name) {
    static QHash<QString, QIcon> cache;
    auto it = cache.find(name);
    if (it != cache.end()) return it.value();
    QIcon ic;
    ic.addPixmap(render(name, 48), QIcon::Normal);
    QPixmap disabled = render(name, 48);
    {
        QPainter p(&disabled);
        p.setCompositionMode(QPainter::CompositionMode_SourceIn);
        p.fillRect(disabled.rect(), QColor(160, 160, 160));
    }
    ic.addPixmap(disabled, QIcon::Disabled);
    cache.insert(name, ic);
    return ic;
}

QIcon appIcon() {
    QPixmap pm(64, 64);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    QRadialGradient gradient(QPointF(24, 20), 56);
    gradient.setColorAt(0.0, QColor(247, 166, 52));
    gradient.setColorAt(0.7, QColor(232, 122, 30));
    gradient.setColorAt(1.0, QColor(200, 90, 18));
    p.setPen(Qt::NoPen);
    p.setBrush(gradient);
    p.drawEllipse(QRectF(2, 2, 60, 60));
    QFont font(QStringLiteral("Segoe UI"));
    font.setPixelSize(36);
    font.setBold(true);
    p.setFont(font);
    p.setPen(Qt::white);
    p.drawText(QRectF(2, 0, 60, 62), Qt::AlignCenter, QStringLiteral("A"));
    p.end();
    return QIcon(pm);
}

QIcon eye(bool visible) {
    return icon(visible ? QStringLiteral("eye") : QStringLiteral("eyeClosed"));
}

QIcon lock(bool locked) {
    return icon(locked ? QStringLiteral("lockClosed") : QStringLiteral("lockOpen"));
}

QPixmap setupBox(bool checked) {
    QPixmap pm(28, 28);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(QPen(QColor(120, 120, 120), 1.6));
    p.setBrush(checked ? QColor(90, 170, 230) : Qt::white);
    p.drawRect(QRectF(5, 5, 18, 18));
    if (checked) {
        p.setPen(QPen(Qt::white, 2.2, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(9, 14), QPointF(13, 18));
        p.drawLine(QPointF(13, 18), QPointF(19, 9));
    }
    return pm;
}

} // namespace ArtProIcons
} // namespace ArtPlus
