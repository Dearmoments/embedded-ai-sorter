#ifndef TCPWIDGET_H
#define TCPWIDGET_H

#include "AbstractWidget.h"
#include <QTcpSocket>

namespace Ui {
class TcpWidget;
}

class TcpWidget : public AbstractWidget
{
    Q_OBJECT

public:
    explicit TcpWidget(QWidget *parent = nullptr);
    ~TcpWidget();

public slots:
        void controlA9(QByteArray data);

private slots:
    void on_pushButton_connect_clicked();

    void on_pushButton_send_clicked();

private:
    Ui::TcpWidget *ui;
    QTcpSocket *mySocket;//创建客户端网络套接字
};

#endif // TCPWIDGET_H
