#ifndef QUIZMANAGER_H
#define QUIZMANAGER_H

#include <QObject>
#include <QTimer>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include "QuizQuestion.h"

class QuizManager : public QObject
{
    Q_OBJECT

    // ── Quiz state ────────────────────────────────────────────
    Q_PROPERTY(int         currentIndex    READ currentIndex    NOTIFY currentIndexChanged)
    Q_PROPERTY(int         score           READ score           NOTIFY scoreChanged)
    Q_PROPERTY(int         timeLeft        READ timeLeft        NOTIFY timeLeftChanged)
    Q_PROPERTY(bool        answered        READ answered        NOTIFY answeredChanged)
    Q_PROPERTY(int         selectedAnswer  READ selectedAnswer  NOTIFY selectedAnswerChanged)
    Q_PROPERTY(int         totalQuestions  READ totalQuestions  NOTIFY dataLoaded)
    Q_PROPERTY(QString     currentQuestion READ currentQuestion NOTIFY currentIndexChanged)
    Q_PROPERTY(QStringList currentAnswers  READ currentAnswers  NOTIFY currentIndexChanged)
    Q_PROPERTY(QString     currentCategory READ currentCategory NOTIFY currentIndexChanged)

    // ── Config data (loaded from JSON) ────────────────────────
    Q_PROPERTY(QVariantList categories     READ categories      NOTIFY dataLoaded)
    Q_PROPERTY(int         timerSeconds    READ timerSeconds    NOTIFY dataLoaded)
    Q_PROPERTY(bool        dataReady       READ dataReady       NOTIFY dataLoaded)
    Q_PROPERTY(QString     loadError       READ loadError       NOTIFY dataLoaded)

public:
    explicit QuizManager(QObject *parent = nullptr);

    // State getters
    int         currentIndex()    const;
    int         score()           const;
    int         timeLeft()        const;
    bool        answered()        const;
    int         selectedAnswer()  const;
    int         totalQuestions()  const;
    QString     currentQuestion() const;
    QStringList currentAnswers()  const;
    QString     currentCategory() const;

    // Config getters
    QVariantList categories()     const;
    int          timerSeconds()   const;
    bool         dataReady()      const;
    QString      loadError()      const;

    // Quiz actions
    Q_INVOKABLE void    selectAnswer(int index);
    Q_INVOKABLE void    resetQuiz();

    // Visual helpers — looked up from JSON category data
    Q_INVOKABLE QString answerColor(int index)            const;
    Q_INVOKABLE QString categoryColor(const QString &cat) const;
    Q_INVOKABLE QString categoryEmoji(const QString &cat) const;
    Q_INVOKABLE QString categoryDarkColor(const QString &cat) const;
    Q_INVOKABLE QString resultMessage()                   const;
    Q_INVOKABLE QString resultColor()                     const;
    Q_INVOKABLE QString categoryGradientBottom(const QString &cat) const;

signals:
    void currentIndexChanged();
    void scoreChanged();
    void timeLeftChanged();
    void answeredChanged();
    void selectedAnswerChanged();
    void quizFinished();
    void dataLoaded();          // emitted after JSON is parsed successfully
    void dataLoadFailed(const QString &error);

private slots:
    void onTimerTick();
    void onNextTimerFired();

private:
    // JSON loading
    bool loadFromJson(const QString &filePath);
    QString resolveDataPath() const;

    // Data — all sourced from JSON
    QList<QuizQuestion> m_questions;
    QVariantList        m_categories;    // raw JSON array — passed directly to QML
    QMap<QString, QVariantMap> m_categoryMap; // name → category object for fast lookup

    // Settings from JSON
    int  m_timerSeconds       = 15;
    int  m_autoAdvanceDelayMs = 1200;

    // Quiz state
    int   m_currentIndex;
    int   m_score;
    int   m_timeLeft;
    bool  m_answered;
    int   m_selectedAnswer;

    // Status
    bool    m_dataReady = false;
    QString m_loadError;

    QTimer *m_countdownTimer;
    QTimer *m_nextTimer;
};

#endif // QUIZMANAGER_H
