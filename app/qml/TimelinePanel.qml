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
    property string selectedClipId: ""
    property real pixelsPerFrame: 3
    readonly property real fitPixelsPerFrame: Math.min(8, Math.max(0.0001,
        (Math.max(1, scroller.width - 80)) / Math.max(1, controller.totalFrames)))
    onProjectFileChanged: {
        selectedClipId = ""
        playheadFrame = 0
        scroller.contentX = 0
        scroller.contentY = 0
    }
    Connections {
        target: root.controller
        function onProjectChanged() {
            root.playheadFrame = Math.min(root.playheadFrame, Math.max(0, controller.totalFrames - 1))
            if (root.selectedClipId && !controller.clips.some(function(clip) { return clip.id === root.selectedClipId }))
                root.selectedClipId = ""
        }
    }
    property int laneHeight: 50
    property color textColor: "#f3f4f7"
    signal editFailed(string message)

    function seek(frame) {
        playheadFrame = Math.max(0, Math.min(Math.max(0, controller.totalFrames - 1), frame))
        if (proxy.ready) {
            if (proxy.player.seekable) proxy.seekFrame(playheadFrame)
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
            Button {
                text: "Dividir"
                enabled: root.selectedClipId.length > 0
                onClicked: { if (!controller.splitClip(root.selectedClipId, root.playheadFrame)) root.editFailed(controller.error) }
            }
            Label { text: "Zoom"; color: root.textColor }
            Slider {
                from: Math.min(0.7, root.fitPixelsPerFrame)
                to: 8
                value: root.pixelsPerFrame
                Layout.preferredWidth: 105
                onMoved: root.pixelsPerFrame = value
            }
            Button {
                objectName: "timeline-fit"
                text: "Ajustar"
                enabled: controller.totalFrames > 0
                onClicked: { root.pixelsPerFrame = root.fitPixelsPerFrame; scroller.contentX = 0 }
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
                ScrollBar.horizontal: ScrollBar { policy: ScrollBar.AsNeeded }
                ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }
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
                        objectName: "timeline-clip-" + modelData.id
                        property real dragX: 0
                        property real dragY: 0
                        property real trimX: 0
                        property real trimStartX: 0
                        readonly property bool canTrimStart: ["video", "audio", "image", "text"].indexOf(modelData.type) >= 0 && (!modelData.animation || Object.keys(modelData.animation).length === 0)
                        x: modelData.timelineStartFrame * root.pixelsPerFrame + dragX + trimStartX
                        y: modelData.track * root.laneHeight + 10 + dragY
                        width: Math.max(12, modelData.durationFrames * root.pixelsPerFrame + trimX - trimStartX)
                        height: 36
                        radius: 5
                        z: 2
                        color: modelData.status === "missing" ? "#7c4a28"
                              : modelData.type === "audio" ? "#276453" : "#285b98"
                        border.color: modelData.status === "missing" ? "#f2ad64" : "#83b9ff"
                        border.width: root.selectedClipId === modelData.id ? 3 : 1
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
                            anchors.rightMargin: Math.min(10, clipBlock.width / 3)
                            anchors.leftMargin: clipBlock.canTrimStart ? Math.min(10, clipBlock.width / 3) : 0
                            preventStealing: true
                            property point origin
                            onPressed: function(mouse) {
                                root.selectedClipId = modelData.id
                                origin = mapToItem(scroller.contentItem, mouse.x, mouse.y)
                            }
                            onPositionChanged: function(mouse) {
                                if (!pressed) return
                                const p = mapToItem(scroller.contentItem, mouse.x, mouse.y)
                                clipBlock.dragX = Math.max(-modelData.timelineStartFrame * root.pixelsPerFrame, p.x - origin.x)
                                clipBlock.dragY = Math.max(-modelData.track * root.laneHeight,
                                    Math.min((controller.laneCount-1-modelData.track)*root.laneHeight, p.y-origin.y))
                            }
                            onReleased: {
                                const start = Math.max(0, modelData.timelineStartFrame + Math.round(clipBlock.dragX/root.pixelsPerFrame))
                                const track = Math.max(0, modelData.track + Math.round(clipBlock.dragY/root.laneHeight))
                                clipBlock.dragX = 0; clipBlock.dragY = 0
                                if (!controller.moveClip(modelData.id, start, track)) root.editFailed(controller.error)
                            }
                            onCanceled: { clipBlock.dragX = 0; clipBlock.dragY = 0 }
                            onDoubleClicked: root.seek(modelData.timelineStartFrame)
                        }
                        Rectangle {
                            objectName: "timeline-trim-start-" + modelData.id
                            visible: clipBlock.canTrimStart
                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.bottom: parent.bottom
                            width: Math.min(10, clipBlock.width / 3)
                            radius: 3
                            color: "#c3d4ec"
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.SizeHorCursor
                                preventStealing: true
                                property real originX
                                onPressed: function(mouse) {
                                    root.selectedClipId = modelData.id
                                    originX = mapToItem(scroller.contentItem, mouse.x, mouse.y).x
                                }
                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    const limit = modelData.type === "text" ? modelData.timelineStartFrame
                                        : Math.min(modelData.timelineStartFrame, modelData.sourceInFrame || 0)
                                    clipBlock.trimStartX = Math.max(-limit * root.pixelsPerFrame,
                                        Math.min((modelData.durationFrames - 1) * root.pixelsPerFrame,
                                            mapToItem(scroller.contentItem, mouse.x, mouse.y).x-originX))
                                }
                                onReleased: {
                                    const delta = Math.round(clipBlock.trimStartX/root.pixelsPerFrame)
                                    clipBlock.trimStartX = 0
                                    if (delta !== 0 && !controller.trimClipStart(modelData.id, delta)) root.editFailed(controller.error)
                                }
                                onCanceled: clipBlock.trimStartX = 0
                            }
                        }
                        Rectangle {
                            objectName: "timeline-trim-" + modelData.id
                            anchors.right: parent.right
                            anchors.top: parent.top
                            anchors.bottom: parent.bottom
                            width: Math.min(10, clipBlock.width / 3)
                            radius: 3
                            color: "#c3d4ec"
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.SizeHorCursor
                                preventStealing: true
                                property real originX
                                onPressed: function(mouse) {
                                    root.selectedClipId = modelData.id
                                    originX = mapToItem(scroller.contentItem, mouse.x, mouse.y).x
                                }
                                onPositionChanged: function(mouse) {
                                    if (pressed) clipBlock.trimX = Math.max((1-modelData.durationFrames)*root.pixelsPerFrame,
                                        mapToItem(scroller.contentItem, mouse.x, mouse.y).x-originX)
                                }
                                onReleased: {
                                    const delta = Math.round(clipBlock.trimX/root.pixelsPerFrame)
                                    clipBlock.trimX = 0
                                    if (delta !== 0 && !controller.trimClip(modelData.id, delta)) root.editFailed(controller.error)
                                }
                                onCanceled: clipBlock.trimX = 0
                            }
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
            text: "Arraste clipes entre faixas; use as bordas para aparar (esquerda sem animação). Dois cliques buscam o quadro."
            color: "#a9b2c0"
            font.pixelSize: 11
            elide: Text.ElideRight
        }
    }
}
