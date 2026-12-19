#include "tipsupdate.h"
#include <QRandomGenerator>
#include <QDir>
#include <QTimer>
#include <QColor>

TipsUpdate::TipsUpdate(QObject *parent, QNetworkAccessManager *network)
    : QObject(parent), manager(network ? network : new QNetworkAccessManager(this)) {}

TipsUpdate::~TipsUpdate() {}

// 启动获取Tips数据
void TipsUpdate::fetchQuote() {
    if (fetching) return;
    fetching = true;
    emit tipsLoadingStarted();

    const QDir directory(":/img/img/tipsimg");
    const QStringList images = directory.entryList({"*.jpg"}, QDir::Files);
    tipsPix = QPixmap();
    if (!images.isEmpty()) {
        const int i = QRandomGenerator::global()->bounded(int(images.size()));
        tipsPix.load(directory.filePath(images.at(i)));
    }
    if (tipsPix.isNull()) {
        tipsPix = QPixmap(320, 180);
        tipsPix.fill(QColor("#E7F1F8"));
    }

    QNetworkRequest request(QUrl("https://uapis.cn/api/say"));
    request.setAttribute(QNetworkRequest::HttpPipeliningAllowedAttribute, true);
    auto *reply = manager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply] { handleReply(reply); });
    QTimer::singleShot(15000, reply, &QNetworkReply::abort);
}

// 处理网络回复
void TipsUpdate::handleReply(QNetworkReply *reply) {
    if (!reply) {
        tipsText = "网络错误: 回复为空";
        finishQuote();
        return;
    }

    if (reply->error() != QNetworkReply::NoError) {
        tipsText = "网络错误: " + reply->errorString();
        reply->deleteLater();
        finishQuote();
        return;
    }

    QByteArray data = reply->readAll();
    reply->deleteLater();

    if (data.isEmpty()) {
        tipsText = "数据为空";
    } else {
        tipsText = QString::fromUtf8(data);
    }

    finishQuote();
}

void TipsUpdate::finishQuote() {
    fetching = false;
    emit tipsReady(tipsPix, tipsText);
}
