#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QColor>
#include "mystorage.h"
#include "canvas.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class QActionGroup;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void chooseColor();
    void deleteSelected();
    void selectAllShapes();
    void deselectAllShapes();
    void clearAll();
    void showHelp();
    void refreshStatus();
    void resetTool();

private:
    void setTool(ShapeType type);

    Ui::MainWindow *ui;      // интерфейс из mainwindow.ui (Designer)
    MyStorage storage;       // контейнер владеет фигурами
    QActionGroup *toolGroup; // эксклюзивный выбор инструмента (Designer не умеет QActionGroup)
    QColor currentColor;     // цвет для новых фигур
};

#endif // MAINWINDOW_H