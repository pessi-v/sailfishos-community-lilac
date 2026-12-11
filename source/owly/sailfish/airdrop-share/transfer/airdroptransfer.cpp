#include "airdroptransfer.h"

#include <QDBusConnection>
#include <QDebug>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QStringList>
#include <QUrl>
#include <QVariantMap>
#include <mediaitem.h>

namespace {
const QString Service = QStringLiteral("io.github.t4t5.Owly.Agent");
const QString Path = QStringLiteral("/io/github/t4t5/Owly/Agent");
const QString Interface = QStringLiteral("io.github.t4t5.Owly.Agent1");
}

AirDropTransfer::AirDropTransfer(QObject *parent)
    : MediaTransferInterface(parent)
{
}

QString AirDropTransfer::displayName() const
{
    return QStringLiteral("AirDrop");
}

QUrl AirDropTransfer::serviceIcon() const
{
    return QUrl(QStringLiteral("image://theme/icon-m-share"));
}

bool AirDropTransfer::cancelEnabled() const
{
    return true;
}

bool AirDropTransfer::restartEnabled() const
{
    return false;
}

void AirDropTransfer::start()
{
    const QUrl url = mediaItem()->value(MediaItem::Url).toUrl();
    const QVariantMap userData = mediaItem()->value(MediaItem::UserData).toMap();
    const QString receiver = userData.value(QStringLiteral("receiver")).toString();
    if (!url.isLocalFile() || receiver.isEmpty()) {
        qWarning() << "AirDrop: nothing to send, or no receiver" << url << userData;
        setStatus(MediaTransferInterface::TransferInterrupted);
        return;
    }

    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.connect(Service, Path, Interface, QStringLiteral("TransferProgress"),
                this, SLOT(transferProgress(quint64,quint64,quint64)));
    bus.connect(Service, Path, Interface, QStringLiteral("TransferFinished"),
                this, SLOT(transferFinished(quint64,QString)));

    QDBusMessage call = QDBusMessage::createMethodCall(Service, Path, Interface, QStringLiteral("Send"));
    call << receiver << QStringList(url.toLocalFile());
    QDBusPendingCallWatcher *watcher = new QDBusPendingCallWatcher(bus.asyncCall(call, 60000), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, &AirDropTransfer::sendReplied);
    setStatus(MediaTransferInterface::TransferStarted);
}

void AirDropTransfer::sendReplied(QDBusPendingCallWatcher *watcher)
{
    QDBusPendingReply<quint64> reply = *watcher;
    watcher->deleteLater();
    if (reply.isError()) {
        qWarning() << "AirDrop: Send failed:" << reply.error().message();
        setStatus(MediaTransferInterface::TransferInterrupted);
        return;
    }
    m_id = reply.value();
    if (m_canceled) {
        cancel();
    } else if (m_early.contains(m_id)) {
        finish(m_early.take(m_id));
    }
}

void AirDropTransfer::transferProgress(quint64 id, quint64 sent, quint64 total)
{
    if (id == m_id && total > 0)
        setProgress(qreal(sent) / qreal(total));
}

void AirDropTransfer::transferFinished(quint64 id, const QString &outcome)
{
    if (m_id == 0)
        m_early.insert(id, outcome);
    else if (id == m_id)
        finish(outcome);
}

void AirDropTransfer::finish(const QString &outcome)
{
    if (outcome == QLatin1String("delivered")) {
        setProgress(1.0);
        setStatus(MediaTransferInterface::TransferFinished);
    } else if (outcome == QLatin1String("canceled")) {
        setStatus(MediaTransferInterface::TransferCanceled);
    } else {
        qWarning() << "AirDrop:" << outcome;
        setStatus(MediaTransferInterface::TransferInterrupted);
    }
}

void AirDropTransfer::cancel()
{
    m_canceled = true;
    if (m_id != 0) {
        QDBusMessage call = QDBusMessage::createMethodCall(Service, Path, Interface, QStringLiteral("CancelTransfer"));
        call << m_id;
        QDBusConnection::sessionBus().asyncCall(call);
    }
    setStatus(MediaTransferInterface::TransferCanceled);
}

MediaTransferInterface *AirDropTransferPlugin::transferObject()
{
    return new AirDropTransfer;
}

QString AirDropTransferPlugin::pluginId() const
{
    return QStringLiteral("AirDrop");
}
