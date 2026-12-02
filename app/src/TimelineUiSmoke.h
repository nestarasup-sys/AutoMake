#pragma once
#include <QString>
class QObject;
class ProjectController;
bool prepareTimelineUiFixture(ProjectController &project, const QString &folder);
int timelineUiSmoke(ProjectController &project, QObject *root);
