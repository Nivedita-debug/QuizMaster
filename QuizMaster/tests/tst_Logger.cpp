#include "tst_Logger.h"
#include "Logger.h"

#include <QFile>

// Logger tests install and shut down the message handler.
// cleanupTestCase() guarantees shutdown even if a test slot fails mid-way.
void TstLogger::cleanupTestCase()
{
    Logger::shutdown();
}

// ── Before install ────────────────────────────────────────────

void TstLogger::testLogFilePathEmptyBeforeInstall()
{
    // Logger has not been installed yet in this test run —
    // logFilePath() should return an empty string.
    const QString path{Logger::logFilePath()};
    QVERIFY(path.isEmpty());
}

// ── install() ────────────────────────────────────────────────

void TstLogger::testInstallDoesNotCrash()
{
    Logger::install();
    QVERIFY(true);   // reaching here means no exception or abort
}

void TstLogger::testLogFilePathNotEmptyAfterInstall()
{
    // install() was called in the previous slot; path must be non-empty.
    const QString path{Logger::logFilePath()};
    QVERIFY(!path.isEmpty());
}

void TstLogger::testLogFileExistsOnDisk()
{
    const QString path{Logger::logFilePath()};
    QVERIFY(!path.isEmpty());
    QVERIFY(QFile::exists(path));
}

// ── shutdown() ───────────────────────────────────────────────

void TstLogger::testShutdownDoesNotCrash()
{
    Logger::shutdown();
    QVERIFY(true);
}

void TstLogger::testLogFilePathEmptyAfterShutdown()
{
    // After shutdown, the file handle is released → path returns empty.
    const QString path{Logger::logFilePath()};
    QVERIFY(path.isEmpty());
}
