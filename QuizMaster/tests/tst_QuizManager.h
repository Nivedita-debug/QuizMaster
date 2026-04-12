#pragma once

#include <QObject>
#include <QtTest>
#include <QVector>

class QuizManager;

class TstQuizManager : public QObject
{
    Q_OBJECT

private slots:
    // Lifecycle
    void initTestCase();
    void cleanupTestCase();

    // Construction / data loading
    void testDataReadyAfterLoad();
    void testTotalQuestions();
    void testTimerSecondsFromJson();
    void testCategoriesCount();

    // Initial state
    void testInitialCurrentIndex();
    void testInitialScore();
    void testInitialAnswered();
    void testInitialSelectedAnswer();
    void testInitialTimeLeft();

    // Question content
    void testCurrentQuestion();
    void testCurrentAnswersCount();
    void testCurrentCategory();

    // Answer selection
    void testSelectCorrectAnswerIncreasesScore();
    void testSelectWrongAnswerKeepsScore();
    void testSelectAnswerSetsAnswered();
    void testSelectAnswerWhenAlreadyAnsweredIsIgnored();

    // Answer colouring
    void testAnswerColorBeforeAnswer();
    void testAnswerColorCorrectIndex();
    void testAnswerColorWrongSelected();
    void testAnswerColorOtherIndex();

    // Category helpers
    void testCategoryColorKnown();
    void testCategoryColorUnknown();
    void testCategoryEmojiKnown();
    void testCategoryDarkColorKnown();

    // Reset
    void testResetQuizClearsScore();
    void testResetQuizResetsIndex();
    void testResetQuizClearsAnswered();

    // Result strings (full play-through required)
    void testResultMessagePerfectScore();
    void testResultMessageExcellent();
    void testResultMessageGoodJob();
    void testResultMessageKeepPracticing();
    void testResultMessageBetterLuck();

    // Result colours
    void testResultColorGreen();
    void testResultColorOrange();
    void testResultColorRed();

    // Signal emission
    void testScoreChangedEmittedOnCorrectAnswer();
    void testQuizFinishedEmittedAtEnd();

private:
    // Writes the 5-question test JSON so resolveDataPath() finds it.
    // Returns true on success.
    bool writeTestJson();

    // Plays all 5 questions with the given answer indices.
    // Waits for auto-advance between questions and quizFinished at the end.
    // Returns true if all signals arrived in time.
    bool playThrough(QuizManager &qm, const QVector<int> &answers);

    QString m_testJsonPath;   // path written by writeTestJson()
};
