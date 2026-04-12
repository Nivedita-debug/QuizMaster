#include "tst_IntellectLevel.h"
#include "QuizManager.h"

#include <QCoreApplication>
#include <QFile>
#include <QDir>
#include <QSignalSpy>

// ─────────────────────────────────────────────────────────────
// The test JSON has 5 questions so every score 0-5 maps cleanly:
//
//   5/5 = 100%  → Grandmaster  🏆  gold    6 stars
//   4/5 =  80%  → Expert       🥇  green   5 stars
//   3/5 =  60%  → Scholar      📚  blue    4 stars
//   2/5 =  40%  → Apprentice   🎯  purple  3 stars
//   1/5 =  20%  → Novice       🌱  orange  2 stars
//   0/5 =   0%  → Beginner     🐣  red     1 star
//
// autoAdvanceDelayMs = 100 keeps play-through tests fast.
// ─────────────────────────────────────────────────────────────
static const char *k_json = R"({
    "settings": { "timerSeconds": 10, "autoAdvanceDelayMs": 100 },
    "categories": [
        { "name":"Test","emoji":"T","color":"#ff0000","darkColor":"#000011","description":"unit test" }
    ],
    "questions": [
        { "question":"Q1?","answers":["A","B","C","D"],"correctIndex":0,"category":"Test" },
        { "question":"Q2?","answers":["A","B","C","D"],"correctIndex":1,"category":"Test" },
        { "question":"Q3?","answers":["A","B","C","D"],"correctIndex":2,"category":"Test" },
        { "question":"Q4?","answers":["A","B","C","D"],"correctIndex":3,"category":"Test" },
        { "question":"Q5?","answers":["A","B","C","D"],"correctIndex":0,"category":"Test" }
    ]
})";

// ── Helpers ───────────────────────────────────────────────────

bool TstIntellectLevel::writeTestJson(int /*timerSeconds*/)
{
    const QString appDir{QCoreApplication::applicationDirPath()};
    m_testJsonPath = appDir + "/../quiz_data.json";

    QFile f{m_testJsonPath};
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QDir().mkpath(appDir + "/assets");
        m_testJsonPath = appDir + "/assets/quiz_data.json";
        f.setFileName(m_testJsonPath);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) { return false; }
    }
    f.write(QByteArray{k_json});
    f.close();
    return true;
}

bool TstIntellectLevel::playThrough(QuizManager &qm, const QVector<int> &answers)
{
    if (answers.size() != 5) { return false; }
    for (int i{0}; i < 5; ++i) {
        const bool last{i == 4};
        if (last) {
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

void TstIntellectLevel::initTestCase()
{
    QVERIFY2(writeTestJson(), "Failed to write test quiz_data.json");
}

void TstIntellectLevel::cleanupTestCase()
{
    QFile::remove(m_testJsonPath);
}

// ── intellectLevel() ──────────────────────────────────────────

void TstIntellectLevel::testLevelGrandmaster()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {0, 1, 2, 3, 0}));  // 5/5
    QCOMPARE(qm.intellectLevel(), QStringLiteral("Grandmaster"));
}

void TstIntellectLevel::testLevelExpert()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 1, 2, 3, 0}));  // 4/5 = 80%
    QCOMPARE(qm.intellectLevel(), QStringLiteral("Expert"));
}

void TstIntellectLevel::testLevelScholar()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 2, 3, 0}));  // 3/5 = 60%
    QCOMPARE(qm.intellectLevel(), QStringLiteral("Scholar"));
}

void TstIntellectLevel::testLevelApprentice()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 3, 0}));  // 2/5 = 40%
    QCOMPARE(qm.intellectLevel(), QStringLiteral("Apprentice"));
}

void TstIntellectLevel::testLevelNovice()
{
    QuizManager qm;
    // Q1-Q4 wrong, Q5 correct (correctIndex=0, answer=0) → 1/5 = 20% → Novice
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 0}));
    QCOMPARE(qm.score(), 1);
    QCOMPARE(qm.intellectLevel(), QStringLiteral("Novice"));
}

void TstIntellectLevel::testLevelBeginner()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 2}));  // 0/5 = 0%
    QCOMPARE(qm.intellectLevel(), QStringLiteral("Beginner"));
}

// ── intellectEmoji() ──────────────────────────────────────────

void TstIntellectLevel::testEmojiGrandmaster()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {0, 1, 2, 3, 0}));
    QCOMPARE(qm.intellectEmoji(), QStringLiteral("🏆"));
}

void TstIntellectLevel::testEmojiExpert()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 1, 2, 3, 0}));
    QCOMPARE(qm.intellectEmoji(), QStringLiteral("🥇"));
}

void TstIntellectLevel::testEmojiScholar()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 2, 3, 0}));
    QCOMPARE(qm.intellectEmoji(), QStringLiteral("📚"));
}

void TstIntellectLevel::testEmojiApprentice()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 3, 0}));
    QCOMPARE(qm.intellectEmoji(), QStringLiteral("🎯"));
}

void TstIntellectLevel::testEmojiNovice()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 0}));  // 1/5 = 20% → Novice
    QCOMPARE(qm.intellectEmoji(), QStringLiteral("🌱"));
}

void TstIntellectLevel::testEmojiBeginner()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 2}));
    QCOMPARE(qm.intellectEmoji(), QStringLiteral("🐣"));
}

// ── intellectDescription() ────────────────────────────────────

void TstIntellectLevel::testDescriptionNonEmptyAllTiers()
{
    // All six tiers must return a non-empty description
    const QVector<QVector<int>> sequences{
        {0, 1, 2, 3, 0},   // Grandmaster
        {1, 1, 2, 3, 0},   // Expert
        {1, 2, 2, 3, 0},   // Scholar
        {1, 2, 3, 3, 0},   // Apprentice
        {1, 2, 3, 0, 0},   // Novice  — Q5 correct (correctIndex=0) → 1/5 = 20%
        {1, 2, 3, 0, 2}    // Beginner
    };

    for (const QVector<int> &seq : sequences) {
        QuizManager qm;
        QVERIFY(playThrough(qm, seq));
        QVERIFY2(!qm.intellectDescription().isEmpty(),
                 qPrintable("Empty description for score " + QString::number(qm.score())));
    }
}

// ── intellectColor() ──────────────────────────────────────────

void TstIntellectLevel::testColorGrandmasterIsGold()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {0, 1, 2, 3, 0}));
    QCOMPARE(qm.intellectColor(), QStringLiteral("#f1c40f"));
}

void TstIntellectLevel::testColorExpertIsGreen()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 1, 2, 3, 0}));
    QCOMPARE(qm.intellectColor(), QStringLiteral("#27ae60"));
}

void TstIntellectLevel::testColorScholarIsBlue()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 2, 3, 0}));
    QCOMPARE(qm.intellectColor(), QStringLiteral("#2980b9"));
}

void TstIntellectLevel::testColorApprenticeIsPurple()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 3, 0}));
    QCOMPARE(qm.intellectColor(), QStringLiteral("#8e44ad"));
}

void TstIntellectLevel::testColorNoviceIsOrange()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 0}));  // 1/5 = 20% → Novice
    QCOMPARE(qm.intellectColor(), QStringLiteral("#e67e22"));
}

void TstIntellectLevel::testColorBeginnerIsRed()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 2}));
    QCOMPARE(qm.intellectColor(), QStringLiteral("#e74c3c"));
}

// ── intellectStars() ──────────────────────────────────────────

void TstIntellectLevel::testStarsGrandmaster()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {0, 1, 2, 3, 0}));
    QCOMPARE(qm.intellectStars(), 6);
}

void TstIntellectLevel::testStarsExpert()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 1, 2, 3, 0}));
    QCOMPARE(qm.intellectStars(), 5);
}

void TstIntellectLevel::testStarsScholar()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 2, 3, 0}));
    QCOMPARE(qm.intellectStars(), 4);
}

void TstIntellectLevel::testStarsApprentice()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 3, 0}));
    QCOMPARE(qm.intellectStars(), 3);
}

void TstIntellectLevel::testStarsNovice()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 0}));  // 1/5 = 20% → Novice
    QCOMPARE(qm.intellectStars(), 2);
}

void TstIntellectLevel::testStarsBeginner()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 2}));
    QCOMPARE(qm.intellectStars(), 1);
}

// ── Stars range ───────────────────────────────────────────────

void TstIntellectLevel::testStarsMinIsOne()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 2}));  // 0/5
    QVERIFY(qm.intellectStars() >= 1);
}

void TstIntellectLevel::testStarsMaxIsSix()
{
    QuizManager qm;
    QVERIFY(playThrough(qm, {0, 1, 2, 3, 0}));  // 5/5
    QVERIFY(qm.intellectStars() <= 6);
}

// ── Consistency after reset ───────────────────────────────────

void TstIntellectLevel::testAllHelpersAgreeAfterReset()
{
    QuizManager qm;

    // First play: Grandmaster
    QVERIFY(playThrough(qm, {0, 1, 2, 3, 0}));
    QCOMPARE(qm.intellectLevel(), QStringLiteral("Grandmaster"));

    // Reset and play as Beginner
    {
        QSignalSpy spy{&qm, &QuizManager::currentIndexChanged};
        qm.resetQuiz();
    }
    QVERIFY(playThrough(qm, {1, 2, 3, 0, 2}));

    // After reset + new play all four helpers must agree on Beginner tier
    QCOMPARE(qm.intellectLevel(),       QStringLiteral("Beginner"));
    QCOMPARE(qm.intellectEmoji(),       QStringLiteral("🐣"));
    QCOMPARE(qm.intellectColor(),       QStringLiteral("#e74c3c"));
    QCOMPARE(qm.intellectStars(),       1);
    QVERIFY(!qm.intellectDescription().isEmpty());
}
