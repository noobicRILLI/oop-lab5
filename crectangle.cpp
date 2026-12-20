#include "crectangle.h"

CRectangle::CRectangle(int x, int y, const QColor& color, int halfW, int halfH)
    : CShape(x, y, halfW, halfH, color) {}

void CRectangle::drawShape(QPainter& painter) const {
    painter.drawRect(x - hw, y - hh, 2 * hw, 2 * hh);
}

bool CRectangle::contains(const QPoint& p) const {
    return qAbs(p.x() - x) <= hw && qAbs(p.y() - y) <= hh;
}

QString CRectangle::className() const { return "Прямоугольник"; }