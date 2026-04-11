#include "LogCategories.h"

// Define each category with its dot-separated identifier.
// The identifier is used in qt.conf / QT_LOGGING_RULES to enable/disable
// individual categories at runtime without recompiling.
//
// Example runtime filter (environment variable):
//   QT_LOGGING_RULES="quizmaster.network.debug=true;quizmaster.*.debug=false"

Q_LOGGING_CATEGORY(lcApp,         "quizmaster.app")
Q_LOGGING_CATEGORY(lcQuizManager, "quizmaster.quiz")
Q_LOGGING_CATEGORY(lcRestApi,     "quizmaster.network")
Q_LOGGING_CATEGORY(lcDataModel,   "quizmaster.data")
Q_LOGGING_CATEGORY(lcAppLogic,    "quizmaster.logic")
Q_LOGGING_CATEGORY(lcViewHelper,  "quizmaster.view")
