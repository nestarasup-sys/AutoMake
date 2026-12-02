#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTimer>
#include <QDebug>
#include <cstdio>
#include <algorithm>
#include "ProjectController.h"
#include "VideoEngineAdapter.h"
#include "FramePreviewAdapter.h"
#include "PreviewProxyService.h"
#include "PlaybackSmoke.h"
#include "MltRuntimePath.h"
#include "RuntimeSetup.h"
#include <QFile>
#include <QTemporaryDir>
#ifdef AUTOMAKE_GUI_TESTS
#include "TimelineUiSmoke.h"
#endif

int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    QGuiApplication::setOrganizationName("AutoMake");
    QGuiApplication::setApplicationName("AutoMake");
    VideoEngineAdapter videoEngine;
    FramePreviewAdapter framePreview;

    // Modo de integração CI: conversão projeto JSON -> XML MLT -> export MP4 real.
    // Sem janela QML, sem shell e com timeout; pode ser usado com projetos locais.
    const auto args = app.arguments();
    // GUI subsystem on Windows otherwise sends Qt logs to the debugger, not CI stderr.
    if (args.size() > 1 && args.at(1).startsWith("--")) {
        qInstallMessageHandler([](QtMsgType, const QMessageLogContext &, const QString &message) {
            const QByteArray bytes = message.toUtf8();
            std::fwrite(bytes.constData(), 1, size_t(bytes.size()), stderr);
            std::fputc('\n', stderr);
            std::fflush(stderr);
        });
    }
    const int setupCli = args.indexOf("--runtime-install-smoke");
    if (setupCli != -1) {
        if (args.size() != setupCli + 3) return 161;
        QTemporaryDir wrong;
        if (!wrong.isValid()) return 162;
        QFile fake(wrong.filePath("invalid.zip"));
        if (!fake.open(QIODevice::WriteOnly) || fake.write("invalid", 7) != 7) return 163;
        fake.close();
        RuntimeSetup installer(nullptr, args.at(setupCli+2));
        if (installer.installArchive(fake.fileName()) || installer.busy() || !installer.status().contains("SHA-256")) return 164;
        QObject::connect(&installer, &RuntimeSetup::installed, &app, [&](const QString &path) {
            qInfo() << "Runtime oficial preparado:" << path;
            app.exit(validatedMltRuntimePath(path).isEmpty() ? 165 : 0);
        });
        QObject::connect(&installer, &RuntimeSetup::failed, &app, [&](const QString &error) {
            qCritical() << error; app.exit(166);
        });
        if (!installer.installArchive(args.at(setupCli+1))) return 167;
        QTimer::singleShot(180000, &app, [&]() { installer.cancel(); app.exit(168); });
        return app.exec();
    }
    if (args.contains("--runtime-path-smoke")) {
        QTemporaryDir folder;
        if (!folder.isValid()) return 131;
        const QString valid = folder.filePath("melt.exe");
        const QString wrong = folder.filePath("other.exe");
        for (const auto &path : {valid, wrong}) {
            QFile file(path);
            if (!file.open(QIODevice::WriteOnly | QIODevice::NewOnly) || file.write("fixture", 7) != 7) return 132;
        }
        if (validatedMltRuntimePath(valid).isEmpty()
            || validatedMltRuntimePath(QUrl::fromLocalFile(valid).toString()) != validatedMltRuntimePath(valid)
            || !validatedMltRuntimePath(wrong).isEmpty()
            || !validatedMltRuntimePath(folder.filePath("absent/melt.exe")).isEmpty()
            || !validatedMltRuntimePath("melt.exe").isEmpty()
            || !validatedMltRuntimePath("https://example.invalid/melt.exe").isEmpty()) return 133;
        qInfo() << "Validação local de caminho MLT aprovada (fixtures nunca executadas).";
        return 0;
    }
    const int longPlaybackCli = args.indexOf("--playback-long");
    if (longPlaybackCli != -1) {
        if (args.size() != longPlaybackCli + 3) return 109;
        return longPlaybackSmoke(app, args.at(longPlaybackCli+1), args.at(longPlaybackCli+2));
    }
    const int playbackCli = args.indexOf("--playback-smoke");
    if (playbackCli != -1) {
        if (args.size() != playbackCli + 3) return 49;
        return playbackSmoke(app, args.at(playbackCli+1), args.at(playbackCli+2));
    }
    const int splitCli = args.indexOf("--split-smoke");
    if (splitCli != -1) {
        if (args.size() != splitCli + 3) return 81;
        ProjectController editor;
        if (!editor.openProject(args.at(splitCli+1))) return 82;
        const QString id = args.at(splitCli+2);
        const auto initial = editor.clips();
        QVariantMap before;
        for (const auto &value : initial)
            if (value.toMap().value("id").toString() == id) before = value.toMap();
        if (before.isEmpty()) return 83;
        const int start = before.value("timelineStartFrame").toInt();
        const int duration = before.value("durationFrames").toInt();
        const int offset = duration/2;
        if (editor.splitClip(id, start) || !editor.splitClip(id, start+offset)) return 84;
        const auto after = editor.clips();
        if (after.size() != initial.size()+1) return 85;
        bool left = false, right = false;
        for (const auto &value : after) {
            const auto clip = value.toMap();
            if (clip.value("id").toString() == id)
                left = clip.value("durationFrames").toInt() == offset;
            else if (clip.value("timelineStartFrame").toInt() == start+offset &&
                     clip.value("track") == before.value("track") &&
                     clip.value("resolvedPath") == before.value("resolvedPath"))
                right = clip.value("durationFrames").toInt() == duration-offset &&
                        clip.value("sourceInFrame").toInt() == before.value("sourceInFrame").toInt()+offset;
        }
        if (!left || !right || !editor.undoEdit() || editor.clips()!=initial ||
            !editor.redoEdit() || editor.clips()!=after) return 86;
        ProjectController loaded;
        if (!loaded.openProject(args.at(splitCli+1)) || loaded.clips()!=after) return 87;
        qInfo() << "Divisão preservou duração, fonte, histórico e arquivo salvo.";
        return 0;
    }
    const int titleCli = args.indexOf("--title-smoke");
    if (titleCli != -1) {
        if (args.size() != titleCli + 3) return 91;
        ProjectController editor;
        if (!editor.openProject(args.at(titleCli+1))) return 92;
        const QString id = args.at(titleCli+2);
        const auto initial = editor.clips();
        if (editor.editTitle(id, "", 48, "#FFFFFF", 0)
            || editor.editTitle(id, "OK", 48, "bad", 0)
            || editor.clips() != initial) return 93;
        if (!editor.editTitle(id, "AUTOMAKE: TÍTULO EDITADO", 80, "#FFD700", 0)) {
            qCritical() << editor.error(); return 94;
        }
        const auto updated = editor.clips();
        bool verified = false;
        for (int i = 0; i < updated.size(); ++i) {
            const auto clip = updated[i].toMap();
            if (clip.value("id").toString() != id) continue;
            const auto before = initial[i].toMap();
            const auto style = clip.value("style").toMap();
            verified = clip.value("text").toString() == "AUTOMAKE: TÍTULO EDITADO"
                && style.value("color").toString() == "#FFD700"
                && style.value("fontSize").toInt() == 80
                && clip.value("timelineStartFrame") == before.value("timelineStartFrame")
                && clip.value("durationFrames") == before.value("durationFrames")
                && !clip.contains("animation");
        }
        if (!verified || !editor.undoEdit() || editor.clips()!=initial ||
            !editor.redoEdit() || editor.clips()!=updated) return 95;
        ProjectController reopened;
        if (!reopened.openProject(args.at(titleCli+1)) || reopened.clips()!=updated) return 96;
        qInfo() << "Edição de título, persistência e undo/redo aprovados.";
        return 0;
    }
    const int relinkCli = args.indexOf("--relink-smoke");
    if (relinkCli != -1) {
        if (args.size() != relinkCli + 4) return 61;
        ProjectController editor;
        if (!editor.openProject(args.at(relinkCli+1))) return 62;
        const QString id = args.at(relinkCli+2);
        const QString chosen = args.at(relinkCli+3);
        const auto initial = editor.clips();
        const auto initialWarnings = editor.warnings();
        QString assetId;
        for (const auto &value : initial) {
            const auto clip = value.toMap();
            if (clip.value("id").toString() == id && clip.value("status").toString() == "missing")
                assetId = clip.value("assetId").toString();
        }
        if (assetId.isEmpty()) return 67;
        if (editor.relinkClip(id, chosen + ".wrong") || editor.clips() != initial
            || editor.warnings() != initialWarnings) return 63;
        if (!editor.relinkClip(id, chosen)) { qCritical() << editor.error(); return 64; }
        const auto linked = editor.clips();
        const auto linkedWarnings = editor.warnings();
        if (linked.size() != initial.size()) return 68;
        int missingCount = 0;
        for (qsizetype i = 0; i < initial.size(); ++i) {
            auto before = initial.at(i).toMap();
            auto after = linked.at(i).toMap();
            if (before.value("assetId").toString() == assetId) {
                if (after.value("status").toString() != "ready"
                    || after.value("resolvedPath").toString().isEmpty()) return 68;
                before.remove("status"); before.remove("resolvedPath");
                after.remove("status"); after.remove("resolvedPath");
            } else if (after.value("status").toString() == "missing") {
                ++missingCount;
            }
            if (before != after) return 68;
        }
        if (linkedWarnings.size() != missingCount) return 68;
        if (!editor.undoEdit() || editor.clips() != initial || editor.warnings() != initialWarnings
            || !editor.redoEdit() || editor.clips() != linked || editor.warnings() != linkedWarnings)
            return 65;
        ProjectController loaded;
        if (!loaded.openProject(args.at(relinkCli+1))) return 66;
        if (loaded.clips() != linked || loaded.warnings() != linkedWarnings) return 67;
        qInfo() << "Relink salvo e reaberto, sem alterar timeline:" << id;
        return 0;
    }
    const int moveCli = args.indexOf("--move-trim-smoke");
    if (moveCli != -1) {
        if (args.size() != moveCli + 3) return 71;
        ProjectController editor;
        if (!editor.openProject(args.at(moveCli+1))) return 72;
        const auto initial = editor.clips();
        const QString id = args.at(moveCli+2);
        if (editor.moveClip(id, -1, 5) || !editor.moveClip(id, 20, 5)
            || !editor.trimClip(id, -5)) return 73;
        const auto edited = editor.clips();
        if (!editor.undoEdit() || !editor.undoEdit() || editor.clips() != initial
            || !editor.redoEdit() || !editor.redoEdit() || editor.clips() != edited) return 74;
        ProjectController loaded;
        if (!loaded.openProject(args.at(moveCli+1)) || loaded.clips() != edited) return 75;
        for (const auto &value : edited) {
            const auto clip = value.toMap();
            if (clip.value("id").toString() == id && clip.value("track").toInt() == 5
                && clip.value("timelineStartFrame").toInt() == 20
                && clip.value("durationFrames").toInt() == 55) {
                qInfo() << "Mudança de faixa, trim e histórico persistidos"; return 0;
            }
        }
        return 76;
    }
    const int edgeCli = args.indexOf("--trim-start-smoke");
    if (edgeCli != -1) {
        if (args.size() != edgeCli + 3) return 137;
        ProjectController editor;
        if (!editor.openProject(args.at(edgeCli+1))) return 138;
        const QString id = args.at(edgeCli+2);
        const auto before = editor.clips();
        QVariantMap original;
        for (const auto &v : before) if (v.toMap().value("id").toString() == id) original = v.toMap();
        if (original.isEmpty() || editor.trimClipStart(id, -1) || editor.clips() != before) return 139;
        if (!editor.trimClipStart(id, 5)) return 140;
        const auto after = editor.clips();
        QVariantMap expected = original;
        expected["timelineStartFrame"] = original.value("timelineStartFrame").toInt()+5;
        expected["durationFrames"] = original.value("durationFrames").toInt()-5;
        expected["sourceInFrame"] = 5;
        bool matched = false;
        for (const auto &v : after) if (v.toMap() == expected) matched = true;
        if (!matched || !editor.undoEdit() || editor.clips() != before
            || !editor.redoEdit() || editor.clips() != after) return 141;
        ProjectController reopened;
        if (!reopened.openProject(args.at(edgeCli+1)) || reopened.clips() != after) return 142;
        qInfo() << "Corte inicial preservou fim e deslocou origem em 5 quadros.";
        return 0;
    }
    const int invariantsCli = args.indexOf("--edit-invariants-smoke");
    if (invariantsCli != -1) {
        if (args.size() != invariantsCli + 2) return 143;
        ProjectController editor;
        if (!editor.openProject(args.at(invariantsCli+1))) return 144;
        const auto before = editor.clips();
        const auto warnings = editor.warnings();
        if (warnings.size() != 3 || !editor.deleteClip("fish") || editor.warnings().size() != 2
            || !editor.undoEdit() || editor.clips() != before || editor.warnings() != warnings
            || !editor.redoEdit()) return 145;
        if (!editor.trimClip("caption", -129)) return 146;
        bool valid = false;
        for (const auto &v : editor.clips()) {
            const auto clip = v.toMap();
            if (clip.value("id").toString() == "caption")
                valid = clip.value("durationFrames").toInt() == 1 && !clip.contains("animation");
        }
        if (!valid) return 147;
        qInfo() << "Avisos de clipes excluídos e fade de título aparado permanecem consistentes.";
        return 0;
    }
    const int recoveryCli = args.indexOf("--recovery-smoke");
    if (recoveryCli != -1) {
        if (args.size() != recoveryCli + 4) return 101;
        ProjectController editor;
        const QString path = args.at(recoveryCli+1);
        const QString target = args.at(recoveryCli+3);
        if (!editor.openProject(path)) return 102;
        const auto before = editor.clips();
        if (!editor.shiftClip(args.at(recoveryCli+2), -5)) return 103;
        const auto after = editor.clips();
        if (before == after || !editor.recoverProject(path + ".previous.json", target)
            || editor.clips() != before) return 104;
        if (editor.recoverProject(path + ".previous.json", target)) return 105;
        ProjectController original;
        if (!original.openProject(path) || original.clips() != after) return 106;
        qInfo() << "Recuperação criada sem substituir projeto atual.";
        return 0;
    }
    const int demoCli = args.indexOf("--demo-smoke");
    if (demoCli != -1) {
        if (args.size() != demoCli + 2) return 172;
        ProjectController demo;
        if (!demo.demoAvailable() || !demo.importDemo(args.at(demoCli+1))
            || demo.clips().size() != 13 || demo.missingCount() != 0
            || !demo.warnings().isEmpty()) return 173;
        const auto before = demo.clips();
        if (demo.importDemo(args.at(demoCli+1)) || demo.clips() != before) return 174;
        qInfo() << "Demo integrada: 13 clipes, pasta existente preservada.";
        return 0;
    }
    const int cancelCli = args.indexOf("--cancel-render-smoke");
    if (cancelCli != -1) {
        if (args.size() != cancelCli + 4) return 175;
        const QString output = args.at(cancelCli+2);
        if (QFile::exists(output) || !videoEngine.setMeltPath(args.at(cancelCli+3))) return 176;
        QObject::connect(&videoEngine, &VideoEngineAdapter::renderCancelled, &app, [&]() {
            qInfo() << "Exportação cancelada, sem MP4 parcial.";
            app.exit(!videoEngine.busy() && !QFile::exists(output) && videoEngine.error().isEmpty() ? 0 : 177);
        });
        QObject::connect(&videoEngine, &VideoEngineAdapter::renderCompleted, &app, [&]() { app.exit(178); });
        QObject::connect(&videoEngine, &VideoEngineAdapter::renderFailed, &app, [&]() { app.exit(179); });
        if (!videoEngine.renderProject(args.at(cancelCli+1), output)) return 180;
        QTimer::singleShot(0, &app, [&]() { videoEngine.cancelRender(); });
        QTimer::singleShot(15000, &app, [&]() { app.exit(181); });
        return app.exec();
    }
    const int importCli = args.indexOf("--import-smoke");
    if (importCli != -1) {
        if (args.size() != importCli + 4) return 41;
        ProjectController importer;
        if (!importer.importScript(args.at(importCli + 1), args.at(importCli + 2),
                                   args.at(importCli + 3))) {
            qCritical() << "Falha na importação:" << importer.error();
            return 42;
        }
        qInfo() << "Importado:" << importer.title() << "clipes:"
                << importer.clips().size() << "avisos:" << importer.warnings().size();
        return 0;
    }
    const int editCli = args.indexOf("--edit-smoke");
    if (editCli != -1) {
        if (args.size() != editCli + 4) return 11;
        ProjectController editor;
        const QString file = args.at(editCli + 1);
        const QString clipId = args.at(editCli + 2);
        bool okNumber = false;
        const int delta = args.at(editCli + 3).toInt(&okNumber);
        if (!okNumber || !editor.openProject(file)) return 12;
        int original = -1;
        for (const auto &c : editor.clips()) {
            const auto clip = c.toMap();
            if (clip.value("id").toString() == clipId)
                original = clip.value("timelineStartFrame").toInt();
        }
        if (original < 0 || !editor.shiftClip(clipId, delta)) return 13;
        if (!editor.canUndo() || !editor.undoEdit() || !editor.canRedo()
            || !editor.redoEdit()) return 14;
        ProjectController reloaded;
        if (!reloaded.openProject(file)) return 15;
        for (const auto &c : reloaded.clips()) {
            const auto clip = c.toMap();
            if (clip.value("id").toString() == clipId) {
                if (clip.value("timelineStartFrame").toInt() != original + delta)
                    return 16;
                qInfo() << "Edição gravada e reaberta:" << clipId << original << "->" << original + delta;
                return 0;
            }
        }
        return 17;
    }
    const int previewCli = args.indexOf("--preview-frame");
    if (previewCli != -1) {
        if (args.size() != previewCli + 5) {
            qCritical() << "Uso: --preview-frame <project.json> <output.png> <frame> <melt.exe>";
            return 31;
        }
        bool ok = false;
        const int frame = args.at(previewCli + 3).toInt(&ok);
        if (!ok) return 32;
        QObject::connect(&framePreview, &FramePreviewAdapter::frameReady,
                         &app, [&app](int f, const QString &path) {
            qInfo() << "Frame preview gerado:" << f << path;
            app.exit(0);
        });
        QObject::connect(&framePreview, &FramePreviewAdapter::frameFailed,
                         &app, [&app](const QString &message) {
            qCritical() << "Preview falhou:" << message;
            app.exit(1);
        });
        if (!framePreview.requestFrame(args.at(previewCli + 1), args.at(previewCli + 4),
                                       frame, args.at(previewCli + 2)))
            return 33;
        QTimer::singleShot(60000, &app, [&app, &framePreview]() {
            if (!framePreview.busy()) return;
            qCritical() << "Timeout do preview";
            framePreview.cancel();
            app.exit(34);
        });
        return app.exec();
    }
    const int cli = args.indexOf("--render-project");
    if (cli != -1) {
        if (args.size() != cli + 4) {
            qCritical() << "Uso: AutoMake --render-project <project.automake.json> <out.mp4> <melt.exe>";
            return 2;
        }
        if (!videoEngine.setMeltPath(args.at(cli + 3))) { qCritical() << videoEngine.error(); return 3; }
        QObject::connect(&videoEngine, &VideoEngineAdapter::renderCompleted,
                         &app, [&app](const QString &path) {
            qInfo() << "Render concluído:" << path;
            app.exit(0);
        });
        QObject::connect(&videoEngine, &VideoEngineAdapter::renderFailed,
                         &app, [&app](const QString &message) {
            qCritical() << "Render falhou:" << message;
            app.exit(1);
        });
        if (!videoEngine.renderProject(args.at(cli + 1), args.at(cli + 2)))
            return 3;
        bool timeoutOk = false;
        const int configured = qEnvironmentVariableIntValue("AUTOMAKE_RENDER_TIMEOUT_SECONDS", &timeoutOk);
        const int timeout = timeoutOk ? std::clamp(configured, 30, 1800) : 300;
        QTimer::singleShot(timeout * 1000, &app, [&]() {
            qCritical() << "Timeout de exportação";
            videoEngine.cancelRender();
            app.exit(4);
        });
        return app.exec();
    }

    ProjectController project;
    RuntimeSetup runtimeSetup;
    PreviewProxyService proxyPreview;
#ifdef AUTOMAKE_GUI_TESTS
    QTemporaryDir timelineFixture;
    const bool timelineUiTest = args.contains("--timeline-ui-smoke");
    if (timelineUiTest && (!timelineFixture.isValid() || !prepareTimelineUiFixture(project, timelineFixture.path()))) return 120;
#endif
    QObject::connect(&project, &ProjectController::projectChanged, &proxyPreview, &PreviewProxyService::invalidate);
    QObject::connect(&project, &ProjectController::projectChanged, &framePreview, &FramePreviewAdapter::invalidate);
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("projectController", &project);
    engine.rootContext()->setContextProperty("runtimeSetup", &runtimeSetup);
    engine.rootContext()->setContextProperty("videoEngine", &videoEngine);
    engine.rootContext()->setContextProperty("framePreview", &framePreview);
    engine.rootContext()->setContextProperty("proxyPreview", &proxyPreview);
    engine.loadFromModule("AutoMake", "Main");
    if (engine.rootObjects().isEmpty()) return 1;
#ifdef AUTOMAKE_GUI_TESTS
    if (timelineUiTest) return timelineUiSmoke(project, engine.rootObjects().first());
#endif
    if (args.contains("--smoke-test")) {
        QTimer::singleShot(1500, &app, &QCoreApplication::quit);
    }
    return app.exec();
}
