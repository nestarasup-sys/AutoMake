#include "TimelineUiSmoke.h"
#include "ProjectController.h"
#include <QFile>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTest>
#include <QDebug>

namespace {
QQuickItem *findItem(QQuickItem *item, const QString &name) {
    if (!item) return nullptr;
    if (item->objectName() == name) return item;
    for (auto *child : item->childItems())
        if (auto *found = findItem(child, name)) return found;
    return nullptr;
}
QPoint center(QQuickItem *item) {
    return item->mapToScene(QPointF(item->width()/2, item->height()/2)).toPoint();
}
bool click(QQuickWindow *window, const QString &name) {
    auto *item = findItem(window->contentItem(), name);
    if (!item || !item->isVisible() || !item->isEnabled()) return false;
    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, center(item));
    QTest::qWait(120);
    return true;
}
bool drag(QQuickWindow *window, const QString &name, const QPoint &delta) {
    auto *item = findItem(window->contentItem(), name);
    if (!item || !item->isVisible() || !item->isEnabled()) return false;
    const auto start = center(item);
    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
    QTest::mouseMove(window, start + delta/2, 30);
    QTest::mouseMove(window, start + delta, 30);
    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, start + delta);
    QTest::qWait(150);
    return true;
}
bool state(const ProjectController &project, int start, int track, int duration) {
    if (project.clips().size() != 1) return false;
    const auto clip = project.clips().first().toMap();
    const bool ok = clip.value("timelineStartFrame").toInt() == start
        && clip.value("track").toInt() == track
        && clip.value("durationFrames").toInt() == duration;
    if (!ok) qCritical() << "Timeline state mismatch:" << clip << "expected" << start << track << duration;
    return ok;
}
}
bool prepareTimelineUiFixture(ProjectController &project, const QString &folder) {
    const QString path = folder + "/project.automake.json";
    QFile file(path);
    const QByteArray bytes = R"JSON({
      "projectVersion":"0.1.0","sourceSchemaVersion":"1.0.0","title":"UI smoke",
      "video":{"width":640,"height":360,"fps":{"num":30,"den":1}},
      "clips":[{"id":"sample","type":"text","status":"ready","track":0,
        "timelineStartFrame":20,"durationFrames":40,"text":"UI smoke"}],
      "assets":[],"warnings":[],"editable":true
    })JSON";
    if (!file.open(QIODevice::WriteOnly | QIODevice::NewOnly) || file.write(bytes) != bytes.size()) return false;
    file.close();
    return project.openProject(path);
}
int timelineUiSmoke(ProjectController &project, QObject *root) {
    auto *window = qobject_cast<QQuickWindow *>(root);
    if (!window || !QTest::qWaitForWindowExposed(window, 5000)) return 121;
    QTest::qWait(300);
    auto *panel = findItem(window->contentItem(), "timeline-panel");
    if (!panel || !state(project,20,0,40)) return 122;
    const double ppf = panel->property("pixelsPerFrame").toDouble();
    const int lane = panel->property("laneHeight").toInt();
    if (ppf != 3 || lane != 50) return 123;
    if (!click(window,"timeline-clip-sample") || panel->property("selectedClipId").toString() != "sample"
        || project.canUndo()) return 124;
    if (!drag(window,"timeline-clip-sample",QPoint(30,lane)) || !state(project,30,1,40)) return 125;
    if (!drag(window,"timeline-trim-sample",QPoint(-15,0)) || !state(project,30,1,35)) return 126;
    if (!click(window,"timeline-undo") || !state(project,30,1,40)) return 127;
    if (!click(window,"timeline-redo") || !state(project,30,1,35)) return 128;
    if (!drag(window,"timeline-trim-start-sample",QPoint(15,0)) || !state(project,35,1,30)) return 134;
    if (!click(window,"timeline-undo") || !state(project,30,1,35)) return 135;
    if (!click(window,"timeline-redo") || !state(project,35,1,30)) return 136;
    if (!click(window,"timeline-fit") || panel->property("pixelsPerFrame").toDouble() != panel->property("fitPixelsPerFrame").toDouble()) return 129;
    if (project.projectFolderUrl().isEmpty() || project.missingCount() != 0 || !project.recentProjects().contains(project.projectPath())) return 169;
    project.forgetRecent(project.projectPath());
    if (project.recentProjects().contains(project.projectPath())) return 170;
    if (!QFile::exists(project.projectPath())) return 171;
    ProjectController reopened;
    if (!reopened.openProject(project.projectPath()) || !state(reopened,35,1,30)) return 130;
    qInfo() << "Qt Quick UI: seleção, arrasto horizontal/vertical, trim bilateral, undo/redo, zoom e reabertura aprovados.";
    return 0;
}
