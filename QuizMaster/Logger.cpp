#include "Logger.h"

#include <QDateTime>
#include <QDir>
#include <QStandardPaths>
#include <QFileInfo>
#include <QStringList>
#include <QLoggingCategory>
#include <QMutexLocker>
#include <QtGlobal>
#include <iostream>

// ── Static member definitions ─────────────────────────────────
QFile       *Logger::s_file   = nullptr;
QTextStream *Logger::s_stream = nullptr;
QMutex       Logger::s_mutex;

// ── install() ─────────────────────────────────────────────────
void Logger::install()
{
    // Determine platform log directory
    // Android: /sdcard/Android/data/<pkg>/files/logs/
    // Desktop: AppData/Roaming/QuizMaster/logs/
    QString logDir = QStandardPaths::writableLocation(
                         QStandardPaths::AppDataLocation) + "/logs";
    QDir().mkpath(logDir);

    // Rotate old log files before opening a new one
    rotateLogs(logDir);

    // New log file named by launch timestamp
    QString timestamp = QDateTime::currentDateTime()
                            .toString("yyyy-MM-dd_HH-mm-ss");
    QString path = logDir + "/quizmaster_" + timestamp + ".log";

    s_file   = new QFile(path);
    s_stream = nullptr;

    if (s_file->open(QIODevice::WriteOnly | QIODevice::Text)) {
        s_stream = new QTextStream(s_file);
        // QTextStream defaults to locale encoding on Windows;
        // force UTF-8 so emoji and unicode log output is preserved
        s_file->setTextModeEnabled(false);   // write raw bytes
    }

    // Install custom handler
    qInstallMessageHandler(Logger::messageHandler);

    // Apply default log rules:
    //   DEBUG off in Release (Qt already does this, but explicit is clearer)
    //   All categories enabled by default
#ifdef QT_NO_DEBUG
    QLoggingCategory::setFilterRules(
        "quizmaster.*.debug=false\n"
        "quizmaster.*.info=true\n"
        "quizmaster.*.warning=true\n"
        "quizmaster.*.critical=true\n"
    );
#else
    // Development: all levels on for all quizmaster categories
    QLoggingCategory::setFilterRules(
        "quizmaster.*.debug=true\n"
    );
#endif

    // Write session header
    if (s_stream) {
        *s_stream << "========================================\n"
                  << "  QuizMaster Log Session\n"
                  << "  Started: " << QDateTime::currentDateTime()
                                              .toString(Qt::ISODate) << "\n"
#ifdef QT_NO_DEBUG
                  << "  Build:   RELEASE\n"
#else
                  << "  Build:   DEBUG\n"
#endif
                  << "========================================\n";
        s_stream->flush();
    }
}

// ── shutdown() ────────────────────────────────────────────────
void Logger::shutdown()
{
    QMutexLocker lock(&s_mutex);
    if (s_stream) {
        *s_stream << "\n[SESSION END] "
                  << QDateTime::currentDateTime().toString(Qt::ISODate)
                  << "\n";
        s_stream->flush();
        delete s_stream;
        s_stream = nullptr;
    }
    if (s_file) {
        s_file->close();
        delete s_file;
        s_file = nullptr;
    }
    qInstallMessageHandler(nullptr); // restore default handler
}

// ── logFilePath() ─────────────────────────────────────────────
QString Logger::logFilePath()
{
    return s_file ? s_file->fileName() : QString();
}

// ── messageHandler() ──────────────────────────────────────────
void Logger::messageHandler(QtMsgType type,
                             const QMessageLogContext &context,
                             const QString &msg)
{
    QMutexLocker lock(&s_mutex);

    // ── Level tag ──────────────────────────────────────────────
    const char *levelTag = nullptr;
    switch (type) {
    case QtDebugMsg:    levelTag = "[DEBUG   ]"; break;
    case QtInfoMsg:     levelTag = "[INFO    ]"; break;
    case QtWarningMsg:  levelTag = "[WARNING ]"; break;
    case QtCriticalMsg: levelTag = "[CRITICAL]"; break;
    case QtFatalMsg:    levelTag = "[FATAL   ]"; break;
    }

    // ── Category (from QLoggingCategory) ───────────────────────
    QString category = context.category
                       ? QString(context.category) : "default";

    // ── Source location (debug builds only) ────────────────────
    QString location;
#ifndef QT_NO_DEBUG
    if (context.file && context.function) {
        location = QString(" (%1:%2)")
                   .arg(QFileInfo(context.file).fileName())
                   .arg(context.line);
    }
#endif

    // ── Assemble the log line ───────────────────────────────────
    QString line = QString("%1 %2 [%3]%4 %5")
                   .arg(QDateTime::currentDateTime()
                            .toString("yyyy-MM-dd HH:mm:ss.zzz"))
                   .arg(levelTag)
                   .arg(category)
                   .arg(location)
                   .arg(msg);

    // ── Write to file ───────────────────────────────────────────
    if (s_stream) {
        *s_stream << line << "\n";
        s_stream->flush();
    }

    // ── Mirror to stderr (Qt Creator Application Output) ───────
    std::cerr << line.toLocal8Bit().constData() << std::endl;

    // Fatal: flush everything then abort
    if (type == QtFatalMsg) {
        if (s_stream) s_stream->flush();
        abort();
    }
}

// ── rotateLogs() ──────────────────────────────────────────────
// Keep only the most recent MAX_LOG_FILES files; delete the rest
void Logger::rotateLogs(const QString &logDir)
{
    QDir dir(logDir);
    QStringList files = dir.entryList({"quizmaster_*.log"},
                                       QDir::Files,
                                       QDir::Time | QDir::Reversed);

    // Delete oldest files beyond the limit
    while (files.size() >= MAX_LOG_FILES) {
        dir.remove(files.takeLast());
    }
}
