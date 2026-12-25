#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "imageeffect.h"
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

    QImage source_image;
    QBarSeries *graph = nullptr;
    ImageEffect *image_process_pipeline = nullptr;

    void displayScaledImage(QImage image);
    QBarSet *calculateBarSet(std::array<double, DOMAIN_SIZE> frequencies);
    void setupAxes(std::array<double, DOMAIN_SIZE> frequency_values);
    void displayImageHistogram(const QImage image);
    void deletePipelineElement(int type);
    void deletePipelineElement(ImageEffect::EffectType type);

    static std::array<double, DOMAIN_SIZE>
    calculateYuvFrequencies(const QImage image);
    static std::array<double, DOMAIN_SIZE>
    calculateFrequencies(const QImage image);

    static void setVerticalRange(QChart *chart, double min, double max);

  private:
    void setImageProcessPipeline(ImageEffect *new_pipeline);

    static QImage histogramEqualization(const QImage image);
    static std::pair<double, double>
    calculateStretchTresholds(QBarSet *set, double low_threshold = 0.1,
                              double high_threshold = 0.99);

    std::array<double, DOMAIN_SIZE> calculateEqualizeLUT(const QImage image);

  private slots:
    void loadImageHandler(bool /*_*/);
    void stretchHistogramHandler(bool state);
    void equalizeHistogramHandler(bool state);
    void binarizeImageHandler(bool state);
    void blackPercentageSelectionHandler(bool state);
    void meanIterativeSelectionHandler(bool state);
};
#endif // MAINWINDOW_H
