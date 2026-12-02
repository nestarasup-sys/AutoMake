import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
import QtMultimedia

ApplicationWindow {
    id: window
    visible: true
    width: 1150
    height: 750
    minimumWidth: 800
    minimumHeight: 540
    title: "AutoMake — " + (projectController.title || "Início")
    color: projectController.darkTheme ? "#15171c" : "#f6f7fa"
    property color foreground: projectController.darkTheme ? "#f3f4f7" : "#20242b"
    property color panelColor: projectController.darkTheme ? "#262a34" : "#ffffff"
    property color accentColor: "#4488ed"
    property string importPath: ""
    property string recoveryPath: ""
    property string errorPopupMessage: ""
    property string relinkId: ""
    property string relinkProjectPath: ""
    property string titleClipId: ""
    property string titleProjectPath: ""
    property bool showingEditor: projectController.title.length > 0
    onShowingEditorChanged: { if (!showingEditor) proxyPreview.pause() }
    function requestExport() {
        if (!videoEngine.meltPath) { motorSetup.open(); return }
        if (projectController.missingCount > 0) missingExport.open()
        else saveVideoFile.open()
    }
    function requestPreview() {
        if (!videoEngine.meltPath) { motorSetup.open(); return }
        if (!proxyPreview.prepare(projectController.projectPath, videoEngine.meltPath)) {
            window.errorPopupMessage = proxyPreview.status
            errorPopup.open()
        }
    }
    function tryEdit(ok) {
        if (!ok) {
            window.errorPopupMessage = projectController.error
            errorPopup.open()
        }
    }

    Shortcut {
        sequences: [StandardKey.Undo]
        enabled: window.showingEditor && projectController.canUndo && !titleEditor.visible && !missingExport.visible && !warningDetails.visible && !motorSetup.visible && !errorPopup.visible
        onActivated: window.tryEdit(projectController.undoEdit())
    }
    Shortcut {
        sequences: [StandardKey.Redo]
        enabled: window.showingEditor && projectController.canRedo && !titleEditor.visible && !missingExport.visible && !warningDetails.visible && !motorSetup.visible && !errorPopup.visible
        onActivated: window.tryEdit(projectController.redoEdit())
    }
    FolderDialog {
        id: demoFolder
        title: "Escolha uma pasta vazia para a demonstração"
        onAccepted: {
            if (projectController.importDemo(selectedFolder.toString())) window.showingEditor = true
            else window.tryEdit(false)
        }
    }
    Dialog {
        id: missingExport
        title: "Exportar com mídias ausentes?"
        modal: true
        width: Math.min(window.width - 40, 480)
        anchors.centerIn: parent
        footer: DialogButtonBox {
            Button { text: "Voltar"; onClicked: missingExport.close() }
            Button { text: "Exportar mesmo assim"; onClicked: { missingExport.close(); saveVideoFile.open() } }
        }
        contentItem: Label {
            text: projectController.missingCount + " clipe(s) ainda sem mídia. A exportação preserva o tempo, mas essas partes não terão a mídia original. Reconecte os arquivos ou confirme a exportação."
            wrapMode: Text.WordWrap; color: foreground
        }
    }
    Dialog {
        id: warningDetails
        title: "Avisos de mídia"
        modal: true
        width: Math.min(window.width - 40, 600)
        height: Math.min(window.height - 60, 400)
        anchors.centerIn: parent
        standardButtons: Dialog.Close
        contentItem: ListView {
            clip: true
            spacing: 8
            model: projectController.warnings
            delegate: Label { width: ListView.view.width; text: modelData; wrapMode: Text.WordWrap; color: foreground }
            ScrollBar.vertical: ScrollBar {}
        }
    }
    FileDialog {
        id: scriptFile
        title: "Importar instruções JSON"
        nameFilters: ["Arquivos JSON (*.json)"]
        onAccepted: {
            importPath = selectedFile.toString()
            mediaFolder.open()
        }
    }
    FolderDialog {
        id: mediaFolder
        title: "Selecione a pasta de mídias autorizada"
        onAccepted: outputFolder.open()
    }
    FolderDialog {
        id: outputFolder
        title: "Selecione uma pasta nova para o projeto"
        onAccepted: {
            if (projectController.importScript(importPath, mediaFolder.selectedFolder.toString(), selectedFolder.toString()))
                window.showingEditor = true
            else
                { window.errorPopupMessage = projectController.error; errorPopup.open() }
        }
    }
    FileDialog {
        id: openProjectFile
        title: "Abrir projeto AutoMake"
        nameFilters: ["Projeto AutoMake (*.json)"]
        onAccepted: {
            if (projectController.openProject(selectedFile.toString()))
                window.showingEditor = true
            else
                { window.errorPopupMessage = projectController.error; errorPopup.open() }
        }
    }
    FileDialog {
        id: recoveryFile
        title: "Escolha uma revisão anterior"
        nameFilters: ["Backup AutoMake (*.previous.json)"]
        onAccepted: { window.recoveryPath = selectedFile.toString(); recoveryDestination.open() }
    }
    FileDialog {
        id: recoveryDestination
        title: "Salvar projeto recuperado com um novo nome"
        fileMode: FileDialog.SaveFile
        nameFilters: ["Projeto AutoMake (*.json)"]
        defaultSuffix: "json"
        onAccepted: {
            if (projectController.recoverProject(window.recoveryPath, selectedFile.toString()))
                window.showingEditor = true
            else window.tryEdit(false)
        }
    }
    Dialog {
        id: motorSetup
        title: "Preparar motor de vídeo"
        modal: true
        width: Math.min(window.width - 40, 540)
        anchors.centerIn: parent
        closePolicy: runtimeSetup.busy ? Popup.NoAutoClose : Popup.CloseOnEscape
        contentItem: ColumnLayout {
            spacing: 12
            Label {
                text: "Para prévia e exportação, use a distribuição oficial Shotcut " + runtimeSetup.referenceVersion + " (MLT). O AutoMake não inclui esse motor no ZIP."
                wrapMode: Text.WordWrap; Layout.fillWidth: true; color: foreground
            }
            Label {
                text: "1. Abra a página oficial e baixe o ZIP portátil Windows x64.\n2. Selecione o ZIP aqui; o AutoMake confere o SHA-256 e prepara uma cópia local sem instalar programas ou executar arquivos durante a extração."
                wrapMode: Text.WordWrap; Layout.fillWidth: true; color: foreground
            }
            Button { text: "Abrir download oficial"; enabled: !runtimeSetup.busy; onClicked: Qt.openUrlExternally(runtimeSetup.releaseUrl) }
            Button { text: "Selecionar ZIP baixado"; enabled: !runtimeSetup.busy; onClicked: runtimeArchive.open() }
            Button { text: "Já tenho melt.exe — selecionar"; enabled: !runtimeSetup.busy; onClicked: { motorSetup.close(); meltFile.open() } }
            BusyIndicator { running: runtimeSetup.busy; visible: running }
            Label { text: runtimeSetup.status; wrapMode: Text.WordWrap; Layout.fillWidth: true; color: foreground }
            Button { text: runtimeSetup.busy ? "Cancelar extração" : "Fechar"; onClicked: runtimeSetup.busy ? runtimeSetup.cancel() : motorSetup.close() }
        }
    }
    FileDialog {
        id: runtimeArchive
        title: "Selecione o ZIP portátil oficial do Shotcut"
        nameFilters: ["Arquivo ZIP (*.zip)"]
        onAccepted: runtimeSetup.installArchive(selectedFile.toString())
    }
    Connections {
        target: runtimeSetup
        function onInstalled(path) {
            if (videoEngine.setMeltPath(path)) {
                proxyPreview.invalidate()
                framePreview.invalidate()
            } else { window.errorPopupMessage = videoEngine.error; errorPopup.open() }
        }
    }
    FileDialog {
        id: meltFile
        title: "Selecione melt.exe da sua instalação MLT/Shotcut"
        nameFilters: ["Executável MLT (melt.exe)"]
        onAccepted: {
            if (videoEngine.setMeltPath(selectedFile.toString())) {
                proxyPreview.invalidate()
                framePreview.invalidate()
            } else {
                window.errorPopupMessage = videoEngine.error
                errorPopup.open()
            }
        }
    }
    FileDialog {
        id: relinkFile
        title: "Localizar o arquivo original"
        onAccepted: {
            if (window.relinkProjectPath === projectController.projectPath)
                window.tryEdit(projectController.relinkClip(window.relinkId, selectedFile.toString()))
        }
    }
    Dialog {
        id: titleEditor
        title: "Editar título da montagem"
        modal: true
        width: Math.min(window.width - 40, 520)
        anchors.centerIn: parent
        function editClip(clip) {
            window.titleClipId = clip.id
            window.titleProjectPath = projectController.projectPath
            titleText.text = clip.text || ""
            titleSize.value = clip.style && clip.style.fontSize ? clip.style.fontSize : 48
            titleColor.text = clip.style && clip.style.color ? clip.style.color : "#FFFFFF"
            titleFade.to = Math.max(0, clip.durationFrames)
            titleFade.value = clip.animation && clip.animation.preset === "fade-in" ? clip.animation.durationFrames : 0
            titleError.text = ""
            open()
        }
        contentItem: ColumnLayout {
            spacing: 10
            Label { text: "Texto"; color: foreground }
            ScrollView {
                Layout.fillWidth: true
                Layout.preferredHeight: 120
                TextArea {
                    id: titleText
                    wrapMode: TextEdit.Wrap
                    selectByMouse: true
                    placeholderText: "Digite o título"
                }
            }
            RowLayout {
                Label { text: "Tamanho"; color: foreground }
                SpinBox { id: titleSize; from: 8; to: 240; editable: true }
                Label { text: "Cor"; color: foreground }
                TextField {
                    id: titleColor
                    Layout.fillWidth: true
                    placeholderText: "#FFFFFF"
                    maximumLength: 7
                    selectByMouse: true
                }
            }
            RowLayout {
                Label { text: "Fade-in (quadros)"; color: foreground }
                SpinBox { id: titleFade; from: 0; to: 0; editable: true }
                Label { text: "0 = sem fade"; color: foreground }
            }
            Label {
                id: titleError
                Layout.fillWidth: true
                color: "#e69e49"
                wrapMode: Text.WordWrap
                visible: text.length > 0
            }
            RowLayout {
                Layout.alignment: Qt.AlignRight
                Button { text: "Cancelar"; onClicked: titleEditor.close() }
                Button {
                    text: "Salvar título"
                    onClicked: {
                        if (window.titleProjectPath !== projectController.projectPath) {
                            titleEditor.close()
                            return
                        }
                        if (projectController.editTitle(window.titleClipId, titleText.text, titleSize.value, titleColor.text, titleFade.value))
                            titleEditor.close()
                        else titleError.text = projectController.error
                    }
                }
            }
        }
    }
    FileDialog {
        id: saveVideoFile
        title: "Exportar vídeo MP4 (experimental)"
        fileMode: FileDialog.SaveFile
        nameFilters: ["Vídeo MP4 (*.mp4)"]
        defaultSuffix: "mp4"
        onAccepted: {
            if (!videoEngine.renderProject(projectController.projectPath, selectedFile.toString())) {
                window.errorPopupMessage = videoEngine.error
                errorPopup.open()
            }
        }
    }
    Connections {
        target: videoEngine
        function onRenderFailed(message) {
            window.errorPopupMessage = message
            errorPopup.open()
        }
    }
    Dialog {
        id: errorPopup
        title: "Erro"
        modal: true
        standardButtons: Dialog.Ok
        anchors.centerIn: parent
        contentItem: Text {
            color: foreground
            text: window.errorPopupMessage
            wrapMode: Text.WordWrap
            width: 330
        }
    }
    header: ToolBar {
        background: Rectangle { color: panelColor }
        RowLayout {
            anchors.fill: parent
            anchors.margins: 10
            spacing: 14
            Button { text: "AutoMake"; onClicked: window.showingEditor = false }
            Label {
                text: showingEditor ? projectController.title : "Seus projetos"
                color: foreground
                font.bold: true
                Layout.fillWidth: true
            }
            Button { text: "Importar JSON"; onClicked: scriptFile.open() }
            Button { text: "Abrir projeto"; onClicked: openProjectFile.open() }
            Button { text: videoEngine.meltPath ? "Configurar MLT" : "Preparar motor"; enabled: !videoEngine.busy && !proxyPreview.busy && !framePreview.busy && !runtimeSetup.busy; onClicked: motorSetup.open() }
            Switch {
                checked: projectController.darkTheme
                text: checked ? "Escuro" : "Claro"
                onToggled: projectController.darkTheme = checked
            }
        }
    }
    StackLayout {
        anchors.fill: parent
        currentIndex: showingEditor ? 1 : 0
        Item {
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 18
                Label { text: "Bem-vindo ao AutoMake"; font.pixelSize: 30; font.bold: true; color: foreground }
                Label { text: "Editor local orientado por roteiro e JSON — protótipo de interface"; color: foreground }
                Button { text: "+ Criar projeto pelo JSON"; onClicked: scriptFile.open() }
                Button { text: "Abrir demonstração incluída"; visible: projectController.demoAvailable; onClicked: demoFolder.open() }
                Label { text: videoEngine.meltPath ? "Motor de vídeo configurado" : "Para reproduzir e exportar, prepare o motor de vídeo."; color: foreground; wrapMode: Text.WordWrap; Layout.fillWidth: true }
                Button { text: "Recuperar revisão anterior"; onClicked: recoveryFile.open() }
                Label { text: "Projetos recentes"; color: foreground; font.bold: true }
                ListView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: projectController.recentProjectPaths
                    delegate: RowLayout {
                        width: ListView.view.width
                        Button {
                            Layout.fillWidth: true
                            text: modelData
                            onClicked: {
                                if (projectController.openProject(modelData)) window.showingEditor = true
                                else window.tryEdit(false)
                            }
                        }
                        Button { text: "Remover da lista"; onClicked: projectController.forgetRecent(modelData) }
                    }
                }
            }
        }
        Item {
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 10
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 180
                    radius: 8
                    color: "#090a0e"
                    border.color: "#454a55"
                    VideoOutput {
                        id: compositionVideo
                        anchors.fill: parent
                        anchors.margins: 3
                        fillMode: VideoOutput.PreserveAspectFit
                        visible: proxyPreview.ready
                        Component.onCompleted: proxyPreview.attachVideoSink(videoSink)
                    }
                    Image {
                        id: previewImage
                        anchors.fill: parent
                        anchors.margins: 3
                        source: framePreview.frameUrl
                        asynchronous: true
                        cache: false
                        fillMode: Image.PreserveAspectFit
                        visible: !proxyPreview.ready && !proxyPreview.busy && framePreview.frameUrl.length > 0
                    }
                    Column {
                        visible: !previewImage.visible && !proxyPreview.ready
                        anchors.centerIn: parent
                        spacing: 6
                        Text { text: "Monitor da montagem"; color: "#ffffff"; font.pixelSize: 18 }
                        Text { text: proxyPreview.busy ? "Renderizando a prévia..." : "Prepare a prévia ou solicite um quadro."; color: "#bbc3d0" }
                    }
                    Text {
                        visible: framePreview.busy
                        text: "Preparando quadro..."
                        color: "#f7bf4e"
                        anchors.right: parent.right
                        anchors.bottom: parent.bottom
                        anchors.margins: 10
                    }
                }
                RowLayout {
                    Layout.fillWidth: true
                    Button {
                        text: proxyPreview.busy ? "Preparando..." : "Preparar prévia"
                        enabled: !proxyPreview.busy && !videoEngine.busy && !framePreview.busy && projectController.totalFrames > 0
                        onClicked: window.requestPreview()
                    }
                    Button {
                        text: proxyPreview.player.playing ? "Pausar" : "Reproduzir"
                        enabled: proxyPreview.ready
                        onClicked: proxyPreview.player.playing ? proxyPreview.pause() : proxyPreview.play()
                    }
                    Button { text: "Cancelar prévia"; enabled: proxyPreview.busy; onClicked: proxyPreview.invalidate() }
                    Label { text: "Volume"; color: foreground }
                    Slider { from: 0; to: 1; value: 0.8; Layout.preferredWidth: 90; onMoved: proxyPreview.setVolume(value) }
                    Label { text: proxyPreview.status; color: foreground; Layout.fillWidth: true; elide: Text.ElideRight }
                }
                RowLayout {
                    Layout.fillWidth: true
                    Label {
                        text: "Timeline — mover, aparar e dividir"
                        color: foreground
                        Layout.fillWidth: true
                    }
                    Button {
                        objectName: "timeline-undo"
                        text: "Desfazer"
                        enabled: projectController.canUndo
                        onClicked: window.tryEdit(projectController.undoEdit())
                    }
                    Button {
                        objectName: "timeline-redo"
                        text: "Refazer"
                        enabled: projectController.canRedo
                        onClicked: window.tryEdit(projectController.redoEdit())
                    }
                    Button {
                        text: videoEngine.busy ? "Exportando..." : "Exportar MP4"
                        enabled: !videoEngine.busy && !proxyPreview.busy && !framePreview.busy && projectController.totalFrames > 0
                        onClicked: window.requestExport()
                    }
                    Button {
                        text: "Cancelar"
                        enabled: videoEngine.busy
                        onClicked: videoEngine.cancelRender()
                    }
                }
                Label {
                    text: "Motor: " + (videoEngine.meltPath || "não configurado")
                    color: foreground
                    elide: Text.ElideMiddle
                    Layout.fillWidth: true
                }
                RowLayout {
                    Layout.fillWidth: true
                    Label { text: videoEngine.status; color: foreground; elide: Text.ElideRight; Layout.fillWidth: true }
                    Button { text: "Pasta do projeto"; enabled: projectController.projectFolderUrl.length > 0; onClicked: Qt.openUrlExternally(projectController.projectFolderUrl) }
                    Button { text: "Pasta do MP4"; enabled: videoEngine.outputFolderUrl.length > 0; onClicked: Qt.openUrlExternally(videoEngine.outputFolderUrl) }
                }
                TimelinePanel {
                    id: timelinePanel
                    objectName: "timeline-panel"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 225
                    controller: projectController
                    preview: framePreview
                    proxy: proxyPreview
                    meltExe: videoEngine.meltPath
                    projectFile: projectController.projectPath
                    textColor: window.foreground
                    onEditFailed: function(message) {
                        window.errorPopupMessage = message
                        errorPopup.open()
                    }
                }
                Label {
                    text: "Edição detalhada de clipes"
                    color: foreground
                    font.bold: true
                }
                ListView {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 125
                    Layout.fillHeight: true
                    clip: true
                    spacing: 5
                    model: projectController.clips
                    delegate: Rectangle {
                        width: ListView.view.width
                        height: 62
                        radius: 7
                        color: panelColor
                        border.color: modelData.status === "missing" ? "#e6a23c" : "#6a7381"
                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 12
                            Text { text: "Faixa " + modelData.track; color: foreground; Layout.preferredWidth: 80 }
                            Text {
                                text: modelData.id + " (" + modelData.type + ")"
                                color: foreground
                                Layout.fillWidth: true
                                elide: Text.ElideRight
                            }
                            Text {
                                text: "Quadro " + modelData.timelineStartFrame + " · " + modelData.durationFrames + "q"
                                color: foreground
                            }
                            Text {
                                text: modelData.status === "missing" ? "⚠ MÍDIA AUSENTE" : "OK"
                                color: modelData.status === "missing" ? "#f3b655" : "#68c5a0"
                            }
                            Button {
                                text: "◀ 1s"
                                onClicked: window.tryEdit(projectController.shiftClip(modelData.id, -projectController.frameStep))
                            }
                            Button {
                                text: "1s ▶"
                                onClicked: window.tryEdit(projectController.shiftClip(modelData.id, projectController.frameStep))
                            }
                            Button {
                                text: "− 1s"
                                onClicked: window.tryEdit(projectController.trimClip(modelData.id, -projectController.frameStep))
                            }
                            Button {
                                text: "+ 1s"
                                onClicked: window.tryEdit(projectController.trimClip(modelData.id, projectController.frameStep))
                            }
                            Button {
                                text: "Editar título"
                                visible: modelData.type === "text"
                                onClicked: titleEditor.editClip(modelData)
                            }
                            Button {
                                text: "Localizar mídia"
                                visible: modelData.status === "missing"
                                onClicked: {
                                    window.relinkId = modelData.id
                                    window.relinkProjectPath = projectController.projectPath
                                    relinkFile.open()
                                }
                            }
                            Button {
                                text: "Excluir"
                                onClicked: window.tryEdit(projectController.deleteClip(modelData.id))
                            }
                        }
                    }
                }
                RowLayout {
                    Layout.fillWidth: true
                    Label { text: "Mídias ausentes: " + projectController.missingCount + " · Avisos: " + projectController.warnings.length; color: foreground; Layout.fillWidth: true }
                    Button { text: "Ver avisos"; enabled: projectController.warnings.length > 0; onClicked: warningDetails.open() }
                }
            }
        }
    }
}
