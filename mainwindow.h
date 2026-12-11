#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QBarSeries>
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;

    QBarSeries *graph;
    QImage source_image;
    void displayScaledCurrentImage();

private slots:
    void loadImageHandler(bool /*_*/);
};
#endif // MAINWINDOW_H
