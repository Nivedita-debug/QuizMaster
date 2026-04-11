#ifndef VIEWHELPER_H
#define VIEWHELPER_H

#include <QObject>
#include <QVariantMap>

// Stateless utility functions for formatting data for display in the UI
class ViewHelper : public QObject
{
    Q_OBJECT

public:
    explicit ViewHelper(QObject *parent = nullptr);

    // Returns a display title for a todo item, e.g. "Todo 5"
    [[nodiscard]] Q_INVOKABLE QString formatTitle(const QVariantMap &todo) const;
};

#endif // VIEWHELPER_H
