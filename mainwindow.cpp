#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "Util.h"
#include <QBarCategoryAxis>
#include <QBarSeries>
#include <QBarSet>
#include <QColorSpace>
#include <QFileDialog>
#include <QMessageBox>
#include <QValueAxis>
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
    connect(ui->stretch_checkbox, &QCheckBox::checkStateChanged, this,
            &MainWindow::stretchHistogramHandler);
}

void MainWindow::loadImageHandler(bool /*_*/) {
    QUrl image_url = QFileDialog::getOpenFileUrl(
        this, "Pick an image to load into the program", QUrl(),
        "Images (*.png *.xpm *.jpg *.jpeg)");

    if (image_url.isEmpty())
        return;

    if (!image_url.isLocalFile())
        throw "cannot use non-local file";

    source_image = QImage(image_url.path());

    if (source_image.isNull())
        throw "failed to write to an image";

    displayScaledImage(source_image);

    displayImageHistogram(source_image);
}

void MainWindow::stretchHistogramHandler(bool state) {
    if (source_image.isNull()) {

        ui->stretch_checkbox->setCheckState(Qt::CheckState::Unchecked);
        return;
    }

    if (state) {
        try {
            QBarSet *set = graph->barSets()[0];

            auto [min, max] = calculateStretchTresholds(set);

            QImage image = contrastStretching(source_image, min, max);

            displayScaledImage(image);
            displayImageHistogram(image);

        } catch (std::runtime_error e) {
            ui->stretch_checkbox->setCheckState(Qt::CheckState::Unchecked);
        }
    } else {
        displayScaledImage(source_image);
        displayImageHistogram(source_image);
    }
}

void MainWindow::displayScaledImage(QImage image) {
    ui->image_label->setPixmap(QPixmap::fromImage(image).scaled(
        ui->image_label->size(), Qt::KeepAspectRatio,
        Qt::SmoothTransformation));
}

QBarSet *
MainWindow::calculateBarSet(std::array<double, DOMAIN_SIZE> frequencies) {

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

    for (auto &v : values)
        v *= 100.0 / (double)pixel_count;

    return values;
}

void MainWindow::setupAxes(std::array<double, DOMAIN_SIZE> frequency_values) {

    double highest_frequency =
        *std::max_element(frequency_values.begin(), frequency_values.end());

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

void MainWindow::displayImageHistogram(const QImage image) {

    auto frequencies = calculateFrequencies(image);
    auto *values_set = calculateBarSet(frequencies);

    graph->clear();
    graph->append(values_set);

    setupAxes(frequencies);
}

void MainWindow::setVerticalRange(QChart *chart, double min, double max) {
    if (!chart)
        return;

    auto *verticalAxis =
        qobject_cast<QValueAxis *>(chart->axes(Qt::Vertical).first());

    if (verticalAxis) {
        verticalAxis->setRange(min, max);
    }
}

QImage MainWindow::contrastStretching(const QImage image, int min, int max) {

    if (image.isNull()) {
        qInfo() << "Cannot stretch a null image";
        QMessageBox::warning(nullptr, "Image conversion failure",
                             "Cannot operate on null images");
        throw std::runtime_error(
            "Cannot perform contrast stretch on a null image");
    }

    QImage result_image;

    if (image.format() != QImage::Format_RGB32)
        result_image = image.convertToFormat(QImage::Format_RGB32);
    else
        result_image = image.copy();

    for (int y = 0; y < result_image.height(); ++y) {
        QRgb *line = reinterpret_cast<QRgb *>(result_image.scanLine(y));

        for (int x = 0; x < result_image.width(); ++x) {
            Util::YUV yuv = Util::rgbToYuv(line[x]);
            QRgb &rgb = line[x];

            yuv.y = std::clamp(255.0 * (yuv.y - min) / (double)(max - min), 0.0,
                               255.0);

            rgb = Util::yuvToRgb(yuv);
        }
    }

    return result_image;
}

std::pair<double, double>
MainWindow::calculateStretchTresholds(QBarSet *set, double low_treshold,
                                      double high_treshold) {

    double sum = 0;
    for (int i = 0; i < set->count(); ++i) {
        sum += (*set)[i];
    }

    double lowerThreshold = sum * lowerThreshold;
    double upperThreshold = sum * high_treshold;

    double cumulative = 0;

    int min = 0;
    int max = 255;

    for (int i = 0; i < set->count(); ++i) {
        cumulative += (*set)[i];

        if (cumulative >= lowerThreshold) {
            min = i;
            break;
        }
    }

    cumulative = 0;

    for (int i = 0; i < set->count(); ++i) {
        cumulative += (*set)[i];

        if (cumulative >= upperThreshold) {
            if (cumulative >= upperThreshold) {
                max = i;
                break;
            }
        }
    }

    return {min, max};
}

MainWindow::~MainWindow() { delete ui; }
