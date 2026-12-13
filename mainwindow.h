#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QBarSeries>
#include <QBarSet>
#include <QMainWindow>

constexpr size_t DOMAIN_SIZE = 256;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() override;

private:
  Ui::MainWindow *ui;

  QBarSeries *graph;
  QImage source_image;
  void displayScaledCurrentImage();
  QBarSet *calculateBarSet(std::array<double, DOMAIN_SIZE> frequencies);
  std::array<double, DOMAIN_SIZE> calculateFrequencies(const QImage image);
  void setupAxes(std::array<double, DOMAIN_SIZE> frequency_values);

  static void setVerticalRange(QChart *chart, double min, double max);

private slots:
  void loadImageHandler(bool /*_*/);
};
#endif // MAINWINDOW_H
