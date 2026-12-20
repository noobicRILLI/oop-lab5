#ifndef CRECTANGLE_H
#define CRECTANGLE_H

#include "cshape.h"

class CRectangle : public CShape {
public:
    CRectangle(int x, int y, const QColor& color, int halfW = 50, int halfH = 35);
    bool contains(const QPoint& p) const override;
    QString className() const override;
protected:
    void drawShape(QPainter& painter) const override;
};

#endif // CRECTANGLE_H