#include "MltProjectWriter.h"

#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QMap>
#include <QRegularExpression>
#include <QSaveFile>
#include <QVector>
#include <QXmlStreamWriter>
#include <algorithm>
#include <limits>

namespace {
struct Clip {
    int track = 0;
    int start = 0;
    int duration = 0;
    int sourceIn = 0;
    QString type;
    QString file;
    QString text;
    QString color = "#FFFFFF";
    int fontSize = 48;
    int fadeFrames = 0;
    int gainDb = 0;
    bool missing = false;
};

void prop(QXmlStreamWriter &xml, const QString &name, const QString &value) {
    xml.writeStartElement("property");
    xml.writeAttribute("name", name);
    xml.writeCharacters(value);
    xml.writeEndElement();
}
void producer(QXmlStreamWriter &xml, const QString &id, const QString &service,
              const QString &resource) {
    xml.writeStartElement("producer");
    xml.writeAttribute("id", id);
    prop(xml, "mlt_service", service);
    prop(xml, "resource", resource);
    xml.writeEndElement();
}
void audioProducer(QXmlStreamWriter &xml, const QString &id, const Clip &clip) {
    xml.writeStartElement("producer");
    xml.writeAttribute("id", id);
    prop(xml, "mlt_service", "avformat");
    prop(xml, "resource", QDir::fromNativeSeparators(clip.file));
    if (clip.gainDb != 0) {
        xml.writeStartElement("filter");
        prop(xml, "mlt_service", "volume");
        prop(xml, "level", QString::number(clip.gainDb));
        xml.writeEndElement();
    }
    xml.writeEndElement();
}
void titleProducer(QXmlStreamWriter &xml, const QString &id, const Clip &clip) {
    xml.writeStartElement("producer");
    xml.writeAttribute("id", id);
    prop(xml, "mlt_service", "qtext");
    prop(xml, "text", clip.text);
    prop(xml, "fgcolour", clip.color);
    prop(xml, "bgcolour", "#00000000");
    prop(xml, "align", "center");
    prop(xml, "family", "Sans");
    prop(xml, "weight", "700");
    prop(xml, "size", QString::number(clip.fontSize));
    if (clip.fadeFrames > 1) {
        xml.writeStartElement("filter");
        xml.writeAttribute("in", "0");
        xml.writeAttribute("out", QString::number(clip.duration - 1));
        prop(xml, "mlt_service", "brightness");
        prop(xml, "level", "1");
        prop(xml, "alpha", "0=0;" + QString::number(clip.fadeFrames - 1) + "=1");
        xml.writeEndElement();
    }
    xml.writeEndElement();
}
void playlist(QXmlStreamWriter &xml, const QString &id,
              const QVector<Clip> &clips, const QString &prefix) {
    xml.writeStartElement("playlist");
    xml.writeAttribute("id", id);
    int cursor = 0;
    for (int i = 0; i < clips.size(); ++i) {
        const Clip &clip = clips[i];
        if (clip.start > cursor) {
            xml.writeEmptyElement("blank");
            xml.writeAttribute("length", QString::number(clip.start - cursor));
        }
        if (clip.missing) {
            xml.writeEmptyElement("blank");
            xml.writeAttribute("length", QString::number(clip.duration));
        } else {
            xml.writeEmptyElement("entry");
            xml.writeAttribute("producer", prefix + QString::number(i));
            xml.writeAttribute("in", QString::number(clip.sourceIn));
            xml.writeAttribute("out", QString::number(clip.sourceIn + clip.duration - 1));
        }
        cursor = clip.start + clip.duration;
    }
    xml.writeEndElement();
}
bool validNumber(const QJsonValue &v, int lower, int upper) {
    if (!v.isDouble()) return false;
    double x = v.toDouble();
    return x >= lower && x <= upper && x == static_cast<int>(x);
}
} // namespace

bool MltProjectWriter::write(const QJsonObject &project, const QString &outputXml, QString *error) {
    const auto fail = [error](const QString &why) {
        if (error) *error = why;
        return false;
    };
    if (project.value("projectVersion").toString() != "0.1.0")
        return fail("Versão do projeto não suportada.");
    const QJsonObject video = project.value("video").toObject();
    const QJsonObject fps = video.value("fps").toObject();
    if (!validNumber(video.value("width"), 64, 7680)
        || !validNumber(video.value("height"), 64, 4320)
        || !validNumber(fps.value("num"), 1, 240000)
        || !validNumber(fps.value("den"), 1, 1001)
        || !project.value("clips").isArray())
        return fail("Perfil de vídeo ou clipes inválidos.");

    QMap<int, QVector<Clip>> videoTracks;
    QMap<int, QVector<Clip>> audioTracks;
    const auto items = project.value("clips").toArray();
    if (items.isEmpty() || items.size() > 10000)
        return fail("Projeto sem clipes ou grande demais.");
    int lastFrame = 0;
    for (const auto &item : items) {
        const QJsonObject obj = item.toObject();
        Clip clip;
        clip.type = obj.value("type").toString();
        if (clip.type != "video" && clip.type != "image" && clip.type != "audio"
            && clip.type != "text")
            return fail("Exportação inicial ainda não suporta: " + clip.type + ". Use vídeo, imagem, texto ou áudio.");
        if (!validNumber(obj.value("track"), 0, 256)
            || !validNumber(obj.value("timelineStartFrame"), 0, 5000000)
            || !validNumber(obj.value("durationFrames"), 1, 5000000))
            return fail("Tempo ou faixa inválida em algum clipe.");
        clip.track = obj.value("track").toInt();
        clip.start = obj.value("timelineStartFrame").toInt();
        clip.duration = obj.value("durationFrames").toInt();
        if (obj.contains("sourceInFrame")) {
            if (clip.type == "text" || !validNumber(obj.value("sourceInFrame"), 0, 5000000))
                return fail("Ponto inicial da mídia inválido.");
            clip.sourceIn = obj.value("sourceInFrame").toInt();
        }
        if (qint64(clip.sourceIn) + clip.duration > 5000000)
            return fail("Intervalo de mídia excede limite permitido.");
        if (clip.start > 5000000 - clip.duration)
            return fail("Timeline excede limite permitido.");
        if (obj.contains("gainDb")) {
            if (clip.type != "audio" || !validNumber(obj.value("gainDb"), -60, 12))
                return fail("Ganho inválido; use -60 a +12 dB em clipe de áudio.");
            clip.gainDb = obj.value("gainDb").toInt();
        }
        clip.missing = obj.value("status").toString() == "missing";
        if (clip.type == "text") {
            clip.missing = false;
            clip.text = obj.value("text").toString();
            if (clip.text.trimmed().isEmpty() || clip.text.size() > 4000)
                return fail("Clipe de texto vazio ou longo demais.");
            const auto style = obj.value("style").toObject();
            if (style.contains("fontSize")) {
                if (!validNumber(style.value("fontSize"), 8, 240))
                    return fail("Tamanho de fonte inválido.");
                clip.fontSize = style.value("fontSize").toInt();
            }
            if (style.contains("color")) {
                clip.color = style.value("color").toString();
                if (!QRegularExpression("^#[0-9a-fA-F]{6}$").match(clip.color).hasMatch())
                    return fail("Cor do texto inválida; use #RRGGBB.");
            }
            const auto animation = obj.value("animation").toObject();
            if (!animation.isEmpty()) {
                if (animation.value("preset").toString() != "fade-in"
                    || !validNumber(animation.value("durationFrames"), 2, clip.duration))
                    return fail("Animação de texto não suportada; somente fade-in com duração válida.");
                clip.fadeFrames = animation.value("durationFrames").toInt();
            }
        } else if (!clip.missing) {
            clip.file = obj.value("resolvedPath").toString();
            if (clip.file.isEmpty() || !QFileInfo(clip.file).isFile())
                return fail("Arquivo de mídia não encontrado: " + obj.value("id").toString());
        }
        if (clip.type == "audio")
            audioTracks[clip.track].append(clip);
        else
            videoTracks[clip.track].append(clip);
        lastFrame = std::max(lastFrame, clip.start + clip.duration);
    }
    if (lastFrame < 1 || lastFrame > 5000000)
        return fail("Duração inválida.");
    auto sortAndCheck = [&fail](QMap<int, QVector<Clip>> &groups) {
        for (auto it = groups.begin(); it != groups.end(); ++it) {
            auto &clips = it.value();
            std::sort(clips.begin(), clips.end(), [](const Clip &a, const Clip &b) {
                return a.start < b.start;
            });
            int end = 0;
            for (const auto &clip : clips) {
                if (clip.start < end)
                    return fail("Dois clipes se sobrepõem na mesma faixa. Mova um deles antes de exportar.");
                end = clip.start + clip.duration;
            }
        }
        return true;
    };
    if (!sortAndCheck(videoTracks) || !sortAndCheck(audioTracks))
        return false;
    if (videoTracks.size() + audioTracks.size() > 128)
        return fail("Faixas demais para o exportador inicial.");

    QSaveFile file(outputXml);
    if (!file.open(QIODevice::WriteOnly))
        return fail("Não foi possível criar o projeto MLT temporário.");
    QXmlStreamWriter xml(&file);
    xml.setAutoFormatting(true);
    xml.writeStartDocument();
    xml.writeStartElement("mlt");
    xml.writeAttribute("producer", "main");
    xml.writeAttribute("root", QDir::fromNativeSeparators(QFileInfo(outputXml).absolutePath()));
    xml.writeEmptyElement("profile");
    xml.writeAttribute("description", "AutoMake exported timeline");
    xml.writeAttribute("width", QString::number(video.value("width").toInt()));
    xml.writeAttribute("height", QString::number(video.value("height").toInt()));
    xml.writeAttribute("progressive", "1");
    xml.writeAttribute("sample_aspect_num", "1");
    xml.writeAttribute("sample_aspect_den", "1");
    xml.writeAttribute("display_aspect_num", QString::number(video.value("width").toInt()));
    xml.writeAttribute("display_aspect_den", QString::number(video.value("height").toInt()));
    xml.writeAttribute("frame_rate_num", QString::number(fps.value("num").toInt()));
    xml.writeAttribute("frame_rate_den", QString::number(fps.value("den").toInt()));
    xml.writeAttribute("colorspace", "709");

    producer(xml, "background", "color", "#15171c");
    int trackIndex = 0;
    for (auto it = videoTracks.cbegin(); it != videoTracks.cend(); ++it) {
        const QString prefix = "v" + QString::number(trackIndex) + "_";
        const auto &clips = it.value();
        for (int i = 0; i < clips.size(); ++i) {
            if (!clips[i].missing) {
                if (clips[i].type == "text")
                    titleProducer(xml, prefix + QString::number(i), clips[i]);
                else
                    producer(xml, prefix + QString::number(i),
                             clips[i].type == "image" ? "qimage" : "avformat",
                             QDir::fromNativeSeparators(clips[i].file));
            }
        }
        ++trackIndex;
    }
    trackIndex = 0;
    for (auto it = audioTracks.cbegin(); it != audioTracks.cend(); ++it) {
        const QString prefix = "a" + QString::number(trackIndex) + "_";
        const auto &clips = it.value();
        for (int i = 0; i < clips.size(); ++i)
            if (!clips[i].missing) audioProducer(xml, prefix + QString::number(i), clips[i]);
        ++trackIndex;
    }

    xml.writeStartElement("playlist");
    xml.writeAttribute("id", "background_track");
    xml.writeEmptyElement("entry");
    xml.writeAttribute("producer", "background");
    xml.writeAttribute("in", "0");
    xml.writeAttribute("out", QString::number(lastFrame - 1));
    xml.writeEndElement();

    trackIndex = 0;
    for (auto it = videoTracks.cbegin(); it != videoTracks.cend(); ++it) {
        playlist(xml, "video_track_" + QString::number(trackIndex), it.value(),
                 "v" + QString::number(trackIndex) + "_");
        ++trackIndex;
    }
    trackIndex = 0;
    for (auto it = audioTracks.cbegin(); it != audioTracks.cend(); ++it) {
        playlist(xml, "audio_track_" + QString::number(trackIndex), it.value(),
                 "a" + QString::number(trackIndex) + "_");
        ++trackIndex;
    }

    xml.writeStartElement("tractor");
    xml.writeAttribute("id", "main");
    xml.writeAttribute("in", "0");
    xml.writeAttribute("out", QString::number(lastFrame - 1));
    xml.writeStartElement("multitrack");
    xml.writeEmptyElement("track");
    xml.writeAttribute("producer", "background_track");
    xml.writeAttribute("hide", "audio");
    int index = 1;
    for (int i = 0; i < videoTracks.size(); ++i) {
        xml.writeEmptyElement("track");
        xml.writeAttribute("producer", "video_track_" + QString::number(i));
        xml.writeAttribute("hide", "audio");
        ++index;
    }
    for (int i = 0; i < audioTracks.size(); ++i) {
        xml.writeEmptyElement("track");
        xml.writeAttribute("producer", "audio_track_" + QString::number(i));
        xml.writeAttribute("hide", "video");
        ++index;
    }
    xml.writeEndElement(); // multitrack

    for (int i = 0; i < videoTracks.size(); ++i) {
        xml.writeStartElement("transition");
        xml.writeAttribute("id", "blend_" + QString::number(i));
        xml.writeAttribute("in", "0");
        xml.writeAttribute("out", QString::number(lastFrame - 1));
        prop(xml, "a_track", "0");
        prop(xml, "b_track", QString::number(i + 1));
        prop(xml, "mlt_service", "qtblend");
        prop(xml, "always_active", "1");
        xml.writeEndElement();
    }
    for (int i = 0; i < audioTracks.size(); ++i) {
        xml.writeStartElement("transition");
        xml.writeAttribute("id", "mix_" + QString::number(i));
        xml.writeAttribute("in", "0");
        xml.writeAttribute("out", QString::number(lastFrame - 1));
        prop(xml, "a_track", "0");
        prop(xml, "b_track", QString::number(videoTracks.size() + i + 1));
        prop(xml, "mlt_service", "mix");
        prop(xml, "always_active", "1");
        xml.writeEndElement();
    }
    xml.writeEndElement(); // tractor
    xml.writeEndElement(); // mlt
    xml.writeEndDocument();

    if (xml.hasError() || !file.commit())
        return fail("Falha ao gravar XML MLT.");
    return true;
}
