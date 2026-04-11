#include "RestApi.h"

#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTimer>
#include <QUrl>

RestApi::RestApi(QObject *parent)
    : QObject(parent)
    , m_busy(false)
    , m_maxRequestTimeout(5000)
{
    m_nam = new QNetworkAccessManager(this);
}

// ── Property accessors ────────────────────────────────────────
bool RestApi::busy()              const { return m_busy; }
int  RestApi::maxRequestTimeout() const { return m_maxRequestTimeout; }

void RestApi::setMaxRequestTimeout(int ms)
{
    if (m_maxRequestTimeout != ms) {
        m_maxRequestTimeout = ms;
        emit maxRequestTimeoutChanged();
    }
}

void RestApi::setBusy(bool value)
{
    if (m_busy != value) {
        m_busy = value;
        emit busyChanged();
    }
}

// ── Private HTTP helpers ──────────────────────────────────────
void RestApi::get(const QString &url,
                  std::function<void(QByteArray)> success,
                  std::function<void(QString)>    error)
{
    setBusy(true);
    QUrl            qurl(url);          // construct QUrl first — avoids most vexing parse
    QNetworkRequest request(qurl);
    QNetworkReply  *reply = m_nam->get(request);

    // Timeout
    QTimer *timer = new QTimer(this);
    timer->setSingleShot(true);
    timer->start(m_maxRequestTimeout);
    connect(timer, &QTimer::timeout, reply, [reply, error, timer]() {
        timer->deleteLater();
        reply->abort();
        error("Request timed out");
    });

    connect(reply, &QNetworkReply::finished, this, [=]() {
        timer->stop();
        timer->deleteLater();
        setBusy(false);
        if (reply->error() == QNetworkReply::NoError)
            success(reply->readAll());
        else
            error(reply->errorString());
        reply->deleteLater();
    });
}

void RestApi::post(const QString &url,
                   const QByteArray &body,
                   std::function<void(QByteArray)> success,
                   std::function<void(QString)>    error)
{
    setBusy(true);
    QUrl            qurl(url);          // construct QUrl first — avoids most vexing parse
    QNetworkRequest request(qurl);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QNetworkReply  *reply = m_nam->post(request, body);

    QTimer *timer = new QTimer(this);
    timer->setSingleShot(true);
    timer->start(m_maxRequestTimeout);
    connect(timer, &QTimer::timeout, reply, [reply, error, timer]() {
        timer->deleteLater();
        reply->abort();
        error("Request timed out");
    });

    connect(reply, &QNetworkReply::finished, this, [=]() {
        timer->stop();
        timer->deleteLater();
        setBusy(false);
        if (reply->error() == QNetworkReply::NoError)
            success(reply->readAll());
        else
            error(reply->errorString());
        reply->deleteLater();
    });
}

// ── Public API methods ────────────────────────────────────────

// GET /todos
void RestApi::getTodos(std::function<void(QVariantList)> success,
                       std::function<void(QString)>      error)
{
    get(m_todoUrl,
        [success](QByteArray data) {
            QJsonDocument doc = QJsonDocument::fromJson(data);
            success(doc.array().toVariantList());
        },
        error);
}

// GET /todos/{id}
void RestApi::getTodoById(int id,
                          std::function<void(QVariantMap)> success,
                          std::function<void(QString)>     error)
{
    get(m_todoUrl + "/" + QString::number(id),
        [success](QByteArray data) {
            QJsonDocument doc = QJsonDocument::fromJson(data);
            success(doc.object().toVariantMap());
        },
        error);
}

// POST /todos
void RestApi::addTodo(QVariantMap todo,
                      std::function<void(QVariantMap)> success,
                      std::function<void(QString)>     error)
{
    QByteArray body = QJsonDocument(QJsonObject::fromVariantMap(todo)).toJson();
    post(m_todoUrl, body,
         [success](QByteArray data) {
             QJsonDocument doc = QJsonDocument::fromJson(data);
             success(doc.object().toVariantMap());
         },
         error);
}
