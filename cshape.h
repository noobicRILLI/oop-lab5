#ifndef CSHAPE_H
#define CSHAPE_H

#include <QPainter>
#include <QPoint>
#include <QSize>
#include <QColor>
#include <QString>

// Типы фигур для панели инструментов
enum class ShapeType { None, Circle, Square, Ellipse, Rectangle, Triangle, Line };

// Абстрактный базовый класс всех фигур.
// Вся общая функциональность вынесена сюда: перемещение, изменение размера,
// контроль границ рабочей области, выделение, отрисовка рамки выделения.
class CShape {
public:
    CShape(int x, int y, int halfW, int halfH, const QColor& color);
    virtual ~CShape() = default;

    void draw(QPainter& painter) const;                 // фигура + рамка выделения
    virtual bool contains(const QPoint& p) const = 0;   // попадание точки решает сама фигура

    void move(int dx, int dy, const QSize& area);       // перемещение с контролем границ
    void resizeBy(int dw, int dh, const QSize& area);   // изменение размера с контролем границ
    void clampToArea(const QSize& area);                // вписать в область (при resize окна)

    void setSelected(bool on);
    bool isSelected() const;
    void setColor(const QColor& c);
    QColor color() const;

    virtual QString className() const = 0;              // имя класса (пригодится в ЛР5-6)

protected:
    virtual void drawShape(QPainter& painter) const = 0; // потомок рисует только свою геометрию
    virtual void applyResize(int dw, int dh);            // как фигура меняет размеры
    virtual void normalizeSize();                        // восстановить пропорции после обрезки

    int x, y;      // центр фигуры
    int hw, hh;    // половины габаритной ширины/высоты

    static constexpr int MIN_SIZE = 5;

private:
    void clampPosition(const QSize& area);  // ЕДИНАЯ проверка выхода за границы
    QColor fillColor;
    bool selected;
};

#endif // CSHAPE_H