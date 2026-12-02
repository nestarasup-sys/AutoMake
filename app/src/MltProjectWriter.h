#pragma once
#include <QJsonObject>
#include <QString>

/**
 * Converte o estado editável AutoMake (project.automake.json) em XML MLT.
 * Não interpreta comandos executáveis do JSON e não o modifica.
 * Escopo inicial: faixas com vídeos/imagens/áudios; clipes ausentes viram lacunas.
 */
class MltProjectWriter final {
public:
    static bool write(const QJsonObject &project, const QString &outputXml, QString *error);
};
