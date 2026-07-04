#include "MainWindow.h"
#include "ui_MainWindow.h"

#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , page(0)
{
    ui->setupUi(this);

    //初始化起始页面
    setWindowIcon(QIcon(":/image/4.png"));
    setWindowTitle("智能分拣");
    ui->stackedWidget->setCurrentIndex(page);
    qDebug() << "总页数：" << ui->stackedWidget->count();

    //完成信号与槽函数绑定
    for (int i = 0; i < ui->stackedWidget->count(); ++i) {
        connect(dynamic_cast<AbstractWidget *>(ui->stackedWidget->widget(i)),
                &AbstractWidget::signalJumpWidget,
                this,
                &MainWindow::slotJumpWidget);
    }

    connect(ui->page_Sort, &SortWidget::sendInfo, this, [=](QByteArray data){
        ui->page_TCP->controlA9(data);
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::slotJumpWidget(WidgetIndex index)
{
    ui->stackedWidget->setCurrentIndex(index);
}


void MainWindow::on_pushButton_clicked()
{
    int num = ui->stackedWidget->count();
    ui->stackedWidget->setCurrentIndex(++page % num);
}
