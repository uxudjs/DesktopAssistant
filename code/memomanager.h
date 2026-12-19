#ifndef MEMOMANAGER_H
#define MEMOMANAGER_H

#include <QObject>
#include <QList>
#include <QPair>
#include <QString>
#include <QSqlDatabase>

// 备忘录管理类
class MemoManager : public QObject {
    Q_OBJECT

public:
    // 构造函数
    explicit MemoManager(QObject *parent = nullptr);

    // 添加备忘录
    bool addMemo(const QString &title, const QString &content);

    // 首页仅显示最近三条，保留主键以区分同名备忘录
    QList<QPair<int, QString>> recentMemos() const;

    // 根据ID获取备忘录内容
    QString memoContent(int id);

    // 根据ID删除备忘录
    bool delMemo(int id);

    // 根据ID更新备忘录
    bool updateMemo(int id, const QString &newTitle, const QString &newContent);

private:
    // 数据库连接对象
    QSqlDatabase m_db;
};

#endif // MEMOMANAGER_H
