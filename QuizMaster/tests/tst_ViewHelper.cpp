#include "tst_ViewHelper.h"
#include "ViewHelper.h"

#include <QVariantMap>

void TstViewHelper::testFormatTitleWithId()
{
    ViewHelper vh;
    QVariantMap todo{};
    todo["id"]    = 5;
    todo["title"] = "Buy groceries";

    const QString result{vh.formatTitle(todo)};

    QVERIFY(!result.isEmpty());
}

void TstViewHelper::testFormatTitleWithDifferentIds()
{
    ViewHelper vh;

    QVariantMap todo1{};
    todo1["id"] = 1;
    const QString r1{vh.formatTitle(todo1)};

    QVariantMap todo2{};
    todo2["id"] = 99;
    const QString r2{vh.formatTitle(todo2)};

    // Different IDs must produce different titles
    QVERIFY(r1 != r2);
}

void TstViewHelper::testFormatTitleWithEmptyMap()
{
    ViewHelper vh;
    const QVariantMap empty{};

    // Empty map is a guarded edge case — must return empty string, not crash
    const QString result{vh.formatTitle(empty)};

    QVERIFY(result.isEmpty());
}

void TstViewHelper::testFormatTitleContainsIdValue()
{
    ViewHelper vh;
    QVariantMap todo{};
    todo["id"] = 42;

    const QString result{vh.formatTitle(todo)};

    QVERIFY(result.contains("42"));
}

void TstViewHelper::testFormatTitleStartsWithTodo()
{
    ViewHelper vh;
    QVariantMap todo{};
    todo["id"] = 7;

    const QString result{vh.formatTitle(todo)};

    QVERIFY(result.startsWith("Todo"));
}
