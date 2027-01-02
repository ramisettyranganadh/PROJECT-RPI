#pragma once

#include <QObject>
#include <QLocalSocket>
#include <QTimer>

class DashboardUpdater final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString state READ state NOTIFY changed)
    Q_PROPERTY(QString message READ message NOTIFY changed)
    Q_PROPERTY(QString installedVersion READ installedVersion NOTIFY changed)
    Q_PROPERTY(QString availableVersion READ availableVersion NOTIFY changed)
    Q_PROPERTY(bool updateAvailable READ updateAvailable NOTIFY changed)
    Q_PROPERTY(bool busy READ busy NOTIFY changed)

public:
    explicit DashboardUpdater(QObject *parent = nullptr);

    QString state() const;
    QString message() const;
    QString installedVersion() const;
    QString availableVersion() const;
    bool updateAvailable() const;
    bool busy() const;

    Q_INVOKABLE void checkForUpdates();
    Q_INVOKABLE void installUpdate();
    Q_INVOKABLE void refresh();

signals:
    void changed();

private:
    void sendRequest(const QString &action);
    void applyResponse(const QByteArray &response);
    void setConnectionError(const QString &message);

    QLocalSocket m_socket;
    QTimer m_pollTimer;
    QByteArray m_responseBuffer;
    QString m_pendingAction;
    QString m_state = QStringLiteral("idle");
    QString m_message = QStringLiteral("Check for dashboard updates.");
    QString m_installedVersion = QStringLiteral("unknown");
    QString m_availableVersion;
    bool m_updateAvailable = false;
    bool m_requestPending = false;
};
