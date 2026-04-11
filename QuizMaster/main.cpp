#include <QApplication>
#include <FelgoApplication>
#include <QQmlApplicationEngine>
#include <QtQml>

#include "QuizManager.h"
#include "DataModel.h"
#include "AppLogic.h"
#include "ViewHelper.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    FelgoApplication felgo;
    felgo.setPreservePlatformFonts(true);

    // ── Wire up DataModel ↔ AppLogic ──────────────────────────
    DataModel dataModel;
    AppLogic  appLogic;
    appLogic.setDataModel(&dataModel);

    ViewHelper viewHelper;

    // ── Register types for use in QML ─────────────────────────
    // Quiz engine — instantiated in Main.qml as: QuizManager { id: quizManager }
    qmlRegisterType<QuizManager>("QuizApp", 1, 0, "QuizManager");

    // Expose shared C++ instances as global QML context properties
    QQmlApplicationEngine engine;
    felgo.initialize(&engine);
    felgo.setLicenseKey(PRODUCT_LICENSE_KEY);

    engine.rootContext()->setContextProperty("dataModel",  &dataModel);
    engine.rootContext()->setContextProperty("appLogic",   &appLogic);
    engine.rootContext()->setContextProperty("viewHelper", &viewHelper);

    felgo.setMainQmlFileName(QStringLiteral("qml/Main.qml"));
    engine.load(QUrl(felgo.mainQmlFileName()));

    return app.exec();
}
