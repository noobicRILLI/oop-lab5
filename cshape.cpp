#include "cshape.h"

CShape::CShape(int x, int y, int halfW, int halfH, const QColor& color)
    : x(x), y(y), hw(halfW), hh(halfH), fillColor(color), selected(false) {}

// Отрисовка: цвет задаёт база, геометрию рисует потомок, рамку выделения — снова база
void CShape::draw(QPainter& painter) const {
    painter.setPen(QPen(fillColor.darker(160), 2));
    painter.setBrush(fillColor);
    drawShape(painter);
    if (selected) {
        painter.setPen(QPen(Qt::red, 1, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(QRect(x - hw, y - hh, 2 * hw, 2 * hh).adjusted(-4, -4, 4, 4));
    }
}

void CShape::move(int dx, int dy, const QSize& area) {
    x += dx;
    y += dy;
    clampPosition(area);
}

void CShape::resizeBy(int dw, int dh, const QSize& area) {
    int oldHw = hw, oldHh = hh;
    applyResize(dw, dh);
    // Не даём фигуре вырасти больше рабочей области — откатываем размер
    if (2 * hw > area.width() || 2 * hh > area.height()) {
        hw = oldHw;
        hh = oldHh;
    }
    clampPosition(area);
}

// Вызывается для всех фигур при изменении размера окна
void CShape::clampToArea(const QSize& area) {
    int maxHw = qMax(1, area.width() / 2);
    int maxHh = qMax(1, area.height() / 2);
    if (hw > maxHw || hh > maxHh) {
        hw = qMin(hw, maxHw);
        hh = qMin(hh, maxHh);
        normalizeSize();   // круг/квадрат сохраняют пропорции
    }
    clampPosition(area);
}

// Единственное место проверки границ: центр ограничивается так,
// чтобы габаритный прямоугольник фигуры целиком лежал в рабочей области
void CShape::clampPosition(const QSize& area) {
    int w = area.width(), h = area.height();
    x = (2 * hw >= w) ? w / 2 : qBound(hw, x, w - hw);
    y = (2 * hh >= h) ? h / 2 : qBound(hh, y, h - hh);
}

// Поведение по умолчанию: ширины и высоты меняются независимо
void CShape::applyResize(int dw, int dh) {
    hw = qMax(MIN_SIZE, hw + dw);
    hh = qMax(MIN_SIZE, hh + dh);
}

void CShape::normalizeSize() {}

void CShape::setSelected(bool on) { selected = on; }
bool CShape::isSelected() const { return selected; }
void CShape::setColor(const QColor& c) { fillColor = c; }
QColor CShape::color() const { return fillColor; }