#include <QCoreApplication>
#include <QtTest>

#include "tst_QuizQuestion.h"
#include "tst_QuizManager.h"
#include "tst_ViewHelper.h"
#include "tst_AppLogic.h"
#include "tst_Logger.h"
#include "tst_IntellectLevel.h"

int main(int argc, char *argv[])
{
    // QApplication is required because QuizManager uses QTimer (event loop)
    QCoreApplication app(argc, argv);
    app.setOrganizationName("NiveditaTest");
    app.setApplicationName("QuizMasterTests");

    int status{0};

    { TstQuizQuestion  t; status |= QTest::qExec(&t, argc, argv); }
    { TstQuizManager   t; status |= QTest::qExec(&t, argc, argv); }
    { TstViewHelper    t; status |= QTest::qExec(&t, argc, argv); }
    { TstAppLogic      t; status |= QTest::qExec(&t, argc, argv); }
    { TstLogger        t; status |= QTest::qExec(&t, argc, argv); }
    { TstIntellectLevel t; status |= QTest::qExec(&t, argc, argv); }

    return status;
}
