import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15

import SceneGraphRendering 1.0
import "qrc:/qml/components"

Item {
    id: root

    signal switchToLineDemo( int no_ed_pnts, int cl )
    signal switchToCircleDemo( int no_ed_pnts )
    signal switchToPlaneDemo( int no_ed_pnts_u, int no_ed_pnts_v )
    signal switchToCylinderDemo( int no_ed_pnts_u, int no_ed_pnts_v )
    signal switchToSphereDemo( int no_ed_pnts_u, int no_ed_pnts_v )
    signal switchToTorusDemo( int no_ed_pnts_u, int no_ed_pnts_v )

    signal toggleHidBindView

    onToggleHidBindView: hid_bind_view.toggle()

    Renderer {                // Renderer er registrert i window.cpp som en FboInSGRenderer
        id:           renderer
        anchors.fill: parent
        camera_group_name:  camera_group_cb.currentText

        ComboBox {                // boksen oppe til venstre for valg av kamera
            id: camera_group_cb
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.margins: 5

            width: 100
            opacity: 0.7
            textRole: "display"
            model: cg_name_model          // Contekst fra GuiApplication og koblet til: _scenario.cgNameModel()
            displayText: "Velg et kamera" // Standard tekst som vises
            Component.onCompleted: {
                currentIndex = 0          // Sett til første element når komponenten er ferdig lastet
            }
        }

        Item {                // Teksten som vises til høyre for "camera_group_cb" boksen
            id: aktiv_kamera
            anchors.top: parent.top
            anchors.topMargin: 4
            anchors.left: camera_group_cb.right
            width: 170
            height: 20
            Text {
                id: aktiv_kamera_tekst
                color: "black"
                text: ""
                Connections {
                    target: camera_change
                    function onValueChanged() {
                        aktiv_kamera_tekst.text = camera_change.value
                    }
                }
                font.pixelSize: 14
            }
        }

        Column {                  // Slideren som endrer skaleringen av replacer'ne
            id: replacer_slider   // Plassert til venstre for ? knappen
            spacing: 0
            anchors.top: parent.top
            anchors.topMargin: 4
            anchors.rightMargin: 8
            anchors.right: hid_bind_on.left // Til venstre for ? knappen
            Slider {
                id: scaleSlider
                width: 125
                from: 0
                to: 40
                value: 20
                stepSize: 1
                onValueChanged: scale_change.scale = value
            }
            Text {
              id: tekstfelt
              text: "Replacer scale: "+(scaleSlider.value<20 ? 0.1+0.9*scaleSlider.value/20 : 9.0*scaleSlider.value/20-8).toFixed(2)
              font.pixelSize: 14
              color: "black"
            }
        }

        Column {                  // Slideren som endrer skaleringen av selektorer
            id: selector_slider   // Plassert til venstre for replacer slideren
            spacing: 0
            anchors.top: parent.top
            anchors.topMargin: 4
            anchors.rightMargin: 12
            anchors.right: replacer_slider.left // Til venstre for replacer-slider
            Slider {
                id: scaleSlider2
                width: 125
                from: 0
                to: 40
                value: 20
                stepSize: 1
                onValueChanged: scale_change2.scale = value
            }
            Text {
              id: tekstfelt2
              text: "Selector scale: "+(scaleSlider2.value<20 ? 0.1+0.9*scaleSlider2.value/20 : 9.0*scaleSlider2.value/20-8).toFixed(2)
              font.pixelSize: 14
              color: "black"
            }
        }

        Rectangle {               // Knyttet til BS-demoen beskrevet i GMlib-boken
            color: "gray"
            id: bs_overlay_control
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            anchors.margins: 5
            height: 30
            opacity: 0.7
            states: [
                State{
                    name: "line"
                    PropertyChanges {
                      ala_line_control.visible: true
                    }
                },
                State{
                    name: "circle"
                    PropertyChanges {
                      ala_cicle_control.visible: true
                    }
                },
                State{
                    name: "plane"
                    PropertyChanges {
                      ala_plane_control.visible: true
                    }
                },
                State{
                    name: "cylinder"
                    PropertyChanges {
                      ala_cylinder_control.visible: true
                    }
                },
                State{
                    name: "sphere"
                    PropertyChanges {
                      ala_sphere_control.visible: true
                    }
                },
                State{
                    name: "torus"
                    PropertyChanges {
                      ala_torus_control.visible: true
                    }
                }        ]

            RowLayout {
                anchors.fill: parent

                ComboBox {
                    id: ala_obj_type
                    Layout.fillHeight: true
                    Layout.minimumWidth: 100
                    opacity: 1
                    model: ListModel {
                        ListElement {
                            display: "Line"
                            obj_id:  "line"
                        }
                        ListElement {
                            display: "Circle"
                            obj_id:  "circle"
                        }
                        ListElement {
                            display: "Plane"
                            obj_id:  "plane"
                        }
                        ListElement {
                            display: "Cylinder"
                            obj_id:  "cylinder"
                        }
                        ListElement {
                            display: "Sphere"
                            obj_id:  "sphere"
                        }
                        ListElement {
                            display: "Torus"
                            obj_id:  "torus"
                        }
                    }
                    textRole: "display"
                    onCurrentIndexChanged: {
                        bs_overlay_control.state = ala_obj_type.model.get(currentIndex).obj_id
                    }
                }

                RowLayout {
                    id: ala_line_control
                    visible: false
                    Layout.fillWidth: true

                    TextEdit  {
                        text: "No. edit pnts:"
                    }
                    SpinBox {
                        id: ala_line_no_ed_pnts
                        from : 2
                        value: 3
                        stepSize: 1
                    }
                    CheckBox {
                        id: ala_line_open_closed
                        text: qsTr("Closed")
                    }
                }

                RowLayout {
                    id: ala_cicle_control
                    visible: false
                    Layout.fillWidth: true

                    TextEdit  {
                        text: "No. edit pnts."
                    }
                    SpinBox {
                        id: ala_circle_no_ed_pnts
                        from : 2
                        value: 3
                        stepSize: 1
                    }
                }

                RowLayout {
                    id: ala_plane_control
                    visible: false
                    Layout.fillWidth: true

                    TextEdit  {
                        text: "No. edit pnts. U"
                    }
                    SpinBox {
                        id: ala_plane_no_ed_pnts_u
                        from : 2
                        value: 3
                        stepSize: 1
                    }
                    TextEdit  {
                        text: "No. edit pnts. V"
                    }
                    SpinBox {
                        id: ala_plane_no_ed_pnts_v
                        from : 2
                        value: 3
                        stepSize: 1
                    }
                }

                RowLayout {
                    id: ala_cylinder_control
                    visible: false
                    Layout.fillWidth: true

                    TextEdit  {
                        text: "No. edit pnts. U"
                    }
                    SpinBox {
                        id: ala_cylinder_no_ed_pnts_u
                        from : 2
                        value: 3
                        stepSize: 1
                    }
                    TextEdit  {
                        text: "No. edit pnts. V"
                    }
                    SpinBox {
                        id: ala_cylinder_no_ed_pnts_v
                        from : 1
                        value: 3
                        stepSize: 1
                    }
                }

                RowLayout {
                    id: ala_sphere_control
                    visible: false
                    Layout.fillWidth: true

                    TextEdit  {
                        text: "No. edit pnts. U"
                    }
                    SpinBox {
                        id: ala_sphere_no_ed_pnts_u
                        from : 1
                        value: 3
                        stepSize: 1
                    }
                    TextEdit  {
                        text: "No. edit pnts. V"
                    }
                    SpinBox {
                        id: ala_sphere_no_ed_pnts_v
                        from : 2
                        value: 3
                        stepSize: 1
                    }
                }

                RowLayout {
                    id: ala_torus_control
                    visible: false
                    Layout.fillWidth: true

                    TextEdit  {
                        text: "No. edit pnts. U"
                    }
                    SpinBox {
                        id: ala_torus_no_ed_pnts_u
                        from : 1
                        value: 3
                        stepSize: 1
                    }
                    TextEdit  {
                        text: "No. edit pnts. V"
                    }
                    SpinBox {
                        id: ala_torus_no_ed_pnts_v
                        from : 1
                        value: 3
                        stepSize: 1
                    }
                }

                Item {
                    id: ala_empty_spacer
                    Layout.fillWidth: true
                }

                Button {
                    id: ala_do_button
                    text: "Update"
                    Layout.fillHeight: true
                    opacity: 1
                    onClicked: {
                        if( bs_overlay_control.state === "line" ) {
                            root.switchToLineDemo(ala_line_no_ed_pnts.value, ala_line_open_closed.checked)
                        } else if( bs_overlay_control.state === "circle" ) {
                            root.switchToCircleDemo(ala_circle_no_ed_pnts.value)
                        } else if( bs_overlay_control.state === "plane" ) {
                            root.switchToPlaneDemo(ala_plane_no_ed_pnts_u.value, ala_plane_no_ed_pnts_v.value)
                        } else if( bs_overlay_control.state === "cylinder" ) {
                            root.switchToCylinderDemo(ala_cylinder_no_ed_pnts_u.value, ala_cylinder_no_ed_pnts_v.value)
                        } else if( bs_overlay_control.state === "sphere" ) {
                            root.switchToSphereDemo(ala_sphere_no_ed_pnts_u.value, ala_sphere_no_ed_pnts_v.value)
                        } else if( bs_overlay_control.state === "torus" ) {
                            root.switchToTorusDemo(ala_torus_no_ed_pnts_u.value, ala_torus_no_ed_pnts_v.value)
                        }
                    }
                }
            }
        }

        Button {
            id: hid_bind_on
            text: "?"
            transform: Scale {
                xScale: 1.1
                yScale: 1.1
            }
            anchors.top: parent.top
            anchors.right: parent.right
            anchors.margins: 5
            anchors.rightMargin: 5   // 🔹 Flytter knappen litt inn
            width: height
            opacity: 0.7
            onClicked: hid_bind_view.toggle()
        }

        HidBindingView {
            id: hid_bind_view
            anchors.fill: parent
            anchors.margins: 50
            visible:false
            states: [
                State{
                    name: "show"
                    PropertyChanges {
                        target: hid_bind_view
                        visible: true
                    }
                }
            ]
            function toggle() {
                if(state === "") state = "show"
                else state = ""
            }
        }
    }
}

