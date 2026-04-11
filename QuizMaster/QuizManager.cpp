#include "QuizManager.h"

// ── Constructor ────────────────────────────────────────────────
QuizManager::QuizManager(QObject *parent)
    : QObject(parent)
    , m_currentIndex(0)
    , m_score(0)
    , m_timeLeft(15)
    , m_answered(false)
    , m_selectedAnswer(-1)
{
    // Countdown timer — fires every 1 second
    m_countdownTimer = new QTimer(this);
    m_countdownTimer->setInterval(1000);
    connect(m_countdownTimer, &QTimer::timeout, this, &QuizManager::onTimerTick);

    // Auto-advance timer — fires once after 1.2s when answer is selected/time up
    m_nextTimer = new QTimer(this);
    m_nextTimer->setInterval(1200);
    m_nextTimer->setSingleShot(true);
    connect(m_nextTimer, &QTimer::timeout, this, &QuizManager::onNextTimerFired);

    loadQuestions();
    m_countdownTimer->start();
}

// ── Load question data ────────────────────────────────────────
void QuizManager::loadQuestions()
{
    m_questions = {

        // ── Animals ───────────────────────────────────────────
        { "Which animal has three hearts?",
          {"Octopus", "Shark", "Dolphin", "Whale"}, 0 },

        { "What is the fastest land animal?",
          {"Cheetah", "Lion", "Horse", "Tiger"}, 0 },

        // ── Countries ─────────────────────────────────────────
        { "What is the capital of Germany?",
          {"Berlin", "Munich", "Frankfurt", "Hamburg"}, 0 },

        { "Which country is known as the Land of the Rising Sun?",
          {"Japan", "China", "Thailand", "South Korea"}, 0 },

        // ── Famous Personalities ──────────────────────────────
        { "Who developed the theory of relativity?",
          {"Albert Einstein", "Isaac Newton", "Galileo Galilei", "Nikola Tesla"}, 0 },

        { "Who is the CEO of Tesla?",
          {"Elon Musk", "Jeff Bezos", "Bill Gates", "Sundar Pichai"}, 0 },

        // ── AI / Technology ───────────────────────────────────
        { "What does AI stand for?",
          {"Artificial Intelligence", "Automated Interface", "Advanced Internet", "Algorithmic Input"}, 0 },

        { "Which company developed ChatGPT?",
          {"OpenAI", "Google", "Microsoft", "Meta"}, 0 },

        // ── Mixed Advanced ────────────────────────────────────
        { "Which country has the largest population (as of recent data)?",
          {"India", "China", "USA", "Indonesia"}, 0 },

        { "Who is known as the father of computers?",
          {"Charles Babbage", "Alan Turing", "John von Neumann", "Steve Jobs"}, 0 },

        // ── Original questions ────────────────────────────────
        { "What is the capital of France?",
          {"Berlin", "Madrid", "Paris", "Rome"}, 2 },

        { "Which planet is closest to the Sun?",
          {"Venus", "Mercury", "Mars", "Earth"}, 1 },

        { "What is 12 x 12?",
          {"124", "144", "132", "156"}, 1 },

        { "Who wrote Romeo and Juliet?",
          {"Charles Dickens", "Mark Twain", "William Shakespeare", "Jane Austen"}, 2 },

        { "What is the largest ocean on Earth?",
          {"Atlantic", "Indian", "Arctic", "Pacific"}, 3 }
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
        // Time ran out — mark as answered and move on
        m_answered = true;
        emit answeredChanged();
        m_nextTimer->start();
    }
}

void QuizManager::onNextTimerFired()
{
    if (m_currentIndex + 1 < m_questions.size()) {
        // Advance to next question
        m_currentIndex++;
        m_selectedAnswer = -1;
        m_answered       = false;
        m_timeLeft       = 15;

        emit currentIndexChanged();
        emit selectedAnswerChanged();
        emit answeredChanged();
        emit timeLeftChanged();
    } else {
        // All questions done
        m_countdownTimer->stop();
        emit quizFinished();
    }
}

// ── Public invokable methods ──────────────────────────────────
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

// ── Answer color logic ────────────────────────────────────────
QString QuizManager::answerColor(int index) const
{
    if (!m_answered)
        return "#16213e";
    if (index == m_questions[m_currentIndex].correctIndex)
        return "#27ae60";   // green — correct answer
    if (index == m_selectedAnswer)
        return "#e74c3c";   // red   — wrong selection
    return "#16213e";       // default
}

// ── Result screen helpers ─────────────────────────────────────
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

// ── Property getters ─────────────────────────────────────────
int         QuizManager::currentIndex()    const { return m_currentIndex; }
int         QuizManager::score()           const { return m_score; }
int         QuizManager::timeLeft()        const { return m_timeLeft; }
bool        QuizManager::answered()        const { return m_answered; }
int         QuizManager::selectedAnswer()  const { return m_selectedAnswer; }
int         QuizManager::totalQuestions()  const { return m_questions.size(); }

QString QuizManager::currentQuestion() const
{
    if (m_currentIndex < m_questions.size())
        return m_questions[m_currentIndex].question;
    return QString();
}

QStringList QuizManager::currentAnswers() const
{
    if (m_currentIndex < m_questions.size())
        return m_questions[m_currentIndex].answers;
    return QStringList();
}
