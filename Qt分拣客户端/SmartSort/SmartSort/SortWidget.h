#ifndef SORTWIDGET_H
#define SORTWIDGET_H

#include "AbstractWidget.h"
#include "Http.h"
#include "Image.h"

#include <QCamera>
#include <QCameraInfo>
#include <QCameraViewfinder>
#include <QCameraImageCapture>

namespace Ui {
class SortWidget;
}

class SortWidget : public AbstractWidget
{
    Q_OBJECT

public:
    explicit SortWidget(QWidget *parent = nullptr);
    ~SortWidget();

signals:
    void sendInfo(QByteArray data);

private slots:
    void on_pushButton_open_clicked();

    void on_pushButton_close_clicked();

    void on_pushButton_return_clicked();

    void on_pushButton_sort_pressed();

    void on_pushButton_sort_released();

private:
    Ui::SortWidget *ui;

    //创建摄像头对象
    QList<QCameraInfo> cameraInfoList;
    QCamera *camera;
    QCameraViewfinder *cameraView;
    QCameraImageCapture *cameraImg;

    QString imgPath; //分拣图片
};

#endif // SORTWIDGET_H
