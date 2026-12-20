#include "cellipse.h"

CEllipse::CEllipse(int x, int y, const QColor& color, int rx, int ry)
    : CShape(x, y, rx, ry, color) {}

void CEllipse::drawShape(QPainter& painter) const {
    painter.drawEllipse(QPoint(x, y), hw, hh);
}

// Точка внутри эллипса: (dx/rx)^2 + (dy/ry)^2 <= 1
bool CEllipse::contains(const QPoint& p) const {
    double dx = double(p.x() - x) / hw;
    double dy = double(p.y() - y) / hh;
    return dx * dx + dy * dy <= 1.0;
}

QString CEllipse::className() const { return "Эллипс"; }