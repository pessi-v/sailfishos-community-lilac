import QtQuick 2.6
import Sailfish.Silica 1.0
import Sailfish.Lipstick 1.0

// The AirDrop request prompt: askTitle ("pessi wants to AirDrop"), askDescription (what, how big),
// Decline and Accept. `result` is the exit code main.cpp returns.
SystemDialog {
    id: dialog

    property int result: 2

    function finish(code) {
        if (_closing)
            return
        result = code
        dismiss()
    }

    contentHeight: content.height
    onDismissed: finish(1)
    onClosed: Qt.quit()
    Component.onCompleted: activate()

    Column {
        id: content

        width: parent.width

        SystemDialogHeader {
            title: askTitle
            description: askDescription
        }

        Row {
            width: parent.width

            SystemDialogTextButton {
                width: parent.width / 2
                //% "Decline"
                text: "Decline"
                onClicked: dialog.finish(1)
            }

            SystemDialogTextButton {
                width: parent.width / 2
                //% "Accept"
                text: "Accept"
                onClicked: dialog.finish(0)
            }
        }
    }

    Timer {
        interval: askSeconds * 1000
        running: true
        onTriggered: dialog.finish(2)
    }
}
