# Auditoria integral do repositório — AutoMake
**Data:** 02/12/2026 · **Escopo:** branch `main`, 47 arquivos / ~233 KiB de código, testes, workflows e documentação antes do fechamento desta rodada.

## Metodologia e evidências
- Conferida a árvore Git recursiva e lidos os conteúdos de **todos os 47 arquivos** (Código C++/QML, Python, JSON, scripts PowerShell, YAML de GitHub Actions e Markdown).
- Busca automatizada por marcadores TODO/FIXME, padrões comuns de tokens/segredos e invocação de shell em cada arquivo. **Nenhuma ocorrência desses padrões foi encontrada**; isso não substitui scanner especializado ou auditoria de segurança.
- Comparados o contrato do projeto, as implementações Python e Qt, os testes e o histórico de execuções aprovadas do GitHub Actions.
- Pesquisadas documentações oficiais: [MLT Melt](https://mltframework.org/docs/melt/), [MLT XML](https://mltframework.org/docs/mltxml/), [Producer QText](https://www.mltframework.org/plugins/ProducerQtext/), [Qt Image](https://doc.qt.io/qt-6/qml-qtquick-image.html).
- **Importante:** arquivos novos podem ser publicados após esta auditoria; validar de novo a árvore e os novos workflows.

## Inventário revisado

| Área | Arquivos examinados | Função |
| --- | --- | --- |
| `app/` | CMake, UI QML e implementações Qt/C++ | Importação, edição, export MP4, preview por quadro e timeline |
| `tools/` | Importação, relink, dependências, fixture MLT e programa GUI CI | Processamento local sem serviços pagos |
| `tests/` | Unittest de importação, mídia, dependências e integração | Regressões cross-platform e preparação de mídia de teste |
| `.github/workflows/` | Qt Windows, export Qt/MLT, fontes, testes Python | Evidências repetíveis no GitHub Actions |
| `deps/` e `schemas/` | 22 pins/SHAs e JSON Schema | Reaproveitamento e contrato entre IA e aplicativo |
| `docs/`, `handoff/`, `AGENTS.md`, README | Estado, roadmap, guias e sucessão entre agentes | Continuidade técnica e decisões de produto |

## Achados prioritários

### P0 — Compatibilidade real do produto
1. **Pré-visualização:** até a revisão anterior, a interface não renderizava quadros da montagem. Nesta rodada foi criado `FramePreviewAdapter` com busca MLT para PNG por quadro, `--preview-frame` e monitor QML. **Só considerar funcional após o teste Windows de quadros 0 e 45 passar.** Ainda não equivale a playback contínuo com áudio.
2. **Timeline visual:** implementado componente `TimelinePanel.qml` com faixas, cursor e movimento horizontal via mouse, reaproveitando `shiftClip`/undo do controlador. Necessário teste manual de arrasto, scrolling e ergonomia. Não suporta ainda aparar pela alça do clipe nem crossfade.
3. **Contrato de render:** a composição MLT atualmente só aceita `video`, `image` e `audio`. O exemplo do produto usa elemento `text`, logo a exportação do exemplo é explicitamente recusada. **Próximo: produtor QText para texto estático, depois animações declarativas.**
4. **Narração raiz:** `examples/peixes-desaparecidos.json` contém `narration.assetId`, mas importadores Python e C++ não criam automaticamente um clipe de áudio da narração. Corrigir sem duplicar áudio caso a IA já coloque uma faixa de voz no roteiro; adicionar testes.

### P1 — Consistência, segurança e estabilidade
5. O JSON Schema 2020-12 documenta um subconjunto do formato, mas as regras Python e C++ não são idênticas (IDs de cena/elemento, limites e tipo de mídia). Gerar contrato mais rigoroso e testes de paridade; recusar documentos inválidos antes de alterar o projeto.
6. Os arquivos `project.automake.json` contêm `resolvedPath` local; validar de forma consistente erros, tempos e caminhos ao carregar projetos existentes. Não interpretar caminhos ou presets como comandos externos.
7. Atualmente falta modelo de `sourceInFrame` para cortes/trim real de mídia. Aparar a duração altera o fim da timeline, mas não expõe ponto inicial de fonte. Adicionar ao contrato e ao writer MLT.
8. O preview por quadro invoca um processo MLT para cada seek: serve de prova funcional, **não de player 24/60 fps contínuo**. Para playback, considerar integração ao frame consumer MLT C/C++ e/ou pipeline Qt Multimedia, com medição de latência.
9. O histórico de undo é limitado a 50 estados em memória; recuperação após falha e transações de múltiplos movimentos continuam faltando.
10. QML mantém caminho `melt.exe` configurado pelo usuário; baixar executável de origem oficial e verificar licença/código. Não executar comandos arbitrários de roteiros JSON.
11. O projeto é público sem arquivo de licença geral, e 21 bibliotecas foram **baixadas como fonte**, não embutidas. Revisar licenças de MLT/Qt/FFmpeg, modelos/vozes, FFmpeg GPL flags e codecs antes de distribuir um instalador.

### P2 — Manutenção de engenharia
12. Workflow Python e Qt estável; adicionar testes CI específicos para preview e interação de timeline; evitar assumir que smoke headless reproduz uso manual.
13. Dependências GitHub Actions são referenciadas por tags (@v4/@v5); fixar por SHA após revisar a cadeia de suprimentos, sem quebrar os workflows.
14. A documentação possui seções históricas com mensagens antigas sobre motor não integrado. `docs/STATUS.md` + handoff devem incluir seção de estado atual no topo, e marcar antigo como histórico.
15. A aceleração AMD não foi testada fisicamente; oferecer CPU fallback e verificar capacidades de codificação da GPU apenas na etapa de benchmark.

## Componentes prontos reaproveitáveis (sem clonagem indiscriminada)

- **MLT/Shotcut runtime:** exportação do AutoMake já comprovada no CI Windows; usar módulo Qt `qtext` para título estático e MLT XML para composição. A execução original foi validada no CI; integração de distribuição ainda pendente.
- **FFmpeg/FFprobe:** probe de streams, quadros e duração em tests; reutilizar para miniaturas/proxies.
- **Qt Quick:** timeline customizada, preview por `Image` com `cache:false`, comandos assíncronos via `QProcess`; não há necessidade de copiar interface de editor GPL.
- **OpenTimelineIO/Manim/Blender/whisper.cpp:** continuam extras sob demanda, não dependências do executável inicial. Inventário de SHAs em [dependencies.lock.json](../deps/dependencies.lock.json).

## Próximos critérios de aceite

1. **Preview:** montar clipes coloridos 640x360, pedir quadros 0 e 45 via `AutoMake.exe`; verificar PNGs distintos, formatos corretos e ausência de travamento.
2. **Timeline:** arrastar um clipe por frames, salvar JSON, desfazer, refazer e exportar com posição nova; inspeção manual para mouse e escala em projetos longos.
3. **Texto e voz:** suportar título básico, narração sem duplicação e render fiel no MP4 e preview.
4. **Produto:** build Windows, aceleração AMD real, editor com playback e keyframes, export 1080p/4K, licença distribuível.

## Arquivos de continuidade
- [STATUS](STATUS.md)
- [ROADMAP](ROADMAP.md)
- [AGENTS.md](../AGENTS.md)
- [Contexto de sucessão](../handoff/CONTEXTO_SUCESSAO.md)

A auditoria não declara "tudo implementado". Seu objetivo é localizar os gargalos reais e convertê-los em testes de software.

## Verificações posteriores à auditoria (02/12/2026)

A auditoria iniciou com 47 arquivos; depois foram adicionados código e testes. Os achados foram parcialmente resolvidos: preview por PNG com seeking em `FramePreviewAdapter` passou [CI 46839275588](https://github.com/nestarasup-sys/AutoMake/actions/runs/46839275588); `TimelinePanel.qml` compila mas requer teste manual de mouse; texto `qtext` aparece no PNG ([CI 46839867684](https://github.com/nestarasup-sys/AutoMake/actions/runs/46839867684)); narração `narration.assetId` funciona em Python+C++ com placeholders ([CI 46840469465](https://github.com/nestarasup-sys/AutoMake/actions/runs/46840469465)); teste formal JSON Schema com 47 testes passou ([CI 46840707890](https://github.com/nestarasup-sys/AutoMake/actions/runs/46840707890)). Itens pendentes P0/P1: playback contínuo, reprodução de narração real, drag test manual, shape/gráfico/3D, licença final.
