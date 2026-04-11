#include "AppLogic.h"

AppLogic::AppLogic(QObject *parent)
    : QObject(parent)
    , m_model(nullptr)
{}

void AppLogic::setDataModel(DataModel *model)
{
    m_model = model;
}

// ── Dispatcher actions ────────────────────────────────────────

void AppLogic::fetchTodos()
{
    if (m_model) m_model->fetchTodos();
}

void AppLogic::fetchTodoDetails(int id)
{
    if (m_model) m_model->fetchTodoDetails(id);
}

// Draft todos use the same storage as regular todos
void AppLogic::fetchDraftTodos()
{
    if (m_model) m_model->fetchTodos();
}

void AppLogic::storeTodo(const QVariantMap &todo)
{
    if (m_model) m_model->storeTodo(todo);
}

void AppLogic::clearCache()
{
    if (m_model) m_model->clearCache();
}

// Login: credentials can be validated here before passing to model
void AppLogic::login(const QString &username, const QString &password)
{
    Q_UNUSED(username)
    Q_UNUSED(password)
    // Extend here for real auth (e.g. API token validation)
    if (m_model) m_model->login();
}

void AppLogic::logout()
{
    if (m_model) m_model->logout();
}

// Helper: builds a draft todo and dispatches storeTodo
void AppLogic::addTodo(const QString &title)
{
    QVariantMap draft;
    draft["completed"] = false;
    draft["title"]     = title;
    draft["userId"]    = 1;
    storeTodo(draft);
}
