#pragma once

#include <QObject>
#include <QtTest>

class TstAppLogic : public QObject
{
    Q_OBJECT

private slots:
    // Null-model safety — none of these should crash
    void testNullModelFetchTodosNoCrash();
    void testNullModelFetchDetailNoCrash();
    void testNullModelStoreTodoNoCrash();
    void testNullModelClearCacheNoCrash();
    void testNullModelLoginNoCrash();
    void testNullModelLogoutNoCrash();
    void testNullModelAddTodoNoCrash();

    // Model attachment
    void testSetDataModelAccepted();
    void testFetchDraftTodosCallsFetchTodos();
};
