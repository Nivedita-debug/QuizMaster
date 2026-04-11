#ifndef DATAMODEL_H
#define DATAMODEL_H

#include <cstdint>
#include <QObject>
#include <QVariantList>
#include <QVariantMap>
#include <QSettings>
#include "RestApi.h"

// Owns all app data: todos list, todo details, login state.
// Uses RestApi for network requests and QSettings for local cache.
class DataModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool         isBusy       READ isBusy       NOTIFY isBusyChanged)
    Q_PROPERTY(bool         userLoggedIn READ userLoggedIn NOTIFY userLoggedInChanged)
    Q_PROPERTY(QVariantList todos        READ todos        NOTIFY todosChanged)
    Q_PROPERTY(QVariantMap  todoDetails  READ todoDetails  NOTIFY todoDetailsChanged)

public:
    explicit DataModel(QObject *parent = nullptr);

    [[nodiscard]] bool         isBusy()       const;
    [[nodiscard]] bool         userLoggedIn() const;
    [[nodiscard]] QVariantList todos()        const;
    [[nodiscard]] QVariantMap  todoDetails()  const;

    // Qt moc requires plain 'int' for Q_INVOKABLE parameters exposed to QML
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

    void todoStored(QVariantMap todo);

    // Qt moc requires plain 'int' in signal signatures
    void fetchTodosFailed(QString error);
    void fetchTodoDetailsFailed(int id, QString error);
    void storeTodoFailed(QVariantMap todo, QString error);

private:
    [[nodiscard]] QVariant cacheGet(const QString &key) const;
    void                   cacheSet(const QString &key, const QVariant &val);

    // m_api and m_cache are parented to 'this' — destroyed by QObject destructor
    RestApi   *m_api{nullptr};
    QSettings *m_cache{nullptr};

    QVariantList m_todos{};
    QVariantMap  m_todoDetails{};
    bool         m_userLoggedIn{false};
};

#endif // DATAMODEL_H
