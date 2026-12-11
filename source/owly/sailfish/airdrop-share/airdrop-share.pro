# AirDrop in Sailfish OS's share menu, through `owly agent` (io.github.t4t5.Owly.Agent on the
# session bus): a sharing plugin (the method and its QML page) and a transfer plugin (the send,
# with progress in the Transfers page).
TEMPLATE = subdirs
SUBDIRS = sharing transfer
qml.files = qml/AirDropShare.qml
qml.path = /usr/share/nemo-transferengine/plugins/sharing
INSTALLS += qml
OTHER_FILES += qml/AirDropShare.qml rpm/owly-airdrop-share.spec
