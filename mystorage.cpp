#include "mystorage.h"

MyStorage::MyStorage() : currentIndex(0) {}

MyStorage::~MyStorage() { clear(); }

void MyStorage::add(CShape* item) { items.push_back(item); }

void MyStorage::removeSelected() {
    auto it = items.begin();
    while (it != items.end()) {
        if ((*it)->isSelected()) {
            delete *it;
            it = items.erase(it);
        } else {
            ++it;
        }
    }
    currentIndex = 0;
}

void MyStorage::clear() {
    for (CShape* item : items) delete item;
    items.clear();
    currentIndex = 0;
}

void MyStorage::first() { currentIndex = 0; }

void MyStorage::next() {
    if (currentIndex < items.size()) currentIndex++;
}

bool MyStorage::eol() const { return currentIndex >= items.size(); }

CShape* MyStorage::getObject() const {
    return eol() ? nullptr : items[currentIndex];
}

int MyStorage::count() const { return int(items.size()); }

int MyStorage::selectedCount() const {
    int n = 0;
    for (CShape* item : items)
        if (item->isSelected()) n++;
    return n;
}

// Верхняя фигура — последняя добавленная (рисуется поверх остальных)
CShape* MyStorage::shapeAt(const QPoint& p) const {
    for (auto it = items.rbegin(); it != items.rend(); ++it)
        if ((*it)->contains(p)) return *it;
    return nullptr;
}

// Возвращает true, если под точкой есть выделенная фигура (можно тащить мышью)
bool MyStorage::selectAt(const QPoint& p, bool additive) {
    CShape* top = shapeAt(p);
    if (!top) {
        deselectAll();          // клик по пустому месту — снять выделение
        return false;
    }
    if (additive) {
        top->setSelected(!top->isSelected());   // Ctrl — переключить
    } else if (!top->isSelected()) {
        deselectAll();                          // обычный клик — выделить только её
        top->setSelected(true);
    }
    return top->isSelected();
}

void MyStorage::selectAll() {
    for (first(); !eol(); next()) getObject()->setSelected(true);
}

void MyStorage::deselectAll() {
    for (first(); !eol(); next()) getObject()->setSelected(false);
}

void MyStorage::moveSelected(int dx, int dy, const QSize& area) {
    for (first(); !eol(); next())
        if (getObject()->isSelected()) getObject()->move(dx, dy, area);
}

void MyStorage::resizeSelected(int dw, int dh, const QSize& area) {
    for (first(); !eol(); next())
        if (getObject()->isSelected()) getObject()->resizeBy(dw, dh, area);
}

void MyStorage::setColorSelected(const QColor& c) {
    for (first(); !eol(); next())
        if (getObject()->isSelected()) getObject()->setColor(c);
}

void MyStorage::clampAll(const QSize& area) {
    for (first(); !eol(); next()) getObject()->clampToArea(area);
}