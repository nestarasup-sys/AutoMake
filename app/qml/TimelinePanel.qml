import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    property var controller
    property var preview
    property var proxy
    property string meltExe: ""
    property string projectFile: ""
    property int playheadFrame: 0
    property real pixelsPerFrame: 3
    property int laneHeight: 50
    property color textColor: "#f3f4f7"
    signal editFailed(string message)

    function seek(frame) {
        playheadFrame = Math.max(0, Math.min(Math.max(0, controller.totalFrames - 1), frame))
        if (proxy.ready && proxy.player.seekable) {
            proxy.seekFrame(playheadFrame)
            return
        }
        if (proxy.busy || preview.busy) return
        if (!projectFile || !meltExe) {
            editFailed("Abra um projeto e selecione melt.exe para visualizar um quadro.")
            return
        }
        if (!preview.requestFrame(projectFile, meltExe, playheadFrame))
            editFailed(preview.error)
    }

    Connections {
        target: root.proxy
        function onPositionChanged() {
            if (root.proxy.ready && !playhead.pressed) root.playheadFrame = root.proxy.currentFrame
        }
    }
    ColumnLayout {
        anchors.fill: parent
        spacing: 6
        RowLayout {
            Layout.fillWidth: true
            Label { text: "TIMELINE"; font.bold: true; color: root.textColor }
            Label {
                text: "Quadro " + root.playheadFrame + " / " + Math.max(0, controller.totalFrames-1)
                color: root.textColor
            }
            Button {
                text: "◀"
                enabled: controller.totalFrames > 0 && !preview.busy && !proxy.busy
                onClicked: root.seek(root.playheadFrame - 1)
            }
            Button {
                text: "▶"
                enabled: controller.totalFrames > 0 && !preview.busy && !proxy.busy
                onClicked: root.seek(root.playheadFrame + 1)
            }
            Slider {
                id: playhead
                Layout.fillWidth: true
                from: 0
                to: Math.max(1, controller.totalFrames - 1)
                value: root.playheadFrame
                enabled: controller.totalFrames > 0 && !preview.busy && !proxy.busy
                onMoved: root.playheadFrame = Math.round(value)
                onPressedChanged: {
                    if (!pressed && enabled)
                        root.seek(Math.round(value))
                }
            }
            Label { text: "Zoom"; color: root.textColor }
            Slider {
                from: 0.7
                to: 8
                value: root.pixelsPerFrame
                Layout.preferredWidth: 105
                onMoved: root.pixelsPerFrame = value
            }
        }
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#161a22"
            border.color: "#4b5364"
            radius: 5
            Flickable {
                id: scroller
                anchors.fill: parent
                anchors.margins: 2
                clip: true
                contentWidth: Math.max(width, controller.totalFrames * root.pixelsPerFrame + 80)
                contentHeight: Math.max(height, controller.laneCount * root.laneHeight + 5)
                boundsBehavior: Flickable.StopAtBounds
                Repeater {
                    model: controller.laneCount
                    delegate: Rectangle {
                        x: 0
                        y: index * root.laneHeight
                        width: scroller.contentWidth
                        height: root.laneHeight - 1
                        color: index % 2 === 0 ? "#212631" : "#1a1f2a"
                        z: 0
                        Text {
                            text: "Faixa " + index
                            anchors.left: parent.left
                            anchors.leftMargin: 6
                            anchors.top: parent.top
                            color: "#7b8595"
                            font.pixelSize: 11
                        }
                    }
                }
                Repeater {
                    model: controller.clips
                    delegate: Rectangle {
                        id: clipBlock
                        property real startingX: 0
                        x: modelData.timelineStartFrame * root.pixelsPerFrame
                        y: modelData.track * root.laneHeight + 10
                        width: Math.max(24, modelData.durationFrames * root.pixelsPerFrame)
                        height: 36
                        radius: 5
                        z: 2
                        color: modelData.status === "missing" ? "#7c4a28"
                              : modelData.type === "audio" ? "#276453" : "#285b98"
                        border.color: modelData.status === "missing" ? "#f2ad64" : "#83b9ff"
                        border.width: 1
                        Text {
                            anchors.fill: parent
                            anchors.margins: 7
                            verticalAlignment: Text.AlignVCenter
                            text: modelData.id + (modelData.status === "missing" ? "  ⚠" : "")
                            color: "#ffffff"
                            elide: Text.ElideRight
                            font.pixelSize: 12
                        }
                        MouseArea {
                            anchors.fill: parent
                            drag.target: clipBlock
                            drag.axis: Drag.XAxis
                            drag.minimumX: 0
                            drag.maximumX: Math.max(0, scroller.contentWidth - clipBlock.width)
                            onPressed: clipBlock.startingX = modelData.timelineStartFrame * root.pixelsPerFrame
                            onReleased: {
                                var delta = Math.round((clipBlock.x - clipBlock.startingX) / root.pixelsPerFrame)
                                if (delta !== 0) {
                                    if (!controller.shiftClip(modelData.id, delta)) {
                                        clipBlock.x = clipBlock.startingX
                                        root.editFailed(controller.error)
                                    }
                                } else {
                                    clipBlock.x = clipBlock.startingX
                                }
                            }
                            onDoubleClicked: root.seek(modelData.timelineStartFrame)
                        }
                    }
                }
                Rectangle {
                    x: root.playheadFrame * root.pixelsPerFrame
                    y: 0
                    width: 2
                    height: scroller.contentHeight
                    color: "#f7bf4e"
                    z: 5
                }
            }
        }
        Label {
            Layout.fillWidth: true
            text: "Arraste os clipes horizontalmente; dê dois cliques para visualizar um quadro. Sobreposições na mesma faixa são bloqueadas."
            color: "#a9b2c0"
            font.pixelSize: 11
            elide: Text.ElideRight
        }
    }
}
