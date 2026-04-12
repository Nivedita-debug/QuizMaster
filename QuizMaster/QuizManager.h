#ifndef QUIZMANAGER_H
#define QUIZMANAGER_H

#include <cstdint>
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

    [[nodiscard]] int32_t       currentIndex()    const;
    [[nodiscard]] int32_t       score()           const;
    [[nodiscard]] int32_t       timeLeft()        const;
    [[nodiscard]] bool          answered()        const;
    [[nodiscard]] int32_t       selectedAnswer()  const;
    [[nodiscard]] int32_t       totalQuestions()  const;
    [[nodiscard]] QString       currentQuestion() const;
    [[nodiscard]] QStringList   currentAnswers()  const;
    [[nodiscard]] QString       currentCategory() const;

    [[nodiscard]] QVariantList  categories()      const;
    [[nodiscard]] int32_t       timerSeconds()    const;
    [[nodiscard]] bool          dataReady()       const;
    [[nodiscard]] QString       loadError()       const;

    // Qt moc requires plain 'int' for Q_INVOKABLE parameters exposed to QML
    Q_INVOKABLE void selectAnswer(int index);
    Q_INVOKABLE void resetQuiz();

    [[nodiscard]] Q_INVOKABLE QString answerColor(int index)                    const;
    [[nodiscard]] Q_INVOKABLE QString categoryColor(const QString &cat)         const;
    [[nodiscard]] Q_INVOKABLE QString categoryEmoji(const QString &cat)         const;
    [[nodiscard]] Q_INVOKABLE QString categoryDarkColor(const QString &cat)     const;
    [[nodiscard]] Q_INVOKABLE QString resultMessage()                           const;
    [[nodiscard]] Q_INVOKABLE QString resultColor()                             const;
    [[nodiscard]] Q_INVOKABLE QString categoryGradientBottom(const QString &cat) const;

    // Intellect level — derived from final score percentage
    [[nodiscard]] Q_INVOKABLE QString intellectLevel()       const;
    [[nodiscard]] Q_INVOKABLE QString intellectEmoji()       const;
    [[nodiscard]] Q_INVOKABLE QString intellectDescription() const;
    [[nodiscard]] Q_INVOKABLE QString intellectColor()       const;
    [[nodiscard]] Q_INVOKABLE int     intellectStars()       const;  // 1-6 stars

signals:
    void currentIndexChanged();
    void scoreChanged();
    void timeLeftChanged();
    void answeredChanged();
    void selectedAnswerChanged();
    void quizFinished();
    void dataLoaded();
    void dataLoadFailed(const QString &error);

private slots:
    void onTimerTick();
    void onNextTimerFired();

private:
    [[nodiscard]] bool    loadFromJson(const QString &filePath);
    [[nodiscard]] QString resolveDataPath() const;

    QList<QuizQuestion>        m_questions{};
    QVariantList               m_categories{};
    QMap<QString, QVariantMap> m_categoryMap{};

    int32_t m_timerSeconds{15};
    int32_t m_autoAdvanceDelayMs{1200};

    int32_t m_currentIndex{0};
    int32_t m_score{0};
    int32_t m_timeLeft{15};
    bool    m_answered{false};
    int32_t m_selectedAnswer{-1};

    bool    m_dataReady{false};
    QString m_loadError{};

    QTimer *m_countdownTimer{nullptr};
    QTimer *m_nextTimer{nullptr};
};

#endif // QUIZMANAGER_H
