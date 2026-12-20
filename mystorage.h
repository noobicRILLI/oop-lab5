#ifndef MYSTORAGE_H
#define MYSTORAGE_H

#include <vector>
#include <QPoint>
#include <QSize>
#include <QColor>
#include "cshape.h"

// Собственный контейнер фигур из ЛР3 (списочный интерфейс).
// Владеет указателями, хранит их на базовый класс CShape.
// Здесь же — логика выделения и манипуляций (форма в неё не лезет).
class MyStorage {
public:
    MyStorage();
    ~MyStorage();
    MyStorage(const MyStorage&) = delete;             // копирование запрещено:
    MyStorage& operator=(const MyStorage&) = delete;  // иначе двойное удаление указателей

    void add(CShape* item);
    void removeSelected();
    void clear();

    // Списочный интерфейс из ЛР3
    void first();
    void next();
    bool eol() const;
    CShape* getObject() const;

    int count() const;
    int selectedCount() const;

    // Логика выделения (как в Word/Visio)
    CShape* shapeAt(const QPoint& p) const;          // верхняя фигура под точкой
    bool selectAt(const QPoint& p, bool additive);   // Ctrl — добавление к выделению
    void selectAll();
    void deselectAll();

    // Манипуляции выделенными объектами
    void moveSelected(int dx, int dy, const QSize& area);
    void resizeSelected(int dw, int dh, const QSize& area);
    void setColorSelected(const QColor& c);
    void clampAll(const QSize& area);                // при изменении размера окна

private:
    std::vector<CShape*> items;
    size_t currentIndex;
};

#endif // MYSTORAGE_H