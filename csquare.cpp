#include "csquare.h"

CSquare::CSquare(int x, int y, const QColor& color, int halfSide)
    : CRectangle(x, y, color, halfSide, halfSide) {}

void CSquare::applyResize(int dw, int dh) {
    hw = hh = qMax(MIN_SIZE, hw + dw + dh);
}

void CSquare::normalizeSize() { hw = hh = qMin(hw, hh); }

QString CSquare::className() const { return "Квадрат"; }