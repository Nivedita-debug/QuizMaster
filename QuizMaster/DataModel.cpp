#include "DataModel.h"
#include "LogCategories.h"

DataModel::DataModel(QObject *parent)
    : QObject(parent)
{
    m_api   = new RestApi(this);
    m_cache = new QSettings("QuizMaster", "cache", this);

    connect(m_api, &RestApi::busyChanged,
            this,  &DataModel::isBusyChanged);

    qCInfo(lcDataModel) << "DataModel initialised — cache group:" << m_cache->group();
}

bool         DataModel::isBusy()       const { return m_api->busy(); }
bool         DataModel::userLoggedIn() const { return m_userLoggedIn; }
QVariantList DataModel::todos()        const { return m_todos; }
QVariantMap  DataModel::todoDetails()  const { return m_todoDetails; }

// ── Cache helpers ─────────────────────────────────────────────
QVariant DataModel::cacheGet(const QString &key) const
{
    const QVariant val{m_cache->value(key)};
    qCDebug(lcDataModel) << "Cache GET" << key
                         << (val.isValid() ? "— HIT" : "— MISS");
    return val;
}

void DataModel::cacheSet(const QString &key, const QVariant &val)
{
    m_cache->setValue(key, val);
    m_cache->sync();
    qCDebug(lcDataModel) << "Cache SET" << key;
}

// ── fetchTodos ────────────────────────────────────────────────
void DataModel::fetchTodos()
{
    qCInfo(lcDataModel) << "fetchTodos — checking cache";
    const QVariant cached{cacheGet("todos")};

    if (cached.isValid()) {
        m_todos = cached.toList();
        emit todosChanged();
        qCInfo(lcDataModel) << "fetchTodos — served" << m_todos.size()
                            << "items from cache";
    }

    m_api->getTodos(
        [this, cached](QVariantList data) {
            qCInfo(lcDataModel) << "fetchTodos — network returned"
                                << data.size() << "items";
            cacheSet("todos", data);
            m_todos = data;
            emit todosChanged();
        },
        [this, cached](QString err) {
            if (!cached.isValid()) {
                qCCritical(lcDataModel) << "fetchTodos failed (no cache fallback):" << err;
                emit fetchTodosFailed(err);
            } else {
                qCWarning(lcDataModel) << "fetchTodos network error (served from cache):" << err;
            }
        });
}

// ── fetchTodoDetails ──────────────────────────────────────────
void DataModel::fetchTodoDetails(int id)
{
    const int32_t safeId{static_cast<int32_t>(id)};
    qCInfo(lcDataModel) << "fetchTodoDetails — id:" << safeId;
    const QString  key{QStringLiteral("todo_") + QString::number(safeId)};
    const QVariant cached{cacheGet(key)};

    if (cached.isValid()) {
        m_todoDetails[QString::number(safeId)] = cached;
        emit todoDetailsChanged();
        qCInfo(lcDataModel) << "fetchTodoDetails — served id" << safeId << "from cache";
    }

    m_api->getTodoById(safeId,
        [this, safeId, key, cached](QVariantMap data) {
            qCInfo(lcDataModel) << "fetchTodoDetails — network returned id" << safeId;
            cacheSet(key, data);
            m_todoDetails[QString::number(safeId)] = data;
            emit todoDetailsChanged();
        },
        [this, safeId, cached](QString err) {
            if (!cached.isValid()) {
                qCCritical(lcDataModel) << "fetchTodoDetails failed — id:" << safeId
                                        << "error:" << err;
                emit fetchTodoDetailsFailed(static_cast<int>(safeId), err);
            } else {
                qCWarning(lcDataModel) << "fetchTodoDetails network error (cache fallback used) — id:"
                                       << safeId << err;
            }
        });
}

// ── storeTodo ─────────────────────────────────────────────────
void DataModel::storeTodo(const QVariantMap &todo)
{
    qCInfo(lcDataModel) << "storeTodo —" << todo.value("title").toString();

    m_api->addTodo(todo,
        [this](QVariantMap data) {
            data["id"] = m_todos.size() + 1;
            cacheSet("todo_" + QString::number(data["id"].toInt()), data);
            m_todos.prepend(data);
            cacheSet("todos", m_todos);
            emit todosChanged();
            emit todoStored(data);
            qCInfo(lcDataModel) << "storeTodo succeeded — local id:"
                                << data["id"].toInt();
        },
        [this, todo](QString err) {
            qCCritical(lcDataModel) << "storeTodo failed —"
                                    << todo.value("title").toString()
                                    << "| error:" << err;
            emit storeTodoFailed(todo, err);
        });
}

// ── clearCache ────────────────────────────────────────────────
void DataModel::clearCache()
{
    m_cache->clear();
    m_cache->sync();
    qCInfo(lcDataModel) << "Cache cleared";
}

// ── login / logout ────────────────────────────────────────────
void DataModel::login()
{
    qCInfo(lcDataModel) << "User logged IN";
    m_userLoggedIn = true;
    emit userLoggedInChanged();
}

void DataModel::logout()
{
    qCInfo(lcDataModel) << "User logged OUT";
    m_userLoggedIn = false;
    emit userLoggedInChanged();
}
