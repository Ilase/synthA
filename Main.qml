import QtQuick
import QtQuick.Window

Window {
    width: 640
    height: 640
    visible: true
    title: "Synth"
    color: "#202024"

    onActiveChanged: {
        if (!active){
            synth.allNotesOff()
        }
    }

    Item {
        anchors.fill: parent
        focus: true
        id: keyboard
        property var pressedKeys: ({})
        function voiceIndex(key) {
            switch (key) {
                case Qt.Key_A: return 0
                case Qt.Key_S: return 1
                case Qt.Key_D: return 2
                case Qt.Key_F: return 3
                case Qt.Key_G: return 4
                case Qt.Key_H: return 5
                case Qt.Key_J: return 6
                case Qt.Key_K: return 7
                case Qt.Key_W: return 8
                case Qt.Key_E: return 9
                case Qt.Key_T: return 10
                case Qt.Key_Y: return 11
                case Qt.Key_U: return 12
                default: return -1
            }
        }
        Keys.onPressed: (event) => {

            const index = voiceIndex(event.key)
            console.log("Pressed:", event.key, "repeat:", event.isAutoRepeat)
            if (index < 0 ) {
                return
            }
            event.accepted = true;
            if(!event.isAutoRepeat) {
                const next = Object.assign({}, keyboard.pressedKeys)
                next[event.key] = true
                keyboard.pressedKeys = next
                synth.noteOn(index)
            }
        }
        Keys.onReleased: (event) => {
            const index = voiceIndex(event.key)
            if(index < 0)
                return
            event.accepted = true
            if (!event.isAutoRepeat) {
                const next = Object.assign({}, keyboard.pressedKeys)
                delete next[event.key]
                keyboard.pressedKeys = next
                synth.noteOff(index)
            }
        }
    }


    Item {
        id: piano
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 20

        property real whiteWidth: 60
        property real whiteHeight: 200
        property real blackWidth: 36
        property real blackHeight: 125

        // Для белых — номер клавиши, для чёрных — граница между белыми.
        property var positions: [0, 1, 1, 2, 2, 3, 4, 4, 5, 5, 6, 6, 7]

        width: 8 * whiteWidth
        height: whiteHeight

        Repeater {
            model: key_bindings

            delegate: Rectangle {
                required property int index
                required property var modelData

                property bool pressed:
                    keyboard.pressedKeys[
                        modelData.key_label.charCodeAt(0)
                        ] === true

                x: piano.positions[index] * piano.whiteWidth
                    - (modelData.sharp ? piano.blackWidth / 2 : 0)
                y: 0
                z: modelData.sharp ? 1 : 0

                width: modelData.sharp
                    ? piano.blackWidth : piano.whiteWidth
                height: modelData.sharp
                    ? piano.blackHeight : piano.whiteHeight

                radius: 4
                border.width: 1
                border.color: "#555555"

                color: pressed
                    ? "#8ab4f8"
                    : (modelData.sharp ? "#181818" : "#f5f5f5")

                Behavior on color {
                    ColorAnimation { duration: 60 }
                }

                Column {
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 12
                    anchors.horizontalCenter: parent.horizontalCenter
                    spacing: 6

                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: modelData.note_label
                        color: modelData.sharp ? "white" : "black"
                    }

                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: modelData.key_label
                        color: modelData.sharp ? "white" : "black"
                        font.bold: true
                    }
                }
            }
        }
    }
}