#include "AdWidget.h"
#include "ui_AdWidget.h"

AdWidget::AdWidget(QWidget *parent) :
    AbstractWidget(parent),
    ui(new Ui::AdWidget)
{
    ui->setupUi(this);
}

AdWidget::~AdWidget()
{
    delete ui;
}
