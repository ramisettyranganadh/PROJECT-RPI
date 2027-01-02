#include "dashboardupdater.h"

#include <QJsonDocument>
#include <QJsonObject>

namespace {
const QString updaterSocket = QStringLiteral("/run/rpi5-dashboard-updater/control.sock");
}

DashboardUpdater::DashboardUpdater(QObject *parent)
    : QObject(parent)
{
    connect(&m_socket, &QLocalSocket::connected, this, [this]() {
        const QJsonObject request{{QStringLiteral("action"), m_pendingAction}};
        m_socket.write(QJsonDocument(request).toJson(QJsonDocument::Compact) + '\n');
    });

    connect(&m_socket, &QLocalSocket::readyRead, this, [this]() {
        m_responseBuffer.append(m_socket.readAll());
        const qsizetype newline = m_responseBuffer.indexOf('\n');
        if (newline < 0)
            return;

        applyResponse(m_responseBuffer.left(newline));
        m_responseBuffer.clear();
        m_requestPending = false;
        emit changed();
        m_socket.disconnectFromServer();
    });

    connect(&m_socket, &QLocalSocket::errorOccurred, this, [this](QLocalSocket::LocalSocketError) {
        if (!m_requestPending)
            return;

        m_requestPending = false;
        setConnectionError(QStringLiteral("Updater service is unavailable."));
    });

    connect(&m_pollTimer, &QTimer::timeout, this, &DashboardUpdater::refresh);
    m_pollTimer.start(2000);
    QTimer::singleShot(0, this, &DashboardUpdater::refresh);
}

QString DashboardUpdater::state() const
{
    return m_state;
}

QString DashboardUpdater::message() const
{
    return m_message;
}

QString DashboardUpdater::installedVersion() const
{
    return m_installedVersion;
}

QString DashboardUpdater::availableVersion() const
{
    return m_availableVersion;
}

bool DashboardUpdater::updateAvailable() const
{
    return m_updateAvailable;
}

bool DashboardUpdater::busy() const
{
    return m_requestPending || m_state == QStringLiteral("checking")
        || m_state == QStringLiteral("downloading")
        || m_state == QStringLiteral("verifying")
        || m_state == QStringLiteral("installing")
        || m_state == QStringLiteral("restarting");
}

void DashboardUpdater::checkForUpdates()
{
    sendRequest(QStringLiteral("check"));
}

void DashboardUpdater::installUpdate()
{
    sendRequest(QStringLiteral("install"));
}

void DashboardUpdater::refresh()
{
    sendRequest(QStringLiteral("status"));
}

void DashboardUpdater::sendRequest(const QString &action)
{
    if (m_requestPending)
        return;

    m_socket.abort();
    m_requestPending = true;
    m_pendingAction = action;
    m_responseBuffer.clear();
    emit changed();

    m_socket.connectToServer(updaterSocket);
}

void DashboardUpdater::applyResponse(const QByteArray &response)
{
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(response, &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        setConnectionError(QStringLiteral("Updater returned an invalid response."));
        return;
    }

    const QJsonObject object = document.object();
    m_state = object.value(QStringLiteral("state")).toString(QStringLiteral("error"));
    m_message = object.value(QStringLiteral("message")).toString();
    m_installedVersion = object.value(QStringLiteral("installed_version"))
                             .toString(QStringLiteral("unknown"));
    m_availableVersion = object.value(QStringLiteral("latest_version")).toString();
    m_updateAvailable = object.value(QStringLiteral("update_available")).toBool();
}

void DashboardUpdater::setConnectionError(const QString &message)
{
    m_state = QStringLiteral("error");
    m_message = message;
    m_updateAvailable = false;
    emit changed();
}
