# AutoMake

## Fechamento da rodada — 02/12/2026

- PR #16 mergeada em [0a6b5954](https://github.com/nestarasup-sys/AutoMake/commit/0a6b5954f499129d39072a615d25cdbdaf7bc836): recuperação de revisão anterior, proteção contra reimportação e alteração externa; [CI integrado 46859309562](https://github.com/nestarasup-sys/AutoMake/actions/runs/46859309562) e build Windows 46859309731 aprovados. Backup de uma revisão, teste de interrupção abrupta e diálogo manual ainda necessários.
- PR #17 mergeada em [bbe8e83a](https://github.com/nestarasup-sys/AutoMake/commit/bbe8e83a6e7bbd97edbb6e9eb5c3b28c100d5555): [CI 46858393080](https://github.com/nestarasup-sys/AutoMake/actions/runs/46858393080) aprovou reprodução contínua 180 s; 5400 frames, 8438 buffers, 180007854 us de áudio, relógio 180211 ms, posição final 180010 ms. Timestamps finais vídeo 180000000 us e áudio 180010666 us. Não prova som audível em hardware real.
- **9/23 gates comprovados**: backup/recuperação e preview longo agora marcados com evidência. Gate de áudio sincronizado em uso real permanece pendente. A PR #18 de pacote isolado segue em validação no CI 46859579027; não publicar como release estável.
- Próxima ação: conferir pacote isolado, revalidar/mergear #18, gerar prévia da main completa e realizar teste manual em Windows real, áudio/relink/arrasto/documentário com narração humana. Distribuição legal do runtime MLT ainda pendente.


## Rodada atual — player aprovado, divisão e títulos integrados (02/12/2026)

**Visão de produto:** IA externa gera JSON, AutoMake cria projeto editável de documentário; não reduzir o produto a um editor manual.

- **Player curto aprovado:** [CI 46854606796](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854606796) preparou proxy pelo exportador compartilhado, executou play/pause/seek/retomada, observou 32 quadros e 48 buffers de áudio; runner sem dispositivo físico. Integrações subsequentes também passaram. O teste comprova decodificação, não som audível ou sincronismo perceptual prolongado. Proxy atualmente usa resolução do projeto; regenerar após edição.
- **PR #15 mergeada** em [2889b95c](https://github.com/nestarasup-sys/AutoMake/commit/2889b95c2e3fd8713d671adfa4f472fe7cad5267): exportação segura, recusa de dois destinos existentes, hashes intactos e staging limpo [46854750243](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854750243). CI da main após merge [46857724348](https://github.com/nestarasup-sys/AutoMake/actions/runs/46857724348) aprovado.
- **PR #13 mergeada** em [0fdf9763](https://github.com/nestarasup-sys/AutoMake/commit/0fdf9763bd1baf67c0089d19993270ebd79d53e1): divisão no cursor, sourceInFrame, continuidade visual e render; [CI 46857827517](https://github.com/nestarasup-sys/AutoMake/actions/runs/46857827517) e [main 46858448133](https://github.com/nestarasup-sys/AutoMake/actions/runs/46858448133) aprovados.
- **PR #14 mergeada** em [aee95d85](https://github.com/nestarasup-sys/AutoMake/commit/aee95d85bf209e535530c0fbf6f591b8c34de286): título editável, cor, fonte e fade-in, undo/redo. [CI 46858591832](https://github.com/nestarasup-sys/AutoMake/actions/runs/46858591832) e [main 46859167402](https://github.com/nestarasup-sys/AutoMake/actions/runs/46859167402) aprovados, incluindo divisão e reprodução. Diálogos/arrasto ainda exigem teste manual.
- **Contrato da IA** publicado na main em [6ec94341](https://github.com/nestarasup-sys/AutoMake/commit/6ec943414d0c1ff04961d6e44dff89134b0c985c): `schemas/automake-render-capabilities-v1.json`, `tools/automake_preflight.py`, `prompts/GERAR_ROTEIRO_AUTOMAKE.md`, `examples/peixes-renderizavel.json`. Distingue campos executáveis de 2D/3D/transform ainda planejados; não executa roteiro e não verifica codecs. 65 testes Python [46859082261](https://github.com/nestarasup-sys/AutoMake/actions/runs/46859082261) e CodeQL [46859082258](https://github.com/nestarasup-sys/AutoMake/actions/runs/46859082258) aprovados.
- **PR #16 recuperação**: recusa importação em pasta não vazia, backup de uma revisão anterior por QSaveFile antes de editar, detecção de alteração externa, recuperar em arquivo novo. [CI inicial 46858052637](https://github.com/nestarasup-sys/AutoMake/actions/runs/46858052637) aprovado. Sincronizada após PRs #13/#14 e preflight no commit dd471238; [novo CI 46859309562](https://github.com/nestarasup-sys/AutoMake/actions/runs/46859309562) em validação. Não mergeada na consulta. Primeira importação usa criação exclusiva (não é atômica no caso de crash); não é backup ilimitado nem proteção de disco.
- **PR #17 reprodução de 180s**: teste completo em Qt com relógio, EndOfMedia, frames válidos, áudio decodificado e timestamps quando disponíveis. [CI 46858393080](https://github.com/nestarasup-sys/AutoMake/actions/runs/46858393080) ainda executando caso 30 FPS / 180s na consulta; 24/60 FPS passaram. Não concluir gate longo por conjectura.
- **PR #18 prévia portátil**: demo sintética 6s + instruções + inventário SHA256 de DLLs/EXEs + smoke sem Qt de desenvolvimento. [Primeiro CI 46858812976](https://github.com/nestarasup-sys/AutoMake/actions/runs/46858812976) falhou no timeout de inicialização do EXE implantado; logs do deploy mostram qwindows, mas não qoffscreen. [Correção ebee7bf5](https://github.com/nestarasup-sys/AutoMake/commit/ebee7bf57bdbb60517ec9774f331370f8f89e5a6) inclui qoffscreen, qt.conf relativo e logs de timeout. [Novo CI 46859579027](https://github.com/nestarasup-sys/AutoMake/actions/runs/46859579027) em validação. Não afirmar novo pacote pronto. MLT externo, auditoria de licenças e Windows 11 limpo pendentes.

**Gates canônicos permanecem 7/23** até evidências suficientes para sincronismo, preview longo, recuperação integrada, relink e edição manual. Não alterar critérios para inflar progresso. Próximo: finalizar integração #16, confirmar #17 e #18, resolver falhas, gerar prévia com demo a partir da main atual e conduzir teste manual de uso real.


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


## Última verificação prática da entrega — 02/12/2026

**Prévia Windows real publicada pelo CI:** [execução 46842605620](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842605620) **aprovada**, 52 testes Python + compilação Qt/MSVC + smoke de GUI + ZIP portátil `AutoMake-preview-Windows`, ~35 MB, com SHA256SUMS e aviso de dependências. O artefato expira em **16/12/2026**. **Não** contém runtime MLT, não é beta nem release 1.0.

Plano definitivo: [execução até v1.0](docs/PLANO_ENTREGA_AUTOMAKE.md), [gates verificáveis](planning/marcos.json), [ADR playback](docs/ADR-002-PLAYER-PREVIEW.md). CI de gates [46842363475](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363475) aprovado; F0 3/3, F1 2/5, F2 1/5, F3 0/5, F4 0/5. **Próximo trabalho técnico exato:** [#7 playback com áudio](https://github.com/nestarasup-sys/AutoMake/issues/7), seguido de relink GUI e documentário de 3 minutos. Status de CodeQL Python deve ser conferido no [Actions](https://github.com/nestarasup-sys/AutoMake/actions), não presumido.


## NOVO PLANO EXECUTIVO — 02/12/2026

**Meta de verdade:** baixar AutoMake no Windows 11, importar roteiro JSON, relinkar mídia, editar timeline, assistir com áudio e exportar MP4, sem comandos técnicos.

- [Plano de entrega até v1.0](docs/PLANO_ENTREGA_AUTOMAKE.md)
- [GitHub/ChatGPT: pesquisa e uso](docs/GITHUB_E_CHATGPT_PARA_AUTOMAKE.md)
- [Gates de aceite](planning/marcos.json); [CI de saúde 46842363475](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363475): 6/23 com evidência; release 1.0 BLOQUEADA
- [52 testes Python aprovados](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363365), em Windows e Linux
- [Licença MIT própria](LICENSE) e [decisão técnica](docs/ADR-001-ARQUITETURA-E-LICENCA.md); dependências externas mantêm próprias licenças
- Issues: [#7 playback](https://github.com/nestarasup-sys/AutoMake/issues/7), [#8 relink Qt](https://github.com/nestarasup-sys/AutoMake/issues/8), [#9 documentário real](https://github.com/nestarasup-sys/AutoMake/issues/9), [#10 pacote Windows](https://github.com/nestarasup-sys/AutoMake/issues/10) e [#11 export 1080p](https://github.com/nestarasup-sys/AutoMake/issues/11).

**Prioridade P0 imediatamente a seguir:** playback contínuo com áudio sincronizado e seek rápido. Fazer uma issue/entrega por vez, provar com CI Windows e teste manual da interface. Não declarar software pronto só com protótipo e vídeo sintético.


Editor de vídeo automatizado por instruções JSON, com projeto editável e foco inicial em **Windows 11 / AMD Ryzen + Radeon**.

> **Status atual: protótipo em desenvolvimento.** A UI Qt/C++ já compila, e **exportação MP4 experimental pelo próprio AutoMake.exe foi comprovada no CI Windows** com áudio e vídeo. Agora há preview por quadro, título básico no MLT e arrasto horizontal implementado na timeline. Reprodução contínua, animações avançadas e 3D ainda faltam; o arrasto requer teste manual.

## Situação verificada em 02/12/2026 — auditoria e integração de documentários

- Auditoria de **47 arquivos anteriores** com inventário de riscos e prioridades: [relatório integral](docs/AUDITORIA-INTEGRAL-2026-12-02.md). O repositório já cresceu após a auditoria.
- **Preview por quadro MLT + timeline gráfica:** `FramePreviewAdapter` solicita PNGs de uma composição real, `TimelinePanel.qml` mostra faixas, cursor, zoom e arrasto horizontal de clipes com `shiftClip`. O [CI Windows 46839275588](https://github.com/nestarasup-sys/AutoMake/actions/runs/46839275588) comprovou quadros 0 e 45 diferentes, ambos 640×360, e export MP4. A compilação/smoke da interface passou no [CI 46839237898](https://github.com/nestarasup-sys/AutoMake/actions/runs/46839237898). **Arrastar com mouse ainda requer validação manual. Não há playback contínuo com áudio.**
- **Texto no vídeo:** o produtor `qtext` do MLT agora traduz `type:"text"` com cor, fonte e propriedade de animação `fade-in`. O [CI 46839867684](https://github.com/nestarasup-sys/AutoMake/actions/runs/46839867684) verificou PNG com título no quadro 20 e MP4 final com vídeo/áudio. A fluidez do fade-in não foi medida visualmente.
- **Narração importada:** Python e C++ criam automaticamente clipe de áudio a partir de `narration.assetId`, sem duplicar voz explícita. O [CI 46840469465](https://github.com/nestarasup-sys/AutoMake/actions/runs/46840469465) importou o exemplo Peixes desaparecidos pelo aplicativo C++, conferiu 4 clipes/3 avisos e exportou o roteiro com placeholders.
- **Schema:** uso opcional de `jsonschema==4.26.0` MIT só no CI; [47 testes Python aprovados](https://github.com/nestarasup-sys/AutoMake/actions/runs/46840707890), Python 3.11/3.13, Windows/Linux. A aplicação continua offline e o importador não precisa dessa biblioteca para funcionar.
- **Ainda falta:** tocar vídeo/áudio em tempo real dentro do editor; acabamento do arraste e trim por alças, transições, gráficos/shape, câmera 3D, TTS local, aceleração AMD real, auditoria de licenças e instalador distribuível.

**Próximos passos reais:** desenvolver playback/seek eficiente sem iniciar novo processo MLT a cada quadro; validar drag com mouse num PC Windows; criar shapes/gráficos animados e posicionamento de texto; melhorar sincronismo da narração e editor de legendas; endurecer schema e validação C++/Python.

## Objetivo

Você escreve um roteiro, uma IA gera um arquivo JSON declarativo e o AutoMake importa o arquivo, localiza vídeos/imagens/áudios nas pastas escolhidas, monta cenas e deixa cada elemento editável. Mídias ausentes **não são substituídas automaticamente**: permanecem como espaços na timeline com aviso.

## Código

- `app/`: protótipo C++20 + Qt 6/QML com tela inicial, temas claro/escuro e visualização dos clipes.
- `tools/automake_import.py`: importador Python de referência (biblioteca padrão).
- `schemas/`: contrato JSON v1 inicial.
- `examples/`: roteiro demonstrativo "Peixes desaparecidos".
- `tests/`: testes de importação e segurança.
- `.github/workflows/`: testes automáticos Python no GitHub Actions.
- `docs/`: plano técnico, status e instruções de desenvolvimento.

## Testar o importador

```bash
python -m unittest discover -s tests -v
python tools/automake_import.py examples/peixes-desaparecidos.json --media-dir examples --output-dir AutoMakeProjects/Demo
```

O projeto importado será salvo como `AutoMakeProjects/Demo/project.automake.json`, com avisos quando arquivos de mídia não forem encontrados.

## Construção Qt (compilação CI Windows validada, teste no PC do usuário pendente)

Requisitos: MSVC C++20, CMake 3.21+, Qt 6.5+ (Core, Gui, Qml, Quick, Quick Controls 2).

```powershell
cmake -S app -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH="C:/Qt/6.8.3/msvc2022_64"
cmake --build build --config Release
```

O caminho do Qt deve ser ajustado à instalação local. O motor MLT é o primeiro candidato a ser integrado; libopenshot será o concorrente/alternativa. Ambos ainda precisam de provas de renderização.

## Estado e próximos passos

Veja [ROADMAP](docs/ROADMAP.md) e [STATUS](docs/STATUS.md).

## Licença

Código original sob [licença MIT](LICENSE). As dependências (Qt, FFmpeg, libopenshot, Blender, vozes) terão licenças analisadas antes da distribuição de binários.

## Reconectar mídias ausentes (CLI de referência)

Após importar, se os arquivos ainda não estiverem disponíveis, é possível procurá-los **apenas em uma pasta autorizada**, pelo mesmo nome/caminho declarado no JSON. Isso preserva os clipes e os quadros da timeline:

```bash
python tools/automake_relink.py AutoMakeProjects/Demo/project.automake.json --media-dir ./meus-arquivos
```

O relink atual é uma ferramenta Python, não uma opção integrada à interface gráfica. Consulte `tests/test_relink.py` para testes e limitações.

## Arquitetura e compilação

- [Arquitetura técnica](docs/ARCHITECTURE.md)
- [Compilar e testar no Windows 11](docs/BUILD_WINDOWS.md)
- [GitHub Actions](https://github.com/nestarasup-sys/AutoMake/actions)

O primeiro build do Qt no Windows 2022 **e o teste automatizado de inicialização QML passaram**. O workflow também gerou um pacote portátil de **protótipo** para Windows. Não há player nem exportação de vídeo.

### Prévia Windows gerada pelo GitHub Actions

A [execução Qt de 02/12/2026](https://github.com/nestarasup-sys/AutoMake/actions/runs/46831249087) terminou com sucesso e publicou **AutoMake-Windows-prototipo** em *Artifacts*. É um ZIP temporário, com duração de 14 dias (até 16/12/2026). Baixe e extraia a pasta inteira. Ele abre a interface inicial, mas **não edita/renderiza vídeos**.

## Bibliotecas comunitárias selecionadas (02/12/2026)

Em vez de recriar um editor inteiro, vamos reutilizar motores prontos. Veja [seleção de bibliotecas open source](docs/COMPONENTES-COMUNIDADE.md).

O [workflow de download Windows](https://github.com/nestarasup-sys/AutoMake/actions/runs/46832724386) verificou com sucesso os checkouts de **MLT v7.42.0** e **libopenshot v1.1.1**. **Não foram compilados nem integrados ao AutoMake ainda.** MLT é agora o primeiro candidato para prova de conceito de reprodução/exportação, com libopenshot como concorrente.

Com Git instalado no Windows, pode-se baixar o código oficial (sem compilá-lo):

```powershell
.\scripts\obter-componentes.ps1 -Componente mlt
.\scripts\obter-componentes.ps1 -Componente libopenshot
```

O script coloca os repositórios em `external/` e preserva suas respectivas licenças; os clones não são enviados para o GitHub do AutoMake.

## Continuidade entre chats e reutilização da comunidade

**Leia primeiro:** [AGENTS.md](AGENTS.md) e [handoff/CONTEXTO_SUCESSAO.md](handoff/CONTEXTO_SUCESSAO.md), com prompt completo de sucessão. Mantenha esses arquivos atualizados após cada entrega.

O [catálogo versionado de 22 fontes](deps/dependencies.lock.json) possui refs e commits fixados, em grupos `core`, `media`, `graphics`, `ai` e uma ferramenta 3D pesada excluída por padrão. [Guia de dependências e licenças](docs/DEPENDENCIAS-E-REUSO.md) e [GitHub Actions de downloads](.github/workflows/dependency-bundles.yml).

Para conferir ou baixar as fontes **sem executar nem integrar os códigos**:

```powershell
python tools/manage_dependencies.py validate
python tools/manage_dependencies.py list
python tools/manage_dependencies.py download --group core --destination external
```

`external/` é ignorado pelo Git. Pacotes temporários de código-fonte podem ser baixados na guia [Actions](https://github.com/nestarasup-sys/AutoMake/actions) **somente após a execução terminar com sucesso**. Licenças do upstream permanecem aplicáveis.

## Marcos verificados de 02/12/2026

- [Catálogo `deps/dependencies.lock.json`](deps/dependencies.lock.json) com 22 ferramentas e pins de commit SHA.
- [GitHub Actions — 21 fontes baixadas em quatro pacotes](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834017139), disponíveis em *Artifacts* até 09/12/2026; Blender excluído do clone automático por volume. Os pacotes são apenas **código-fonte** e não bibliotecas incorporadas ao programa.
- [GitHub Actions — render MLT de duas faixas de vídeo + uma faixa WAV](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834728409), MP4 gerado com sucesso e trilhas `video`/`audio` confirmadas pelo `ffprobe`. É uma prova com motor externo, **não** exportação dentro da interface AutoMake.
- **36 testes Python passaram** no CI Windows/Linux, além da compilação e smoke test da UI Qt no Windows.
- [Guia de composição MLT](docs/MLT_POC.md) e [inventário de dependências](docs/DEPENDENCIAS-E-REUSO.md).

Para retomar em outro chat, leia [AGENTS.md](AGENTS.md) e [CONTEXTO_SUCESSAO.md](handoff/CONTEXTO_SUCESSAO.md). A prioridade técnica é implementar `VideoEngineAdapter` e conectar MLT ao Qt.

## Exportação MP4 pelo aplicativo (marco de 02/12/2026)

O [CI Windows 46836689757](https://github.com/nestarasup-sys/AutoMake/actions/runs/46836689757) aprovou a compilação nativa, conversão `project.automake.json` -> XML MLT, execução `melt.exe` pelo próprio `AutoMake.exe` e export MP4 com vídeo e áudio (90 quadros em 3,008 segundos). [Instruções e limitações](docs/EXPORTACAO-MLT-APP.md).

Os controles básicos de edição (mover/aparar/excluir/desfazer/refazer) já estão no código QML/C++ e sua persistência **passou no [CI 46837310603](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837310603)**; **a timeline ainda não é arrastável**. Não é software de edição finalizado.

### Versão compilada com edição básica

A [execução Qt Windows 46837305710](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837305710) passou na compilação e no smoke de abertura e publicou o ZIP `AutoMake-Windows-prototipo` (até 16/12/2026). O [teste integrado de edição + render 46837310603](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837310603) aprovou edição/undo/redo/reabertura e MP4 com áudio. A interface exige um `melt.exe` separado escolhido pelo usuário para renderizar. **Sem preview contínuo e sem drag/drop ainda.**

### Continuação planejada depois desta entrega

A [issue #5 — Player de preview e seeking](https://github.com/nestarasup-sys/AutoMake/issues/5) detalha a próxima implementação, baseada na exportação que já funciona. Também foi corrigido nos controles QML o passo de 1 segundo para usar o FPS racional de cada projeto, em vez de fixar 30 quadros; confirmar CI Windows da revisão em https://github.com/nestarasup-sys/AutoMake/actions antes de declarar essa última correção aprovada. Priorizar preview de vídeo e áudio, playhead, seeking preciso e, depois, drag-and-drop da timeline; manter `project.automake.json` como fonte editável e preservar placeholders.

## Fechamento CI da correção FPS — 02/12/2026

A última revisão da branch `main` inclui `ProjectController.frameStep`: os botões de deslocar/aparar **1 segundo** agora usam a taxa racional de frames do projeto (24/30/60 etc.) e não mais 30 quadros fixos. Foram verificados dois workflows Windows na mesma revisão:

- [QT Windows 46837970975](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837970975) — compilação MSVC/Qt6, smoke de abertura QML e pacote portátil `AutoMake-Windows-prototipo` **aprovados**, artefato temporário até 16/12/2026.
- [Exportação MLT 46837971066](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837971066) — C++/Qt, teste edição/undo/redo/reabertura e export MP4 com vídeo/áudio **aprovados**, artefato temporário até 09/12/2026.

O próximo desenvolvimento é a [issue #5 — preview/seek por frames](https://github.com/nestarasup-sys/AutoMake/issues/5), seguida de arrastar-e-soltar na timeline e renderização de gráficos/textos/3D. O backend permanece dependente do `melt.exe` externo escolhido pelo usuário e não foi testado na GPU AMD física.
