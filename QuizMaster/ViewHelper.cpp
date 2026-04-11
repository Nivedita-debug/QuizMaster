#include "ViewHelper.h"
#include "LogCategories.h"

ViewHelper::ViewHelper(QObject *parent)
    : QObject(parent)
{
    qCDebug(lcViewHelper) << "ViewHelper initialised";
}

QString ViewHelper::formatTitle(const QVariantMap &todo) const
{
    if (todo.isEmpty()) {
        qCWarning(lcViewHelper) << "formatTitle called with empty todo map";
        return QString();
    }
    QString title = QObject::tr("Todo") + " " + todo.value("id").toString();
    qCDebug(lcViewHelper) << "formatTitle →" << title;
    return title;
}
