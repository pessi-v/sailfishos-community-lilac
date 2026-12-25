import QtQuick 2.0
import Sailfish.Silica 1.0
import Nemo.Configuration 1.0

Page {
    id: page

    ConfigurationValue {
        id: nightLight

        key: "/desktop/lilac/night_light"
        defaultValue: false
    }

    ConfigurationValue {
        id: strength

        key: "/desktop/lilac/night_light_strength"
        defaultValue: 0.4
    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height + Theme.paddingLarge

        Column {
            id: column

            width: parent.width

            PageHeader {
                title: "Night light"
            }

            TextSwitch {
                automaticCheck: false
                checked: nightLight.value === true
                text: "Night light"
                description: "Makes the colours of the screen warmer, for use in the evening"
                onClicked: nightLight.value = !checked
            }

            Slider {
                width: parent.width
                enabled: nightLight.value === true
                label: "Strength"
                minimumValue: 0.1
                maximumValue: 1.0
                stepSize: 0.05
                value: strength.value
                valueText: Math.round(value * 100) + " %"
                onReleased: strength.value = value
            }
        }

        VerticalScrollDecorator {}
    }
}
