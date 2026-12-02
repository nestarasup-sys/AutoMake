# AutoMake — Plano executivo do produto até a versão utilizável

**Decisão de engenharia:** 02/12/2026 • **Fonte da verdade:** GitHub `main` + CI + [marcos verificáveis](../planning/marcos.json).

## Definição do produto que será entregue
Um **editor de vídeo para Windows 11 x64** em português, local/offline, com projeto de documentário gerado por JSON e **sempre editável**. Aceita vídeo, imagem, texto e narração importada, permite montar a timeline multifaixa, pré-visualizar com áudio, salvar/reabrir e exportar MP4 H.264/AAC. Mídia ausente fica como placeholder e pode ser relinkada manualmente. AMD Ryzen/Radeon é o primeiro alvo de otimização, mas renderização por CPU deve funcionar.

**A versão 1.0 não depende de IA em nuvem, Blender, TTS neural, editor 3D completo ou mais 21 bibliotecas compiladas.** Isso é expansão modular posterior. O critério é **ser usado para produzir vídeos**, não quantidade de funcionalidades anunciadas.

## Decisões irreversíveis apenas quando testadas

| Tema | Decisão |
| --- | --- |
| Aplicativo | C++20 + Qt 6/QML; não reescrever em Java, Electron ou web |
| Motor | MLT com FFmpeg por adaptador; runtime hoje externo por `melt.exe`; caminho definitivo deve ser empacotamento auditado ou integração nativa |
| Timeline | Estado `project.automake.json` independente do backend, clipes em frames inteiros e FPS racional |
| Entrada | `automake-script.json` validado; somente operações declarativas, nunca comandos arbitrários |
| Armazenamento | Pastas de projeto + JSON com gravação atômica; SQLite opcional depois, não bloqueia MVP |
| Preview | Substituir PNG por processo a cada seek por playback eficiente **com áudio**; mesmo motor no preview/export |
| Efeitos MVP | Texto básico, fade, volume, posição/tamanho/corte simples; biblioteca complexa de presets em V2 |
| 3D | Futuro módulo Blender externo, com jobs isolados e cache de clipes renderizados |
| Distribuição | ZIP portátil Windows **com dependências legais incluídas** antes de instalador/MSIX; publicação via GitHub Releases |
| Licença do código próprio | MIT; licenças de Qt/MLT/FFmpeg, codecs e ativos seguem separadas, com auditoria antes de redistribuir |

## Linha de entrega com começo, meio e fim

### F0 — Base técnica auditável — **concluída para o protótipo**
Critério de passagem: compilação Qt/MSVC no Windows, JSON convertido em projeto editável, teste Python, exportação MP4 por AutoMake.exe. Evidências anteriores: [build e smoke Qt](https://github.com/nestarasup-sys/AutoMake/actions/runs/46840426498), [47 testes Python](https://github.com/nestarasup-sys/AutoMake/actions/runs/46840707890), [export/import do roteiro](https://github.com/nestarasup-sys/AutoMake/actions/runs/46840469465). **Ainda sem teste manual na máquina do usuário.**

### F1 — Alpha que edita e toca
Ordem obrigatória:
1. Preview **contínuo**, play/pause, seek com áudio e sem inicializar um `melt.exe` por quadro.
2. Timeline com seleção, arrastar, cortar pela borda, mover entre faixas, zoom, playhead, undo/redo.
3. Testes Windows de vídeo+áudio sincronizados; validar ação de mouse manualmente e medir estabilidade.

**Aceite F1:** abrir um projeto real, dar play com áudio, buscar frame 300, mover e aparar um clipe, salvar, fechar e reabrir com posição preservada. Se não puder assistir, **F1 não está pronta**.

### F2 — MVP que produz vídeos de documentários
4. Interface de relink manual de arquivos ausentes e biblioteca local de mídia sem varrer pastas sem consentimento.
5. Textos, legendas por cena e narração no preview e MP4; corrigir diferenças entre os caminhos Python/C++.
6. Exportar H.264/AAC em 1080p, 24/30/60 fps e verificar tempo/frames/áudio com FFprobe.
7. Montar um documentário de referência com **pelo menos 3 minutos** e mídia permitida/licenciada; importar roteiro JSON, editar e exportar sem usar CLI manual.
8. Corrigir falhas P0 de crash, perda de arquivo e sincronismo.

**Aceite F2:** usuário abre AutoMake, importa roteiro, relinka mídia, edita vídeo e áudio na timeline, assiste e exporta MP4 utilizável; repete após fechar/reabrir. **Este é o primeiro aplicativo realmente utilizável.**

### F3 — Beta Windows distribuível
9. Resolver dependências Qt/MLT/FFmpeg e licenças: ZIP portátil que abre em **Windows 11 limpo**, sem pedir instalação manual de `melt.exe`.
10. Empacotar notices de licenças e atribuições; testes automáticos e manuais em AMD Ryzen/Radeon, com fallback CPU.
11. Publicar **pre-release** em GitHub Releases com executável, checksum SHA-256, changelog e roteiro de instalação.
12. Implementar relatório de erros, backups e recuperação básica de projeto.

**Aceite F3:** baixar o ZIP no GitHub, descompactar, abrir, importar JSON, editar e renderizar no PC real, sem seguir comandos de desenvolvedor.

### F4 — AutoMake 1.0
13. Testar material real longo (>= 20 minutos), arquivos 1080p, faixas múltiplas e projetos interrompidos, sem perdas.
14. Corrigir falhas críticas, finalizar guia de usuário, política de compatibilidade JSON e atualizador/migrações de projeto.
15. Publicar GitHub Release `v1.0.0` com instalador Windows opcional, ZIP portátil, checksum, licença, notas e instruções de recuperação.

**Aceite F4:** testes de ponta a ponta aprovados + uso no hardware AMD real + build reprodutível + documentação/licenças. Não liberar `v1.0.0` porque os testes unitários passaram apenas.

## Fluxo real de trabalho de IA + GitHub

```
Issue com aceite → branch curta → código/artefato → PR → CI Windows/Linux →
revisão de logs e risco → merge → atualização AGENTS/handoff/status →
prévia portátil → teste manual → marco concluído → Release
```

**Regra de foco:** no máximo **uma prioridade P0 de produto ativa por rodada**. Download de biblioteca sem ligação ao produto não marca marco como concluído. Usar GitHub Issues como backlog técnico; [planning/marcos.json](../planning/marcos.json) como quadro simples verificável; GitHub Projects em visualização Roadmap se o proprietário habilitar. PR deve citar issue e logs. Não habilitar proteção de branch tão rígida que impeça o mantenedor sozinho de trabalhar; exigir CI quando pipeline estiver estável.

## Definição de pronto para qualquer tarefa
- Mudança implementada, commit verificável, teste relevante e evidência do CI.
- Ao afetar GUI, informar **teste manual ainda não feito** até existir evidência da interação real.
- Compatibilidade de projeto salva e reaberta; nenhum arquivo pessoal em repositório público.
- Respeito à licença do componente de terceiros.
- Status, [AGENTS.md](../AGENTS.md) e [contexto de sucessão](../handoff/CONTEXTO_SUCESSAO.md) atualizados.
- Para um marco de produto: **gate funcional completo**; não usar porcentagens subjetivas.

## Sequência da PRÓXIMA implementação
1. Implementar playback contínuo com áudio via MLT/Qt de modo sustentável (sem PNG + melt por frame).
2. Integrar com QML (play/pause/seek) e criar teste CI com áudio+vídeo e teste manual identificado.
3. Em seguida, trim por alças + movimento de faixa + undo/redo; depois relink gráfico.
4. Só então declarar F1 e começar documento/vídeo real de 3 minutos para F2.

**Sem estimativa artificial de conclusão:** progresso é fechado por evidências. Não prometer execução automática entre chats; CI roda por eventos e ChatGPT só age entre chats quando houver uma tarefa/automação explicitamente configurada.
