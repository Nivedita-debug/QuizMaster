#include "RestApi.h"
#include "LogCategories.h"

#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTimer>
#include <QUrl>

RestApi::RestApi(QObject *parent)
    : QObject(parent)
{
    m_nam = new QNetworkAccessManager(this);
    qCInfo(lcRestApi) << "RestApi initialised — timeout:" << m_maxRequestTimeout << "ms";
}

bool    RestApi::busy()              const { return m_busy; }
int32_t RestApi::maxRequestTimeout() const { return m_maxRequestTimeout; }

void RestApi::setMaxRequestTimeout(int32_t ms)
{
    if (m_maxRequestTimeout != ms) {
        qCDebug(lcRestApi) << "maxRequestTimeout changed:"
                           << m_maxRequestTimeout << "ms ->" << ms << "ms";
        m_maxRequestTimeout = ms;
        emit maxRequestTimeoutChanged();
    }
}

void RestApi::setBusy(bool value)
{
    if (m_busy != value) {
        m_busy = value;
        qCDebug(lcRestApi) << "Network busy state:" << (value ? "BUSY" : "IDLE");
        emit busyChanged();
    }
}

// ── Private GET helper ────────────────────────────────────────
void RestApi::get(const QString &url,
                  std::function<void(QByteArray)> success,
                  std::function<void(QString)>    error)
{
    qCInfo(lcRestApi) << "GET" << url;
    setBusy(true);

    const QUrl            qurl{url};
    const QNetworkRequest request{qurl};
    QNetworkReply * const reply{m_nam->get(request)};

    // QTimer is parented to 'this'; deleteLater() called in both branches
    QTimer * const timer{new QTimer(this)};
    timer->setSingleShot(true);
    timer->start(m_maxRequestTimeout);

    connect(timer, &QTimer::timeout, reply, [=]() {
        qCWarning(lcRestApi) << "GET timeout after"
                             << m_maxRequestTimeout << "ms —" << url;
        timer->deleteLater();
        reply->abort();
        error("Request timed out");
    });

    connect(reply, &QNetworkReply::finished, this, [=]() {
        timer->stop();
        timer->deleteLater();
        setBusy(false);

        if (reply->error() == QNetworkReply::NoError) {
            const QByteArray data{reply->readAll()};
            qCInfo(lcRestApi) << "GET success —" << url
                              << "| bytes received:" << data.size();
            success(data);
        } else {
            qCCritical(lcRestApi) << "GET failed —" << url
                                  << "| error:" << reply->errorString();
            error(reply->errorString());
        }
        reply->deleteLater();
    });
}

// ── Private POST helper ───────────────────────────────────────
void RestApi::post(const QString &url,
                   const QByteArray &body,
                   std::function<void(QByteArray)> success,
                   std::function<void(QString)>    error)
{
    qCInfo(lcRestApi) << "POST" << url
                      << "| payload size:" << body.size() << "bytes";
    setBusy(true);

    const QUrl      qurl{url};
    QNetworkRequest request{qurl};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QNetworkReply * const reply{m_nam->post(request, body)};

    QTimer * const timer{new QTimer(this)};
    timer->setSingleShot(true);
    timer->start(m_maxRequestTimeout);

    connect(timer, &QTimer::timeout, reply, [=]() {
        qCWarning(lcRestApi) << "POST timeout after"
                             << m_maxRequestTimeout << "ms —" << url;
        timer->deleteLater();
        reply->abort();
        error("Request timed out");
    });

    connect(reply, &QNetworkReply::finished, this, [=]() {
        timer->stop();
        timer->deleteLater();
        setBusy(false);

        if (reply->error() == QNetworkReply::NoError) {
            const QByteArray data{reply->readAll()};
            qCInfo(lcRestApi) << "POST success —" << url
                              << "| response size:" << data.size() << "bytes";
            success(data);
        } else {
            qCCritical(lcRestApi) << "POST failed —" << url
                                  << "| error:" << reply->errorString();
            error(reply->errorString());
        }
        reply->deleteLater();
    });
}

// ── Public API methods ────────────────────────────────────────
void RestApi::getTodos(std::function<void(QVariantList)> success,
                       std::function<void(QString)>      error)
{
    get(m_todoUrl,
        [this, success](QByteArray data) {
            const QVariantList list{QJsonDocument::fromJson(data).array().toVariantList()};
            qCDebug(lcRestApi) << "getTodos parsed" << list.size() << "items";
            success(list);
        }, error);
}

void RestApi::getTodoById(int32_t id,
                          std::function<void(QVariantMap)> success,
                          std::function<void(QString)>     error)
{
    qCDebug(lcRestApi) << "getTodoById — id:" << id;
    get(m_todoUrl + "/" + QString::number(id),
        [this, id, success](QByteArray data) {
            const QVariantMap map{QJsonDocument::fromJson(data).object().toVariantMap()};
            qCDebug(lcRestApi) << "getTodoById parsed — id:" << id
                               << "title:" << map.value("title").toString();
            success(map);
        }, error);
}

void RestApi::addTodo(QVariantMap todo,
                      std::function<void(QVariantMap)> success,
                      std::function<void(QString)>     error)
{
    qCInfo(lcRestApi) << "addTodo —" << todo.value("title").toString();
    const QByteArray body{QJsonDocument(QJsonObject::fromVariantMap(todo)).toJson()};
    post(m_todoUrl, body,
         [this, success](QByteArray data) {
             const QVariantMap map{QJsonDocument::fromJson(data).object().toVariantMap()};
             qCInfo(lcRestApi) << "addTodo succeeded — server id:"
                               << map.value("id").toInt();
             success(map);
         }, error);
}
