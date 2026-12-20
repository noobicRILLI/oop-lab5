#ifndef CTRIANGLE_H
#define CTRIANGLE_H

#include "cshape.h"

// Равнобедренный треугольник: вершина сверху, основание снизу
class CTriangle : public CShape {
public:
    CTriangle(int x, int y, const QColor& color);
    bool contains(const QPoint& p) const override;
    QString className() const override;
protected:
    void drawShape(QPainter& painter) const override;
};

#endif // CTRIANGLE_H