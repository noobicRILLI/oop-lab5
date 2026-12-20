#ifndef CANVAS_H
#define CANVAS_H

#include <QWidget>
#include "mystorage.h"

// Рабочая область. Отвечает ТОЛЬКО за взаимодействие с пользователем:
// мышь, клавиатура, отрисовка. Вся логика — в контейнере и фигурах.
// В mainwindow.ui подключён как promoted widget (базовый класс QWidget).
class Canvas : public QWidget {
    Q_OBJECT
public:
    explicit Canvas(QWidget *parent = nullptr);   // конструктор для uic
    void setStorage(MyStorage *storage);          // контейнер живёт в MainWindow
    void setTool(ShapeType tool);
    void setDefaultColor(const QColor &color);
    void resizeSelectedBy(int delta);

signals:
    void contentChanged();   // изменилось содержимое или выделение
    void shapeCreated();     // фигура создана — вернуть инструмент "Выбор"

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    MyStorage *storage;      // не владеет
    ShapeType currentTool;
    QColor defaultColor;
    bool dragging;
    QPoint lastMousePos;
    void notifyChanged();
};

#endif // CANVAS_H