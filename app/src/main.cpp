#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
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
    return app.exec();
}
