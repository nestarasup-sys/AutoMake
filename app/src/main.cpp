#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTimer>
#include "ProjectController.h"

int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    QGuiApplication::setOrganizationName("AutoMake");
    QGuiApplication::setApplicationName("AutoMake");

    ProjectController project;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("projectController", &project);
    engine.loadFromModule("AutoMake", "Main");
    if (engine.rootObjects().isEmpty()) return 1;

    // Verificação automatizada: carrega o QML, verifica se há janela raiz
    // e encerra sem intervenção humana. Não testa renderização de vídeo.
    if (app.arguments().contains("--smoke-test")) {
        QTimer::singleShot(1500, &app, &QCoreApplication::quit);
    }
    return app.exec();
}
