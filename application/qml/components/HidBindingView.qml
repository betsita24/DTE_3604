import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15


Rectangle {
  id: root
  opacity: 0.6
  border.color: "blue"
  border.width: 5
  radius: 20
  clip: true

  ListView {
    id: listView
    anchors.fill: parent
    model: hidmanager_model // hidmanager_model er en HidManagerTreeModel
    spacing: 10  // Avstand mellom rader
    anchors.margins: 25
    delegate: Item {
      width: ListView.view.width
      height: childrenRect.height
      Column {
        width: parent.width
        Text {              // Typenavn
          text: type
          font.pixelSize: 14
          font.bold: true
          font.underline: true
          anchors.margins: 10
        }
        Repeater {          // Hver hid og binding
          model: hids
          delegate: Column {
            width: parent.width
            RowLayout {
              width: parent.width
              Item { width: 15 }
              Item {
                height: hid_name_text.height;
                Layout.fillWidth: true
                Text{
                  id: hid_name_text;
                  font.pixelSize: 14
                  text: hidname ? hidname : "Name N/A" }
              }
              Item {
                height: hid_binding_text.height;
                implicitWidth: hid_binding_text.contentWidth;
                Text{
                  id: hid_binding_text;
                  text: binding ? binding : "Binding N/A"
                  font.bold: true
                  font.pixelSize: 14
                  anchors.right: parent.right
                }
              }
              Item { width: 15 }
            }
            RowLayout {     // Beskrivelse
              Item { width: 40}
              Item {
                id: hid_description
                implicitHeight: hid_description_text.height;
                Layout.fillWidth: true;
                Text{
                  id: hid_description_text;
                  text: description ? description : "Description N/A";
                  width: hid_description.width // width must be explicit for Text wraping
                  wrapMode: Text.WordWrap
                  font.italic: true;
                  color: "gray"
                }
              }
              Item { width: 5 }
            }
            Item { height: 5 }
          }
        }
      }
    }
  }
}
