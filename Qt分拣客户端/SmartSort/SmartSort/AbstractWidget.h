#ifndef ABSTRACTWIDGET_H
#define ABSTRACTWIDGET_H

#include <QWidget>
#include "config.h"

class AbstractWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AbstractWidget(QWidget *parent = nullptr);

signals:
    //提供统一规范的界面跳转接口
    void signalJumpWidget(WidgetIndex index);

public slots:
};

#endif // ABSTRACTWIDGET_H
