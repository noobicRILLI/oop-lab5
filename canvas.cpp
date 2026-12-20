#include "canvas.h"
#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include "ccircle.h"
#include "csquare.h"
#include "cellipse.h"
#include "crectangle.h"
#include "ctriangle.h"
#include "cline.h"

// Фабрика фигур: единственное место, где знают о конкретных классах
static CShape* createShape(ShapeType type, const QPoint &pos, const QColor &color) {
    switch (type) {
    case ShapeType::Circle:    return new CCircle(pos.x(), pos.y(), color);
    case ShapeType::Square:    return new CSquare(pos.x(), pos.y(), color);
    case ShapeType::Ellipse:   return new CEllipse(pos.x(), pos.y(), color);
    case ShapeType::Rectangle: return new CRectangle(pos.x(), pos.y(), color);
    case ShapeType::Triangle:  return new CTriangle(pos.x(), pos.y(), color);
    case ShapeType::Line:      return new CLine(pos.x(), pos.y(), color);
    default:                   return nullptr;
    }
}

Canvas::Canvas(QWidget *parent)
    : QWidget(parent), storage(nullptr), currentTool(ShapeType::None),
    defaultColor(20, 220, 255), dragging(false) {}

void Canvas::setStorage(MyStorage *s) {
    storage = s;
    update();
}

void Canvas::setTool(ShapeType tool) { currentTool = tool; }
void Canvas::setDefaultColor(const QColor &color) { defaultColor = color; }

void Canvas::notifyChanged() {
    update();
    emit contentChanged();
}

void Canvas::paintEvent(QPaintEvent*) {
    if (!storage) return;
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);
    painter.setPen(Qt::gray);
    painter.drawRect(rect().adjusted(0, 0, -1, -1));

    // Каждая фигура рисует себя сама
    for (storage->first(); !storage->eol(); storage->next())
        storage->getObject()->draw(painter);

    if (storage->count() == 0) {
        painter.setPen(Qt::gray);
        painter.drawText(rect(), Qt::AlignCenter,
                         "Выберите фигуру на панели инструментов\nи щёлкните по рабочей области");
    }
}

void Canvas::mousePressEvent(QMouseEvent *event) {
    if (!storage || event->button() != Qt::LeftButton) return;
    setFocus();

    if (currentTool != ShapeType::None) {
        // Режим создания: ставим фигуру выбранного типа
        CShape *shape = createShape(currentTool, event->pos(), defaultColor);
        shape->clampToArea(size());
        storage->deselectAll();
        shape->setSelected(true);
        storage->add(shape);
        emit shapeCreated();       // возвращаем инструмент "Выбор"
        notifyChanged();
        return;
    }

    // Режим выбора: логика выделения — в контейнере
    bool hit = storage->selectAt(event->pos(), event->modifiers() & Qt::ControlModifier);
    if (hit) {
        dragging = true;
        lastMousePos = event->pos();
    }
    notifyChanged();
}

void Canvas::mouseMoveEvent(QMouseEvent *event) {
    if (storage && dragging && (event->buttons() & Qt::LeftButton)) {
        QPoint d = event->pos() - lastMousePos;
        storage->moveSelected(d.x(), d.y(), size());
        lastMousePos = event->pos();
        notifyChanged();
    }
}

void Canvas::mouseReleaseEvent(QMouseEvent*) { dragging = false; }

// Стрелки — перемещение (Ctrl — точный шаг), Shift+стрелки — размер
void Canvas::keyPressEvent(QKeyEvent *event) {
    if (!storage) { QWidget::keyPressEvent(event); return; }
    int dx = 0, dy = 0;
    switch (event->key()) {
    case Qt::Key_Left:  dx = -1; break;
    case Qt::Key_Right: dx =  1; break;
    case Qt::Key_Up:    dy = -1; break;
    case Qt::Key_Down:  dy =  1; break;
    default:
        QWidget::keyPressEvent(event);
        return;
    }
    int step = (event->modifiers() & Qt::ControlModifier) ? 1 : 5;
    if (event->modifiers() & Qt::ShiftModifier)
        storage->resizeSelected(dx * step, dy * step, size());
    else
        storage->moveSelected(dx * step, dy * step, size());
    notifyChanged();
    event->accept();
}

// При изменении размера окна все фигуры вписываются в новую область
void Canvas::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    if (storage) storage->clampAll(size());
    update();
}
// Меняет размер всех выделенных фигур; контроль границ выполняет базовый класс
void Canvas::resizeSelectedBy(int delta) {
    if (!storage) return;
    storage->resizeSelected(delta, delta, size());
    notifyChanged();
}