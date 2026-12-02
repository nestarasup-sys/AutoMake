# ADR-002 — Como o AutoMake vai reproduzir vídeo e áudio na interface

## Diagnóstico final desta rodada — preview e PRs

- [CI 46853386834](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853386834) falhou no playback após todos os passos de exportação aprovados. Logs: estágio 0, posição 0, NoMedia, nenhum quadro/buffer, status "Preparando prévia da montagem completa...". O runner não tem dispositivo de áudio, mas o teste nem chegou à fase de decodificação. **O bloqueio observado é a preparação do proxy, não uma prova de incompatibilidade do decodificador.**
- [Commit 556c5851](https://github.com/nestarasup-sys/AutoMake/commit/556c58513bedd4ac14d82c11ae4532b1b16f32b0) refatora PreviewProxyService para reutilizar VideoEngineAdapter em vez de duplicar processo/parâmetros MLT. Usa resolução do projeto inicialmente, limite de cache e watchdog, mantém áudio, player e invalidação. Essa escolha sacrifica a resolução reduzida até comprovar a reprodução; a causa exata do hang anterior ainda não foi isolada. Conferir [integração 46854606796](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854606796) e [build 46854606911](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854606911).
- PR #13: teste de divisão e exportação passou novamente na branch sincronizada, Python 58 testes e build Windows aprovados. Playback compartilhado ainda impede declarar integração verde.
- PR #14: build Windows e passo específico de edição de título/hash do PNG passaram; CI 46853632506 falhou no playback compartilhado. Não mergeada.
- PR #15: build Windows e export normal passaram; os dois destinos existentes foram recusados com código 3. O teste de recusa terminou com falha no workflow sem mensagem de hash alterado; provável código negativo remanescente do PowerShell. [Commit 9a5a2798](https://github.com/nestarasup-sys/AutoMake/commit/9a5a2798d0f3e7975d705403d79ac607d963e660) exige código 3, compara hashes e sai 0 somente depois das asserções. Confirmar novo CI. Não mergeada.
- [Gates 46854235578](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854235578) aprovados após marcar 1080p: **7/23**. Não concluir gates de uso manual ou reprodução ainda.

Próxima execução: conferir o render compartilhado e o playback, ler logs se falhar, sincronizar as PRs com a correção mais recente e validar uma por vez antes de merge. Evitar aumentar escopo enquanto o caminho crítico do player e a integração estiverem bloqueados.


## Correções após resultados de CI — 02/12/2026

- [CI 46848088853](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848088853) chegou ao teste de playback (os passos anteriores, incluindo relink e edição multifaixa, foram concluídos); falhou no timeout do teste, código 53. Sem logs detalhados Qt na saída do programa GUI Windows. **Playback não aprovado.**
- [CI 46848475887](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848475887) falhou na checagem de clipes/avisos da importação dos três perfis; o executável retornou 0, mas os requisitos de mídia não foram cumpridos. Não há prova de MP4 1080p desses casos.
- [Commit 04998ec5](https://github.com/nestarasup-sys/AutoMake/commit/04998ec5030e7b6fe1c78130b6cde93ba84e3367): normaliza o caminho canônico com barras Qt e preserva a fronteira da pasta autorizada; instrumenta Qt via stderr em modo CLI; inicia reprodução quando o proxy está pronto, contabiliza buffers e frames após retomar, registra diagnóstico por segundo, mantém exigência de seek/pausa/áudio/vídeo. Permite timeout de render CLI configurável (30–1800 s; padrão 300). O teste longo usa 1200 s. Referências: [QFile](https://doc.qt.io/qt-6.8/qfile.html), [QMediaPlayer](https://doc.qt.io/qt-6.8/qmediaplayer.html).
- Novas execuções: [integração 46849308467](https://github.com/nestarasup-sys/AutoMake/actions/runs/46849308467), [1080p 46849308442](https://github.com/nestarasup-sys/AutoMake/actions/runs/46849308442), [build Windows 46849308439](https://github.com/nestarasup-sys/AutoMake/actions/runs/46849308439). **Ainda sem conclusão na consulta atual.** Não marcar os gates por conjectura.
- [PR #13](https://github.com/nestarasup-sys/AutoMake/pull/13) inclui prova mais forte de continuidade em fonte dinâmica (quadros diferentes antes da divisão, hash do quadro 75 igual após a divisão), [CI Python 46848877683](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848877683) e [build Qt 46848877671](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848877671) aprovados; integração [46848877811](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848877811) ainda deve concluir. Sincronizar a branch com as correções da main antes de integrar, sem sobrescrever alterações. 
- **Progresso canônico permanece 6/23 gates**, pois a aprovação final da reprodução, diálogo/arrasto manual, 1080p e documentário real não foi alcançada. Priorizar diagnóstico e correções; não bloquear trabalho independente esperando CI.


## Rodada de implementação em paralelo — 02/12/2026

**Visão original permanece:** IA externa gera instruções JSON e o AutoMake monta um projeto de documentário editável. A timeline é instrumento de ajuste, não substituto da automação.

- Player de proxy MLT + Qt Multimedia implementado em [d7b50fc5](https://github.com/nestarasup-sys/AutoMake/commit/d7b50fc52cd1a1c9de6744c8f109e673f796e6e1); [compilação Windows](https://github.com/nestarasup-sys/AutoMake/actions/runs/46847549400) e [pacote de prévia](https://github.com/nestarasup-sys/AutoMake/actions/runs/46847549393) aprovados. O teste integrado anterior foi cancelado pela atualização da main; a execução atual [46848088853](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848088853) valida playback, áudio decodificado, relink e export. Não afirmar aprovação de playback até conferir seus resultados.
- [9fc2f361](https://github.com/nestarasup-sys/AutoMake/commit/9fc2f361ee77b80c3adeb1595661524c01c17741): relink manual pelo nome original, atualização dos clipes que referenciam o mesmo ativo, undo/redo, arrasto horizontal e vertical, seleção, alça direita de trim e invalidação de preview estático. [Build e smoke QML aprovados](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848088847). O diálogo/arrasto por mouse ainda requer teste manual. Relink verifica leitura de imagem e extensão de áudio/vídeo, não inspeção completa do codec.
- [d501355f](https://github.com/nestarasup-sys/AutoMake/commit/d501355f85b5bb5b154125923f60c67b0aeac6b1): gerador de montagem de 180 s, seis cenas, 13 clipes, imagens procedurais e WAV de pulsos (não voz humana), aceita narração própria. Verificador H.264/AAC, 1080p, FPS, frames e duração. **[56 testes Python aprovados](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848321523)** e [CodeQL Python aprovado](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848321568).
- [Workflow 1080p](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848475887): 24/60 fps em 6 s e 30 fps em 180 s, teste CLI do aplicativo. Conferir conclusões; não equivale ao documentário produzido pela GUI com narração real.
- [PR #13](https://github.com/nestarasup-sys/AutoMake/pull/13): divisão no cursor de mídia sem animação e sourceInFrame (origem da mídia) com retrocompatibilidade, undo/redo e testes de continuidade de quadros. **Branch separada, ainda não mergeada.** Verificar CI e corrigir antes de merge.

### Regra de trabalho enquanto o CI executa
Não gastar uma rodada apenas disparando Actions e encerrando ou consultando repetidamente o mesmo job. Desenvolver a próxima tarefa independente em branch/PR enquanto o CI valida a main, sem cancelar desnecessariamente os testes por commits sucessivos. Conservar uma main verificável, commits pequenos e independentes, logs, documentação e limitações. Não confundir isso com trabalho contínuo do ChatGPT fora da sessão: workflows podem executar no GitHub; novas mudanças exigem nova ação do agente.

### Próximos bloqueios
Conferir logs reais da reprodução/relacionamento de mídias e do teste de 180 s; corrigir falhas (incluindo timeout do CLI, se ocorrer). Conferir e integrar PR #13 após aprovação. Testar no Windows real: áudio audível/sincronismo, mouse, relink e reabertura. Só então atualizar os gates. Mantêm-se pendentes distribuição legal do runtime, recuperação e hardware AMD real.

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
