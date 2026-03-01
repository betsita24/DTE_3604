import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15

import "qrc:/qml/components"

import SceneGraphRendering 1.0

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

    Renderer {
        id:           renderer
        anchors.fill: parent
        rcpair_name:  rc_pair_cb.currentText

        ComboBox {
            id: rc_pair_cb
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.margins: 5

            width: 128
            opacity: 0.7
            textRole: "display"
            model: rc_name_model
            displayText: "Velg et kamera"  // Standard tekst som vises
            Component.onCompleted: {
                currentIndex = 0  // Sett til første element når komponenten er ferdig lastet
            }
        }

        Rectangle {
            color: "gray"

            id: ala_overlay_control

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
                        target: ala_line_control
                        visible: true
                    }
                },
                State{
                    name: "circle"
                    PropertyChanges {
                        target: ala_cicle_control
                        visible: true
                    }
                },
                State{
                    name: "plane"
                    PropertyChanges {
                        target: ala_plane_control
                        visible: true
                    }
                },
                State{
                    name: "cylinder"
                    PropertyChanges {
                        target: ala_cylinder_control
                        visible: true
                    }
                },
                State{
                    name: "sphere"
                    PropertyChanges {
                        target: ala_sphere_control
                        visible: true
                    }
                },
                State{
                    name: "torus"
                    PropertyChanges {
                        target: ala_torus_control
                        visible: true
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
                        ala_overlay_control.state = ala_obj_type.model.get(currentIndex).obj_id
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
                    Item {
                        width: 20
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
                    Item {
                        width: 20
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
                    Item {
                        width: 20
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
                    Item {
                        width: 20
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
                    width: 148

                    opacity: 1

                    onClicked: {
                        if( ala_overlay_control.state === "line" ) {
                            root.switchToLineDemo(ala_line_no_ed_pnts.value, ala_line_open_closed.checked)
                        } else if( ala_overlay_control.state === "circle" ) {
                            root.switchToCircleDemo(ala_circle_no_ed_pnts.value)
                        } else if( ala_overlay_control.state === "plane" ) {
                            root.switchToPlaneDemo(ala_plane_no_ed_pnts_u.value, ala_plane_no_ed_pnts_v.value)
                        } else if( ala_overlay_control.state === "cylinder" ) {
                            root.switchToCylinderDemo(ala_cylinder_no_ed_pnts_u.value, ala_cylinder_no_ed_pnts_v.value)
                        } else if( ala_overlay_control.state === "sphere" ) {
                            root.switchToSphereDemo(ala_sphere_no_ed_pnts_u.value, ala_sphere_no_ed_pnts_v.value)
                        } else if( ala_overlay_control.state === "torus" ) {
                            root.switchToTorusDemo(ala_torus_no_ed_pnts_u.value, ala_torus_no_ed_pnts_v.value)
                        }
                    }
                }
            }
        }

        Button {
            text: "?"
            anchors.top: parent.top
            anchors.right: parent.right
            anchors.margins: 5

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

