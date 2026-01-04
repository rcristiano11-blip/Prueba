import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
  id: root
  property var tabs: []
  signal activateTab(int tabId)
  signal closeTab(int tabId)

  RowLayout {
    anchors.fill: parent
    spacing: 8

    Repeater {
      model: root.tabs

      delegate: Rectangle {
        required property var modelData
        radius: 12
        color: modelData.active ? "#111827" : "#0f172a"
        border.color: modelData.active ? "#00faff" : "#334155"
        border.width: 1
        Layout.preferredWidth: 180
        Layout.preferredHeight: 36

        RowLayout {
          anchors.fill: parent
          anchors.margins: 6
          spacing: 6

          Text {
            Layout.fillWidth: true
            text: modelData.title
            color: modelData.active ? "#00faff" : "#cbd5f5"
            font.pixelSize: 12
            elide: Text.ElideRight
          }

          Button {
            text: "✕"
            onClicked: root.closeTab(modelData.id)
            background: Rectangle {
              radius: 6
              color: "transparent"
            }
            contentItem: Text {
              text: "✕"
              color: "#94a3b8"
            }
          }
        }

        MouseArea {
          anchors.fill: parent
          onClicked: root.activateTab(modelData.id)
        }
      }
    }
  }
}

