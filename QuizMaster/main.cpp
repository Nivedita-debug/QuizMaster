#include <cstdint>
#include <QApplication>
#include <FelgoApplication>
#include <QQmlApplicationEngine>
#include <QtQml>

#include "Logger.h"
#include "LogCategories.h"
#include "QuizManager.h"
#include "DataModel.h"
#include "AppLogic.h"
#include "ViewHelper.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setOrganizationName("Nivedita");
    app.setApplicationName("QuizMaster");
    app.setApplicationVersion("1.0.0");

    // ── 1. Initialise logger FIRST — before everything else ───
    Logger::install();
    qCInfo(lcApp) << "========== QuizMaster starting — v"
                  << app.applicationVersion() << "==========";

    // ── 2. Felgo setup ────────────────────────────────────────
    FelgoApplication felgo;
    felgo.setPreservePlatformFonts(true);

    // ── 3. Wire DataModel <-> AppLogic ────────────────────────
    qCInfo(lcApp) << "Constructing application services";
    DataModel  dataModel;
    AppLogic   appLogic;
    ViewHelper viewHelper;
    appLogic.setDataModel(&dataModel);

    // ── 4. Register QuizManager as a QML type ────────────────
    qmlRegisterType<QuizManager>("QuizApp", 1, 0, "QuizManager");
    qCInfo(lcApp) << "QML types registered";

    // ── 5. Set up QML engine ──────────────────────────────────
    QQmlApplicationEngine engine;
    felgo.initialize(&engine);
    felgo.setLicenseKey(PRODUCT_LICENSE_KEY);

    engine.rootContext()->setContextProperty("dataModel",  &dataModel);
    engine.rootContext()->setContextProperty("appLogic",   &appLogic);
    engine.rootContext()->setContextProperty("viewHelper", &viewHelper);

    // ── 6. Load QML ───────────────────────────────────────────
    qCInfo(lcApp) << "Loading QML entry point";
    felgo.setMainQmlFileName(QStringLiteral("qml/Main.qml"));
    engine.load(QUrl(felgo.mainQmlFileName()));

    if (engine.rootObjects().isEmpty()) {
        qCCritical(lcApp) << "QML engine failed to load — aborting";
        Logger::shutdown();
        return -1;
    }

    qCInfo(lcApp) << "QML engine loaded successfully — entering event loop";

    const int32_t result{app.exec()};

    // ── 7. Shutdown ───────────────────────────────────────────
    qCInfo(lcApp) << "Application exiting — result code:" << result;
    Logger::shutdown();

    return result;
}
