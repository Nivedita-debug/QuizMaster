#include "DataModel.h"
#include <QJsonDocument>

DataModel::DataModel(QObject *parent)
    : QObject(parent)
    , m_userLoggedIn(false)
{
    m_api   = new RestApi(this);
    m_cache = new QSettings("QuizMaster", "cache", this);

    // Propagate busy state from api
    connect(m_api, &RestApi::busyChanged,
            this,  &DataModel::isBusyChanged);
}

// ── Property getters ──────────────────────────────────────────
bool         DataModel::isBusy()       const { return m_api->busy(); }
bool         DataModel::userLoggedIn() const { return m_userLoggedIn; }
QVariantList DataModel::todos()        const { return m_todos; }
QVariantMap  DataModel::todoDetails()  const { return m_todoDetails; }

// ── Cache helpers ─────────────────────────────────────────────
QVariant DataModel::cacheGet(const QString &key) const
{
    return m_cache->value(key);
}

void DataModel::cacheSet(const QString &key, const QVariant &val)
{
    m_cache->setValue(key, val);
    m_cache->sync();
}

// ── Actions ───────────────────────────────────────────────────

// Action 1: fetchTodos — checks cache first then loads from API
void DataModel::fetchTodos()
{
    QVariant cached = cacheGet("todos");
    if (cached.isValid()) {
        m_todos = cached.toList();
        emit todosChanged();
    }

    m_api->getTodos(
        [this, cached](QVariantList data) {
            cacheSet("todos", data);
            m_todos = data;
            emit todosChanged();
        },
        [this, cached](QString err) {
            if (!cached.isValid())
                emit fetchTodosFailed(err);
        });
}

// Action 2: fetchTodoDetails — checks cache first then loads from API
void DataModel::fetchTodoDetails(int id)
{
    QString key = "todo_" + QString::number(id);
    QVariant cached = cacheGet(key);
    if (cached.isValid()) {
        m_todoDetails[QString::number(id)] = cached;
        emit todoDetailsChanged();
    }

    m_api->getTodoById(id,
        [this, id, key, cached](QVariantMap data) {
            cacheSet(key, data);
            m_todoDetails[QString::number(id)] = data;
            emit todoDetailsChanged();
        },
        [this, id, cached](QString err) {
            if (!cached.isValid())
                emit fetchTodoDetailsFailed(id, err);
        });
}

// Action 3: storeTodo — posts to API then updates local cache & list
void DataModel::storeTodo(const QVariantMap &todo)
{
    m_api->addTodo(todo,
        [this](QVariantMap data) {
            // Dummy API always returns id 201 — use local list size instead
            data["id"] = m_todos.size() + 1;

            // Cache the new item details
            cacheSet("todo_" + QString::number(data["id"].toInt()), data);

            // Prepend to list and update cache
            m_todos.prepend(data);
            cacheSet("todos", m_todos);
            emit todosChanged();
            emit todoStored(data);
        },
        [this, todo](QString err) {
            emit storeTodoFailed(todo, err);
        });
}

// Action 4: clearCache — wipes all stored values
void DataModel::clearCache()
{
    m_cache->clear();
    m_cache->sync();
}

// Action 5 & 6: login / logout
void DataModel::login()
{
    m_userLoggedIn = true;
    emit userLoggedInChanged();
}

void DataModel::logout()
{
    m_userLoggedIn = false;
    emit userLoggedInChanged();
}
