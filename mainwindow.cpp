#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "ModalValueGrabber.hpp"
#include "Util.h"
#include "imageeffectbinarize.h"
#include "imageeffecthistogramequalizing.h"
#include "imageeffectmeaniterativeselection.h"
#include "imageeffectpercentageblackselection.h"
#include "imageeffectstretchhistogram.h"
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
    connect(ui->equalize_checkbox, &QCheckBox::checkStateChanged, this,
            &MainWindow::equalizeHistogramHandler);
    connect(ui->binarize_threshold_checkbox, &QCheckBox::checkStateChanged,
            this, &MainWindow::binarizeImageHandler);
    connect(ui->percentage_black_selection_checkbox,
            &QCheckBox::checkStateChanged, this,
            &MainWindow::blackPercentageSelectionHandler);
    connect(ui->mean_iterative_selection_checkbox,
            &QCheckBox::checkStateChanged, this,
            &MainWindow::meanIterativeSelectionHandler);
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

    QImage result_image;

    if (image_process_pipeline)
        result_image = image_process_pipeline->apply(source_image);
    else
        result_image = source_image;

    displayScaledImage(result_image);

    displayImageHistogram(result_image);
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

            image_process_pipeline = new ImageEffectStretchHistogram(
                image_process_pipeline, min, max);

            QImage image = image_process_pipeline->apply(source_image);

            displayScaledImage(image);
            displayImageHistogram(image);

        } catch (std::runtime_error &e) {
            ui->stretch_checkbox->setCheckState(Qt::CheckState::Unchecked);
        }
    } else {
        deletePipelineElement(ImageEffect::EffectType::HISTOGRAM_STRETCHING);

        QImage image = (image_process_pipeline)
                           ? image_process_pipeline->apply(source_image)
                           : source_image;

        displayScaledImage(image);
        displayImageHistogram(image);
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

    std::array<double, DOMAIN_SIZE> frequencies{};

    if (image.isNull())
        return frequencies;

    QImage rgb_image = image.convertToFormat(QImage::Format_RGB32);

    const size_t pixel_count =
        static_cast<size_t>(rgb_image.width()) * rgb_image.height();

    for (int y = 0; y < rgb_image.height(); ++y) {

        const QRgb *scanline =
            reinterpret_cast<const QRgb *>(rgb_image.constScanLine(y));

        for (int x = 0; x < rgb_image.width(); ++x) {

            const Util::YUV yuv = Util::rgbToYuv(scanline[x]);

            const int luminance = std::clamp(static_cast<int>(yuv.y), 0,
                                             static_cast<int>(DOMAIN_SIZE - 1));

            ++frequencies[luminance];
        }
    }

    for (auto &frequency : frequencies)
        frequency *= 100.0 / static_cast<double>(pixel_count);

    return frequencies;
}

std::array<double, DOMAIN_SIZE>
MainWindow::calculateYuvFrequencies(const QImage image) {

    auto frequencies = calculateFrequencies(image);

    for (auto &frequency : frequencies)
        frequency /= 100.0;

    return frequencies;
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

        for (int i = 0; i < (int)DOMAIN_SIZE; ++i)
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

std::pair<double, double>
MainWindow::calculateStretchTresholds(QBarSet *set, double low_threshold,
                                      double high_threshold) {
    double sum = 0;
    for (int i = 0; i < set->count(); ++i) {
        sum += (*set)[i];
    }

    double lowerThreshold = sum * low_threshold;
    double upperThreshold = sum * high_threshold;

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
            max = i;
            break;
        }
    }

    return {min, max};
}

QImage MainWindow::histogramEqualization(const QImage image) {
    std::array<double, DOMAIN_SIZE> frequencies =
        calculateYuvFrequencies(image);

    std::array<double, DOMAIN_SIZE> lut = {0};

    double sum = 0.0;

    for (int i = 0; i < (int)frequencies.size(); ++i) {
        sum += frequencies[i];
        lut[i] = sum;
    }

    QImage result_image;

    if (image.format() != QImage::Format_RGB32)
        result_image = image.convertToFormat(QImage::Format_RGB32);
    else
        result_image = image.copy();

    QRgb *scanline = nullptr;

    for (int y = 0; y < result_image.height(); ++y) {

        scanline = reinterpret_cast<QRgb *>(result_image.scanLine(y));

        for (int x = 0; x < result_image.width(); ++x) {
            QRgb &rgb = scanline[x];
            Util::YUV yuv = Util::rgbToYuv(rgb);

            yuv.y = 255.0 * lut[static_cast<int>(yuv.y)];

            rgb = Util::yuvToRgb(yuv);
        }
    }

    return result_image;
}

void MainWindow::setImageProcessPipeline(ImageEffect *new_pipeline) {
    if (!image_process_pipeline)
        delete image_process_pipeline;

    image_process_pipeline = new_pipeline;
}

void MainWindow::deletePipelineElement(int type) {
    if (!image_process_pipeline)
        return;
    auto head = image_process_pipeline->unlink_type(type);
    if (head != image_process_pipeline) {
        delete image_process_pipeline;
        image_process_pipeline = head;

        qInfo() << "[DELETING EFFECT]" << head;
        qInfo() << "head: " << head;
        qInfo() << "image_process_pipeline: " << image_process_pipeline;
        qInfo() << "image_process_pipeline->type: "
                << ((image_process_pipeline) ? image_process_pipeline->getType()
                                             : -1);
    }
}

void MainWindow::deletePipelineElement(ImageEffect::EffectType type) {
    deletePipelineElement(static_cast<int>(type));
}

void MainWindow::equalizeHistogramHandler(bool state) {

    if (source_image.isNull()) {

        ui->equalize_checkbox->setCheckState(Qt::CheckState::Unchecked);
        return;
    }

    if (state) {
        try {
            image_process_pipeline =
                new ImageEffectHistogramEqualizing(image_process_pipeline);

            QImage image = image_process_pipeline->apply(source_image);

            displayScaledImage(image);
            displayImageHistogram(image);

        } catch (std::runtime_error &e) {
            ui->equalize_checkbox->setCheckState(Qt::CheckState::Unchecked);
        }
    } else {
        deletePipelineElement(ImageEffect::EffectType::HISTOGRAM_EQUALIZATION);

        QImage image = (image_process_pipeline)
                           ? image_process_pipeline->apply(source_image)
                           : source_image;

        displayScaledImage(image);
        displayImageHistogram(image);
    }
}

void MainWindow::binarizeImageHandler(bool state) {

    if (source_image.isNull()) {
        ui->binarize_threshold_checkbox->setCheckState(
            Qt::CheckState::Unchecked);
        return;
    }

    if (state) {
        try {
            float user_threshold = ModalValueGrabber::getFloatFromUser(this);

            if (user_threshold == 0.0f) {
                ui->binarize_threshold_checkbox->setCheckState(
                    Qt::CheckState::Unchecked);
                return;
            }

            image_process_pipeline =
                new ImageEffectBinarize(image_process_pipeline, user_threshold);

            QImage image = image_process_pipeline->apply(source_image);

            displayScaledImage(image);
            displayImageHistogram(image);

        } catch (std::runtime_error &e) {
            ui->binarize_threshold_checkbox->setCheckState(
                Qt::CheckState::Unchecked);
        }
    } else {
        deletePipelineElement(ImageEffect::EffectType::BINARIZATION);

        QImage image = (image_process_pipeline)
                           ? image_process_pipeline->apply(source_image)
                           : source_image;

        displayScaledImage(image);
        displayImageHistogram(image);
    }
}

void MainWindow::blackPercentageSelectionHandler(bool state) {

    if (source_image.isNull()) {
        ui->percentage_black_selection_checkbox->setCheckState(
            Qt::CheckState::Unchecked);
        return;
    }

    if (state) {
        try {
            float user_black_percent_threshold =
                ModalValueGrabber::getFloatFromUser(this);

            if (user_black_percent_threshold == 0.0f) {
                ui->percentage_black_selection_checkbox->setCheckState(
                    Qt::CheckState::Unchecked);
                return;
            }

            image_process_pipeline = new ImageEffectPercentageBlackSelection(
                image_process_pipeline, user_black_percent_threshold);

            QImage image = image_process_pipeline->apply(source_image);

            displayScaledImage(image);
            displayImageHistogram(image);

        } catch (std::runtime_error &e) {
            ui->percentage_black_selection_checkbox->setCheckState(
                Qt::CheckState::Unchecked);
        }
    } else {
        deletePipelineElement(ImageEffect::EffectType::PERCENT_BLACK);

        QImage image = (image_process_pipeline)
                           ? image_process_pipeline->apply(source_image)
                           : source_image;

        displayScaledImage(image);
        displayImageHistogram(image);
    }
}

void MainWindow::meanIterativeSelectionHandler(bool state) {

    if (source_image.isNull()) {
        ui->mean_iterative_selection_checkbox->setCheckState(
            Qt::CheckState::Unchecked);
        return;
    }

    if (state) {
        try {
            image_process_pipeline =
                new ImageEffectMeanIterativeSelection(image_process_pipeline);

            QImage image = image_process_pipeline->apply(source_image);

            displayScaledImage(image);
            displayImageHistogram(image);

        } catch (std::runtime_error &e) {
            ui->mean_iterative_selection_checkbox->setCheckState(
                Qt::CheckState::Unchecked);
        }
    } else {
        deletePipelineElement(ImageEffect::EffectType::MEAN_ITERATIVE);

        QImage image = (image_process_pipeline)
                           ? image_process_pipeline->apply(source_image)
                           : source_image;

        displayScaledImage(image);
        displayImageHistogram(image);
    }
}

MainWindow::~MainWindow() { delete ui; }
