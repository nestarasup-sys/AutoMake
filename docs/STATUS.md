# Estado real do AutoMake

## Implementado como protótipo
- Estrutura C++20/Qt6/QML, tela inicial, temas claro/escuro, lista de projetos e visualização de clipes.
- Importação JSON em C++ (ainda sem compilação real validada).
- Importador Python com validação de IDs, tipos e caminhos, projeto editável JSON e placeholders.
- Testes automatizados Python (9 casos locais aprovados antes da publicação).
- Exemplo de documentário sobre peixes e schema inicial.
- GitHub Actions para testes do importador em Windows e Linux.

## Não implementado
- Renderização e player reais, motor libopenshot/MLT, composição de múltiplas faixas.
- Timeline drag-and-drop, undo/redo, autosave, thumbnails e indexação.
- TTS local, animações 2D/3D completas, exportação MP4, instalador Windows.
- Prova de conceito e benchmark em GPU AMD.
- Schema completo e paridade total das validações Python/C++.

## Estratégia
Prioridade 1: validar build C++/Qt e workflow de testes.
Prioridade 2: integrar libopenshot ou MLT em um adaptador com testes de reprodução/exportação.
Prioridade 3: evoluir a timeline e a importação com persistência e edição real.

Arquitetura: https://docs.google.com/document/d/1nZPJsqGHayy2Q8R7A61ArSywE0VS-GuWjg_IcJx7Arc/edit
Requisitos: https://docs.google.com/document/d/1Rf1AXiQcbN2J7S4IFO_GMjhf1UR35rbPcsioLd-Yr6E/edit

## Atualização: relink de mídias

A ferramenta de linha de comando `tools/automake_relink.py` foi adicionada. Procura mídias apenas nas pastas fornecidas, pelo nome exato, atualiza links no `project.automake.json` e preserva a organização dos clipes. Quatro testes adicionais passaram localmente (13 testes no total). A opção ainda não está disponível na interface Qt. O workflow Windows de compilação Qt foi configurado e ainda deve ser validado antes de anunciar um executável utilizável.

## Compilação Qt no GitHub

A compilação básica C++20/Qt6/MSVC no Windows 2022 foi concluída com sucesso no GitHub Actions (execução 46830845933). Isso comprova build, **não** abertura da janela nem renderização de vídeo. Adicionado workflow com teste automático de inicialização e pacote portátil com windeployqt (resultado pendente). Documento de instalação: docs/BUILD_WINDOWS.md. O motor libopenshot/MLT continua não integrado.

## Validação Windows adicional confirmada

O workflow [Qt Windows — execução 46831249087](https://github.com/nestarasup-sys/AutoMake/actions/runs/46831249087) concluiu com sucesso: compilação MSVC 2022, teste automatizado da inicialização QML (headless) e empacotamento por windeployqt. O GitHub disponibiliza o artefato `AutoMake-Windows-prototipo` até 16/12/2026. Isso **não** valida execução na máquina AMD do usuário, player, exportação ou timeline arrastável. Estado: protótipo de interface compilável e empacotado.

## Bibliotecas comunitárias e downloads confirmados

Foi concluída comparação de bibliotecas: MLT será primeira prova de conceito de motor e libopenshot será alternativa. Versões selecionadas: MLT v7.42.0; libopenshot v1.1.1. Códigos oficiais foram obtidos e os checkouts verificados por GitHub Actions Windows no workflow https://github.com/nestarasup-sys/AutoMake/actions/runs/46832724386 (duas tarefas aprovadas). Script de download: scripts/obter-componentes.ps1; catálogo e decisões: docs/COMPONENTES-COMUNIDADE.md. Também avaliados OpenTimelineIO, Manim, Blender, whisper.cpp e Windows SAPI para etapas futuras. **Sem build nem renderização real dos motores ainda.**
