#ifndef APPLOGIC_H
#define APPLOGIC_H

#include <QObject>
#include <QVariantMap>
#include "DataModel.h"

// Mirrors Logic.qml
// Acts as the action dispatcher between UI and DataModel
// UI calls AppLogic methods → AppLogic calls DataModel actions
class AppLogic : public QObject
{
    Q_OBJECT

public:
    explicit AppLogic(QObject *parent = nullptr);

    // Attach the data model this logic should drive
    void setDataModel(DataModel *model);

    // Actions callable from QML
    Q_INVOKABLE void fetchTodos();
    Q_INVOKABLE void fetchTodoDetails(int id);
    Q_INVOKABLE void fetchDraftTodos();
    Q_INVOKABLE void storeTodo(const QVariantMap &todo);
    Q_INVOKABLE void clearCache();
    Q_INVOKABLE void login(const QString &username, const QString &password);
    Q_INVOKABLE void logout();

    // Helper: creates a draft todo map and stores it
    Q_INVOKABLE void addTodo(const QString &title);

private:
    DataModel *m_model;
};

#endif // APPLOGIC_H
