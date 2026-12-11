# owly-ask: the AirDrop request prompt for `owly agent` on Sailfish OS, a system dialog over
# whatever is on screen, like the Bluetooth file prompt.
TARGET = owly-ask
CONFIG += sailfishapp
SOURCES += src/main.cpp
DISTFILES += qml/owly-ask.qml rpm/owly-ask.spec
