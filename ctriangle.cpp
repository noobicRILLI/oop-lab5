#include "ctriangle.h"
#include <QPolygon>

CTriangle::CTriangle(int x, int y, const QColor& color)
    : CShape(x, y, 40, 35, color) {}

void CTriangle::drawShape(QPainter& painter) const {
    QPolygon poly;
    poly << QPoint(x, y - hh)        // вершина
         << QPoint(x - hw, y + hh)   // левый нижний
         << QPoint(x + hw, y + hh);  // правый нижний
    painter.drawPolygon(poly);
}

// Ширина треугольника линейно растёт от вершины к основанию
bool CTriangle::contains(const QPoint& p) const {
    int dy = p.y() - (y - hh);
    if (dy < 0 || dy > 2 * hh) return false;
    return qAbs(p.x() - x) * 2 * hh <= hw * dy;
}

QString CTriangle::className() const { return "Треугольник"; }