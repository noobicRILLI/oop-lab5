#ifndef CSQUARE_H
#define CSQUARE_H

#include "crectangle.h"

// Квадрат — частный случай прямоугольника с равными сторонами
class CSquare : public CRectangle {
public:
    CSquare(int x, int y, const QColor& color, int halfSide = 35);
    QString className() const override;
protected:
    void applyResize(int dw, int dh) override;
    void normalizeSize() override;
};

#endif // CSQUARE_H