# STATUS REAL — AutoMake

## Continuação — pacote integrado verificado, corte bilateral e ganho de áudio (02/12/2026)

- [PR #21](https://github.com/nestarasup-sys/AutoMake/pull/21) **mergeada** em [79dedc14](https://github.com/nestarasup-sys/AutoMake/commit/79dedc140abac427f6547a416df7e52be8fa0e27); [CI MLT 46862467036](https://github.com/nestarasup-sys/AutoMake/actions/runs/46862467036) e [build/gestos 46862467120](https://github.com/nestarasup-sys/AutoMake/actions/runs/46862467120) aprovados. Validação de caminhos locais MLT; não é verificação de assinatura nem instala runtime.
- [PR #23](https://github.com/nestarasup-sys/AutoMake/pull/23) **mergeada** em [19aa39a9](https://github.com/nestarasup-sys/AutoMake/commit/19aa39a9e2b5fe9d3b9074cda1c450e52adb8e51); pacote, Python e CodeQL aprovados na PR. [CI de pacote integrado na main 46864170546](https://github.com/nestarasup-sys/AutoMake/actions/runs/46864170546) aprovado: 81 testes Python, importação de 13 clipes, 96 binários com hashes verificados após compactar. [ZIP experimental 44,5 MB](https://github.com/nestarasup-sys/AutoMake/actions/runs/46864170546/artifacts/15595607299). Ainda exige melt.exe externo; não distribuir como beta/estável.
- [PR #24](https://github.com/nestarasup-sys/AutoMake/pull/24), [ff9e9ff9](https://github.com/nestarasup-sys/AutoMake/commit/ff9e9ff90a1b5d7cbc40d19a99df9fb59ffbf648): alça esquerda para mídia/texto sem animação com sourceIn e fim fixo, ajuste de fade-in de título encurtado, avisos coerentes após excluir/dividir/relinkar. Testes de gestos bilateral, histórico, reabertura, invariantes e comparação de quadro. [CI MLT 46864405482](https://github.com/nestarasup-sys/AutoMake/actions/runs/46864405482) e [build/gestos 46864405512](https://github.com/nestarasup-sys/AutoMake/actions/runs/46864405512) em andamento. Não mergeada. Duração física de mídia não medida; alça esquerda não rebaseia animações.
- [PR #25](https://github.com/nestarasup-sys/AutoMake/pull/25), [4131ae3d](https://github.com/nestarasup-sys/AutoMake/commit/4131ae3d5f910d51f64486684a985883a6e646da): ganho por clipe de áudio -60 a +12 dB, persistência, undo/redo, filtro MLT volume, diálogo e teste de RMS do AAC exportado comparando -12 dB com original. [CI MLT 46864621601](https://github.com/nestarasup-sys/AutoMake/actions/runs/46864621601), [build 46864621654](https://github.com/nestarasup-sys/AutoMake/actions/runs/46864621654), [Python 46864621721](https://github.com/nestarasup-sys/AutoMake/actions/runs/46864621721) e CodeQL 46864621598 em andamento. Não mergeada; não afirmar ganho comprovado até medição. Não é normalização, mute absoluto, áudio embutido em vídeo ou TTS. Fonte: https://mltframework.org/plugins/FilterVolume/ (módulo GPLv2, rever distribuição).
- **9/23 gates completos.** Próxima ação: verificar #24/#25; integrar uma por vez, reconciliar mudanças concorrentes em ProjectController/main/workflow sem perder nenhuma funcionalidade e revalidar. Depois avançar no inventário de fontes/licenças e runtime separado e realizar testes físicos Windows de áudio, mouse, diálogo e documentário narrado. Sem execução em segundo plano do agente; workflows já iniciados seguem no GitHub.

## Continuação — reconexão comprovada, gestos Qt Quick e auditoria do runtime (02/12/2026)

- [PR #19](https://github.com/nestarasup-sys/AutoMake/pull/19) **mergeada** em [1a3a45b9](https://github.com/nestarasup-sys/AutoMake/commit/1a3a45b935341512fe7e08248cfca04da8fbf94c). [CI 46860682435](https://github.com/nestarasup-sys/AutoMake/actions/runs/46860682435) passou inclusive reconexão de 7 mídias, invariância da timeline, undo/redo, reabertura e export H.264/AAC 1080p. [CI main 46861364768](https://github.com/nestarasup-sys/AutoMake/actions/runs/46861364768) e build 46861364758 aprovados. Diálogo de relink real ainda pendente.
- [PR #20](https://github.com/nestarasup-sys/AutoMake/pull/20) **mergeada** em [3eab73fe](https://github.com/nestarasup-sys/AutoMake/commit/3eab73fe638af3ab9fe21e5f63354c68592e6569). Zoom ajustar e barras de rolagem; teste Qt Test envia eventos de mouse à janela Qt Quick: seleção, arrasto horizontal/vertical, trim, undo/redo, ajuste e reabertura [CI 46861623260](https://github.com/nestarasup-sys/AutoMake/actions/runs/46861623260) aprovado. Integração MLT [46861623276](https://github.com/nestarasup-sys/AutoMake/actions/runs/46861623276) aprovada. Qt Test só no build separado, não distribuído. Smoke offscreen não substitui ergonomia/DPI/hardware físico.
- [PR #21](https://github.com/nestarasup-sys/AutoMake/pull/21): caminho MLT já persistia; agora valida seleção local e caminhos obsoletos, impede outro nome de EXE e não troca configuração inválida. Não verifica assinatura/autenticidade, não baixa runtime. Build 46861967191 aprovado; integrado com #20 na branch em [54e691bf](https://github.com/nestarasup-sys/AutoMake/commit/54e691bf179ac8c6f8d2348610e7b4b64c6e60b8), [CI integrado 46862467036](https://github.com/nestarasup-sys/AutoMake/actions/runs/46862467036) e build 46862467120 em andamento. Não mergeada.
- [PR #22](https://github.com/nestarasup-sys/AutoMake/pull/22): inventário por SHA-256 do ZIP oficial de referência, **536 binários e 3 candidatos a documentos de licença**, sem extrair/executar/redistribuir binários. [CI inicial 46862156310](https://github.com/nestarasup-sys/AutoMake/actions/runs/46862156310) aprovado; testes Windows falharam porque zipfile normalizava barras na fixture. [Correção 344dc566](https://github.com/nestarasup-sys/AutoMake/commit/344dc566b2ddb8417eb7b4a275eac9ecc2e8713a) usa nome bruto do ZIP. [Matriz Python 46862391419](https://github.com/nestarasup-sys/AutoMake/actions/runs/46862391419) e [inventário 46862391393](https://github.com/nestarasup-sys/AutoMake/actions/runs/46862391393) aprovados; CodeQL 46862391528 aprovado; PR #22 **mergeada** em [83449b2c](https://github.com/nestarasup-sys/AutoMake/commit/83449b2cebb67c0553be4e1864f4807a916c4765). [Relatório JSON](https://github.com/nestarasup-sys/AutoMake/actions/runs/46862391393/artifacts/15595375089). Não é SBOM completa nem auditoria legal aprovada.
- [PR #23](https://github.com/nestarasup-sys/AutoMake/pull/23), [e50eb15f](https://github.com/nestarasup-sys/AutoMake/commit/e50eb15f3e08306affc79dbe937b61e260da351a): verifica ZIP final sem extração, SHA-256 externo, conjunto e hashes de DLLs/EXEs, commit, arquivos essenciais e demo, ausência de melt.exe. 7 novos testes; relatório package-verification.json somente se verificação passar. [CI pacote 46862866234](https://github.com/nestarasup-sys/AutoMake/actions/runs/46862866234), Python 46862866244 e CodeQL 46862866218 em execução. Não mergeada nem novo pacote confirmado. A PR é independente da #21; após ambas aprovadas, sincronizar sem perder alterações e validar pacote final da main.
- Prévia da main [46860929440](https://github.com/nestarasup-sys/AutoMake/actions/runs/46860929440) aprovada, [artefato 15594840427](https://github.com/nestarasup-sys/AutoMake/actions/runs/46860929440/artifacts/15594840427); anterior aos merges #19/#20. Gerar prévia atualizada após integração.
- **9/23 gates completos**, evidências parciais para mouse e relink adicionadas em planning/marcos.json. Próxima ação: confirmar CI #21/#23, integrar apenas revisões aprovadas, gerar prévia integrada; usar inventário para mapear licenças/fontes/build real do runtime separado e realizar aceite manual Windows. Não afirmar teste físico, áudio audível ou distribuição legal completa.

## Continuação — prévia portátil e relink integral (02/12/2026)

- A [PR #18](https://github.com/nestarasup-sys/AutoMake/pull/18) passou no [CI 46859579027](https://github.com/nestarasup-sys/AutoMake/actions/runs/46859579027), inclusive inicialização/importação do pacote isolado do PATH de desenvolvimento, ZIP temporário com demo de 6s e inventário de binários. Sincronizada com main em [18c4d1a2](https://github.com/nestarasup-sys/AutoMake/commit/18c4d1a23fcd5b39d014566848584016335bc14d). Python, CodeQL e [CI portátil 46860461758](https://github.com/nestarasup-sys/AutoMake/actions/runs/46860461758) **aprovados** nessa revisão; [artefato temporário 15593157648](https://github.com/nestarasup-sys/AutoMake/actions/runs/46860461758/artifacts/15593157648) disponível (~44,5 MB). PR #18 **mergeada** em [1dba2683](https://github.com/nestarasup-sys/AutoMake/commit/1dba26834a094918ef607f574d2c0869e3d8335e); [CI da prévia da main 46860929440](https://github.com/nestarasup-sys/AutoMake/actions/runs/46860929440) em andamento.
- Enquanto o CI roda, foi criada [PR #19](https://github.com/nestarasup-sys/AutoMake/pull/19), [18d27ccf](https://github.com/nestarasup-sys/AutoMake/commit/18d27ccf955d06136ffcc7d4886c87986ea9d1c3): smoke C++ de relink verifica propriedades de todos os clipes, avisos, undo/redo e reabertura; novo teste importa montagem de 6s com sete placeholders, reconecta mídia original e exporta/valida 1080p H.264/AAC. [Integração 46860682435](https://github.com/nestarasup-sys/AutoMake/actions/runs/46860682435) e [build 46860682792](https://github.com/nestarasup-sys/AutoMake/actions/runs/46860682792) em andamento. Não é teste manual da GUI.
- **9/23 gates permanecem comprovados.** Próxima ação: verificar CI da main e logs #19, corrigir falhas e integrar #19 se aprovada, garantindo que não sobrescrevam mudanças da main; gerar pacote integrado e seguir [aceite manual Windows](https://github.com/nestarasup-sys/AutoMake/blob/main/docs/ACEITE-MANUAL-WINDOWS.md). Sem fechar gates de áudio, arrasto, relink ou documentário real sem evidência. MLT externo e auditoria de distribuição continuam pendentes.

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


## Diagnóstico final desta rodada — preview e PRs

- [CI 46853386834](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853386834) falhou no playback após todos os passos de exportação aprovados. Logs: estágio 0, posição 0, NoMedia, nenhum quadro/buffer, status "Preparando prévia da montagem completa...". O runner não tem dispositivo de áudio, mas o teste nem chegou à fase de decodificação. **O bloqueio observado é a preparação do proxy, não uma prova de incompatibilidade do decodificador.**
- [Commit 556c5851](https://github.com/nestarasup-sys/AutoMake/commit/556c58513bedd4ac14d82c11ae4532b1b16f32b0) refatora PreviewProxyService para reutilizar VideoEngineAdapter em vez de duplicar processo/parâmetros MLT. Usa resolução do projeto inicialmente, limite de cache e watchdog, mantém áudio, player e invalidação. Essa escolha sacrifica a resolução reduzida até comprovar a reprodução; a causa exata do hang anterior ainda não foi isolada. Conferir [integração 46854606796](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854606796) e [build 46854606911](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854606911).
- PR #13: teste de divisão e exportação passou novamente na branch sincronizada, Python 58 testes e build Windows aprovados. Playback compartilhado ainda impede declarar integração verde.
- PR #14: build Windows e passo específico de edição de título/hash do PNG passaram; CI 46853632506 falhou no playback compartilhado. Não mergeada.
- PR #15: build Windows e export normal passaram; os dois destinos existentes foram recusados com código 3. O teste de recusa terminou com falha no workflow sem mensagem de hash alterado; provável código negativo remanescente do PowerShell. [Commit 9a5a2798](https://github.com/nestarasup-sys/AutoMake/commit/9a5a2798d0f3e7975d705403d79ac607d963e660) exige código 3, compara hashes e sai 0 somente depois das asserções. Confirmar novo CI. Não mergeada.
- [Gates 46854235578](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854235578) aprovados após marcar 1080p: **7/23**. Não concluir gates de uso manual ou reprodução ainda.

Próxima execução: conferir o render compartilhado e o playback, ler logs se falhar, sincronizar as PRs com a correção mais recente e validar uma por vez antes de merge. Evitar aumentar escopo enquanto o caminho crítico do player e a integração estiverem bloqueados.


## Rodada atual — 1080p comprovado, títulos editáveis e proteção de exportações (02/12/2026)

- Erro MSVC C2139 por classe QAudioDevice incompleta corrigido no [commit ee51ae86](https://github.com/nestarasup-sys/AutoMake/commit/ee51ae86edb6b511e5d3fa397738a6db204bbff0). [Build Qt Windows 46853387099](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853387099) aprovado.
- **Exportação 1080p/24, 30 e 60 FPS aprovada** no [CI 46853492874](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853492874). Os três casos importaram 13 clipes/0 avisos. 24 FPS: 144 quadros/6 s. 30 FPS: 5400 quadros/180,010667 s; render em 60,11 s no runner. 60 FPS: 360 quadros/6 s. Todos H.264/AAC e 1920x1080. Mídia sintética; não é benchmark AMD nem documentário real produzido manualmente pela GUI.
- A normalização dos caminhos Windows comprovou resolução das sete mídias de teste. Gate `1080p_2460` atualizado: **7/23 critérios** (não porcentagem de conclusão do app).
- [CI de integração 46853386834](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853386834) aprovou os passos relink, edição multifaixa, preview por PNG, export MP4, import/export com placeholders e FFprobe. Artefato AutoMake-Qt-MLT-export-MP4 publicado até 09/12/2026. Playback ainda em validação na consulta; não considerar gate completo.
- [PR #13](https://github.com/nestarasup-sys/AutoMake/pull/13) sincronizada com main no commit 1825b8c9, preservando as correções. Antes da sincronização, CI 46848877811 passou os passos de divisão, continuidade visual e export, mas falhou no playback. [58 testes Python na branch](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853824926) aprovados; CI integrado atualizado [46853824898](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853824898) deve ser conferido. Ainda não mergeada.
- [PR #14](https://github.com/nestarasup-sys/AutoMake/pull/14): diálogo para editar título, tamanho, cor e fade-in, com undo/redo, gravação e preview invalidado. [Build Qt aprovado 46853632584](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853632584); teste de hash antes/depois e export [46853632506](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853632506) deve concluir. Teste manual pendente.
- [PR #15](https://github.com/nestarasup-sys/AutoMake/pull/15): exportação não destrutiva com staging temporário no volume do destino, recusa de sobrescrita, limpeza após conclusão/falha normal, teste de hash de mídia fonte e saída existente. Decisão de UX: usar nome novo para exportar. CI [46854053523](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854053523) e [build 46854053530](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854053530) em validação. Não mergeada.
- Próximo: diagnosticar resultado do playback com logs Qt/FFmpeg; corrigir se falhar; sincronizar/validar/integrar PRs uma por vez, resolvendo eventuais conflitos de workflow e controlador. Testes GUI no Windows e áudio audível/sincronismo seguem pendentes. Não aumentar gates além da evidência disponível.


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


## Última verificação prática da entrega — 02/12/2026

**Prévia Windows real publicada pelo CI:** [execução 46842605620](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842605620) **aprovada**, 52 testes Python + compilação Qt/MSVC + smoke de GUI + ZIP portátil `AutoMake-preview-Windows`, ~35 MB, com SHA256SUMS e aviso de dependências. O artefato expira em **16/12/2026**. **Não** contém runtime MLT, não é beta nem release 1.0.

Plano definitivo: [execução até v1.0](PLANO_ENTREGA_AUTOMAKE.md), [gates verificáveis](../planning/marcos.json), [ADR playback](ADR-002-PLAYER-PREVIEW.md). CI de gates [46842363475](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363475) aprovado; F0 3/3, F1 2/5, F2 1/5, F3 0/5, F4 0/5. **Próximo trabalho técnico exato:** [#7 playback com áudio](https://github.com/nestarasup-sys/AutoMake/issues/7), seguido de relink GUI e documentário de 3 minutos. **CodeQL Python aprovado** no [CI 46842917119](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842917119). Alertas existentes devem ser inspecionados na guia Security; job aprovado não garante código livre de vulnerabilidades.


## NOVO PLANO EXECUTIVO — 02/12/2026

**Meta de verdade:** baixar AutoMake no Windows 11, importar roteiro JSON, relinkar mídia, editar timeline, assistir com áudio e exportar MP4, sem comandos técnicos.

- [Plano de entrega até v1.0](PLANO_ENTREGA_AUTOMAKE.md)
- [GitHub/ChatGPT: pesquisa e uso](GITHUB_E_CHATGPT_PARA_AUTOMAKE.md)
- [Gates de aceite](../planning/marcos.json); [CI de saúde 46842363475](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363475): 6/23 com evidência; release 1.0 BLOQUEADA
- [52 testes Python aprovados](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363365), em Windows e Linux
- [Licença MIT própria](../LICENSE) e [decisão técnica](ADR-001-ARQUITETURA-E-LICENCA.md); dependências externas mantêm próprias licenças
- Issues: [#7 playback](https://github.com/nestarasup-sys/AutoMake/issues/7), [#8 relink Qt](https://github.com/nestarasup-sys/AutoMake/issues/8), [#9 documentário real](https://github.com/nestarasup-sys/AutoMake/issues/9), [#10 pacote Windows](https://github.com/nestarasup-sys/AutoMake/issues/10) e [#11 export 1080p](https://github.com/nestarasup-sys/AutoMake/issues/11).

**Prioridade P0 imediatamente a seguir:** playback contínuo com áudio sincronizado e seek rápido. Fazer uma issue/entrega por vez, provar com CI Windows e teste manual da interface. Não declarar software pronto só com protótipo e vídeo sintético.


**Atualizado em 02/12/2026.** Este documento registra somente resultados observados no repositório e no GitHub Actions. Não confundir código-fonte baixado, teste de um motor externo, e funcionalidade já integrada ao aplicativo.

## Situação verificada em 02/12/2026 — auditoria e integração de documentários

- Auditoria de **47 arquivos anteriores** com inventário de riscos e prioridades: [relatório integral](AUDITORIA-INTEGRAL-2026-12-02.md). O repositório já cresceu após a auditoria.
- **Preview por quadro MLT + timeline gráfica:** `FramePreviewAdapter` solicita PNGs de uma composição real, `TimelinePanel.qml` mostra faixas, cursor, zoom e arrasto horizontal de clipes com `shiftClip`. O [CI Windows 46839275588](https://github.com/nestarasup-sys/AutoMake/actions/runs/46839275588) comprovou quadros 0 e 45 diferentes, ambos 640×360, e export MP4. A compilação/smoke da interface passou no [CI 46839237898](https://github.com/nestarasup-sys/AutoMake/actions/runs/46839237898). **Arrastar com mouse ainda requer validação manual. Não há playback contínuo com áudio.**
- **Texto no vídeo:** o produtor `qtext` do MLT agora traduz `type:"text"` com cor, fonte e propriedade de animação `fade-in`. O [CI 46839867684](https://github.com/nestarasup-sys/AutoMake/actions/runs/46839867684) verificou PNG com título no quadro 20 e MP4 final com vídeo/áudio. A fluidez do fade-in não foi medida visualmente.
- **Narração importada:** Python e C++ criam automaticamente clipe de áudio a partir de `narration.assetId`, sem duplicar voz explícita. O [CI 46840469465](https://github.com/nestarasup-sys/AutoMake/actions/runs/46840469465) importou o exemplo Peixes desaparecidos pelo aplicativo C++, conferiu 4 clipes/3 avisos e exportou o roteiro com placeholders.
- **Schema:** uso opcional de `jsonschema==4.26.0` MIT só no CI; [47 testes Python aprovados](https://github.com/nestarasup-sys/AutoMake/actions/runs/46840707890), Python 3.11/3.13, Windows/Linux. A aplicação continua offline e o importador não precisa dessa biblioteca para funcionar.
- **Ainda falta:** tocar vídeo/áudio em tempo real dentro do editor; acabamento do arraste e trim por alças, transições, gráficos/shape, câmera 3D, TTS local, aceleração AMD real, auditoria de licenças e instalador distribuível.

**Próximos passos reais:** desenvolver playback/seek eficiente sem iniciar novo processo MLT a cada quadro; validar drag com mouse num PC Windows; criar shapes/gráficos animados e posicionamento de texto; melhorar sincronismo da narração e editor de legendas; endurecer schema e validação C++/Python.

## Marco novo de integração C++/Qt/MLT — 02/12/2026

**EXPORTAÇÃO MP4 PELO PRÓPRIO AUTOMAKE VALIDADA:** [execução GitHub Actions 46836689757](https://github.com/nestarasup-sys/AutoMake/actions/runs/46836689757) concluiu com sucesso após correção do executor Windows para aguardar processo GUI. O próprio `AutoMake.exe --render-project` leu `project.automake.json`, converteu via `MltProjectWriter` em XML MLT, lançou `melt.exe` via `QProcess` sem shell e gerou MP4 com vídeo e áudio. O FFprobe contou **90 quadros, 3,008 segundos e faixas video/audio**. Artefato temporário `AutoMake-Qt-MLT-export-MP4` na execução (validade 7 dias). Isso é diferente da antiga prova MLT externa e é o primeiro render executado **pela aplicação**.

Arquivos: `app/src/MltProjectWriter.cpp/.h`, `app/src/VideoEngineAdapter.cpp/.h`, `tools/create_mlt_integration_project.py`, workflow `.github/workflows/mlt-app-integration.yml`, guia [EXPORTACAO-MLT-APP.md](EXPORTACAO-MLT-APP.md). O usuário precisa apontar o `melt.exe` local de distribuição confiável. **O programa ainda não tem preview contínuo, transições avançadas, textos/gráficos renderizados ou 3D**. Export inicial trabalha com vídeo, imagem e áudio.

**Edição básica implementada e validada no CI Windows:** `ProjectController` agora contém `shiftClip`, `trimClip`, `deleteClip`, `undoEdit` e `redoEdit`, persistindo projeto em `QSaveFile`. A interface QML tem botões para mover/aparar em 1 segundo, excluir, desfazer/refazer. A workflow Windows foi ampliada com `--edit-smoke` para verificar edição, undo, redo e reabertura antes de exportar. **Teste aprovado no workflow 46837310603**, com edição do quadro 30 para 25, undo, redo, reabertura e renderização posterior. Ainda não existe drag/drop real.

**EDIÇÃO BÁSICA CONFIRMADA EM CI WINDOWS:** [execução 46837310603](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837310603) passou. `AutoMake.exe --edit-smoke` moveu o clipe "overlay" de frame 30 para 25, desfez, refez, reabriu o projeto e comprovou o valor persistido; na mesma execução, `--render-project` exportou MP4 com **90 quadros, 3,008 segundos e vídeo+áudio**. Também passou o smoke de UI e empacotamento da [execução Qt 46837305710](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837305710).

A edição QML possui mover início ±1s, aparar fim ±1s, excluir, desfazer e refazer com salvamento atômico `QSaveFile`. Ainda faltam drag-and-drop, transições, preview e render de textos/gráficos/3D. **36 testes Python passaram** em Windows/Linux no [CI 46836799622](https://github.com/nestarasup-sys/AutoMake/actions/runs/46836799622).

## Repositório e sucessão

- Repositório oficial público: https://github.com/nestarasup-sys/AutoMake
- Instruções para agentes: [AGENTS.md](../AGENTS.md).
- Prompt para o próximo chat e contexto integral: [handoff/CONTEXTO_SUCESSAO.md](../handoff/CONTEXTO_SUCESSAO.md).
- Decisões: aplicativo Windows 11 Pro x64, AMD Ryzen/Radeon, C++20/Qt6/QML, processamento inicialmente gratuito/local, JSON da IA, timeline totalmente editável, mídia ausente como placeholder.

## Implementado no código do AutoMake

- Protótipo Qt/C++: tela inicial, opção claro/escuro, projetos recentes, importação/abertura de JSON, clipes e avisos visíveis; ainda **não** possui player, timeline arrastável nem renderização.
- Importador JSON em Python + versão inicial C++: cenas, mídias locais autorizadas, frames inteiros, placeholders para arquivos ausentes, salvamento do projeto JSON.
- Ferramenta CLI de relink de mídia por nome/caminho exatos, sem selecionar alternativas parecidas.
- Catálogo de **22 bibliotecas e ferramentas externas** em [deps/dependencies.lock.json](../deps/dependencies.lock.json), com SHA fixada e flags de licenças; gerenciador `tools/manage_dependencies.py`; documentação em [DEPENDENCIAS-E-REUSO.md](DEPENDENCIAS-E-REUSO.md).
- Uma ferramenta é excluída do download automático: o grande repositório do Blender, cuja instalação será separada.

## Testes e resultados concretos

| Validação | Resultado confirmado | Evidência |
| --- | --- | --- |
| Testes Python do importador, relink e catálogo | **36 testes aprovados** na suíte, Python 3.11/3.13 em Windows/Linux | [Workflow Python](https://github.com/nestarasup-sys/AutoMake/actions) |
| Compilação C++20/Qt6/MSVC Windows | Sucesso; smoke de inicialização QML e pacote portátil | [Execução 46831249087](https://github.com/nestarasup-sys/AutoMake/actions/runs/46831249087) |
| Checkout MLT e libopenshot (prova inicial) | Sucesso | [Execução 46832724386](https://github.com/nestarasup-sys/AutoMake/actions/runs/46832724386) |
| Baixar **21 fontes** por SHA e empacotar em quatro grupos | **Sucesso**, todos os grupos com artefatos ZIP temporários | [Execução 46834017139](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834017139) |
| Render básico MLT Windows | **Sucesso:** `melt.exe` gerou MP4 de cor sólida | [Execução 46834362739](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834362739) |
| Render MLT multifaixa com áudio | **Sucesso:** 2 faixas de vídeo + WAV sintetizado, export MP4 com trilhas de vídeo/áudio verificadas | [Execução 46834728409](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834728409) |

Artefatos do catálogo: `AutoMake-deps-core` (~55 MB), `AutoMake-deps-media` (~6 MB), `AutoMake-deps-graphics` (~344 MB), `AutoMake-deps-ai` (~84 MB), expiram aproximadamente em **09/12/2026**. São **fontes upstream**, não bibliotecas compiladas nem integradas ao executável. As execuções MLT publicam `AutoMake-MLT-primeiro-MP4` e `AutoMake-MLT-prova-3faixas` (inclui XML e WAV), também temporários. Não redistribuir binário Shotcut sem avaliação jurídica.

O MLT usado nessas provas veio do **runtime Shotcut v26.11.15** (pacote Windows oficial com checksum SHA-256 conferido), e foi executado **separadamente** do AutoMake. **O MLT não é linkado como biblioteca ao Qt; a exportação experimental agora o executa como processo MLT externo a partir do próprio AutoMake.**

## Ainda não implementado

- Reprodução/preview **contínuo** com áudio e integração MLT por linkagem nativa: hoje há preview por PNG sob demanda e exportação via processo externo.
- Composição de 2 ou mais faixas e narração sincronizada **no AutoMake**. Prova externa MLT de três faixas e áudio já passou, mas ainda não está integrada ao aplicativo.
- Ergonomia e testes manuais da timeline de arrasto, cortes avançados, autosave periódico e recuperação. Movimento horizontal por mouse e undo/redo já estão implementados.
- SQLite, thumbnails, indexação inteligente, cache de proxies e relink por UI.
- Animações completas 2D/3D, presets, TTS local, legendas automáticas e reconhecimento de fala integrado.
- Aceleração AMD verificada no PC do usuário, render 4K, distribuição final/instalador.
- Auditoria jurídica final das licenças de módulos, codecs, bibliotecas e modelos de voz.

## Próxima ação exata — orientações para novo chat

1. Leia [AGENTS.md](../AGENTS.md) + [CONTEXTO_SUCESSAO.md](../handoff/CONTEXTO_SUCESSAO.md).
2. A prova externa MLT com duas faixas de vídeo + WAV passou. Agora valide duração/frames e qualidade visual com ffprobe e componha mídia real de exemplo; **não** copie a UI do Shotcut.
3. `VideoEngineAdapter` C++ já exporta MP4 via processo externo; próximo passo é adicionar preview/seek e interface de timeline com drag/drop.
4. Implementar modelo de timeline editável persistente e conectar JSON importado.
5. Testar em GitHub Actions Windows, registrar link e atualizar este arquivo, handoff e issue correspondente.

**Política:** reportar de forma precisa o que foi realmente testado, sem prometer trabalho em segundo plano. O GitHub é a fonte principal do código e o Drive é complemento documental.

## Fechamento CI da correção FPS — 02/12/2026

A última revisão da branch `main` inclui `ProjectController.frameStep`: os botões de deslocar/aparar **1 segundo** agora usam a taxa racional de frames do projeto (24/30/60 etc.) e não mais 30 quadros fixos. Foram verificados dois workflows Windows na mesma revisão:

- [QT Windows 46837970975](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837970975) — compilação MSVC/Qt6, smoke de abertura QML e pacote portátil `AutoMake-Windows-prototipo` **aprovados**, artefato temporário até 16/12/2026.
- [Exportação MLT 46837971066](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837971066) — C++/Qt, teste edição/undo/redo/reabertura e export MP4 com vídeo/áudio **aprovados**, artefato temporário até 09/12/2026.

O próximo desenvolvimento é a [issue #5 — preview/seek por frames](https://github.com/nestarasup-sys/AutoMake/issues/5), seguida de arrastar-e-soltar na timeline e renderização de gráficos/textos/3D. O backend permanece dependente do `melt.exe` externo escolhido pelo usuário e não foi testado na GPU AMD física.
