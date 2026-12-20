#ifndef CCIRCLE_H
#define CCIRCLE_H

#include "cellipse.h"

// Круг — частный случай эллипса с равными полуосями.
// draw() и contains() наследуются, переопределяется только изменение размера.
class CCircle : public CEllipse {
public:
    CCircle(int x, int y, const QColor& color, int radius = 30);
    QString className() const override;
protected:
    void applyResize(int dw, int dh) override;  // радиус один на обе оси
    void normalizeSize() override;
};

#endif // CCIRCLE_H