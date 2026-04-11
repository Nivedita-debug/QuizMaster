#ifndef RESTAPI_H
#define RESTAPI_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QVariantMap>
#include <functional>

// Mirrors RestAPI.qml
// Handles all HTTP GET / POST calls to jsonplaceholder API
class RestApi : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(int maxRequestTimeout READ maxRequestTimeout
               WRITE setMaxRequestTimeout NOTIFY maxRequestTimeoutChanged)

public:
    explicit RestApi(QObject *parent = nullptr);

    bool busy()             const;
    int  maxRequestTimeout()const;
    void setMaxRequestTimeout(int ms);

    // Public API methods — callbacks follow (success, error) pattern
    void getTodos   (std::function<void(QVariantList)> success,
                     std::function<void(QString)>      error);

    void getTodoById(int id,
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

    QNetworkAccessManager *m_nam;
    bool m_busy;
    int  m_maxRequestTimeout;
    const QString m_todoUrl = "https://jsonplaceholder.typicode.com/todos";
};

#endif // RESTAPI_H
