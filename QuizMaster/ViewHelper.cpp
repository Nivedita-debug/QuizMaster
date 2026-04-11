#include "ViewHelper.h"

ViewHelper::ViewHelper(QObject *parent)
    : QObject(parent)
{}

// Mirrors ViewHelper.qml → formatTitle(todo)
// Returns empty string if todo is invalid, otherwise "Todo {id}"
QString ViewHelper::formatTitle(const QVariantMap &todo) const
{
    if (todo.isEmpty())
        return QString();

    return QObject::tr("Todo") + " " + todo.value("id").toString();
}
