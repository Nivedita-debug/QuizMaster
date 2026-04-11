#ifndef DATAMODEL_H
#define DATAMODEL_H

#include <QObject>
#include <QVariantList>
#include <QVariantMap>
#include <QSettings>
#include "RestApi.h"

// Mirrors DataModel.qml
// Owns all app data: todos list, todo details, login state
// Uses RestApi for network + QSettings for local cache
class DataModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool         isBusy       READ isBusy       NOTIFY isBusyChanged)
    Q_PROPERTY(bool         userLoggedIn READ userLoggedIn NOTIFY userLoggedInChanged)
    Q_PROPERTY(QVariantList todos        READ todos        NOTIFY todosChanged)
    Q_PROPERTY(QVariantMap  todoDetails  READ todoDetails  NOTIFY todoDetailsChanged)

public:
    explicit DataModel(QObject *parent = nullptr);

    bool         isBusy()       const;
    bool         userLoggedIn() const;
    QVariantList todos()        const;
    QVariantMap  todoDetails()  const;

    // Actions — called by AppLogic dispatcher
    Q_INVOKABLE void fetchTodos();
    Q_INVOKABLE void fetchTodoDetails(int id);
    Q_INVOKABLE void storeTodo(const QVariantMap &todo);
    Q_INVOKABLE void clearCache();
    Q_INVOKABLE void login();
    Q_INVOKABLE void logout();

signals:
    void isBusyChanged();
    void userLoggedInChanged();
    void todosChanged();
    void todoDetailsChanged();

    // Success signals
    void todoStored(QVariantMap todo);

    // Error signals
    void fetchTodosFailed(QString error);
    void fetchTodoDetailsFailed(int id, QString error);
    void storeTodoFailed(QVariantMap todo, QString error);

private:
    // Cache helpers
    QVariant    cacheGet(const QString &key)               const;
    void        cacheSet(const QString &key, const QVariant &val);

    RestApi      *m_api;
    QSettings    *m_cache;

    QVariantList  m_todos;
    QVariantMap   m_todoDetails;
    bool          m_userLoggedIn;
};

#endif // DATAMODEL_H
