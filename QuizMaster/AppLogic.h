#ifndef APPLOGIC_H
#define APPLOGIC_H

#include <cstdint>
#include <QObject>
#include <QVariantMap>
#include "DataModel.h"

// Acts as the action dispatcher between the UI and DataModel.
// QML calls AppLogic methods → AppLogic calls DataModel actions.
class AppLogic : public QObject
{
    Q_OBJECT

public:
    explicit AppLogic(QObject *parent = nullptr);

    void setDataModel(DataModel *model);

    // Qt moc requires plain 'int' for Q_INVOKABLE parameters exposed to QML
    Q_INVOKABLE void fetchTodos();
    Q_INVOKABLE void fetchTodoDetails(int id);
    Q_INVOKABLE void fetchDraftTodos();
    Q_INVOKABLE void storeTodo(const QVariantMap &todo);
    Q_INVOKABLE void clearCache();
    Q_INVOKABLE void login(const QString &username, const QString &password);
    Q_INVOKABLE void logout();
    Q_INVOKABLE void addTodo(const QString &title);

private:
    DataModel *m_model{nullptr};
};

#endif // APPLOGIC_H
