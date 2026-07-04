#include "TcpWidget.h"
#include "ui_TcpWidget.h"

TcpWidget::TcpWidget(QWidget *parent) :
    AbstractWidget(parent),
    ui(new Ui::TcpWidget),
    mySocket(new QTcpSocket(this))
{
    ui->setupUi(this);
}

TcpWidget::~TcpWidget()
{
    delete ui;
}

void TcpWidget::controlA9(QByteArray data)
{
    data.append('\n');
    mySocket->write(data);
    mySocket->flush();
    qDebug() << "data:" << data;
}

void TcpWidget::on_pushButton_connect_clicked()
{
    if (mySocket->state() == QTcpSocket::ConnectedState) {
        mySocket->disconnectFromHost();
        ui->pushButton_connect->setText("连接服务器");
        ui->textEdit->append("服务器已断开连接！");
        return ;
    }

    //获取IP、PORT
    QString ip = ui->lineEdit_IP->text();
    quint16 port = ui->lineEdit_PORT->text().toUShort();
    mySocket->connectToHost(ip, port);

    if (mySocket->waitForConnected(2000)) {
        ui->textEdit->append("✅服务器连接！");
        signalJumpWidget(SORT_WIDGET);
        ui->pushButton_connect->setText("断开服务器");
    } else
        ui->textEdit->append("❌服务器连接失败！" + mySocket->errorString());
}


void TcpWidget::on_pushButton_send_clicked()
{
    if (mySocket->state() != QTcpSocket::ConnectedState) {
        ui->textEdit->append("请先连接服务器！");
        return ;
    }

    QString info = ui->lineEdit_info->text();
    if (info.isEmpty())
        return ;

    QByteArray data = info.toUtf8();
//    data.append('\n');
    mySocket->write(data);
    mySocket->flush();
}
