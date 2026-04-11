#ifndef LOGCATEGORIES_H
#define LOGCATEGORIES_H

#include <QLoggingCategory>

// ── One logging category per module ───────────────────────────
// Usage:
//   qCDebug   (lcQuizManager) << "message"
//   qCInfo    (lcRestApi)     << "GET" << url
//   qCWarning (lcDataModel)   << "cache miss"
//   qCCritical(lcApp)         << "Fatal startup error"

Q_DECLARE_LOGGING_CATEGORY(lcApp)           // main / startup
Q_DECLARE_LOGGING_CATEGORY(lcQuizManager)   // quiz engine
Q_DECLARE_LOGGING_CATEGORY(lcRestApi)       // network layer
Q_DECLARE_LOGGING_CATEGORY(lcDataModel)     // data store / cache
Q_DECLARE_LOGGING_CATEGORY(lcAppLogic)      // dispatcher
Q_DECLARE_LOGGING_CATEGORY(lcViewHelper)    // formatting utilities

#endif // LOGCATEGORIES_H
