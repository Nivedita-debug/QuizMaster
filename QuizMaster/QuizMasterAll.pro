# ── QuizMasterAll.pro ─────────────────────────────────────────
# Top-level SUBDIRS project.
# Open THIS file in Qt Creator to build both the app and the tests.
# ─────────────────────────────────────────────────────────────

TEMPLATE = subdirs

SUBDIRS += QuizMaster
SUBDIRS += tests

# Use .file so qmake points directly at each .pro
QuizMaster.file  = QuizMaster.pro
tests.file       = tests/QuizMasterTests.pro
tests.depends    = QuizMaster
