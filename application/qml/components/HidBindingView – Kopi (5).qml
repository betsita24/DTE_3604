import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
  id: root

  opacity: 0.4
  border.color: "blue"
  border.width: 5
  radius: 20

  ListView {
    id: listView
    model: hidmanager_model  // Dette er modellen som er satt i C++ koden
    width: parent.width
    spacing: 5  // Avstand mellom rader
    anchors.fill: parent
    anchors.margins: 10

    delegate: Item {
      width: listView.width
      height:  90 // childrenRect.height +
      anchors.margins: 10

      ColumnLayout {
        id: group_column
        anchors.fill: parent
        anchors.margins: 20
        spacing: 10
        // Første kolonne, type - for eksempel "Application"
        Text { text: model.name; font.pixelSize: 16; font.bold: true; font.underline: true}

        // Andre og tredje kolonne (elementer og egenskaper)
        Repeater {
          Layout.fillWidth: true
          model: listView
          width: listView.width
          delegate: GridLayout {
//            property bool show_description: false // kanskje unødvendig
            columns: 3
            // Andre kolonne (element)
            Item { width: 20 }
            Item {
              height: hid_name_text.height;
              Layout.fillWidth: true
              Text{
                font.pixelSize: 14
                id: hid_name_text;
                text: name ? name : "Name N/A"
              }
            }
            // Tredje kolonne (egenskap)
            Item {
              height: hid_name_text.height;
              Layout.fillWidth: true
              Layout.alignment: Qt.AlignRight
              Text{
                id: hid_binding_text;
                horizontalAlignment: Text.AlignRight
                text: binding ? binding : "Binding N/A"
                font.bold: true
              }
            }
          }
        }
      }
      Item { height: 15}
    }
  }
}
