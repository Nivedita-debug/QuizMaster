#include "QuizManager.h"
#include "LogCategories.h"

QuizManager::QuizManager(QObject *parent)
    : QObject(parent)
    , m_currentIndex(0)
    , m_score(0)
    , m_timeLeft(15)
    , m_answered(false)
    , m_selectedAnswer(-1)
{
    qCInfo(lcQuizManager) << "QuizManager initialising";

    m_countdownTimer = new QTimer(this);
    m_countdownTimer->setInterval(1000);
    connect(m_countdownTimer, &QTimer::timeout, this, &QuizManager::onTimerTick);

    m_nextTimer = new QTimer(this);
    m_nextTimer->setInterval(1200);
    m_nextTimer->setSingleShot(true);
    connect(m_nextTimer, &QTimer::timeout, this, &QuizManager::onNextTimerFired);

    loadQuestions();
    m_countdownTimer->start();

    qCInfo(lcQuizManager) << "QuizManager ready —"
                          << m_questions.size() << "questions loaded";
}

// ── Question bank ─────────────────────────────────────────────
void QuizManager::loadQuestions()
{
    qCDebug(lcQuizManager) << "Loading question bank";

    m_questions = {
        { "Which animal has three hearts?",
          {"Octopus","Shark","Dolphin","Whale"}, 0, "Animals" },
        { "What is the fastest land animal?",
          {"Cheetah","Lion","Horse","Tiger"}, 0, "Animals" },
        { "What is the capital of Germany?",
          {"Berlin","Munich","Frankfurt","Hamburg"}, 0, "Countries" },
        { "Which country is known as the Land of the Rising Sun?",
          {"Japan","China","Thailand","South Korea"}, 0, "Countries" },
        { "What is the capital of France?",
          {"Berlin","Madrid","Paris","Rome"}, 2, "Countries" },
        { "What is the largest ocean on Earth?",
          {"Atlantic","Indian","Arctic","Pacific"}, 3, "Countries" },
        { "Who developed the theory of relativity?",
          {"Albert Einstein","Isaac Newton","Galileo Galilei","Nikola Tesla"}, 0, "Personalities" },
        { "Who is the CEO of Tesla?",
          {"Elon Musk","Jeff Bezos","Bill Gates","Sundar Pichai"}, 0, "Personalities" },
        { "Who wrote Romeo and Juliet?",
          {"Charles Dickens","Mark Twain","William Shakespeare","Jane Austen"}, 2, "Personalities" },
        { "Who is known as the father of computers?",
          {"Charles Babbage","Alan Turing","John von Neumann","Steve Jobs"}, 0, "Personalities" },
        { "What does AI stand for?",
          {"Artificial Intelligence","Automated Interface","Advanced Internet","Algorithmic Input"}, 0, "Technology" },
        { "Which company developed ChatGPT?",
          {"OpenAI","Google","Microsoft","Meta"}, 0, "Technology" },
        { "Which planet is closest to the Sun?",
          {"Venus","Mercury","Mars","Earth"}, 1, "Mixed" },
        { "What is 12 x 12?",
          {"124","144","132","156"}, 1, "Mixed" },
        { "Which country has the largest population (as of recent data)?",
          {"India","China","USA","Indonesia"}, 0, "Mixed" }
    };

    qCDebug(lcQuizManager) << "Question bank loaded:"
                           << m_questions.size() << "questions";
}

// ── Timer slots ───────────────────────────────────────────────
void QuizManager::onTimerTick()
{
    if (m_answered) return;

    if (m_timeLeft > 0) {
        m_timeLeft--;
        emit timeLeftChanged();
        qCDebug(lcQuizManager) << "Timer tick — timeLeft:"
                               << m_timeLeft
                               << "| question:" << m_currentIndex + 1;
    } else {
        qCWarning(lcQuizManager) << "Time expired on question"
                                 << m_currentIndex + 1
                                 << "—" << m_questions[m_currentIndex].question;
        m_answered = true;
        emit answeredChanged();
        m_nextTimer->start();
    }
}

void QuizManager::onNextTimerFired()
{
    if (m_currentIndex + 1 < m_questions.size()) {
        m_currentIndex++;
        m_selectedAnswer = -1;
        m_answered       = false;
        m_timeLeft       = 15;

        qCInfo(lcQuizManager) << "Advancing to question"
                              << m_currentIndex + 1
                              << "| category:" << m_questions[m_currentIndex].category
                              << "| score so far:" << m_score;

        emit currentIndexChanged();
        emit selectedAnswerChanged();
        emit answeredChanged();
        emit timeLeftChanged();
    } else {
        qCInfo(lcQuizManager) << "Quiz finished — final score:"
                              << m_score << "/" << m_questions.size()
                              << "(" << resultMessage() << ")";
        m_countdownTimer->stop();
        emit quizFinished();
    }
}

// ── selectAnswer() ────────────────────────────────────────────
void QuizManager::selectAnswer(int index)
{
    if (m_answered) {
        qCWarning(lcQuizManager) << "selectAnswer() called but already answered — ignored";
        return;
    }

    m_selectedAnswer = index;
    m_answered       = true;

    bool correct = (index == m_questions[m_currentIndex].correctIndex);

    qCInfo(lcQuizManager) << "Q" << (m_currentIndex + 1)
                          << "answered — selected:" << index
                          << "| correct index:" << m_questions[m_currentIndex].correctIndex
                          << "| result:" << (correct ? "CORRECT" : "WRONG");

    if (correct) {
        m_score++;
        emit scoreChanged();
        qCDebug(lcQuizManager) << "Score updated to" << m_score;
    }

    emit selectedAnswerChanged();
    emit answeredChanged();
    m_nextTimer->start();
}

// ── resetQuiz() ───────────────────────────────────────────────
void QuizManager::resetQuiz()
{
    qCInfo(lcQuizManager) << "Quiz reset — starting new session";

    m_countdownTimer->stop();
    m_nextTimer->stop();
    m_currentIndex   = 0;
    m_score          = 0;
    m_timeLeft       = 15;
    m_answered       = false;
    m_selectedAnswer = -1;

    emit currentIndexChanged();
    emit scoreChanged();
    emit timeLeftChanged();
    emit answeredChanged();
    emit selectedAnswerChanged();

    m_countdownTimer->start();
}

// ── Visual helpers ────────────────────────────────────────────
QString QuizManager::answerColor(int index) const
{
    if (!m_answered)  return "#1e2d45";
    if (index == m_questions[m_currentIndex].correctIndex) return "#27ae60";
    if (index == m_selectedAnswer)  return "#e74c3c";
    return "#1e2d45";
}

QString QuizManager::resultMessage() const
{
    double pct = static_cast<double>(m_score) / m_questions.size();
    if (pct == 1.0) return "Perfect Score!";
    if (pct >= 0.8) return "Excellent!";
    if (pct >= 0.6) return "Good Job!";
    if (pct >= 0.4) return "Keep Practicing!";
    return "Better Luck Next Time!";
}

QString QuizManager::resultColor() const
{
    double pct = static_cast<double>(m_score) / m_questions.size();
    if (pct >= 0.8) return "#27ae60";
    if (pct >= 0.5) return "#f39c12";
    return "#e74c3c";
}

QString QuizManager::categoryEmoji(const QString &cat) const
{
    if (cat == "Animals")       return QString::fromUtf8("\xF0\x9F\x90\xBE");
    if (cat == "Countries")     return QString::fromUtf8("\xF0\x9F\x8C\x8D");
    if (cat == "Personalities") return QString::fromUtf8("\xF0\x9F\x91\xA4");
    if (cat == "Technology")    return QString::fromUtf8("\xF0\x9F\xA4\x96");
    return QString::fromUtf8("\xF0\x9F\xA7\xA0");
}

QString QuizManager::categoryColor(const QString &cat) const
{
    if (cat == "Animals")       return "#e67e22";
    if (cat == "Countries")     return "#27ae60";
    if (cat == "Personalities") return "#8e44ad";
    if (cat == "Technology")    return "#2980b9";
    return "#e94560";
}

QString QuizManager::categoryGradientTop(const QString &cat) const
{
    if (cat == "Animals")       return "#7d3c00";
    if (cat == "Countries")     return "#0d4f2e";
    if (cat == "Personalities") return "#4a1a6e";
    if (cat == "Technology")    return "#0d3a5c";
    return "#6b1726";
}

QString QuizManager::categoryGradientBottom(const QString &cat) const
{
    Q_UNUSED(cat)
    return "#1a1a2e";   // all categories share the same bottom colour
}

// ── Getters ───────────────────────────────────────────────────
int         QuizManager::currentIndex()    const { return m_currentIndex; }
int         QuizManager::score()           const { return m_score; }
int         QuizManager::timeLeft()        const { return m_timeLeft; }
bool        QuizManager::answered()        const { return m_answered; }
int         QuizManager::selectedAnswer()  const { return m_selectedAnswer; }
int         QuizManager::totalQuestions()  const { return m_questions.size(); }

QString QuizManager::currentQuestion() const
{
    return (m_currentIndex < m_questions.size())
           ? m_questions[m_currentIndex].question : QString();
}

QStringList QuizManager::currentAnswers() const
{
    return (m_currentIndex < m_questions.size())
           ? m_questions[m_currentIndex].answers : QStringList();
}

QString QuizManager::currentCategory() const
{
    return (m_currentIndex < m_questions.size())
           ? m_questions[m_currentIndex].category : QString();
}
