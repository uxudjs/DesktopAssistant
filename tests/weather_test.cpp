#include "weatherupdate.h"
#include "tipsupdate.h"
#include <QTest>
#include <cstring>

class FakeReply final : public QNetworkReply {
public:
    explicit FakeReply(const QNetworkRequest &request, QObject *parent) : QNetworkReply(parent) {
        setRequest(request);
        setUrl(request.url());
        open(QIODevice::ReadOnly | QIODevice::Unbuffered);
    }

    void complete(const QByteArray &payload, NetworkError error = NoError) {
        if (isFinished()) return;
        data = payload;
        if (error != NoError) setError(error, "simulated failure");
        setFinished(true);
        emit finished();
    }

    void abort() override { complete({}, OperationCanceledError); }
    qint64 bytesAvailable() const override { return data.size() + QIODevice::bytesAvailable(); }

protected:
    qint64 readData(char *out, qint64 size) override {
        if (data.isEmpty()) return -1;
        const qint64 n = qMin<qint64>(size, data.size());
        std::memcpy(out, data.constData(), size_t(n));
        data.remove(0, n);
        return n;
    }

private:
    QByteArray data;
};

class FakeManager final : public QNetworkAccessManager {
public:
    QList<FakeReply *> replies;
protected:
    QNetworkReply *createRequest(Operation, const QNetworkRequest &req, QIODevice *) override {
        auto *reply = new FakeReply(req, this);
        replies.append(reply);
        return reply;
    }
};

class WeatherTest : public QObject {
    Q_OBJECT
private slots:
    void init() {
        qunsetenv("QWEATHER_API_HOST");
        qunsetenv("QWEATHER_API_KEY");
    }

    void noCredentialsOrInvalidHost() {
        FakeManager net;
        WeatherUpdate weather(nullptr, &net);
        QStringList prompts;
        connect(&weather, &WeatherUpdate::weatherReady, this,
                [&](const QString &info, const QPixmap &, const QString *) { prompts << info; });
        weather.fetchWeather();
        qputenv("QWEATHER_API_KEY", "local-test");
        qputenv("QWEATHER_API_HOST", "example.invalid");
        weather.fetchWeather();
        QCOMPARE(net.replies.size(), 0);
        QCOMPARE(prompts.size(), 2);
        QVERIFY(prompts[0].contains("QWEATHER_API_KEY"));
        QVERIFY(prompts[1].contains("QWEATHER_API_HOST"));
    }

    void refreshAndRecovery() {
        FakeManager net;
        WeatherUpdate weather(nullptr, &net);
        qputenv("QWEATHER_API_KEY", "local-test");
        qputenv("QWEATHER_API_HOST", "unit.re.qweatherapi.com");
        QStringList reports;
        QString fourth;
        bool hasIcon = false;
        connect(&weather, &WeatherUpdate::weatherReady, this,
                [&](const QString &info, const QPixmap &pix, const QString *days) {
                    reports << info;
                    fourth = days[3];
                    hasIcon = !pix.isNull();
                });
        weather.fetchWeather();
        weather.fetchWeather();
        QCOMPARE(net.replies.size(), 2);
        for (auto *reply : net.replies) {
            const auto req = reply->request();
            QCOMPARE(req.url().scheme(), QString("https"));
            QCOMPARE(req.url().host(), QString("unit.re.qweatherapi.com"));
            QCOMPARE(req.rawHeader("X-QW-Api-Key"), QByteArray("local-test"));
            QVERIFY(!req.url().toString().contains("local-test"));
            QCOMPARE(req.attribute(QNetworkRequest::RedirectPolicyAttribute).toInt(),
                     int(QNetworkRequest::ManualRedirectPolicy));
        }
        net.replies.at(0)->complete({}, QNetworkReply::AuthenticationRequiredError);
        QVERIFY(reports.isEmpty());
        net.replies.at(1)->abort();
        QCOMPARE(reports.size(), 1);
        QVERIFY(reports.first().contains("simulated failure"));
        QVERIFY(fourth.contains("simulated failure"));

        weather.fetchWeather();
        QCOMPARE(net.replies.size(), 4);
        QJsonArray days;
        for (int i = 0; i < 4; ++i) {
            days.append(QJsonObject{{"textDay","Sunny"},{"textNight","Cloudy"},
                                    {"tempMax",QString::number(20+i)},{"tempMin","10"}});
        }
        net.replies.at(3)->complete(QJsonDocument(QJsonObject{{"daily",days}}).toJson());
        QCOMPARE(reports.size(), 1);
        net.replies.at(2)->complete(R"({"now":{"text":"晴","temp":"22"}})");
        QCOMPARE(reports.size(), 2);
        QVERIFY(reports.last().contains("22"));
        QVERIFY(fourth.contains("23"));
        QVERIFY(hasIcon);
    }

    void quoteRefreshAndFallback() {
        FakeManager net;
        TipsUpdate tips(nullptr, &net);
        QStringList reports;
        QPixmap background;
        connect(&tips, &TipsUpdate::tipsReady, this,
                [&](const QPixmap &pix, const QString &text) {
                    reports << text;
                    background = pix;
                });
        tips.fetchQuote();
        tips.fetchQuote();
        QCOMPARE(net.replies.size(), 1);
        net.replies.at(0)->abort();
        QCOMPARE(reports.size(), 1);
        QVERIFY(reports.first().contains("simulated failure"));
        QVERIFY(!background.isNull());
        tips.fetchQuote();
        QCOMPARE(net.replies.size(), 2);
        net.replies.at(1)->complete("sample");
        QCOMPARE(reports.size(), 2);
        QCOMPARE(reports.last(), QString("sample"));
    }

    void deadline() {
        FakeManager net;
        WeatherUpdate weather(nullptr, &net);
        qputenv("QWEATHER_API_KEY", "local-test");
        int ready = 0;
        connect(&weather, &WeatherUpdate::weatherReady, this, [&]() { ++ready; });
        weather.fetchWeather();
        QTRY_COMPARE_WITH_TIMEOUT(ready, 1, 20000);
        weather.fetchWeather();
        QCOMPARE(net.replies.size(), 4);
    }
};

QTEST_MAIN(WeatherTest)
#include "weather_test.moc"
