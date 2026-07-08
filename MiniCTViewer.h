#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_MiniCTViewer.h"
#include <QGraphicsScene>
#include <QVector>
#include <QString>
#include <QImage>
#include <QTimer>
#include <QGraphicsPixmapItem>
class MiniCTViewer : public QMainWindow
{
    Q_OBJECT

public:
    MiniCTViewer(QWidget *parent = nullptr);    
    ~MiniCTViewer();

private:
    Ui::MiniCTViewerClass ui;
        
    QGraphicsScene* scene;
    QVector<QString> imageFiles;
    QImage originalImage;
    int currentSlice;
    QTimer* adjustmentTimer;
    void loadImages(const QString& folderPath);
    void displayImage(bool fitView = false);
    void applyImageAdjustments();
    QGraphicsPixmapItem* imageItem = nullptr;
};

