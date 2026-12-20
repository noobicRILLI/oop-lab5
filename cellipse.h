#ifndef CELLIPSE_H
#define CELLIPSE_H

#include "cshape.h"

class CEllipse : public CShape {
public:
    CEllipse(int x, int y, const QColor& color, int rx = 50, int ry = 30);
    bool contains(const QPoint& p) const override;
    QString className() const override;
protected:
    void drawShape(QPainter& painter) const override;
};

#endif // CELLIPSE_H