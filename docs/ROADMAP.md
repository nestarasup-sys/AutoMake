# Roteiro do AutoMake

## NOVO PLANO EXECUTIVO — 02/12/2026

**Meta de verdade:** baixar AutoMake no Windows 11, importar roteiro JSON, relinkar mídia, editar timeline, assistir com áudio e exportar MP4, sem comandos técnicos.

- [Plano de entrega até v1.0](PLANO_ENTREGA_AUTOMAKE.md)
- [GitHub/ChatGPT: pesquisa e uso](GITHUB_E_CHATGPT_PARA_AUTOMAKE.md)
- [Gates de aceite](../planning/marcos.json); [CI de saúde 46842363475](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363475): 6/23 com evidência; release 1.0 BLOQUEADA
- [52 testes Python aprovados](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363365), em Windows e Linux
- [Licença MIT própria](../LICENSE) e [decisão técnica](ADR-001-ARQUITETURA-E-LICENCA.md); dependências externas mantêm próprias licenças
- Issues: [#7 playback](https://github.com/nestarasup-sys/AutoMake/issues/7), [#8 relink Qt](https://github.com/nestarasup-sys/AutoMake/issues/8), [#9 documentário real](https://github.com/nestarasup-sys/AutoMake/issues/9), [#10 pacote Windows](https://github.com/nestarasup-sys/AutoMake/issues/10) e [#11 export 1080p](https://github.com/nestarasup-sys/AutoMake/issues/11).

**Prioridade P0 imediatamente a seguir:** playback contínuo com áudio sincronizado e seek rápido. Fazer uma issue/entrega por vez, provar com CI Windows e teste manual da interface. Não declarar software pronto só com protótipo e vídeo sintético.


**Status:** protótipo com export MP4 e preview estático por quadro integrados via processo MLT externo; sem playback contínuo.

- [x] Especificação arquitetural inicial
- [x] Importador JSON de referência e exemplos
- [x] Protótipo de interface C++/Qt/QML
- [x] Testes unitários do importador
- [x] Workflow GitHub Actions (execução no GitHub a verificar)
- [x] Compilação e smoke test de Qt/MSVC no CI Windows (teste manual no PC ainda pendente)
- [ ] Spike MLT para reprodução, seek, faixas, áudio e exportação MP4
- [ ] Benchmark libopenshot como concorrente/alternativa ao MLT
- [ ] Completar/validar manualmente timeline arrastável (arrasto horizontal, mover/aparar por botões, excluir e undo/redo implementados)
- [ ] Autosave periódico e recuperação (gravação atômica a cada edição básica já implementada)
- [ ] Catálogo de mídias SQLite, miniaturas, proxies e relink
- [ ] Completar texto, gráficos, transições e keyframes 2D (QText básico e fade-in já implementados/testados)
- [ ] Narração local e sincronização com cenas
- [ ] 3D com modelos externos e Blender
- [ ] GPU AMD, renderização e instalador
- [ ] Revisão de licenças e testes de qualidade

## Aceite do motor de vídeo

1. Exibir duas faixas simultâneas e reproduzir uma trilha de áudio.
2. Seeking consistente a 24/30/60 FPS.
3. Exportar MP4 com duração e sincronização corretas.
4. Salvar e reabrir o mesmo projeto sem deslocar frames.
5. Compilar de forma reproduzível no Windows 11 x64.

A integração com libopenshot/MLT só será declarada concluída após os testes.

## Avanço de implementação

- [x] Ferramenta CLI para reconectar arquivos ausentes sem deslocar clipes
- [x] Quatro testes para relink e segurança, totalizando 13 testes locais
- [ ] Integrar o relink ao painel de mídias da interface Qt
- [x] Validar build e smoke test headless do Qt no GitHub Actions Windows

## Reaproveitamento de bibliotecas existentes

- [x] Pesquisar projetos open source e confirmar licenças principais
- [x] Selecionar MLT v7.42.0 para primeiro teste, libopenshot v1.1.1 como alternativa
- [x] Criar script de checkout dos códigos oficiais no Windows
- [x] Verificar downloads dos dois motores via GitHub Actions
- [ ] Compilar dependências completas e integrar primeiro motor com `VideoEngineAdapter`
- [ ] Testar vídeo, seek, transições e export MP4 em Windows
- [ ] Criar integração opcional de gráficos com Manim e narração Windows SAPI

## Biblioteca e sucessão (02/12/2026)

- [x] Criar `AGENTS.md` e `handoff/CONTEXTO_SUCESSAO.md` com prompt para próximo chat
- [x] Pesquisar e fixar 22 repositórios com SHAs em `deps/dependencies.lock.json`
- [x] Criar gerenciador de download seguro e testes do catálogo
- [x] Criar CI que baixa grupos de fontes e gera ZIPs temporários
- [x] Confirmar sucesso de todos os grupos no GitHub Actions: 21 fontes, quatro pacotes por 7 dias
- [x] Testar motor MLT externo no Windows: MP4 básico + composição de 2 faixas e áudio
- [ ] Integrar motor MLT ao aplicativo AutoMake e validar preview/export reais

## Marco de integração C++/Qt/MLT (02/12/2026)

- [x] Render MP4 pelo próprio AutoMake.exe com 2 faixas e áudio; 90 quadros em 3,008s via [CI 46836689757](https://github.com/nestarasup-sys/AutoMake/actions/runs/46836689757)
- [x] Edição de clipes com movimento, trim, exclusão, undo/redo e salvamento automático em cada edição
- [x] Teste integrado Windows com mover quadro 30->25, undo, redo, reabertura e export MP4: [CI 46837310603](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837310603)
- [x] Smoke UI e empacotamento [CI Qt 46837305710](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837305710)
- [ ] Visualização ao vivo e seeking em quadros com o motor real
- [ ] Arrastar, soltar e editar com mouse diretamente na timeline
- [ ] Exportar textos, gráficos e animações 2D/3D conforme roteiro

## Fechamento CI da correção FPS — 02/12/2026

A última revisão da branch `main` inclui `ProjectController.frameStep`: os botões de deslocar/aparar **1 segundo** agora usam a taxa racional de frames do projeto (24/30/60 etc.) e não mais 30 quadros fixos. Foram verificados dois workflows Windows na mesma revisão:

- [QT Windows 46837970975](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837970975) — compilação MSVC/Qt6, smoke de abertura QML e pacote portátil `AutoMake-Windows-prototipo` **aprovados**, artefato temporário até 16/12/2026.
- [Exportação MLT 46837971066](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837971066) — C++/Qt, teste edição/undo/redo/reabertura e export MP4 com vídeo/áudio **aprovados**, artefato temporário até 09/12/2026.

O próximo desenvolvimento é a [issue #5 — preview/seek por frames](https://github.com/nestarasup-sys/AutoMake/issues/5), seguida de arrastar-e-soltar na timeline e renderização de gráficos/textos/3D. O backend permanece dependente do `melt.exe` externo escolhido pelo usuário e não foi testado na GPU AMD física.

### Marcos adicionais desta rodada

- [x] Auditoria dos 47 arquivos anteriores com rastreamento de riscos
- [x] Preview real por quadro via MLT: CI Windows 46839275588
- [x] Timeline Qt Quick gráfica com faixas e arrasto horizontal implementado; teste manual pendente
- [x] Título básico qtext + fade-in no XML MLT, imagem diferente ao aparecer texto: CI 46839867684
- [x] Narrador importado automático em Python e C++ (sem duplicação, com placeholder): CI 46840469465
- [x] JSON Schema com testes usando pacote MIT, 47 testes no CI 46840707890
- [ ] Player contínuo com áudio, seeking eficiente, alças de trim, shapes/infográficos e keyframes completos
