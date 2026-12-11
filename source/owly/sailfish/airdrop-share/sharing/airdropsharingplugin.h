#ifndef AIRDROPSHARINGPLUGIN_H
#define AIRDROPSHARINGPLUGIN_H

#include <QObject>
#include <sharingplugininfo.h>
#include <sharingplugininterface.h>

// The "AirDrop" method in the share menu: its page is AirDropShare.qml, its transfers go to the
// transfer plugin with the same ID.
class AirDropPluginInfo : public SharingPluginInfo
{
    Q_OBJECT
public:
    QList<SharingMethodInfo> info() const override;
    void query() override;

private:
    QList<SharingMethodInfo> m_info;
};

class AirDropSharingPlugin : public QObject, public SharingPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "org.sailfishos.SharingPluginInterface/1.0")
    Q_INTERFACES(SharingPluginInterface)
public:
    SharingPluginInfo *infoObject() override;
    QString pluginId() const override;
};

#endif
