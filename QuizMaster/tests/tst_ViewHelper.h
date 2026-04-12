#pragma once

#include <QObject>
#include <QtTest>

class TstViewHelper : public QObject
{
    Q_OBJECT

private slots:
    void testFormatTitleWithId();
    void testFormatTitleWithDifferentIds();
    void testFormatTitleWithEmptyMap();
    void testFormatTitleContainsIdValue();
    void testFormatTitleStartsWithTodo();
};
