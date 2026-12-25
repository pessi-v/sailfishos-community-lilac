import QtQuick 2.0
import Sailfish.Silica 1.0
import com.jolla.settings 1.0
import Nemo.Configuration 1.0

SettingsToggle {
    name: "Night light"
    icon.source: "image://theme/icon-m-night"
    checked: nightLight.value === true
    onToggled: nightLight.value = !checked

    ConfigurationValue {
        id: nightLight

        key: "/desktop/lilac/night_light"
        defaultValue: false
    }
}
