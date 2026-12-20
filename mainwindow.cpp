#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QAction>
#include <QActionGroup>
#include <QColorDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow),
    toolGroup(nullptr), currentColor(20, 220, 255)
{
    ui->setupUi(this);
    ui->menubar->setVisible(false);   // скрыть строку меню при запуске
    ui->canvas->setStorage(&storage);
    ui->canvas->setDefaultColor(currentColor);

    // Эксклюзивная группа инструментов: "Выбор" + 6 фигур.
    // QActionGroup не задаётся в Designer, поэтому собираем её в коде.
    toolGroup = new QActionGroup(this);
    toolGroup->setExclusive(true);
    toolGroup->addAction(ui->actionPointer);
    toolGroup->addAction(ui->actionCircle);
    toolGroup->addAction(ui->actionSquare);
    toolGroup->addAction(ui->actionEllipse);
    toolGroup->addAction(ui->actionRectangle);
    toolGroup->addAction(ui->actionTriangle);
    toolGroup->addAction(ui->actionLine);

    // Инструменты: выбор типа фигуры для следующего клика
    connect(ui->actionPointer,   &QAction::triggered, this, [this] { setTool(ShapeType::None); });
    connect(ui->actionCircle,    &QAction::triggered, this, [this] { setTool(ShapeType::Circle); });
    connect(ui->actionSquare,    &QAction::triggered, this, [this] { setTool(ShapeType::Square); });
    connect(ui->actionEllipse,   &QAction::triggered, this, [this] { setTool(ShapeType::Ellipse); });
    connect(ui->actionRectangle, &QAction::triggered, this, [this] { setTool(ShapeType::Rectangle); });
    connect(ui->actionTriangle,  &QAction::triggered, this, [this] { setTool(ShapeType::Triangle); });
    connect(ui->actionLine,      &QAction::triggered, this, [this] { setTool(ShapeType::Line); });

    // Команды меню и панели инструментов
    connect(ui->actionColor,     &QAction::triggered, this, &MainWindow::chooseColor);
    connect(ui->actionDelete,    &QAction::triggered, this, &MainWindow::deleteSelected);
    connect(ui->actionSelectAll, &QAction::triggered, this, &MainWindow::selectAllShapes);
    connect(ui->actionDeselect,  &QAction::triggered, this, &MainWindow::deselectAllShapes);
    connect(ui->actionClear,     &QAction::triggered, this, &MainWindow::clearAll);
    connect(ui->actionHelp,      &QAction::triggered, this, &MainWindow::showHelp);
    connect(ui->actionExit,      &QAction::triggered, this, [this] { close(); });

    // Кнопки как в ЛР3 дублируют те же действия — обработчик один
    connect(ui->btnDeleteSelected, &QPushButton::clicked, ui->actionDelete,    &QAction::trigger);
    connect(ui->btnClearAll,       &QPushButton::clicked, ui->actionClear,     &QAction::trigger);
    connect(ui->btnSelectAll,      &QPushButton::clicked, ui->actionSelectAll, &QAction::trigger);

    connect(ui->canvas, &Canvas::contentChanged, this, &MainWindow::refreshStatus);
    connect(ui->canvas, &Canvas::shapeCreated,   this, &MainWindow::resetTool);

    // Кнопки "+" и "-": размер выделенных фигур шагами по 5 px
    connect(ui->actionZoomIn,  &QAction::triggered, this, [this] { ui->canvas->resizeSelectedBy(+5); ui->canvas->setFocus(); });
    connect(ui->actionZoomOut, &QAction::triggered, this, [this] { ui->canvas->resizeSelectedBy(-5); ui->canvas->setFocus(); });

    refreshStatus();
    ui->canvas->setFocus();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::setTool(ShapeType type) {
    ui->canvas->setTool(type);
    ui->canvas->setFocus();   // чтобы стрелки работали сразу после клика по панели
}

// После создания фигуры возвращаемся к инструменту "Выбор" (как в Visio)
void MainWindow::resetTool() {
    ui->actionPointer->setChecked(true);
    ui->canvas->setTool(ShapeType::None);
}

void MainWindow::chooseColor() {
    QColor c = QColorDialog::getColor(currentColor, this, "Выбор цвета фигуры");
    if (!c.isValid()) return;
    currentColor = c;
    ui->canvas->setDefaultColor(c);   // цвет для новых фигур
    storage.setColorSelected(c);      // и для выделенных, если они есть
    ui->canvas->update();
    refreshStatus();
    ui->canvas->setFocus();
}

void MainWindow::deleteSelected() {
    storage.removeSelected();
    ui->canvas->update();
    refreshStatus();
    ui->canvas->setFocus();
}

void MainWindow::selectAllShapes() {
    storage.selectAll();
    ui->canvas->update();
    refreshStatus();
    ui->canvas->setFocus();
}

void MainWindow::deselectAllShapes() {
    storage.deselectAll();
    ui->canvas->update();
    refreshStatus();
    ui->canvas->setFocus();
}


void MainWindow::clearAll() {
    if (storage.count() == 0) return;
    if (QMessageBox::question(this, "Очистка", "Удалить все объекты?") != QMessageBox::Yes) return;
    storage.clear();
    ui->canvas->update();
    refreshStatus();
    ui->canvas->setFocus();
}

void MainWindow::showHelp() {
    QMessageBox::information(this, "Управление",
                             "ЛКМ — выбор фигуры, Ctrl+ЛКМ — несколько\n"
                             "ЛКМ по пустому месту — снять выделение\n"
                             "Перетаскивание мышью — перемещение\n"
                             "Стрелки — перемещение на 5 px, Ctrl+стрелки — на 1 px\n"
                             "Shift+стрелки — изменение размера\n"
                             "Ctrl+A — выделить всё, Esc — снять выделение\n"
                             "Delete — удалить выделенные");
}

void MainWindow::refreshStatus() {
    statusBar()->showMessage(QString("Объектов: %1    Выделено: %2")
                                 .arg(storage.count()).arg(storage.selectedCount()));
}