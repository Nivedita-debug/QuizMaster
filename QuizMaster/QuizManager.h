#ifndef QUIZMANAGER_H
#define QUIZMANAGER_H

#include <QObject>
#include <QTimer>
#include <QStringList>
#include "QuizQuestion.h"

class QuizManager : public QObject
{
    Q_OBJECT

    // ── Properties exposed to QML ──────────────────────────────
    Q_PROPERTY(int          currentIndex    READ currentIndex    NOTIFY currentIndexChanged)
    Q_PROPERTY(int          score           READ score           NOTIFY scoreChanged)
    Q_PROPERTY(int          timeLeft        READ timeLeft        NOTIFY timeLeftChanged)
    Q_PROPERTY(bool         answered        READ answered        NOTIFY answeredChanged)
    Q_PROPERTY(int          selectedAnswer  READ selectedAnswer  NOTIFY selectedAnswerChanged)
    Q_PROPERTY(int          totalQuestions  READ totalQuestions  CONSTANT)
    Q_PROPERTY(QString      currentQuestion READ currentQuestion NOTIFY currentIndexChanged)
    Q_PROPERTY(QStringList  currentAnswers  READ currentAnswers  NOTIFY currentIndexChanged)

public:
    explicit QuizManager(QObject *parent = nullptr);

    // Property getters
    int         currentIndex()   const;
    int         score()          const;
    int         timeLeft()       const;
    bool        answered()       const;
    int         selectedAnswer() const;
    int         totalQuestions() const;
    QString     currentQuestion()const;
    QStringList currentAnswers() const;

    // Methods callable from QML
    Q_INVOKABLE void    selectAnswer(int index);
    Q_INVOKABLE void    resetQuiz();
    Q_INVOKABLE QString answerColor(int index)  const;
    Q_INVOKABLE QString resultMessage()         const;
    Q_INVOKABLE QString resultColor()           const;

signals:
    void currentIndexChanged();
    void scoreChanged();
    void timeLeftChanged();
    void answeredChanged();
    void selectedAnswerChanged();
    void quizFinished();            // emitted when all questions done

private slots:
    void onTimerTick();
    void onNextTimerFired();

private:
    void loadQuestions();

    QList<QuizQuestion> m_questions;
    int   m_currentIndex;
    int   m_score;
    int   m_timeLeft;
    bool  m_answered;
    int   m_selectedAnswer;

    QTimer *m_countdownTimer;   // 1-second tick
    QTimer *m_nextTimer;        // 1.2s delay before moving to next question
};

#endif // QUIZMANAGER_H
