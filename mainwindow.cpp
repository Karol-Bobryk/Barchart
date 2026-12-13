#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QBarCategoryAxis>
#include <QBarSeries>
#include <QBarSet>
#include <QColorSpace>
#include <QFileDialog>
#include <QValueAxis>
#include <qbarset.h>
#include <qcolorspace.h>
#include <qimage.h>
#include <qvariant.h>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);

  graph = new QBarSeries(this);
  graph->setBarWidth(1.0);

  auto chart = new QChart();

  chart->addSeries(graph);

  ui->chart_view->setChart(chart);

  connect(ui->load_image_button, &QPushButton::clicked, this,
          &MainWindow::loadImageHandler);
}

void MainWindow::loadImageHandler(bool /*_*/) {
  QUrl image_url = QFileDialog::getOpenFileUrl(
      this, "Pick an image to load into the program", QUrl(),
      "Images (*.png *.xpm *.jpg)");

  if (image_url.isEmpty())
    return;

  if (!image_url.isLocalFile())
    throw "cannot use non-local file";

  source_image = QImage(image_url.path());

  if (source_image.isNull())
    throw "failed to write to an image";

  displayScaledCurrentImage();

  auto frequencies = calculateFrequencies(source_image);
  auto *values_set = calculateBarSet(frequencies);

  graph->clear();
  graph->append(values_set);

  setupAxes(frequencies);
 }

void MainWindow::displayScaledCurrentImage() {
  ui->image_label->setPixmap(QPixmap::fromImage(source_image)
                                 .scaled(ui->image_label->size(),
                                         Qt::KeepAspectRatio,
                                         Qt::SmoothTransformation));
}

QBarSet *MainWindow::calculateBarSet(std::array<double, DOMAIN_SIZE> frequencies) {

  QBarSet *set = new QBarSet("Histogram");

  for (const auto v : std::as_const(frequencies))
    set->append(v);

  return set;
}

std::array<double, DOMAIN_SIZE>
MainWindow::calculateFrequencies(const QImage image) {

  QImage gray_image = image.convertToFormat(QImage::Format_Grayscale8);

  std::array<double, DOMAIN_SIZE> values = {0.0};

  const size_t pixel_count = image.width() * image.height();

  const uchar *scanline = nullptr;

  for (int y = 0; y < gray_image.height(); ++y) {

    scanline = gray_image.constScanLine(y);
    for (int x = 0; x < gray_image.width(); ++x)
      ++values[scanline[x]];
  }

  for (auto v : values)
    v *= 100.0 / (double)pixel_count;

  return values;
}

void MainWindow::setupAxes(std::array<double, DOMAIN_SIZE> frequency_values) {

  double highest_frequency = *std::max_element(frequency_values.begin(), frequency_values.end());

  auto *chart = ui->chart_view->chart();

  if (chart)
    chart->createDefaultAxes();

  chart->axes(Qt::Horizontal).first()->setGridLineVisible(false);

  auto *axis =
      qobject_cast<QBarCategoryAxis *>(chart->axes(Qt::Horizontal).first());

  if (axis) {
    QStringList categories;

    setVerticalRange(chart, 0, highest_frequency);

    for (int i = 0; i < DOMAIN_SIZE; ++i)
      categories.append(QString::number(i));

    axis->setCategories(categories);
  }

}

void MainWindow::setVerticalRange(QChart *chart, double min, double max) {
  if(!chart)
    return;

  auto *verticalAxis =
      qobject_cast<QValueAxis *>(chart->axes(Qt::Vertical).first());

  if (verticalAxis) {
    verticalAxis->setRange(min, max);
  }
}

MainWindow::~MainWindow() { delete ui; }
