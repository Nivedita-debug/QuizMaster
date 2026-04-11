#ifndef LOGGER_H
#define LOGGER_H

#include <QFile>
#include <QTextStream>
#include <QMutex>
#include <QtGlobal>
#include <QString>

// ── Logger ────────────────────────────────────────────────────
// Installs a custom Qt message handler that:
//   • Writes timestamped, level-tagged lines to a rotating log file
//   • Mirrors output to stderr (visible in Qt Creator's Application Output)
//   • Suppresses qCDebug() in Release builds automatically (Qt default)
//   • Keeps the last MAX_LOG_FILES rotated files on disk
//
// Initialise once in main() before engine.load():
//   Logger::install();
//
// Then use standard Qt logging macros anywhere in C++:
//   qCDebug   (lcQuizManager) << "Timer started";
//   qCInfo    (lcRestApi)     << "GET" << url;
//   qCWarning (lcDataModel)   << "Cache miss for key" << key;
//   qCCritical(lcApp)         << "Engine failed to load QML";

class Logger
{
public:
    // Call once in main() — opens the log file and installs the handler
    static void install();

    // Flush and close the log file (call before app.exec() returns)
    static void shutdown();

    // Current log file path (useful to display in a "Send logs" feature)
    static QString logFilePath();

private:
    static void messageHandler(QtMsgType type,
                               const QMessageLogContext &context,
                               const QString &msg);

    static void rotateLogs(const QString &logDir);

    static QFile        *s_file;
    static QTextStream  *s_stream;
    static QMutex        s_mutex;

    static const int MAX_LOG_FILES = 5;
};

#endif // LOGGER_H
