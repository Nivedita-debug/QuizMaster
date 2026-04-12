#include "tst_QuizManager.h"
#include "QuizManager.h"

#include <QCoreApplication>
#include <QFile>
#include <QDir>
#include <QSignalSpy>

// ─────────────────────────────────────────────────────────────
// Test JSON used for all QuizManager tests
//
//  5 questions, all in category "Test":
//    Q1 correctIndex=0   Q2 correctIndex=1   Q3 correctIndex=2
//    Q4 correctIndex=3   Q5 correctIndex=0
//
//  Scoring sequences:
//    All correct   : [0,1,2,3,0] → 5/5 → "Perfect Score!"
//    4/5 correct   : [1,1,2,3,0] → 80% → "Excellent!"
//    3/5 correct   : [1,2,2,3,0] → 60% → "Good Job!"
//    2/5 correct   : [1,2,3,3,0] → 40% → "Keep Practicing!"
//    1/5 correct   : [1,2,3,0,0] → 20% → "Better Luck Next Time!"
//
//  autoAdvanceDelayMs=100  keeps play-through tests fast.
// ─────────────────────────────────────────────────────────────
static const char *k_testJson = R"({
    "settings": { "timerSeconds": 10, "autoAdvanceDelayMs": 100 },
    "categories": [
        {
            "name": "Test",
            "emoji": "T",
            "color": "#ff0000",
            "darkColor": "#000011",
            "description": "Unit test category"
        }
    ],
    "questions": [
        { "question": "Q1?", "answers": ["A","B","C","D"], "correctIndex": 0, "category": "Test" },
        { "question": "Q2?", "answers": ["A","B","C","D"], "correctIndex": 1, "category": "Test" },
        { "question": "Q3?", "answers": ["A","B","C","D"], "correctIndex": 2, "category": "Test" },
        { "question": "Q4?", "answers": ["A","B","C","D"], "correctIndex": 3, "category": "Test" },
        { "question": "Q5?", "answers": ["A","B","C","D"], "correctIndex": 0, "category": "Test" }
    ]
})";

// ── Helpers ───────────────────────────────────────────────────

bool TstQuizManager::writeTestJson()
{
    // Write to the first candidate path that resolveDataPath() checks:
    //   appDir + "/../quiz_data.json"
    const QString appDir{QCoreApplication::applicationDirPath()};
    m_testJsonPath = appDir + "/../quiz_data.json";

    QFile f{m_testJsonPath};
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        // Try the assets sub-path (third candidate) as a fallback
        QDir().mkpath(appDir + "/assets");
        m_testJsonPath = appDir + "/assets/quiz_data.json";
        f.setFileName(m_testJsonPath);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
            return false;
        }
    }
    f.write(QByteArray{k_testJson});
    f.close();
    return true;
}

bool TstQuizManager::playThrough(QuizManager &qm, const QVector<int> &answers)
{
    if (answers.size() != 5) { return false; }

    for (int i{0}; i < 5; ++i) {
        const bool lastQuestion{i == 4};
        if (lastQuestion) {
            QSignalSpy spy{&qm, &QuizManager::quizFinished};
            qm.selectAnswer(answers[i]);
            if (!spy.wait(500)) { return false; }
        } else {
            QSignalSpy spy{&qm, &QuizManager::currentIndexChanged};
            qm.selectAnswer(answers[i]);
            if (!spy.wait(500)) { return false; }
        }
    }
    return true;
}

// ── Lifecycle ─────────────────────────────────────────────────

void TstQuizManager::initTestCase()
{
    QVERIFY2(writeTestJson(), "Failed to write test quiz_data.json");
}

void TstQuizManager::cleanupTestCase()
{
    QFile::remove(m_testJsonPath);
}

// ── Construction / data loading ───────────────────────────────

void TstQuizManager::testDataReadyAfterLoad()
{
    QuizManager qm;
    QVERIFY(qm.dataReady());
    QVERIFY(qm.loadError().isEmpty());
}

void TstQuizManager::testTotalQuestions()
{
    QuizManager qm;
    QCOMPARE(qm.totalQuestions(), 5);
}

void TstQuizManager::testTimerSecondsFromJson()
{
    QuizManager qm;
    QCOMPARE(qm.timerSeconds(), 10);
}

void TstQuizManager::testCategoriesCount()
{
    QuizManager qm;
    QCOMPARE(qm.categories().size(), 1);
}

// ── Initial state ─────────────────────────────────────────────

void TstQuizManager::testInitialCurrentIndex()
{
    QuizManager qm;
    QCOMPARE(qm.currentIndex(), 0);
}

void TstQuizManager::testInitialScore()
{
    QuizManager qm;
    QCOMPARE(qm.score(), 0);
}

void TstQuizManager::testInitialAnswered()
{
    QuizManager qm;
    QVERIFY(!qm.answered());
}

void TstQuizManager::testInitialSelectedAnswer()
{
    QuizManager qm;
    QCOMPARE(qm.selectedAnswer(), -1);
}

void TstQuizManager::testInitialTimeLeft()
{
    QuizManager qm;
    // timeLeft is loaded from JSON (timerSeconds=10)
    QCOMPARE(qm.timeLeft(), 10);
}

// ── Question content ──────────────────────────────────────────

void TstQuizManager::testCurrentQuestion()
{
    QuizManager qm;
    QCOMPARE(qm.currentQuestion(), QString("Q1?"));
}

void TstQuizManager::testCurrentAnswersCount()
{
    QuizManager qm;
    QCOMPARE(qm.currentAnswers().size(), 4);
}

void TstQuizManager::testCurrentCategory()
{
    QuizManager qm;
    QCOMPARE(qm.currentCategory(), QString("Test"));
}

// ── Answer selection ──────────────────────────────────────────

void TstQuizManager::testSelectCorrectAnswerIncreasesScore()
{
    QuizManager qm;
    QCOMPARE(qm.score(), 0);

    qm.selectAnswer(0);   // Q1 correctIndex=0

    QCOMPARE(qm.score(), 1);
}

void TstQuizManager::testSelectWrongAnswerKeepsScore()
{
    QuizManager qm;
    QCOMPARE(qm.score(), 0);

    qm.selectAnswer(3);   // Q1 correctIndex=0; answer 3 is wrong

    QCOMPARE(qm.score(), 0);
}

void TstQuizManager::testSelectAnswerSetsAnswered()
{
    QuizManager qm;
    QVERIFY(!qm.answered());

    qm.selectAnswer(0);

    QVERIFY(qm.answered());
    QCOMPARE(qm.selectedAnswer(), 0);
}

void TstQuizManager::testSelectAnswerWhenAlreadyAnsweredIsIgnored()
{
    QuizManager qm;

    qm.selectAnswer(0);   // first call — correct → score=1
    QCOMPARE(qm.score(), 1);

    qm.selectAnswer(1);   // second call — must be ignored
    QCOMPARE(qm.score(), 1);
    QCOMPARE(qm.selectedAnswer(), 0);   // still the first selection
}

// ── Answer colouring ──────────────────────────────────────────

void TstQuizManager::testAnswerColorBeforeAnswer()
{
    QuizManager qm;
    // Before any answer, all indices show the neutral colour
    QCOMPARE(qm.answerColor(0), QString("#1e2d45"));
    QCOMPARE(qm.answerColor(2), QString("#1e2d45"));
}

void TstQuizManager::testAnswerColorCorrectIndex()
{
    QuizManager qm;
    qm.selectAnswer(3);   // wrong answer — Q1 correctIndex=0

    // Correct index (0) must turn green regardless of what was selected
    QCOMPARE(qm.answerColor(0), QString("#27ae60"));
}

void TstQuizManager::testAnswerColorWrongSelected()
{
    QuizManager qm;
    qm.selectAnswer(3);   // wrong answer selected

    // The selected wrong answer turns red
    QCOMPARE(qm.answerColor(3), QString("#e74c3c"));
}

void TstQuizManager::testAnswerColorOtherIndex()
{
    QuizManager qm;
    qm.selectAnswer(3);   // correct=0, selected=3

    // Index 1 and 2 are neither correct nor selected → neutral
    QCOMPARE(qm.answerColor(1), QString("#1e2d45"));
    QCOMPARE(qm.answerColor(2), QString("#1e2d45"));
}

// ── Category helpers ──────────────────────────────────────────

void TstQuizManager::testCategoryColorKnown()
{
    QuizManager qm;
    QCOMPARE(qm.categoryColor("Test"), QString("#ff0000"));
}

void TstQuizManager::testCategoryColorUnknown()
{
    QuizManager qm;
    // Unknown category falls back to the default colour defined in the helper
    QCOMPARE(qm.categoryColor("NoSuchCategory"), QString("#e94560"));
}

void TstQuizManager::testCategoryEmojiKnown()
{
    QuizManager qm;
    QCOMPARE(qm.categoryEmoji("Test"), QString("T"));
}

void TstQuizManager::testCategoryDarkColorKnown()
{
    QuizManager qm;
    QCOMPARE(qm.categoryDarkColor("Test"), QString("#000011"));
}

// ── Reset ─────────────────────────────────────────────────────

void TstQuizManager::testResetQuizClearsScore()
{
    QuizManager qm;
    qm.selectAnswer(0);   // correct → score=1
    QCOMPARE(qm.score(), 1);

    qm.resetQuiz();

    QCOMPARE(qm.score(), 0);
}

void TstQuizManager::testResetQuizResetsIndex()
{
    QuizManager qm;

    // Advance to Q2
    {
        QSignalSpy spy{&qm, &QuizManager::currentIndexChanged};
        qm.selectAnswer(0);
        QVERIFY(spy.wait(500));
    }
    QCOMPARE(qm.currentIndex(), 1);

    qm.resetQuiz();
    QCOMPARE(qm.currentIndex(), 0);
}

void TstQuizManager::testResetQuizClearsAnswered()
{
    QuizManager qm;
    qm.selectAnswer(0);
    QVERIFY(qm.answered());

    qm.resetQuiz();
    QVERIFY(!qm.answered());
    QCOMPARE(qm.selectedAnswer(), -1);
}

// ── Result strings (full play-through) ───────────────────────

void TstQuizManager::testResultMessagePerfectScore()
{
    QuizManager qm;
    // [0,1,2,3,0] → 5/5 correct
    QVERIFY(playThrough(qm, {0, 1, 2, 3, 0}));
    QCOMPARE(qm.score(), 5);
    QCOMPARE(qm.resultMessage(), QString("Perfect Score!"));
}

void TstQuizManager::testResultMessageExcellent()
{
    QuizManager qm;
    // [1,1,2,3,0] → Q1 wrong, rest correct → 4/5 = 80%
    QVERIFY(playThrough(qm, {1, 1, 2, 3, 0}));
    QCOMPARE(qm.score(), 4);
    QCOMPARE(qm.resultMessage(), QString("Excellent!"));
}

void TstQuizManager::testResultMessageGoodJob()
{
    QuizManager qm;
    // [1,2,2,3,0] → Q1,Q2 wrong → 3/5 = 60%
    QVERIFY(playThrough(qm, {1, 2, 2, 3, 0}));
    QCOMPARE(qm.score(), 3);
    QCOMPARE(qm.resultMessage(), QString("Good Job!"));
}

void TstQuizManager::testResultMessageKeepPracticing()
{
    QuizManager qm;
    // [1,2,3,3,0] → Q1,Q2,Q3 wrong → 2/5 = 40%
    QVERIFY(playThrough(qm, {1, 2, 3, 3, 0}));
    QCOMPARE(qm.score(), 2);
    QCOMPARE(qm.resultMessage(), QString("Keep Practicing!"));
}

void TstQuizManager::testResultMessageBetterLuck()
{
    QuizManager qm;
    // [1,2,3,0,0] → Q1,Q2,Q3,Q4 wrong → 1/5 = 20%
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 0}));
    QCOMPARE(qm.score(), 1);
    QCOMPARE(qm.resultMessage(), QString("Better Luck Next Time!"));
}

// ── Result colours ────────────────────────────────────────────

void TstQuizManager::testResultColorGreen()
{
    QuizManager qm;
    // 5/5 → 100% ≥ 80%
    QVERIFY(playThrough(qm, {0, 1, 2, 3, 0}));
    QCOMPARE(qm.resultColor(), QString("#27ae60"));
}

void TstQuizManager::testResultColorOrange()
{
    QuizManager qm;
    // [1,2,3,3,0] → 2/5 = 40%: not ≥80% but ≥50%? No, 40% < 50%.
    // Use 3/5 = 60% → ≥50%, <80% → orange
    QVERIFY(playThrough(qm, {1, 2, 2, 3, 0}));
    QCOMPARE(qm.score(), 3);
    QCOMPARE(qm.resultColor(), QString("#f39c12"));
}

void TstQuizManager::testResultColorRed()
{
    QuizManager qm;
    // 1/5 = 20% < 50% → red
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 0}));
    QCOMPARE(qm.score(), 1);
    QCOMPARE(qm.resultColor(), QString("#e74c3c"));
}

// ── Signal emission ───────────────────────────────────────────

void TstQuizManager::testScoreChangedEmittedOnCorrectAnswer()
{
    QuizManager qm;
    QSignalSpy spy{&qm, &QuizManager::scoreChanged};

    qm.selectAnswer(0);   // correct

    QCOMPARE(spy.count(), 1);
}

void TstQuizManager::testQuizFinishedEmittedAtEnd()
{
    QuizManager qm;
    QSignalSpy spy{&qm, &QuizManager::quizFinished};

    QVERIFY(playThrough(qm, {0, 1, 2, 3, 0}));

    QCOMPARE(spy.count(), 1);
}
