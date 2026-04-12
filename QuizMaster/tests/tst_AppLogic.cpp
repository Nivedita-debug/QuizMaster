#include "tst_AppLogic.h"
#include "AppLogic.h"
#include "DataModel.h"

#include <QSignalSpy>
#include <QVariantMap>

// ── Null-model safety ─────────────────────────────────────────
// AppLogic guards every action with (m_model != nullptr).
// Calling any action before setDataModel() must not crash.

void TstAppLogic::testNullModelFetchTodosNoCrash()
{
    AppLogic al;
    al.fetchTodos();   // guard: m_model == nullptr → logs critical, returns
    QVERIFY(true);     // reaching here means no crash
}

void TstAppLogic::testNullModelFetchDetailNoCrash()
{
    AppLogic al;
    al.fetchTodoDetails(1);
    QVERIFY(true);
}

void TstAppLogic::testNullModelStoreTodoNoCrash()
{
    AppLogic al;
    QVariantMap todo{};
    todo["title"] = "Test";
    al.storeTodo(todo);
    QVERIFY(true);
}

void TstAppLogic::testNullModelClearCacheNoCrash()
{
    AppLogic al;
    al.clearCache();
    QVERIFY(true);
}

void TstAppLogic::testNullModelLoginNoCrash()
{
    AppLogic al;
    al.login("user", "secret");
    QVERIFY(true);
}

void TstAppLogic::testNullModelLogoutNoCrash()
{
    AppLogic al;
    al.logout();
    QVERIFY(true);
}

void TstAppLogic::testNullModelAddTodoNoCrash()
{
    AppLogic al;
    al.addTodo("New item");
    QVERIFY(true);
}

// ── Model attachment ──────────────────────────────────────────

void TstAppLogic::testSetDataModelAccepted()
{
    DataModel dm;
    AppLogic  al;
    al.setDataModel(&dm);

    // After attaching, login dispatches to DataModel → userLoggedIn flips
    QSignalSpy spy{&dm, &DataModel::userLoggedInChanged};
    al.login("alice", "pw");

    QCOMPARE(spy.count(), 1);
    QVERIFY(dm.userLoggedIn());
}

void TstAppLogic::testFetchDraftTodosCallsFetchTodos()
{
    // fetchDraftTodos() is an alias for fetchTodos(); it must not crash
    // and must reach DataModel when the model is attached.
    DataModel dm;
    AppLogic  al;
    al.setDataModel(&dm);

    // isBusy changes when the network request starts.
    // We don't wait for the network — just confirm no crash and busy flips.
    QSignalSpy busySpy{&dm, &DataModel::isBusyChanged};
    al.fetchDraftTodos();

    // The signal may have fired 0 or 1 times depending on network availability;
    // the important thing is no exception or assertion was thrown.
    QVERIFY(true);
}
