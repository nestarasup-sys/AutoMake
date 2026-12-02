# ADR-002 — Como o AutoMake vai reproduzir vídeo e áudio na interface
**Decidido:** 02/12/2026 • **Status:** direção técnica aprovada; implementação do player pendente de teste.

## O problema atual
O exportador usa `MltProjectWriter` → `melt.exe` → MP4. O preview de `FramePreviewAdapter` chama o MLT para gerar PNG específico por quadro. Isso é útil para exatidão e testes, mas iniciar um novo processo em cada seek **não produz playback fluido nem áudio**.

## Escolha por etapas, sem descartar código validado

### Entrega A — áudio e vídeo utilizáveis rapidamente
Criar `PreviewProxyService`, mantendo o mesmo XML MLT da exportação:
- Após importar/editar, gerar **um proxy temporário de preview** 540p/720p, H.264/AAC, no diretório `cache/`, em processo assíncrono QProcess sem shell.
- Usar **Qt Multimedia `MediaPlayer` + `AudioOutput` + `VideoOutput`** no QML para play/pause/seek contínuos do proxy. Reaproveitar as dependências Qt já adotadas.
- O proxy tem identificador de revisão (hash do projeto + perfil + referências de mídia), é invalidado quando a timeline muda e nunca vira fonte da verdade do projeto.
- Exibir que o proxy está sendo preparado e manter o editor responsivo; controlar cancelamento, limites de cache, falta de espaço e erros de mídia.
- O seek via `QMediaPlayer` é em milissegundos, não garante acerto de quadro absoluto em todos os codecs. Para seleção de quadro exato, manter `FramePreviewAdapter` até a próxima fase.

**Vantagem:** reaproveita MLT para montagem e Qt para reprodução, cria experiência utilizável sem grandes alterações nativas do MLT. **Desvantagem:** demora para atualizar a prévia após uma edição longa; isso é ponte para protótipo, não solução final de baixa latência.

### Entrega B — engine de preview definitivo para o MVP/beta
- Implementar `MltPreviewEngine` em C++ sobre API MLT/MLT++ persistente: `Producer`, `Tractor`, `Consumer` e leitura de frames sem relançar executável.
- Usar callback de frames/consumer para compor vídeo, transferir buffers à thread Qt com limite de cópias/fila e apresentar em `VideoOutput`/render próprio. Gerenciar áudio por consumer sincronizado ou `QAudioSink` com relógio monotônico.
- Explorar `sdl2`, `sdl2_audio`, `qglsl`, eventos `consumer-frame-show` e `multi` apenas após prova de composição no Windows e licença de distribuição revisada. **Não presumir** que `sdl2_audio` entrega vídeo diretamente ao QML.
- A exportação fica no mesmo projeto MLT; medir sync, seek, memória, resolução e fallback CPU. Prévia proxy fica disponível se backend nativo falhar.

**Critério para substituir proxy por engine direta:** seek previsível, áudio/video sem drift por 3 min, preview/export equivalentes em clipes e textos, estabilidade de uso em vídeo de 20 min.

## Não fazer
- **Não** tocar o vídeo original via QMediaPlayer ignorando faixas, cortes e títulos: isso criaria uma prévia falsa.
- **Não** renderizar novo vídeo inteiro no caminho da UI síncrona.
- **Não** copiar toda a UI do Shotcut/Kdenlive nem trocar C++ por outro framework.
- **Não** declarar que QVideoSink sozinho fornece decoder/engine de composição: é saída/recepção de frames Qt, não substituto do MLT.

## Testes
1. Build Windows Qt Multimedia + teste de reprodução de proxy sintético com áudio, sem câmera/dispositivos especiais.
2. Ao editar um clipe, validar invalidação de proxy e reabertura com conteúdo atualizado.
3. Pausar, seek, play e reiniciar arquivo sem travar UI.
4. Comparar frames de referência renderizados pelo MLT com o vídeo do proxy; validar FFprobe, FPS e áudio.
5. Testar depois em Ryzen/Radeon real e CPU fallback.

## Fontes oficiais consultadas
- [MLT Framework — modelo producer/consumer/tractor](https://mltframework.org/docs/framework/)
- [MLT — XML](https://mltframework.org/docs/mltxml/)
- [MLT — SDL2 consumer](https://mltframework.org/plugins/ConsumerSdl2/)
- [MLT — múltiplos consumers](https://www.mltframework.org/plugins/ConsumerMulti/)
- [MLT — OpenGL e consumer-frame-show](https://www.mltframework.org/docs/opengl/)
- [Qt Multimedia — panorama](https://doc.qt.io/qt-6/qtmultimedia-index.html)
- [Qt VideoOutput](https://doc.qt.io/qt-6/qml-qtmultimedia-videooutput.html)
- [Qt QVideoSink](https://doc.qt.io/qt-6/qvideosink.html)
- [Qt QVideoFrameInput (Qt 6.8+)](https://doc.qt.io/qt-6.8/qvideoframeinput.html)

**Próxima ação exata:** inserir Qt Multimedia na compilação Windows e implementar a prova A com proxy do projeto (não vídeo-fonte isolado). A fase B começa após o player A estar reproduzindo áudio+vídeo e ter gargalos medidos.
