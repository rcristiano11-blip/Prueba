import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Effects

ApplicationWindow {
  id: window
  width: 1280
  height: 720
  visible: true
  title: browserModel.title

  Theme { id: theme }
  Controls { id: controls }

  Rectangle {
    anchors.fill: parent
    color: theme.backdrop

    Rectangle {
      anchors.fill: parent
      gradient: Gradient {
        GradientStop { position: 0.0; color: "#05080f" }
        GradientStop { position: 1.0; color: "#0f172a" }
      }
      opacity: 0.9
    }

    Rectangle {
      width: parent.width * 0.6
      height: parent.height * 0.6
      anchors.centerIn: parent
      radius: width
      color: "#1e293b"
      opacity: 0.15
      layer.enabled: true
      layer.effect: GaussianBlur { radius: 60 }
    }
  }

  ColumnLayout {
    anchors.fill: parent
    anchors.margins: 24
    spacing: 16

    RowLayout {
      Layout.fillWidth: true
      spacing: 12

      Text {
        text: "DL X – Secure Futurism Browser"
        font.pixelSize: 20
        font.family: "Orbitron"
        color: theme.neonBlue
        layer.enabled: true
        layer.effect: DropShadow {
          color: theme.neonBlue
          radius: 12
          samples: 24
        }
      }

      Item { Layout.fillWidth: true }

      Text {
        text: browserModel.securityLabel
        font.pixelSize: 12
        color: theme.neonViolet
      }
    }

    TabStrip {
      id: tabStrip
      Layout.fillWidth: true
      Layout.preferredHeight: 40
      tabs: browserModel.tabs
      onActivateTab: browserModel.activateTab(tabId)
      onCloseTab: browserModel.closeTab(tabId)
    }

    Rectangle {
      Layout.fillWidth: true
      Layout.preferredHeight: 64
      radius: 18
      color: theme.surfaceLight
      opacity: 0.9
      border.color: "#e2e8f0"
      border.width: 1
      layer.enabled: true
      layer.effect: DropShadow {
        color: "#0f172a"
        radius: 20
        samples: 32
      }

      RowLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 12

        controls.NeonButton {
          text: "←"
          onClicked: browserModel.goBack()
        }

        controls.NeonButton {
          text: "→"
          onClicked: browserModel.goForward()
        }

        controls.NeonButton {
          text: "⟳"
          onClicked: browserModel.reload()
        }

        controls.NeonButton {
          text: "⌂"
          onClicked: browserModel.goHome()
        }

        TextField {
          Layout.fillWidth: true
          text: browserModel.url
          placeholderText: "Type secure address"
          font.pixelSize: 14
          font.family: "Exo"
          background: Rectangle {
            radius: 12
            color: "#ffffff"
            opacity: 0.75
            border.color: "#00faff"
            border.width: 1
          }
          onAccepted: browserModel.navigateTo(text)
        }

        controls.NeonButton {
          text: "+"
          onClicked: browserModel.newTab(false)
        }

        controls.NeonButton {
          text: "🕶"
          onClicked: browserModel.newTab(true)
        }
      }
    }

    Rectangle {
      Layout.fillWidth: true
      Layout.fillHeight: true
      radius: 24
      color: theme.glass
      border.color: "#1f2937"
      border.width: 1
      layer.enabled: true
      layer.effect: DropShadow {
        color: "#00faff"
        radius: 24
        samples: 32
      }

      ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        Text {
          text: "Gecko render surface placeholder"
          color: theme.textPrimary
          font.pixelSize: 18
        }

        Text {
          text: "Integrate libxul / GeckoView here. Navigation events are wired through the core module."
          color: theme.textMuted
          wrapMode: Text.WordWrap
        }
      }
    }

    Rectangle {
      Layout.fillWidth: true
      Layout.preferredHeight: 72
      radius: 18
      color: "#0f172a"
      border.color: "#334155"
      border.width: 1

      RowLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        ColumnLayout {
          Layout.fillWidth: true
          spacing: 4
          Text {
            text: "Panel de seguridad"
            color: theme.neonBlue
            font.pixelSize: 14
          }
          Text {
            text: "HTTPS / permisos / trackers"
            color: theme.textMuted
            font.pixelSize: 12
          }
        }

        controls.NeonButton {
          text: "Settings"
        }
      }
    }
  }
}

