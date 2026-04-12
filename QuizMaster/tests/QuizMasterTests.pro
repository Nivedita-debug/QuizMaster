QT += testlib network core
CONFIG += c++17
CONFIG -= app_bundle

TEMPLATE = app
TARGET   = QuizMasterTests

# Causes Qt Creator to show a "Run Tests" button and exit code = pass/fail count
CONFIG += testcase

INCLUDEPATH += ..

# ── How to run ────────────────────────────────────────────────
# Method A — standalone (simplest):
#   File → Open File or Project → select THIS file (tests/QuizMasterTests.pro)
#   Configure with Desktop Qt 5.15.2 MinGW 32-bit → press Ctrl+R
#
# Method B — from the parent subdirs project (QuizMasterAll.pro):
#   Open QuizMasterAll.pro → Build menu → "Run" dropdown at bottom-left
#   → click the project name to expand the kit selector → choose "tests"
# ─────────────────────────────────────────────────────────────

# ── Source files under test ───────────────────────────────────
SOURCES += \
    ../QuizManager.cpp   \
    ../Logger.cpp        \
    ../LogCategories.cpp \
    ../ViewHelper.cpp    \
    ../AppLogic.cpp      \
    ../DataModel.cpp     \
    ../RestApi.cpp

HEADERS += \
    ../QuizQuestion.h   \
    ../QuizManager.h    \
    ../Logger.h         \
    ../LogCategories.h  \
    ../ViewHelper.h     \
    ../AppLogic.h       \
    ../DataModel.h      \
    ../RestApi.h

# ── Test sources ──────────────────────────────────────────────
SOURCES += \
    main_tests.cpp          \
    tst_QuizQuestion.cpp    \
    tst_QuizManager.cpp     \
    tst_ViewHelper.cpp      \
    tst_AppLogic.cpp        \
    tst_Logger.cpp          \
    tst_IntellectLevel.cpp

HEADERS += \
    tst_QuizQuestion.h   \
    tst_QuizManager.h    \
    tst_ViewHelper.h     \
    tst_AppLogic.h       \
    tst_Logger.h         \
    tst_IntellectLevel.h
