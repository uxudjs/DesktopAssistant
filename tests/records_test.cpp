#include "databasemanager.h"
#include "memomanager.h"
#include "managememodialog.h"
#include "importantdaymanager.h"
#include "managedaydialog.h"
#include "adddaydialog.h"
#include <QApplication>
#include <QDir>
#include <QMessageBox>
#include <QStandardPaths>
#include <QTest>
#include <QTimer>
#include <QUuid>

class RecordsTest : public QObject {
    Q_OBJECT
    QString dbPath;
    QTimer responder;
    bool created = false;

private slots:
    void initTestCase() {
        QStandardPaths::setTestModeEnabled(true);
        QCoreApplication::setOrganizationName("DesktopAssistantTests");
        QCoreApplication::setApplicationName(QUuid::createUuid().toString(QUuid::WithoutBraces));
        const QDir root(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
        dbPath = root.filePath("data.db");
        QVERIFY(!QFile::exists(dbPath));
        QVERIFY(QSqlDatabase::isDriverAvailable("QSQLITE"));
        const auto &db = DataBaseManager::instance()->db();
        QVERIFY(db.isOpen());
        QCOMPARE(db.databaseName(), dbPath);
        created = true;
        connect(&responder, &QTimer::timeout, this, [] {
            auto *dialog = QApplication::activeModalWidget();
            if (auto *box = qobject_cast<QMessageBox *>(dialog)) {
                const auto answer = box->icon() == QMessageBox::Question
                    ? QMessageBox::Yes : QMessageBox::Ok;
                if (auto *button = box->button(answer)) button->click();
            } else if (auto *editor = qobject_cast<AddDayDialog *>(dialog)) {
                editor->setTitle("edited");
                editor->accept();
            }
        });
        responder.start(10);
    }

    void duplicateMemoTitles() {
        MemoManager manager;
        for (int i = 1; i <= 4; ++i) QVERIFY(manager.addMemo("duplicate", QString::number(i)));
        const auto recent = manager.recentMemos();
        QCOMPARE(recent.size(), 3);
        const int newest = recent.first().first;
        QCOMPARE(manager.memoContent(newest), QString("4"));
        ManageMemoDialog dialog(&manager, nullptr, newest);
        auto *editor = dialog.findChild<QTextEdit *>();
        auto *table = dialog.findChild<QTableWidget *>();
        QVERIFY(table && editor && table->currentItem());
        QCOMPARE(editor->toPlainText(), QString("4"));
        QCOMPARE(table->currentItem()->data(Qt::UserRole).toInt(), newest);
        editor->setPlainText("changed");
        QVERIFY(QMetaObject::invokeMethod(&dialog, "saveChanges", Qt::DirectConnection));
        QCOMPARE(manager.memoContent(newest), QString("changed"));
        const int oldest = table->item(0, 0)->data(Qt::UserRole).toInt();
        QCOMPARE(manager.memoContent(oldest), QString("1"));
        table->setCurrentCell(3, 0);
        QVERIFY(QMetaObject::invokeMethod(&dialog, "removeMemo", Qt::DirectConnection));
        QVERIFY(manager.memoContent(newest).isEmpty());
        QCOMPARE(manager.memoContent(oldest), QString("1"));
        QCOMPARE(table->rowCount(), 3);
    }

    void duplicateDays() {
        ImportantDayManager manager;
        for (int i = 0; i < 3; ++i) QVERIFY(manager.addDay("duplicate", QDate::currentDate()));
        ManageDayDialog dialog(&manager);
        auto *table = dialog.findChild<QTableWidget *>();
        QVERIFY(table);
        QCOMPARE(table->rowCount(), 3);
        const int first = table->item(0, 0)->data(Qt::UserRole).toInt();
        const int second = table->item(1, 0)->data(Qt::UserRole).toInt();
        const int third = table->item(2, 0)->data(Qt::UserRole).toInt();
        QVERIFY(first < second && second < third);
        const QModelIndex index = table->model()->index(1, 0);
        QVERIFY(QMetaObject::invokeMethod(&dialog, "onDoubleClick", Qt::DirectConnection,
                                          Q_ARG(QModelIndex, index)));
        QCOMPARE(table->item(1, 0)->text(), QString("edited"));
        table->setCurrentCell(2, 0);
        QVERIFY(QMetaObject::invokeMethod(&dialog, "removeDay", Qt::DirectConnection));
        QCOMPARE(table->rowCount(), 2);
        QCOMPARE(table->item(0, 0)->data(Qt::UserRole).toInt(), first);
        QCOMPARE(table->item(1, 0)->data(Qt::UserRole).toInt(), second);
    }

    void cleanupTestCase() {
        responder.stop();
        if (!created) return;
        auto &db = DataBaseManager::instance()->db();
        if (!db.isOpen() || db.databaseName() != dbPath) return;
        db.close();
        QVERIFY(QFile::remove(dbPath));
        QDir().rmdir(QFileInfo(dbPath).absolutePath());
    }
};

QTEST_MAIN(RecordsTest)
#include "records_test.moc"
