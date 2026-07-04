#ifndef CONFIG_H
#define CONFIG_H

#include <QObject>
#include <QString>
#include <QtGlobal>

//对应功能页面编号
enum WidgetIndex
{
    AD_WIDGET = 0,
    TCP_WIDGET,
    SORT_WIDGET
};

// Read Baidu AI credentials from environment variables.
// Set BAIDU_CLIENT_ID and BAIDU_CLIENT_SECRET before starting the Qt client.
const QString client_id = QString::fromLocal8Bit(qgetenv("BAIDU_CLIENT_ID"));
const QString secret_id = QString::fromLocal8Bit(qgetenv("BAIDU_CLIENT_SECRET"));

const QString baiduToken = "https://aip.baidubce.com/oauth/2.0/token?grant_type=client_credentials&client_id=%1&client_secret=%2&";
const QString baiduImageUrl = "https://aip.baidubce.com/rest/2.0/image-classify/v2/advanced_general?access_token=%1";


#endif // CONFIG_H
