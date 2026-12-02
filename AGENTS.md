# AGENTS.md — Instruções para agentes e próximos chats

**Aplicação:** todo o repositório `nestarasup-sys/AutoMake`. Idioma padrão do projeto: português brasileiro.

## Marco de integração do motor (02/12/2026)

- **Exportação real pelo próprio AutoMake.exe C++/Qt validada** no [CI 46836689757](https://github.com/nestarasup-sys/AutoMake/actions/runs/46836689757) com 90 quadros, MP4 e áudio. Backend atual lança melt.exe externo, não o embute/linka.
- Editor QML possui botão experimental de exportação MP4. `ProjectController` recebeu movimentação, trim, exclusão e undo/redo com salvamento. **A última alteração de edição ainda precisa da confirmação do CI mais recente.**
- Próximo: corrigir/verificar os testes de edição, depois player/seek e timeline arrastável. Guia: [EXPORTACAO-MLT-APP.md](docs/EXPORTACAO-MLT-APP.md).

## Estado verificado mais recente

- **21 fontes verificadas por SHA e empacotadas em 4 grupos** no [CI 46834017139](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834017139); Blender é apenas ferramenta externa, não download automático.
- **Render externo MLT com duas faixas de vídeo + áudio WAV** aprovado no [CI 46834728409](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834728409). **Não** confundir com export/preview implementado no AutoMake.
- **30 testes Python aprovados**, smoke Qt Windows aprovado. **Próxima ação:** integração `VideoEngineAdapter` com MLT. Veja issues [#2](https://github.com/nestarasup-sys/AutoMake/issues/2) e [#4](https://github.com/nestarasup-sys/AutoMake/issues/4).

## Primeiro passo obrigatório
1. Leia [handoff/CONTEXTO_SUCESSAO.md](handoff/CONTEXTO_SUCESSAO.md) **inteiro** antes de alterar código, fluxo CI ou arquitetura.
2. Consulte [docs/STATUS.md](docs/STATUS.md), [docs/ROADMAP.md](docs/ROADMAP.md), [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) e [deps/dependencies.lock.json](deps/dependencies.lock.json).
3. Verifique os arquivos e resultados **reais** da branch `main` e de [GitHub Actions](https://github.com/nestarasup-sys/AutoMake/actions). Documentação histórica pode estar desatualizada.
4. Escolha a próxima issue/etapa ainda não concluída. Não peça ao proprietário para repetir decisões já documentadas.

## Regras de produto inegociáveis
- Aplicativo nativo **Windows 11 Pro x64**, hardware inicial **AMD Ryzen + GPU AMD**. Funcionamento local e gratuito primeiro; nuvem é opcional e futura.
- Interface própria C++20 + Qt6/QML, tela inicial de projetos, temas claro/escuro, timeline estilo CapCut **totalmente editável**.
- Roteiro escrito pelo usuário -> IA externa gera JSON declarativo -> importação cria projeto editável. Não executar scripts/comandos vindos do JSON.
- Buscar mídia **somente em pastas autorizadas**. Se não existir, manter clipe/placeholder de duração/posição originais e avisar; **não** selecionar arquivo parecido automaticamente.
- Voz local gratuita ou áudio importado, animações 2D/3D e cenas de documentários narrados. Construir por fases sem desviar do produto final.
- Separar `automake-script.json` (instruções) de `project.automake.json` (estado editável). Usar frames inteiros e FPS racional.

## Arquitetura e dependências
- **Não criar editor de mídia do zero** nem copiar UI de Shotcut/Kdenlive; usar bibliotecas de terceiros sob suas licenças.
- Motor: testar **MLT primeiro**, `libopenshot` como alternativa, através de adaptador independente do motor.
- Dependências da comunidade: todas as candidatas, versões/SHAs e licenças estão em `deps/dependencies.lock.json`. Clones devem ficar em `external/` (ignorado pelo Git), fora do código oficial.
- Consultar `docs/DEPENDENCIAS-E-REUSO.md` antes de incorporar dependências. **Fonte baixada não significa biblioteca compilada, integrada ou legalmente distribuível.**
- Módulos GPL/NOASSERTION ou modelos com licença própria exigem revisão. Não embutir nem redistribuir sem verificar obrigações; baixar opcionalmente é diferente de linkar código.
- Blender é processador externo, não uma dependência a ser compilada ou clonada automaticamente com gigabytes de histórico.

## Trabalho de engenharia
- Faça mudanças pequenas, testáveis e documentadas. Prefira testes que comprovem funcionalidade no CI Windows.
- Rode `python -m unittest discover -s tests -v` e os testes da gerência de dependências. Preserve workflows CI existentes.
- Para o binário, verificar Qt/MSVC build, smoke QML, áudio/vídeo/seek/export separados; nunca anunciar vídeo funcional só porque a UI compilou.
- Não executar código, comandos ou scripts de repositórios externos sem revisão técnica/segurança.
- Nunca incluir tokens, credenciais, segredos, caminhos pessoais ou dados privados no repositório público.
- Não modificar outros repositórios do usuário sem autorização. Branch principal atual: `main`.

## Rotina de sucessão após cada etapa
1. Atualize `docs/STATUS.md` com **concluído**, **testado**, **falhou**, **pendente** e URLs de CI.
2. Atualize `handoff/CONTEXTO_SUCESSAO.md` com decisão, commit/link, resultados e **próxima ação exata**.
3. Marque a issue correspondente somente quando seus critérios de aceite estiverem efetivamente verificados.
4. Em sua resposta ao usuário, declare o que foi realmente alterado/publicado, o que não foi validado e próximas tarefas. **Não prometa execução em segundo plano.**

Este arquivo existe para orientar agentes de programação e manter continuidade ao trocar de conversa.
