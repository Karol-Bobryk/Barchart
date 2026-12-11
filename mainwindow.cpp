#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QBarSeries>
#include <QBarSet>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);

  auto *set = new QBarSet("Sales");
  *set << 20 << 50 << 80 << 40;

  graph = new QBarSeries(this);

  graph->append(set);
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

  // TODO: add calculating bar set
}

void MainWindow::displayScaledCurrentImage() {
  ui->image_label->setPixmap(QPixmap::fromImage(source_image)
                                 .scaled(ui->image_label->size(),
                                         Qt::KeepAspectRatio,
                                         Qt::SmoothTransformation));
}

MainWindow::~MainWindow() { delete ui; }
