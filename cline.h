#ifndef CLINE_H
#define CLINE_H

#include "cshape.h"

// Горизонтальный отрезок; hh — допуск попадания мышкой по толщине
class CLine : public CShape {
public:
    CLine(int x, int y, const QColor& color);
    bool contains(const QPoint& p) const override;
    QString className() const override;
protected:
    void drawShape(QPainter& painter) const override;
    void applyResize(int dw, int dh) override;  // меняется только длина
};

#endif // CLINE_H