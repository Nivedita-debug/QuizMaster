#include "QuizManager.h"

QuizManager::QuizManager(QObject *parent)
    : QObject(parent)
    , m_currentIndex(0)
    , m_score(0)
    , m_timeLeft(15)
    , m_answered(false)
    , m_selectedAnswer(-1)
{
    m_countdownTimer = new QTimer(this);
    m_countdownTimer->setInterval(1000);
    connect(m_countdownTimer, &QTimer::timeout, this, &QuizManager::onTimerTick);

    m_nextTimer = new QTimer(this);
    m_nextTimer->setInterval(1200);
    m_nextTimer->setSingleShot(true);
    connect(m_nextTimer, &QTimer::timeout, this, &QuizManager::onNextTimerFired);

    loadQuestions();
    m_countdownTimer->start();
}

// ── Question bank ──────────────────────────────────────────────
void QuizManager::loadQuestions()
{
    m_questions = {
        // ── Animals ───────────────────────────────────────────
        { "Which animal has three hearts?",
          {"Octopus", "Shark", "Dolphin", "Whale"}, 0, "Animals" },

        { "What is the fastest land animal?",
          {"Cheetah", "Lion", "Horse", "Tiger"}, 0, "Animals" },

        // ── Countries ─────────────────────────────────────────
        { "What is the capital of Germany?",
          {"Berlin", "Munich", "Frankfurt", "Hamburg"}, 0, "Countries" },

        { "Which country is known as the Land of the Rising Sun?",
          {"Japan", "China", "Thailand", "South Korea"}, 0, "Countries" },

        { "What is the capital of France?",
          {"Berlin", "Madrid", "Paris", "Rome"}, 2, "Countries" },

        { "What is the largest ocean on Earth?",
          {"Atlantic", "Indian", "Arctic", "Pacific"}, 3, "Countries" },

        // ── Famous Personalities ──────────────────────────────
        { "Who developed the theory of relativity?",
          {"Albert Einstein", "Isaac Newton", "Galileo Galilei", "Nikola Tesla"}, 0, "Personalities" },

        { "Who is the CEO of Tesla?",
          {"Elon Musk", "Jeff Bezos", "Bill Gates", "Sundar Pichai"}, 0, "Personalities" },

        { "Who wrote Romeo and Juliet?",
          {"Charles Dickens", "Mark Twain", "William Shakespeare", "Jane Austen"}, 2, "Personalities" },

        { "Who is known as the father of computers?",
          {"Charles Babbage", "Alan Turing", "John von Neumann", "Steve Jobs"}, 0, "Personalities" },

        // ── AI / Technology ───────────────────────────────────
        { "What does AI stand for?",
          {"Artificial Intelligence", "Automated Interface", "Advanced Internet", "Algorithmic Input"}, 0, "Technology" },

        { "Which company developed ChatGPT?",
          {"OpenAI", "Google", "Microsoft", "Meta"}, 0, "Technology" },

        // ── Mixed ─────────────────────────────────────────────
        { "Which planet is closest to the Sun?",
          {"Venus", "Mercury", "Mars", "Earth"}, 1, "Mixed" },

        { "What is 12 x 12?",
          {"124", "144", "132", "156"}, 1, "Mixed" },

        { "Which country has the largest population (as of recent data)?",
          {"India", "China", "USA", "Indonesia"}, 0, "Mixed" }
    };
}

// ── Timer slots ───────────────────────────────────────────────
void QuizManager::onTimerTick()
{
    if (m_answered) return;
    if (m_timeLeft > 0) {
        m_timeLeft--;
        emit timeLeftChanged();
    } else {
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
        emit currentIndexChanged();
        emit selectedAnswerChanged();
        emit answeredChanged();
        emit timeLeftChanged();
    } else {
        m_countdownTimer->stop();
        emit quizFinished();
    }
}

// ── Quiz actions ──────────────────────────────────────────────
void QuizManager::selectAnswer(int index)
{
    if (m_answered) return;
    m_selectedAnswer = index;
    m_answered       = true;
    if (index == m_questions[m_currentIndex].correctIndex) {
        m_score++;
        emit scoreChanged();
    }
    emit selectedAnswerChanged();
    emit answeredChanged();
    m_nextTimer->start();
}

void QuizManager::resetQuiz()
{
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

// ── Answer colour (called from QML binding) ───────────────────
QString QuizManager::answerColor(int index) const
{
    if (!m_answered)  return "#1e2d45";
    if (index == m_questions[m_currentIndex].correctIndex) return "#27ae60";
    if (index == m_selectedAnswer)  return "#e74c3c";
    return "#1e2d45";
}

// ── Result helpers ────────────────────────────────────────────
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

// ── Category visual helpers ───────────────────────────────────
QString QuizManager::categoryEmoji(const QString &cat) const
{
    if (cat == "Animals")       return "🐾";
    if (cat == "Countries")     return "🌍";
    if (cat == "Personalities") return "👤";
    if (cat == "Technology")    return "🤖";
    return "🧠";   // Mixed
}

QString QuizManager::categoryColor(const QString &cat) const
{
    if (cat == "Animals")       return "#e67e22";   // orange
    if (cat == "Countries")     return "#27ae60";   // green
    if (cat == "Personalities") return "#8e44ad";   // purple
    if (cat == "Technology")    return "#2980b9";   // blue
    return "#e94560";                               // red — Mixed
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
    if (cat == "Animals")       return "#1a1a2e";
    if (cat == "Countries")     return "#1a1a2e";
    if (cat == "Personalities") return "#1a1a2e";
    if (cat == "Technology")    return "#1a1a2e";
    return "#1a1a2e";
}

// ── Property getters ──────────────────────────────────────────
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
