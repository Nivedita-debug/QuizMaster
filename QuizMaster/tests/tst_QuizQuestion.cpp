#include "tst_QuizQuestion.h"
#include "QuizQuestion.h"

// ── Default construction ──────────────────────────────────────
void TstQuizQuestion::defaultValues()
{
    const QuizQuestion q{};

    QVERIFY(q.question.isEmpty());
    QVERIFY(q.answers.isEmpty());
    QVERIFY(q.category.isEmpty());
    QCOMPARE(q.correctIndex, -1);
}

// ── Value assignment and read-back ────────────────────────────
void TstQuizQuestion::assignAndRead()
{
    QuizQuestion q{};
    q.question     = "What is 2 + 2?";
    q.answers = QStringList({"3", "4", "5", "6"});
    q.correctIndex = 1;
    q.category     = "Math";

    QCOMPARE(q.question,     QString("What is 2 + 2?"));
    QCOMPARE(q.answers.size(), 4);
    QCOMPARE(q.answers.at(1), QString("4"));
    QCOMPARE(q.correctIndex, 1);
    QCOMPARE(q.category,     QString("Math"));
}

// ── Default correctIndex is sentinel -1 ───────────────────────
void TstQuizQuestion::correctIndexIsNegativeByDefault()
{
    const QuizQuestion q{};
    QVERIFY(q.correctIndex < 0);
}
