#include "AppLogic.h"
#include "LogCategories.h"

AppLogic::AppLogic(QObject *parent)
    : QObject(parent)
{
    qCInfo(lcAppLogic) << "AppLogic initialised";
}

void AppLogic::setDataModel(DataModel *model)
{
    m_model = model;
    qCInfo(lcAppLogic) << "DataModel attached to AppLogic";
}

// ── Dispatcher actions ────────────────────────────────────────

void AppLogic::fetchTodos()
{
    qCInfo(lcAppLogic) << "dispatch → fetchTodos";
    if (m_model != nullptr) {
        m_model->fetchTodos();
    } else {
        qCCritical(lcAppLogic) << "fetchTodos called but DataModel is null";
    }
}

void AppLogic::fetchTodoDetails(int id)
{
    const int32_t safeId{static_cast<int32_t>(id)};
    qCInfo(lcAppLogic) << "dispatch → fetchTodoDetails id:" << safeId;
    if (m_model != nullptr) {
        m_model->fetchTodoDetails(static_cast<int>(safeId));
    } else {
        qCCritical(lcAppLogic) << "fetchTodoDetails called but DataModel is null";
    }
}

void AppLogic::fetchDraftTodos()
{
    qCDebug(lcAppLogic) << "dispatch → fetchDraftTodos (alias for fetchTodos)";
    fetchTodos();
}

void AppLogic::storeTodo(const QVariantMap &todo)
{
    qCInfo(lcAppLogic) << "dispatch → storeTodo title:"
                       << todo.value("title").toString();
    if (m_model != nullptr) {
        m_model->storeTodo(todo);
    } else {
        qCCritical(lcAppLogic) << "storeTodo called but DataModel is null";
    }
}

void AppLogic::clearCache()
{
    qCInfo(lcAppLogic) << "dispatch → clearCache";
    if (m_model != nullptr) {
        m_model->clearCache();
    } else {
        qCCritical(lcAppLogic) << "clearCache called but DataModel is null";
    }
}

// password is intentionally not logged or forwarded to avoid credential leakage
void AppLogic::login(const QString &username, [[maybe_unused]] const QString &password)
{
    qCInfo(lcAppLogic) << "dispatch → login user:" << username;
    if (m_model != nullptr) {
        m_model->login();
    } else {
        qCCritical(lcAppLogic) << "login called but DataModel is null";
    }
}

void AppLogic::logout()
{
    qCInfo(lcAppLogic) << "dispatch → logout";
    if (m_model != nullptr) {
        m_model->logout();
    } else {
        qCCritical(lcAppLogic) << "logout called but DataModel is null";
    }
}

void AppLogic::addTodo(const QString &title)
{
    qCInfo(lcAppLogic) << "addTodo helper — title:" << title;
    QVariantMap draft{};
    draft["completed"] = false;
    draft["title"]     = title;
    draft["userId"]    = 1;
    storeTodo(draft);
}
