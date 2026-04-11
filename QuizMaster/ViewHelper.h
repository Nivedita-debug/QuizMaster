#ifndef VIEWHELPER_H
#define VIEWHELPER_H

#include <QObject>
#include <QVariantMap>

// Mirrors ViewHelper.qml
// Stateless utility functions for formatting data for display in UI
class ViewHelper : public QObject
{
    Q_OBJECT

public:
    explicit ViewHelper(QObject *parent = nullptr);

    // Returns display title for a todo item
    // e.g. "Todo 5" — appends id like the original QML version
    Q_INVOKABLE QString formatTitle(const QVariantMap &todo) const;
};

#endif // VIEWHELPER_H
