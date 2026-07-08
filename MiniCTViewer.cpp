#include "MiniCTViewer.h"
#include <QFileDialog>
#include <QDir>
#include <QFileInfoList>
#include <QPixmap>
#include <QGraphicsPixmapItem>
MiniCTViewer::MiniCTViewer(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    scene = new QGraphicsScene(this);
    ui.graphicsView->setScene(scene);

    ui.horizontalSlider_2->setRange(-100, 100);
    ui.horizontalSlider_2->setValue(0);

    ui.horizontalSlider_3->setRange(-100, 100);
    ui.horizontalSlider_3->setValue(0);

    adjustmentTimer = new QTimer(this);
    adjustmentTimer->setSingleShot(true);

    currentSlice = 0;
    connect(ui.btnOpenFolder, &QPushButton::clicked,
        this,
        [this]()
        {
            QString folderPath = QFileDialog::getExistingDirectory(
                this,
                "Select Image Folder");

            if (!folderPath.isEmpty())
            {
                loadImages(folderPath);
            }
        });

    connect(ui.btnNext, &QPushButton::clicked, this, [this]()
        {
            if (currentSlice < imageFiles.size() - 1)
            {
                currentSlice++;
                displayImage();
            }
        });
    connect(ui.btnPrevious, &QPushButton::clicked,this, [this]()
        {
            if (currentSlice > 0)
            {
                currentSlice--;
                displayImage();
            }
        });

    connect(ui.horizontalSlider, &QSlider::valueChanged,
        this,
        [this](int value)
        {
            currentSlice = value;
            displayImage();
        });

    connect(ui.horizontalSlider_2, &QSlider::valueChanged,
        this,
        [this](int)
        {
            adjustmentTimer->start(20);
        });
    connect(ui.horizontalSlider_3, &QSlider::valueChanged,
        this,
        [this](int)
        {
            adjustmentTimer->start(20);
        });

    connect(adjustmentTimer, &QTimer::timeout,
        this,
        [this]()
        {
            applyImageAdjustments();
        });
}

MiniCTViewer::~MiniCTViewer()
{}

void MiniCTViewer::loadImages(const QString& folderPath)
{
    imageFiles.clear();

    QDir dir(folderPath);

    QStringList filters;
    filters << "*.png" << "*.jpg" << "*.jpeg" << "*.bmp";

    QFileInfoList files = dir.entryInfoList(filters, QDir::Files);

    for (const QFileInfo& file : files)
    {
        imageFiles.append(file.absoluteFilePath());
    }

    if (!imageFiles.isEmpty())
    {
        currentSlice = 0;

        ui.horizontalSlider->setMinimum(0);
        ui.horizontalSlider->setMaximum(imageFiles.size() - 1);
        ui.horizontalSlider->setValue(0);

        displayImage();
    }
}

void MiniCTViewer::displayImage()
{
    if (imageFiles.isEmpty())
        return;

    scene->clear();

    originalImage.load(imageFiles[currentSlice]);

    QPixmap pixmap = QPixmap::fromImage(originalImage);

    scene->addPixmap(pixmap);

    ui.graphicsView->fitInView(scene->itemsBoundingRect(), Qt::KeepAspectRatio);

    ui.label_Slice->setText(
        QString("%1 / %2")
        .arg(currentSlice + 1)
        .arg(imageFiles.size()));
}

void MiniCTViewer::applyImageAdjustments()
{
    if (originalImage.isNull())
        return;

    int brightness = ui.horizontalSlider_2->value();
    int contrast = ui.horizontalSlider_3->value();

    double contrastFactor = 1.0 + (contrast / 100.0);

    QImage adjustedImage =
        originalImage.convertToFormat(QImage::Format_ARGB32);

    for (int y = 0; y < adjustedImage.height(); ++y)
    {
        QRgb* pixels =
            reinterpret_cast<QRgb*>(adjustedImage.scanLine(y));

        for (int x = 0; x < adjustedImage.width(); ++x)
        {
            QRgb pixel = pixels[x];

            int red = qBound(
                0,
                static_cast<int>(
                    (qRed(pixel) - 128) * contrastFactor
                    + 128 + brightness),
                255);

            int green = qBound(
                0,
                static_cast<int>(
                    (qGreen(pixel) - 128) * contrastFactor
                    + 128 + brightness),
                255);

            int blue = qBound(
                0,
                static_cast<int>(
                    (qBlue(pixel) - 128) * contrastFactor
                    + 128 + brightness),
                255);

            pixels[x] = qRgb(red, green, blue);
        }
    }

    scene->clear();
    scene->addPixmap(QPixmap::fromImage(adjustedImage));
}
