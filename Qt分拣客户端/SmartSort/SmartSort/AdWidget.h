#ifndef ADWIDGET_H
#define ADWIDGET_H

#include "AbstractWidget.h"

namespace Ui {
class AdWidget;
}

class AdWidget : public AbstractWidget
{
    Q_OBJECT

public:
    explicit AdWidget(QWidget *parent = nullptr);
    ~AdWidget();

private:
    Ui::AdWidget *ui;
};

#endif // ADWIDGET_H
