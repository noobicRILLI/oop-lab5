#include "cline.h"

CLine::CLine(int x, int y, const QColor& color)
    : CShape(x, y, 50, 4, color) {}

void CLine::drawShape(QPainter& painter) const {
    painter.setPen(QPen(color(), 3));
    painter.drawLine(x - hw, y, x + hw, y);
}

bool CLine::contains(const QPoint& p) const {
    return qAbs(p.x() - x) <= hw && qAbs(p.y() - y) <= hh;
}

void CLine::applyResize(int dw, int dh) {
    hw = qMax(MIN_SIZE, hw + dw + dh);
}

QString CLine::className() const { return "Отрезок"; }