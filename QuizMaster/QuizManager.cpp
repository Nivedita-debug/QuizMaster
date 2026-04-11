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
    , m_currentIndex(0)
    , m_score(0)
    , m_timeLeft(15)
    , m_answered(false)
    , m_selectedAnswer(-1)
{
    qCInfo(lcQuizManager) << "QuizManager initialising";

    m_countdownTimer = new QTimer(this);
    connect(m_countdownTimer, &QTimer::timeout, this, &QuizManager::onTimerTick);

    m_nextTimer = new QTimer(this);
    m_nextTimer->setSingleShot(true);
    connect(m_nextTimer, &QTimer::timeout, this, &QuizManager::onNextTimerFired);

    // Load all data from JSON — no hardcoded values remain
    QString path = resolveDataPath();
    if (loadFromJson(path)) {
        m_countdownTimer->setInterval(1000);
        m_nextTimer->setInterval(m_autoAdvanceDelayMs);
        m_timeLeft   = m_timerSeconds;
        m_dataReady  = true;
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
//   1. External file in app data dir (allows OTA update without reinstall)
//   2. Deployed assets folder (development builds)
//   3. Qt resource (qrc — compiled into binary for release builds)
QString QuizManager::resolveDataPath() const
{
    const QString filename  = "quiz_data.json";
    const QString appDir    = QCoreApplication::applicationDirPath();

    // Candidate paths — checked in priority order
    // On Windows desktop the exe lives in  build-dir/debug/
    // Felgo deploys assets one level up at  build-dir/assets/
    QStringList candidates = {
        appDir + "/../quiz_data.json",          // 1: OTA external override
        appDir + "/../assets/" + filename,      // 2: Felgo dev build (build-dir/assets/)
        appDir + "/assets/"    + filename,      // 3: release install layout
        ":/assets/"            + filename       // 4: compiled qrc (publishing)
    };

    for (const QString &path : candidates) {
        if (QFile::exists(path)) {
            qCInfo(lcQuizManager) << "quiz_data.json found at:" << path;
            return path;
        }
        qCDebug(lcQuizManager) << "Not found:" << path;
    }

    // Last resort — return qrc path and let QFile handle the error message
    qCWarning(lcQuizManager) << "No quiz_data.json found in any candidate path"
                             << "— falling back to qrc";
    return ":/assets/" + filename;
}

// ── JSON parser ────────────────────────────────────────────────
bool QuizManager::loadFromJson(const QString &filePath)
{
    qCInfo(lcQuizManager) << "Loading quiz data from:" << filePath;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        m_loadError = "Cannot open file: " + filePath;
        qCCritical(lcQuizManager) << m_loadError;
        emit dataLoadFailed(m_loadError);
        return false;
    }

    QJsonParseError parseError;
    QJsonDocument   doc = QJsonDocument::fromJson(file.readAll(), &parseError);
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

    QJsonObject root = doc.object();

    // ── Parse settings ─────────────────────────────────────────
    if (root.contains("settings") && root["settings"].isObject()) {
        QJsonObject s   = root["settings"].toObject();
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
        if (!val.isObject()) continue;
        QVariantMap cat = val.toObject().toVariantMap();
        QString name    = cat.value("name").toString();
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

    int skipped = 0;
    for (const QJsonValue &val : root["questions"].toArray()) {
        if (!val.isObject()) { skipped++; continue; }
        QJsonObject obj = val.toObject();

        QuizQuestion q;
        q.question     = obj.value("question").toString().trimmed();
        q.correctIndex = obj.value("correctIndex").toInt(-1);
        q.category     = obj.value("category").toString().trimmed();

        // Parse answers array
        if (obj.contains("answers") && obj["answers"].isArray()) {
            for (const QJsonValue &a : obj["answers"].toArray())
                q.answers << a.toString();
        }

        // Validate before accepting
        if (q.question.isEmpty()) {
            qCWarning(lcQuizManager) << "Skipping question with empty text";
            skipped++; continue;
        }
        if (q.answers.size() != 4) {
            qCWarning(lcQuizManager) << "Skipping question (expected 4 answers, got"
                                     << q.answers.size() << "):" << q.question;
            skipped++; continue;
        }
        if (q.correctIndex < 0 || q.correctIndex >= q.answers.size()) {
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

    if (skipped > 0)
        qCWarning(lcQuizManager) << skipped << "questions skipped due to validation errors";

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
    if (m_answered) return;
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
    if (m_currentIndex + 1 < m_questions.size()) {
        m_currentIndex++;
        m_selectedAnswer = -1;
        m_answered       = false;
        m_timeLeft       = m_timerSeconds;   // from JSON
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
    m_selectedAnswer = index;
    m_answered       = true;
    bool correct = (index == m_questions[m_currentIndex].correctIndex);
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

// ── Visual helpers — read from JSON category map ───────────────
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

QString QuizManager::categoryGradientBottom(const QString &cat) const
{
    Q_UNUSED(cat)
    return "#1a1a2e";
}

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

// ── Getters ────────────────────────────────────────────────────
int          QuizManager::currentIndex()   const { return m_currentIndex; }
int          QuizManager::score()          const { return m_score; }
int          QuizManager::timeLeft()       const { return m_timeLeft; }
bool         QuizManager::answered()       const { return m_answered; }
int          QuizManager::selectedAnswer() const { return m_selectedAnswer; }
int          QuizManager::totalQuestions() const { return m_questions.size(); }
QVariantList QuizManager::categories()     const { return m_categories; }
int          QuizManager::timerSeconds()   const { return m_timerSeconds; }
bool         QuizManager::dataReady()      const { return m_dataReady; }
QString      QuizManager::loadError()      const { return m_loadError; }

QString QuizManager::currentQuestion() const {
    return m_currentIndex < m_questions.size()
           ? m_questions[m_currentIndex].question : QString();
}
QStringList QuizManager::currentAnswers() const {
    return m_currentIndex < m_questions.size()
           ? m_questions[m_currentIndex].answers : QStringList();
}
QString QuizManager::currentCategory() const {
    return m_currentIndex < m_questions.size()
           ? m_questions[m_currentIndex].category : QString();
}
