#include "airdropsharingplugin.h"

QList<SharingMethodInfo> AirDropPluginInfo::info() const
{
    return m_info;
}

void AirDropPluginInfo::query()
{
    SharingMethodInfo method;
    method.setDisplayName(QStringLiteral("AirDrop"));
    method.setSubtitle(QStringLiteral("iPhone, iPad and Mac nearby"));
    method.setMethodId(QStringLiteral("AirDrop"));
    method.setMethodIcon(QStringLiteral("image://theme/icon-m-share"));
    method.setShareUIPath(QStringLiteral("/usr/share/nemo-transferengine/plugins/sharing/AirDropShare.qml"));
    method.setCapabilities(QStringList() << QStringLiteral("*"));
    method.setSupportsMultipleFiles(false);
    m_info.clear();
    m_info << method;
    emit infoReady();
}

SharingPluginInfo *AirDropSharingPlugin::infoObject()
{
    return new AirDropPluginInfo;
}

QString AirDropSharingPlugin::pluginId() const
{
    return QStringLiteral("AirDrop");
}
