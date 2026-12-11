import QtQuick 2.6
import Sailfish.Silica 1.0
import Sailfish.TransferEngine 1.0
import Nemo.DBus 2.0

// The share menu's AirDrop page: looks for receivers through `owly agent` and sends to the one
// tapped. While it's open the phone's Wi-Fi is off (AWDL takes wlan0), unless AirDrop receiving
// is already on.
Column {
    id: root

    property var shareAction
    property bool browsing: true
    property bool picked

    width: parent.width

    Component.onCompleted: {
        sailfishTransfer.loadConfiguration(shareAction.toConfiguration())
        agent.typedCall("Browse", [{ "type": "u", "value": 120 }])
    }
    Component.onDestruction: agent.typedCall("StopBrowsing", [])

    SailfishTransfer {
        id: sailfishTransfer
    }

    DBusInterface {
        id: agent

        service: "io.github.t4t5.Owly.Agent"
        path: "/io/github/t4t5/Owly/Agent"
        iface: "io.github.t4t5.Owly.Agent1"
        signalsEnabled: true

        function receiverFound(id, name) {
            receivers.append({ "receiverId": id, "name": name })
        }

        function browsingFinished() {
            root.browsing = false
        }
    }

    ListModel {
        id: receivers
    }

    Item {
        width: parent.width
        height: Theme.itemSizeSmall

        BusyIndicator {
            id: busy
            x: Theme.horizontalPageMargin
            anchors.verticalCenter: parent.verticalCenter
            size: BusyIndicatorSize.Small
            running: root.browsing
            visible: running
        }

        Label {
            anchors {
                left: busy.visible ? busy.right : parent.left
                leftMargin: busy.visible ? Theme.paddingMedium : Theme.horizontalPageMargin
                right: parent.right
                rightMargin: Theme.horizontalPageMargin
                verticalCenter: parent.verticalCenter
            }
            truncationMode: TruncationMode.Fade
            color: Theme.highlightColor
            font.pixelSize: Theme.fontSizeSmall
            text: root.browsing
                  ? "Looking for AirDrop receivers…"
                  : (receivers.count > 0 ? "AirDrop receivers" : "No AirDrop receivers found")
        }
    }

    Repeater {
        model: receivers

        BackgroundItem {
            width: root.width
            height: Theme.itemSizeMedium
            enabled: !root.picked

            Icon {
                id: icon
                x: Theme.horizontalPageMargin
                anchors.verticalCenter: parent.verticalCenter
                source: "image://theme/icon-m-device"
            }

            Label {
                anchors {
                    left: icon.right
                    leftMargin: Theme.paddingMedium
                    right: parent.right
                    rightMargin: Theme.horizontalPageMargin
                    verticalCenter: parent.verticalCenter
                }
                truncationMode: TruncationMode.Fade
                text: model.name
            }

            onClicked: {
                root.picked = true
                sailfishTransfer.userData = { "receiver": model.receiverId }
                sailfishTransfer.start()
                shareAction.done()
            }
        }
    }

    Label {
        x: Theme.horizontalPageMargin
        width: parent.width - 2 * Theme.horizontalPageMargin
        topPadding: Theme.paddingMedium
        bottomPadding: Theme.paddingLarge
        wrapMode: Text.Wrap
        color: Theme.secondaryHighlightColor
        font.pixelSize: Theme.fontSizeExtraSmall
        text: "The receiver needs AirDrop on (Everyone for 10 minutes on an iPhone) and its screen on. Wi-Fi is off while AirDrop looks and sends."
    }
}
