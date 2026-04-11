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
std::unique_ptr<QFile>       Logger::s_file{};
std::unique_ptr<QTextStream> Logger::s_stream{};
QMutex                       Logger::s_mutex{};

// ── install() ─────────────────────────────────────────────────
void Logger::install()
{
    // Determine platform log directory
    // Android: /sdcard/Android/data/<pkg>/files/logs/
    // Desktop: AppData/Roaming/QuizMaster/logs/
    const QString logDir{
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/logs"
    };
    QDir().mkpath(logDir);

    rotateLogs(logDir);

    const QString timestamp{
        QDateTime::currentDateTime().toString("yyyy-MM-dd_HH-mm-ss")
    };
    const QString path{logDir + "/quizmaster_" + timestamp + ".log"};

    s_file = std::make_unique<QFile>(path);
    s_stream.reset();

    if (s_file->open(QIODevice::WriteOnly | QIODevice::Text)) {
        // QTextStream does not take ownership of the QFile pointer;
        // Logger owns both via unique_ptr and guarantees correct
        // destruction order (s_stream before s_file) in shutdown().
        s_stream = std::make_unique<QTextStream>(s_file.get());
        s_file->setTextModeEnabled(false);   // write raw bytes — preserves unicode/emoji
    }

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
    QLoggingCategory::setFilterRules(
        "quizmaster.*.debug=true\n"
    );
#endif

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
        s_stream.reset();
    }
    if (s_file) {
        s_file->close();
        s_file.reset();
    }
    qInstallMessageHandler(nullptr);
}

// ── logFilePath() ─────────────────────────────────────────────
QString Logger::logFilePath()
{
    return s_file ? s_file->fileName() : QString{};
}

// ── messageHandler() ──────────────────────────────────────────
void Logger::messageHandler(QtMsgType type,
                             const QMessageLogContext &context,
                             const QString &msg)
{
    QMutexLocker lock(&s_mutex);

    const char *levelTag{nullptr};
    switch (type) {
    case QtDebugMsg:    levelTag = "[DEBUG   ]"; break;
    case QtInfoMsg:     levelTag = "[INFO    ]"; break;
    case QtWarningMsg:  levelTag = "[WARNING ]"; break;
    case QtCriticalMsg: levelTag = "[CRITICAL]"; break;
    case QtFatalMsg:    levelTag = "[FATAL   ]"; break;
    default:            levelTag = "[UNKNOWN ]"; break;
    }

    const QString category{context.category
                           ? QString{context.category} : QStringLiteral("default")};

    QString location{};
#ifndef QT_NO_DEBUG
    if ((context.file != nullptr) && (context.function != nullptr)) {
        location = QString{" (%1:%2)"}
                   .arg(QFileInfo{context.file}.fileName())
                   .arg(context.line);
    }
#endif

    const QString line{
        QString{"%1 %2 [%3]%4 %5"}
        .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz"))
        .arg(levelTag)
        .arg(category)
        .arg(location)
        .arg(msg)
    };

    if (s_stream) {
        *s_stream << line << "\n";
        s_stream->flush();
    }

    std::cerr << line.toLocal8Bit().constData() << std::endl;

    if (type == QtFatalMsg) {
        if (s_stream) { s_stream->flush(); }
        abort();
    }
}

// ── rotateLogs() ──────────────────────────────────────────────
// Keep only the most recent MAX_LOG_FILES files; delete the rest
void Logger::rotateLogs(const QString &logDir)
{
    QDir dir{logDir};
    QStringList files{dir.entryList({"quizmaster_*.log"},
                                     QDir::Files,
                                     QDir::Time | QDir::Reversed)};

    while (files.size() >= static_cast<qsizetype>(MAX_LOG_FILES)) {
        dir.remove(files.takeLast());
    }
}
