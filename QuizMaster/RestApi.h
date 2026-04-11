#ifndef RESTAPI_H
#define RESTAPI_H

#include <cstdint>
#include <functional>
#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QVariantMap>

// Handles all HTTP GET / POST calls to the jsonplaceholder API
class RestApi : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool busy             READ busy             NOTIFY busyChanged)
    Q_PROPERTY(int  maxRequestTimeout READ maxRequestTimeout
               WRITE setMaxRequestTimeout NOTIFY maxRequestTimeoutChanged)

public:
    explicit RestApi(QObject *parent = nullptr);

    [[nodiscard]] bool    busy()              const;
    [[nodiscard]] int32_t maxRequestTimeout() const;
    void setMaxRequestTimeout(int32_t ms);

    void getTodos   (std::function<void(QVariantList)> success,
                     std::function<void(QString)>      error);

    void getTodoById(int32_t id,
                     std::function<void(QVariantMap)>  success,
                     std::function<void(QString)>      error);

    void addTodo    (QVariantMap todo,
                     std::function<void(QVariantMap)>  success,
                     std::function<void(QString)>      error);

signals:
    void busyChanged();
    void maxRequestTimeoutChanged();

private:
    void get (const QString &url,
              std::function<void(QByteArray)> success,
              std::function<void(QString)>    error);

    void post(const QString &url,
              const QByteArray &body,
              std::function<void(QByteArray)> success,
              std::function<void(QString)>    error);

    void setBusy(bool value);

    // m_nam is parented to 'this' — destroyed automatically by QObject destructor
    QNetworkAccessManager *m_nam{nullptr};
    bool                   m_busy{false};
    int32_t                m_maxRequestTimeout{5000};
    const QString          m_todoUrl{QStringLiteral("https://jsonplaceholder.typicode.com/todos")};
};

#endif // RESTAPI_H
