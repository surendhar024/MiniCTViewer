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

    QPixmap pixmap(imageFiles[currentSlice]);

    scene->addPixmap(pixmap);

    ui.graphicsView->fitInView(scene->itemsBoundingRect(), Qt::KeepAspectRatio);

    ui.label_Slice->setText(
        QString("%1 / %2")
        .arg(currentSlice + 1)
        .arg(imageFiles.size()));
}
