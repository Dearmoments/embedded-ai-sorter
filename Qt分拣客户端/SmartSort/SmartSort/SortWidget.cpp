#include "SortWidget.h"
#include "ui_SortWidget.h"

#include <QDateTime>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonArray>
#include <QMessageBox>
#include <QCoreApplication>

SortWidget::SortWidget(QWidget *parent) :
    AbstractWidget(parent),
    ui(new Ui::SortWidget)
{
    ui->setupUi(this);

    cameraInfoList = QCameraInfo::availableCameras();
}

SortWidget::~SortWidget()
{
    delete ui;
}

void SortWidget::on_pushButton_open_clicked()
{
    ui->label_camera->clear();
    ui->lineEdit_info->clear();

    QCameraInfo cameraInfo = cameraInfoList.at(0);
    camera = new QCamera(cameraInfo);
    cameraView = new QCameraViewfinder(ui->label_camera);
    cameraView->resize(ui->label_camera->size());
    camera->setViewfinder(cameraView);
    cameraView->show();

    camera->start();
    cameraImg = new QCameraImageCapture(camera);
}

void SortWidget::on_pushButton_close_clicked()
{
    camera->stop();
    cameraView->close();
    ui->label_camera->clear();
    ui->lineEdit_info->clear();

    //你自己电脑里的这个路径，没有你就新建
    QPixmap pix("D:/Qt/Project/fangzhi/SmartSort/img/1.jpg");
    pix = pix.scaled(ui->label_camera->size());
    ui->label_camera->setPixmap(pix);
}

void SortWidget::on_pushButton_return_clicked()
{
    signalJumpWidget(TCP_WIDGET);
}

void SortWidget::on_pushButton_sort_pressed()
{
    QDateTime dataTime(QDateTime::currentDateTime());
    QString time = dataTime.toString("yyyy-MM-dd-hh-mm-ss");
    imgPath = QString("D:/Qt/Project/fangzhi/SmartSort/img/%1.jpg").arg(time);
    camera->searchAndLock();
    cameraImg->capture(imgPath);
    QPixmap pix(imgPath);
    pix.toImage().save(imgPath);
}

void SortWidget::on_pushButton_sort_released()
{
    QByteArray img = Image::imageToBase64(imgPath);
       QByteArray imgData = "image=" + img;
       QByteArray replyData;
       QString url = QString(baiduToken).arg(client_id).arg(secret_id);
       QMap<QString, QString> header;
       header.insert(QString("Content-Type"), QString("application/x-www-form-urlencoded"));

       QString accessToken;
       bool result;
       result = Http::post_sync(url, header, img, replyData);
       if (result) {
           QJsonObject obj = QJsonDocument::fromJson(replyData).object();
           accessToken = obj.value("access_token").toString();
       }

       replyData.clear();
       QString imgUrl = QString(baiduImageUrl).arg(accessToken);
       result = Http::post_sync(imgUrl, header, imgData, replyData);
       if (result) {
           QJsonObject obj = QJsonDocument::fromJson(replyData).object();
           QJsonValue value = obj.value("result");
           if (value.isArray()) {
               QJsonValue first = value.toArray().at(0);
               if (first.isObject()) {
                   QString goodsName = first.toObject().value("keyword").toString();
                   qDebug() << goodsName;
                   ui->lineEdit_info->setText(goodsName);
                    if (goodsName == "鼠标") {
                        emit sendInfo("1");
                    }
                   return ;
               }
           }
       }

       ui->lineEdit_info->setText("未知商品，请重新分拣！");
}
