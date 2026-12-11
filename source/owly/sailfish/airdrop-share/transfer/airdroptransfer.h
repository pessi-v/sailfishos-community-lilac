#ifndef AIRDROPTRANSFER_H
#define AIRDROPTRANSFER_H

#include <QHash>
#include <QObject>
#include <mediatransferinterface.h>
#include <transferplugininterface.h>

class QDBusPendingCallWatcher;

// One AirDrop transfer: the file of the share, to the receiver the share page picked
// (userData "receiver", an ID from the agent's ReceiverFound), sent by `owly agent`.
class AirDropTransfer : public MediaTransferInterface
{
    Q_OBJECT
public:
    explicit AirDropTransfer(QObject *parent = nullptr);

    QString displayName() const override;
    QUrl serviceIcon() const override;
    bool cancelEnabled() const override;
    bool restartEnabled() const override;

public Q_SLOTS:
    void start() override;
    void cancel() override;

private Q_SLOTS:
    void sendReplied(QDBusPendingCallWatcher *watcher);
    void transferProgress(quint64 id, quint64 sent, quint64 total);
    void transferFinished(quint64 id, const QString &outcome);

private:
    void finish(const QString &outcome);

    quint64 m_id = 0;
    bool m_canceled = false;
    // Outcomes that came before Send's reply said which transfer is ours.
    QHash<quint64, QString> m_early;
};

class AirDropTransferPlugin : public QObject, public TransferPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "org.nemo.TransferPluginInterface/1.0")
    Q_INTERFACES(TransferPluginInterface)
public:
    MediaTransferInterface *transferObject() override;
    QString pluginId() const override;
};

#endif
