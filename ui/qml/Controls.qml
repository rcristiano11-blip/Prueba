import QtQuick
import QtQuick.Controls
import QtQuick.Effects

QtObject {
  component NeonButton: Button {
    id: control
    padding: 8
    font.pixelSize: 12
    font.family: "Orbitron"
    background: Rectangle {
      radius: 10
      color: "transparent"
      border.color: control.hovered ? "#00faff" : "#4b5563"
      border.width: 1
      layer.enabled: true
      layer.effect: DropShadow {
        color: control.hovered ? "#00faff" : "#1f2937"
        radius: control.hovered ? 12 : 6
        samples: 16
      }
    }
    contentItem: Text {
      text: control.text
      font: control.font
      color: control.hovered ? "#00faff" : "#e2e8f0"
      horizontalAlignment: Text.AlignHCenter
      verticalAlignment: Text.AlignVCenter
    }
  }
}
