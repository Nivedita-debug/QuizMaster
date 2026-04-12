#pragma once

#include <QObject>
#include <QtTest>

class TstIntellectLevel : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    // intellectLevel()
    void testLevelGrandmaster();
    void testLevelExpert();
    void testLevelScholar();
    void testLevelApprentice();
    void testLevelNovice();
    void testLevelBeginner();

    // intellectEmoji()
    void testEmojiGrandmaster();
    void testEmojiExpert();
    void testEmojiScholar();
    void testEmojiApprentice();
    void testEmojiNovice();
    void testEmojiBeginner();

    // intellectDescription() — non-empty for every tier
    void testDescriptionNonEmptyAllTiers();

    // intellectColor()
    void testColorGrandmasterIsGold();
    void testColorExpertIsGreen();
    void testColorScholarIsBlue();
    void testColorApprenticeIsPurple();
    void testColorNoviceIsOrange();
    void testColorBeginnerIsRed();

    // intellectStars()
    void testStarsGrandmaster();
    void testStarsExpert();
    void testStarsScholar();
    void testStarsApprentice();
    void testStarsNovice();
    void testStarsBeginner();

    // Stars range
    void testStarsMinIsOne();
    void testStarsMaxIsSix();

    // Consistency — level, emoji, color, stars all agree on the same tier
    void testAllHelpersAgreeAfterReset();

private:
    bool writeTestJson(int timerSeconds = 10);
    bool playThrough(class QuizManager &qm, const QVector<int> &answers);
    QString m_testJsonPath;
};
