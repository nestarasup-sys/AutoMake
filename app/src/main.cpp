#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTimer>
#include <QDebug>
#include "ProjectController.h"
#include "VideoEngineAdapter.h"

int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    QGuiApplication::setOrganizationName("AutoMake");
    QGuiApplication::setApplicationName("AutoMake");
    VideoEngineAdapter videoEngine;

    // Modo de integração CI: conversão projeto JSON -> XML MLT -> export MP4 real.
    // Sem janela QML, sem shell e com timeout; pode ser usado com projetos locais.
    const auto args = app.arguments();
    const int cli = args.indexOf("--render-project");
    if (cli != -1) {
        if (args.size() != cli + 4) {
            qCritical() << "Uso: AutoMake --render-project <project.automake.json> <out.mp4> <melt.exe>";
            return 2;
        }
        videoEngine.setMeltPath(args.at(cli + 3));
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
        QTimer::singleShot(300000, &app, [&]() {
            qCritical() << "Timeout de exportação";
            videoEngine.cancelRender();
            app.exit(4);
        });
        return app.exec();
    }

    ProjectController project;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("projectController", &project);
    engine.rootContext()->setContextProperty("videoEngine", &videoEngine);
    engine.loadFromModule("AutoMake", "Main");
    if (engine.rootObjects().isEmpty()) return 1;
    if (args.contains("--smoke-test")) {
        QTimer::singleShot(1500, &app, &QCoreApplication::quit);
    }
    return app.exec();
}
