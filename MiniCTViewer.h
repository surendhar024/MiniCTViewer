#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_MiniCTViewer.h"
#include <QGraphicsScene>
#include <QVector>
#include <QString>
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
    int currentSlice;

    void loadImages(const QString& folderPath);
    void displayImage();
};

