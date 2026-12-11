import QtQuick 2.0
import Sailfish.Silica 1.0
import com.jolla.settings 1.0
import Nemo.DBus 2.0

// The top menu's AirDrop switch: receivable for 10 minutes (like iOS "Everyone for 10 minutes"),
// then off by itself. While it's on, the phone's Wi-Fi is off: AWDL takes wlan0. Talks to
// `owly agent` (io.github.t4t5.Owly.Agent on the session bus, started on demand).
SettingsToggle {
    id: root

    property bool starting: agent.status === "starting"

    name: "AirDrop"
    icon.source: "image://theme/icon-m-share"
    checked: agent.receiving
    busy: starting
    onToggled: {
        if (agent.receiving)
            agent.typedCall("StopReceiving", [])
        else
            agent.typedCall("StartReceiving", [{ "type": "u", "value": 600 }])
    }

    DBusInterface {
        id: agent

        property bool receiving
        property string status

        service: "io.github.t4t5.Owly.Agent"
        path: "/io/github/t4t5/Owly/Agent"
        iface: "io.github.t4t5.Owly.Agent1"
        propertiesEnabled: true

        function refresh() {
            getProperty("Receiving", function (v) { receiving = v })
            getProperty("Status", function (v) { status = v })
        }

        Component.onCompleted: refresh()
    }
}
