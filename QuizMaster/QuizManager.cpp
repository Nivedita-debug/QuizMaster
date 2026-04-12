#include "QuizManager.h"
#include "LogCategories.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QCoreApplication>

// ── Constructor ────────────────────────────────────────────────
QuizManager::QuizManager(QObject *parent)
    : QObject(parent)
{
    qCInfo(lcQuizManager) << "QuizManager initialising";

    m_countdownTimer = new QTimer(this);
    connect(m_countdownTimer, &QTimer::timeout, this, &QuizManager::onTimerTick);

    m_nextTimer = new QTimer(this);
    m_nextTimer->setSingleShot(true);
    connect(m_nextTimer, &QTimer::timeout, this, &QuizManager::onNextTimerFired);

    const QString path{resolveDataPath()};
    if (loadFromJson(path)) {
        m_countdownTimer->setInterval(1000);
        m_nextTimer->setInterval(m_autoAdvanceDelayMs);
        m_timeLeft  = m_timerSeconds;
        m_dataReady = true;
        emit dataLoaded();
        m_countdownTimer->start();
        qCInfo(lcQuizManager) << "Ready —" << m_questions.size()
                              << "questions |" << m_categories.size()
                              << "categories | timer:" << m_timerSeconds << "s";
    } else {
        qCCritical(lcQuizManager) << "Failed to load quiz data from:" << path;
    }
}

// ── JSON path resolution ───────────────────────────────────────
// Priority:
//   1. External file alongside the executable (allows OTA update)
//   2. Deployed assets folder (development builds)
//   3. Release install layout
//   4. Qt resource compiled into the binary (publishing)
QString QuizManager::resolveDataPath() const
{
    const QString filename{"quiz_data.json"};
    const QString appDir{QCoreApplication::applicationDirPath()};

    const QStringList candidates{
        appDir + "/../quiz_data.json",
        appDir + "/../assets/" + filename,
        appDir + "/assets/"   + filename,
        ":/assets/"           + filename
    };

    for (const QString &path : candidates) {
        if (QFile::exists(path)) {
            qCInfo(lcQuizManager) << "quiz_data.json found at:" << path;
            return path;
        }
        qCDebug(lcQuizManager) << "Not found:" << path;
    }

    qCWarning(lcQuizManager) << "No quiz_data.json found in any candidate path — falling back to qrc";
    return QString{":/assets/"} + filename;
}

// ── JSON parser ────────────────────────────────────────────────
bool QuizManager::loadFromJson(const QString &filePath)
{
    qCInfo(lcQuizManager) << "Loading quiz data from:" << filePath;

    QFile file{filePath};
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        m_loadError = "Cannot open file: " + filePath;
        qCCritical(lcQuizManager) << m_loadError;
        emit dataLoadFailed(m_loadError);
        return false;
    }

    QJsonParseError parseError{};
    const QJsonDocument doc{QJsonDocument::fromJson(file.readAll(), &parseError)};
    file.close();

    if (parseError.error != QJsonParseError::NoError) {
        m_loadError = "JSON parse error at offset "
                      + QString::number(parseError.offset)
                      + ": " + parseError.errorString();
        qCCritical(lcQuizManager) << m_loadError;
        emit dataLoadFailed(m_loadError);
        return false;
    }

    if (!doc.isObject()) {
        m_loadError = "Root JSON element must be an object";
        qCCritical(lcQuizManager) << m_loadError;
        emit dataLoadFailed(m_loadError);
        return false;
    }

    const QJsonObject root{doc.object()};

    // ── Parse settings ─────────────────────────────────────────
    if (root.contains("settings") && root["settings"].isObject()) {
        const QJsonObject s{root["settings"].toObject()};
        m_timerSeconds       = s.value("timerSeconds").toInt(15);
        m_autoAdvanceDelayMs = s.value("autoAdvanceDelayMs").toInt(1200);
        qCDebug(lcQuizManager) << "Settings — timer:" << m_timerSeconds
                               << "s | advance delay:" << m_autoAdvanceDelayMs << "ms";
    }

    // ── Parse categories ───────────────────────────────────────
    m_categories.clear();
    m_categoryMap.clear();

    if (!root.contains("categories") || !root["categories"].isArray()) {
        m_loadError = "Missing or invalid 'categories' array in JSON";
        qCCritical(lcQuizManager) << m_loadError;
        emit dataLoadFailed(m_loadError);
        return false;
    }

    for (const QJsonValue &val : root["categories"].toArray()) {
        if (!val.isObject()) { continue; }
        const QVariantMap cat{val.toObject().toVariantMap()};
        const QString name{cat.value("name").toString()};
        if (name.isEmpty()) {
            qCWarning(lcQuizManager) << "Skipping category with empty name";
            continue;
        }
        m_categories.append(cat);
        m_categoryMap.insert(name, cat);
        qCDebug(lcQuizManager) << "Category loaded:" << name
                               << "emoji:" << cat.value("emoji").toString();
    }

    qCInfo(lcQuizManager) << "Categories loaded:" << m_categories.size();

    // ── Parse questions ────────────────────────────────────────
    m_questions.clear();

    if (!root.contains("questions") || !root["questions"].isArray()) {
        m_loadError = "Missing or invalid 'questions' array in JSON";
        qCCritical(lcQuizManager) << m_loadError;
        emit dataLoadFailed(m_loadError);
        return false;
    }

    int32_t skipped{0};
    for (const QJsonValue &val : root["questions"].toArray()) {
        if (!val.isObject()) { skipped++; continue; }
        const QJsonObject obj{val.toObject()};

        QuizQuestion q{};
        q.question     = obj.value("question").toString().trimmed();
        q.correctIndex = obj.value("correctIndex").toInt(-1);
        q.category     = obj.value("category").toString().trimmed();

        if (obj.contains("answers") && obj["answers"].isArray()) {
            for (const QJsonValue &a : obj["answers"].toArray()) {
                q.answers << a.toString();
            }
        }

        if (q.question.isEmpty()) {
            qCWarning(lcQuizManager) << "Skipping question with empty text";
            skipped++; continue;
        }
        if (q.answers.size() != 4) {
            qCWarning(lcQuizManager) << "Skipping question (expected 4 answers, got"
                                     << q.answers.size() << "):" << q.question;
            skipped++; continue;
        }
        if ((q.correctIndex < 0) || (q.correctIndex >= static_cast<int32_t>(q.answers.size()))) {
            qCWarning(lcQuizManager) << "Skipping question (invalid correctIndex"
                                     << q.correctIndex << "):" << q.question;
            skipped++; continue;
        }
        if (!m_categoryMap.contains(q.category)) {
            qCWarning(lcQuizManager) << "Question references unknown category '"
                                     << q.category << "' — skipping:" << q.question;
            skipped++; continue;
        }

        m_questions.append(q);
        qCDebug(lcQuizManager) << "Question loaded [" << q.category << "]:" << q.question;
    }

    if (skipped > 0) {
        qCWarning(lcQuizManager) << skipped << "questions skipped due to validation errors";
    }

    if (m_questions.isEmpty()) {
        m_loadError = "No valid questions found in JSON";
        qCCritical(lcQuizManager) << m_loadError;
        emit dataLoadFailed(m_loadError);
        return false;
    }

    qCInfo(lcQuizManager) << "Questions loaded:" << m_questions.size()
                          << "| skipped:" << skipped;
    return true;
}

// ── Timer slots ────────────────────────────────────────────────
void QuizManager::onTimerTick()
{
    if (m_answered) { return; }
    if (m_timeLeft > 0) {
        m_timeLeft--;
        emit timeLeftChanged();
        qCDebug(lcQuizManager) << "Tick — Q" << m_currentIndex + 1
                               << "timeLeft:" << m_timeLeft;
    } else {
        qCWarning(lcQuizManager) << "Time expired — Q" << m_currentIndex + 1
                                 << ":" << m_questions[m_currentIndex].question;
        m_answered = true;
        emit answeredChanged();
        m_nextTimer->start();
    }
}

void QuizManager::onNextTimerFired()
{
    if (m_currentIndex + 1 < static_cast<int32_t>(m_questions.size())) {
        m_currentIndex++;
        m_selectedAnswer = -1;
        m_answered       = false;
        m_timeLeft       = m_timerSeconds;
        emit currentIndexChanged();
        emit selectedAnswerChanged();
        emit answeredChanged();
        emit timeLeftChanged();
        qCInfo(lcQuizManager) << "Advanced to Q" << m_currentIndex + 1
                              << "[" << m_questions[m_currentIndex].category << "]"
                              << "| score:" << m_score;
    } else {
        m_countdownTimer->stop();
        qCInfo(lcQuizManager) << "Quiz complete — score:" << m_score
                              << "/" << m_questions.size()
                              << "(" << resultMessage() << ")";
        emit quizFinished();
    }
}

// ── Quiz actions ───────────────────────────────────────────────
void QuizManager::selectAnswer(int index)
{
    if (m_answered) {
        qCWarning(lcQuizManager) << "selectAnswer ignored — already answered";
        return;
    }
    m_selectedAnswer = static_cast<int32_t>(index);
    m_answered       = true;
    const bool correct{static_cast<int32_t>(index) == m_questions[m_currentIndex].correctIndex};
    qCInfo(lcQuizManager) << "Q" << m_currentIndex + 1
                          << "answered:" << index
                          << "| correct:" << m_questions[m_currentIndex].correctIndex
                          << "|" << (correct ? "CORRECT" : "WRONG");
    if (correct) { m_score++; emit scoreChanged(); }
    emit selectedAnswerChanged();
    emit answeredChanged();
    m_nextTimer->start();
}

void QuizManager::resetQuiz()
{
    qCInfo(lcQuizManager) << "Quiz reset";
    m_countdownTimer->stop();
    m_nextTimer->stop();
    m_currentIndex   = 0;
    m_score          = 0;
    m_timeLeft       = m_timerSeconds;
    m_answered       = false;
    m_selectedAnswer = -1;
    emit currentIndexChanged();
    emit scoreChanged();
    emit timeLeftChanged();
    emit answeredChanged();
    emit selectedAnswerChanged();
    m_countdownTimer->start();
}

// ── Visual helpers ─────────────────────────────────────────────
QString QuizManager::categoryColor(const QString &cat) const
{
    return m_categoryMap.value(cat).value("color", "#e94560").toString();
}

QString QuizManager::categoryEmoji(const QString &cat) const
{
    return m_categoryMap.value(cat).value("emoji", "?").toString();
}

QString QuizManager::categoryDarkColor(const QString &cat) const
{
    return m_categoryMap.value(cat).value("darkColor", "#1a1a2e").toString();
}

QString QuizManager::categoryGradientBottom([[maybe_unused]] const QString &cat) const
{
    return QStringLiteral("#1a1a2e");
}

QString QuizManager::answerColor(int index) const
{
    const int32_t idx{static_cast<int32_t>(index)};
    if (!m_answered) {
        return QStringLiteral("#1e2d45");
    } else if (idx == m_questions[m_currentIndex].correctIndex) {
        return QStringLiteral("#27ae60");
    } else if (idx == m_selectedAnswer) {
        return QStringLiteral("#e74c3c");
    } else {
        return QStringLiteral("#1e2d45");
    }
}

QString QuizManager::resultMessage() const
{
    const double pct{static_cast<double>(m_score) / static_cast<double>(m_questions.size())};
    if (pct == 1.0) {
        return QStringLiteral("Perfect Score!");
    } else if (pct >= 0.8) {
        return QStringLiteral("Excellent!");
    } else if (pct >= 0.6) {
        return QStringLiteral("Good Job!");
    } else if (pct >= 0.4) {
        return QStringLiteral("Keep Practicing!");
    } else {
        return QStringLiteral("Better Luck Next Time!");
    }
}

QString QuizManager::resultColor() const
{
    const double pct{static_cast<double>(m_score) / static_cast<double>(m_questions.size())};
    if (pct >= 0.8) {
        return QStringLiteral("#27ae60");
    } else if (pct >= 0.5) {
        return QStringLiteral("#f39c12");
    } else {
        return QStringLiteral("#e74c3c");
    }
}

// ── Intellect level helpers ────────────────────────────────────
// Six tiers based on score percentage:
//   100%        → Grandmaster
//   80–99%      → Expert
//   60–79%      → Scholar
//   40–59%      → Apprentice
//   20–39%      → Novice
//    0–19%      → Beginner

QString QuizManager::intellectLevel() const
{
    const double pct{static_cast<double>(m_score) / static_cast<double>(m_questions.size())};
    if (pct == 1.0) {
        return QStringLiteral("Grandmaster");
    } else if (pct >= 0.8) {
        return QStringLiteral("Expert");
    } else if (pct >= 0.6) {
        return QStringLiteral("Scholar");
    } else if (pct >= 0.4) {
        return QStringLiteral("Apprentice");
    } else if (pct >= 0.2) {
        return QStringLiteral("Novice");
    } else {
        return QStringLiteral("Beginner");
    }
}

QString QuizManager::intellectEmoji() const
{
    const double pct{static_cast<double>(m_score) / static_cast<double>(m_questions.size())};
    if (pct == 1.0) {
        return QStringLiteral("🏆");
    } else if (pct >= 0.8) {
        return QStringLiteral("🥇");
    } else if (pct >= 0.6) {
        return QStringLiteral("📚");
    } else if (pct >= 0.4) {
        return QStringLiteral("🎯");
    } else if (pct >= 0.2) {
        return QStringLiteral("🌱");
    } else {
        return QStringLiteral("🐣");
    }
}

QString QuizManager::intellectDescription() const
{
    const double pct{static_cast<double>(m_score) / static_cast<double>(m_questions.size())};
    if (pct == 1.0) {
        return QStringLiteral("Flawless. You are in the top 1% of quiz champions.");
    } else if (pct >= 0.8) {
        return QStringLiteral("Outstanding recall and reasoning. Truly impressive.");
    } else if (pct >= 0.6) {
        return QStringLiteral("Strong academic aptitude. Keep pushing your limits.");
    } else if (pct >= 0.4) {
        return QStringLiteral("Good foundation. A little more study goes a long way.");
    } else if (pct >= 0.2) {
        return QStringLiteral("Early learner with real potential. Keep going!");
    } else {
        return QStringLiteral("Every expert was once a beginner. Start your journey!");
    }
}

QString QuizManager::intellectColor() const
{
    const double pct{static_cast<double>(m_score) / static_cast<double>(m_questions.size())};
    if (pct == 1.0) {
        return QStringLiteral("#f1c40f");   // gold
    } else if (pct >= 0.8) {
        return QStringLiteral("#27ae60");   // green
    } else if (pct >= 0.6) {
        return QStringLiteral("#2980b9");   // blue
    } else if (pct >= 0.4) {
        return QStringLiteral("#8e44ad");   // purple
    } else if (pct >= 0.2) {
        return QStringLiteral("#e67e22");   // orange
    } else {
        return QStringLiteral("#e74c3c");   // red
    }
}

int QuizManager::intellectStars() const
{
    const double pct{static_cast<double>(m_score) / static_cast<double>(m_questions.size())};
    if (pct == 1.0)       { return 6; }
    else if (pct >= 0.8)  { return 5; }
    else if (pct >= 0.6)  { return 4; }
    else if (pct >= 0.4)  { return 3; }
    else if (pct >= 0.2)  { return 2; }
    else                  { return 1; }
}

// ── Getters ────────────────────────────────────────────────────
int32_t      QuizManager::currentIndex()   const { return m_currentIndex; }
int32_t      QuizManager::score()          const { return m_score; }
int32_t      QuizManager::timeLeft()       const { return m_timeLeft; }
bool         QuizManager::answered()       const { return m_answered; }
int32_t      QuizManager::selectedAnswer() const { return m_selectedAnswer; }
int32_t      QuizManager::totalQuestions() const { return static_cast<int32_t>(m_questions.size()); }
QVariantList QuizManager::categories()     const { return m_categories; }
int32_t      QuizManager::timerSeconds()   const { return m_timerSeconds; }
bool         QuizManager::dataReady()      const { return m_dataReady; }
QString      QuizManager::loadError()      const { return m_loadError; }

QString QuizManager::currentQuestion() const
{
    return (m_currentIndex < static_cast<int32_t>(m_questions.size()))
           ? m_questions[m_currentIndex].question : QString{};
}

QStringList QuizManager::currentAnswers() const
{
    return (m_currentIndex < static_cast<int32_t>(m_questions.size()))
           ? m_questions[m_currentIndex].answers : QStringList{};
}

QString QuizManager::currentCategory() const
{
    return (m_currentIndex < static_cast<int32_t>(m_questions.size()))
           ? m_questions[m_currentIndex].category : QString{};
}
