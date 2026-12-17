#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QBarSeries>
#include <QBarSet>
#include <QMainWindow>
#include <array>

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
    void displayScaledImage(QImage image);
    QBarSet *calculateBarSet(std::array<double, DOMAIN_SIZE> frequencies);
    std::array<double, DOMAIN_SIZE> calculateFrequencies(const QImage image);
    void setupAxes(std::array<double, DOMAIN_SIZE> frequency_values);
    void displayImageHistogram(const QImage image);

    static void setVerticalRange(QChart *chart, double min, double max);
    static QImage contrastStretching(const QImage image, int min, int max);
    static std::pair<double, double>
    calculateStretchTresholds(QBarSet *set, double low_treshold = 0.1,
                              double high_treshold = 0.99);

  private slots:
    void loadImageHandler(bool /*_*/);
    void stretchHistogramHandler(bool state);
};
#endif // MAINWINDOW_H
