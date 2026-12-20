#include "ccircle.h"

CCircle::CCircle(int x, int y, const QColor& color, int radius)
    : CEllipse(x, y, color, radius, radius) {}

// Любая стрелка меняет радиус, полуоси всегда равны
void CCircle::applyResize(int dw, int dh) {
    hw = hh = qMax(MIN_SIZE, hw + dw + dh);
}

void CCircle::normalizeSize() { hw = hh = qMin(hw, hh); }

QString CCircle::className() const { return "Круг"; }