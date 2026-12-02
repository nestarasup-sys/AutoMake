# CONTEXTO DE SUCESSÃO — Projeto Editor AutoMake

## Continuação — rodada de dez tarefas, assistente e prévia integrados (02/12/2026)

- [PR #27](https://github.com/nestarasup-sys/AutoMake/pull/27) **mergeada** em [86e2a7c0](https://github.com/nestarasup-sys/AutoMake/commit/86e2a7c09afe10f16e532089e51f449dba20a687); CI 46866979851 aprovado. [PR #26](https://github.com/nestarasup-sys/AutoMake/pull/26) **mergeada** em [6da80780](https://github.com/nestarasup-sys/AutoMake/commit/6da80780b231ae638bfe7887430394c18c953d50); CI MLT 46866796943 e build 46866796705 aprovados. Main MLT 46867909480 e build 46867909413 aprovados.
- **Novo pacote experimental da main** [CI 46867909378](https://github.com/nestarasup-sys/AutoMake/actions/runs/46867909378), [artefato 15596797422](https://github.com/nestarasup-sys/AutoMake/actions/runs/46867909378/artifacts/15596797422) (~44,5 MB): 81 testes, 96 binários verificados, 13 clipes, export 1920x1080/30 fps/180 quadros/6,016 s H.264/AAC, playback com 31 quadros e 47 buffers de áudio até 1941 ms. Contém assistente Preparar motor; usuário baixa ZIP upstream fixado e escolhe localmente, não é motor embutido, beta nem release legalmente auditada.
- [PR #25](https://github.com/nestarasup-sys/AutoMake/pull/25): revisão 000edf3e passou também na matriz 46866480051 (24/30/60 fps e 180 s). Reconciliada com #26/#27 em [0a8e535e](https://github.com/nestarasup-sys/AutoMake/commit/0a8e535efb8ecf7c72e42fce7f2f7c987ab51e76); CI integrado [46867992415](https://github.com/nestarasup-sys/AutoMake/actions/runs/46867992415) aprovado com runtime extraído pelo assistente, -12,0008 dB medidos e playback; build 46867992398, Python 46867992527 e CodeQL 46867992248 aprovados. Matriz [46867992382](https://github.com/nestarasup-sys/AutoMake/actions/runs/46867992382) em andamento (24/60 aprovados; 180 s pendente). Não mergeada ainda.
- [PR #28](https://github.com/nestarasup-sys/AutoMake/pull/28), [873383de](https://github.com/nestarasup-sys/AutoMake/commit/873383de1b85d1ca00e477d15aa5086914d34883): demo direta do pacote, recents reativos/remoção sem apagar arquivo, erros corretos, consulta dos avisos, confirmação de exportar lacunas, encaminhamento ao assistente quando falta motor, botões abrir pastas, atalhos undo/redo, cursor sem motor, cancelamento limpo de exportação e propagação ao proxy. Smoke demo e cancelamento, recents/pasta/gestos, pacote integral. CI [46868317379](https://github.com/nestarasup-sys/AutoMake/actions/runs/46868317379), [46868316485](https://github.com/nestarasup-sys/AutoMake/actions/runs/46868316485), [46868316265](https://github.com/nestarasup-sys/AutoMake/actions/runs/46868316265) **aprovados**: demo 13 clipes e pasta preservada, cancelamento sem MP4/staging, gestos e recentes, export e playback do pacote. [Artefato experimental da branch 15597736624](https://github.com/nestarasup-sys/AutoMake/actions/runs/46868317379/artifacts/15597736624), não é a main. Não mergeada. Ao sincronizar com #25, preservar diálogo de volume, atalhos não devem interceptar campos de texto do diálogo de áudio.
- [PR #29](https://github.com/nestarasup-sys/AutoMake/pull/29), [98e39277](https://github.com/nestarasup-sys/AutoMake/commit/98e392778dba9c358685e49c3f5d2e04fe88a1bf): baixado e examinado inventário real 15595375089, 536 binários/436928050 bytes; triagem 9 famílias (Frei0r 176, Qt 116, outros 99, LADSPA 96, MLT módulos 26, FFmpeg 10, IA/voz 8, MLT core 3, Shotcut ferramentas 2). Script e 5 testes, CI inventário [46868567540](https://github.com/nestarasup-sys/AutoMake/actions/runs/46868567540) e Python 46868567792 aprovados; [relatório 15596074958](https://github.com/nestarasup-sys/AutoMake/actions/runs/46868567540/artifacts/15596074958); CodeQL 46868567818 aprovado. PR #29 **mergeada** em [c881091d](https://github.com/nestarasup-sys/AutoMake/commit/c881091db49b30b13c463af85b72966ccb7387a9). Nomes são candidatos, não licenças comprovadas.
- [PR #30](https://github.com/nestarasup-sys/AutoMake/pull/30), [b8dda709](https://github.com/nestarasup-sys/AutoMake/commit/b8dda709872a73e3e20452da3f12bc0d6d0403a8): verificação/cópia ZIP em blocos de 1 MiB com progresso e event loop, cancelamento limpa staging antes da extração, teste rejeita ZIP falso, cancela cópia do ZIP verdadeiro e repete até extrair. [CI MLT 46869110890](https://github.com/nestarasup-sys/AutoMake/actions/runs/46869110890), build 46869110899 em andamento. Não mergeada. Reconciliar bloco setupCli em main.cpp com #25/#28; não executar tar antes do hash. Sem teste físico de responsividade.
- **9/23 gates completos.** Próximo: verificar #25/#28/#30, integrar somente CI aprovado, resolver mudanças concorrentes em main.cpp, Main.qml, ProjectController e workflows, revalidar pacote atualizado. Mapear fontes/licenças e construir runtime separado. Aceite GUI físico, áudio audível, Windows limpo, AMD e documentário narrado permanecem pendentes. Workflows iniciados seguem no GitHub; não há trabalho do agente sem sessão ativa.

## Continuação — trim integrado, ganho medido e preparação guiada do runtime (02/12/2026)

- [PR #24](https://github.com/nestarasup-sys/AutoMake/pull/24) **mergeada** em [400aa169](https://github.com/nestarasup-sys/AutoMake/commit/400aa16902f9efc46ffcbfa71730a314a3e26c3d). [CI MLT 46864405482](https://github.com/nestarasup-sys/AutoMake/actions/runs/46864405482), [gestos 46864405512](https://github.com/nestarasup-sys/AutoMake/actions/runs/46864405512) e main 46866238457/46866238431 aprovados. Trim bilateral, correção de fade e avisos integrados.
- [PR #25](https://github.com/nestarasup-sys/AutoMake/pull/25) inicialmente falhou no CI 46864621601 porque ffmpeg.exe não estava no PATH (persistência e export tinham passado). Resolvido com decodificação via Qt QAudioBufferOutput, sincronizando #24 em [000edf3e](https://github.com/nestarasup-sys/AutoMake/commit/000edf3e5011ec80337d490b8572ed0a13dd0921). [CI integrado 46866480086](https://github.com/nestarasup-sys/AutoMake/actions/runs/46866480086) **aprovado**: ganho medido -12,0008 dB (191998 amostras em cada arquivo, RMS 0,0847105 -> 0,0212763). Python 46866480055 e CodeQL 46866479994 aprovados. Build/gestos 46866479993 e matriz de perfis 46866480051 em andamento; não mergear antes de confirmar.
- [PR #26](https://github.com/nestarasup-sys/AutoMake/pull/26), [3eae34d1](https://github.com/nestarasup-sys/AutoMake/commit/3eae34d154aacd3ff9cabc7f2a3b818655f3150a): assistente Preparar motor, abre página upstream, aceita ZIP oficial baixado pelo usuário, verifica SHA-256 da cópia antes de extrair com tar.exe do sistema, prepara distribuição intacta local e configura melt.exe. Sem admin, instalação silenciosa ou redistribuição. Arquivos de licença preservados, 512 MiB máx de ZIP/2 GiB livres. Hash/cópia síncronos, extração assíncrona cancelável. CI testa ZIP falso e verdadeiro e usa runtime extraído nos renders. [46866796943](https://github.com/nestarasup-sys/AutoMake/actions/runs/46866796943) e [46866796705](https://github.com/nestarasup-sys/AutoMake/actions/runs/46866796705) em andamento. Não mergeada. Reconciliar main.cpp, Main.qml e workflow com #25 antes de integrar.
- [PR #27](https://github.com/nestarasup-sys/AutoMake/pull/27), [b09c03ea](https://github.com/nestarasup-sys/AutoMake/commit/b09c03eaf8059eab3e9346a6c9cb6a6cd66cea67): testa exportação 1080p30 e playback com o EXE portátil isolado do Qt de desenvolvimento, motor externo upstream fixado separado em temp, FFprobe e relatório de export; prévia regenerada automaticamente nas mudanças de app em main. [CI 46866979851](https://github.com/nestarasup-sys/AutoMake/actions/runs/46866979851) em andamento; não mergeada. Não inclui runtime/MP4 de teste no ZIP. 
- Pacote último confirmado [main 46864170546](https://github.com/nestarasup-sys/AutoMake/actions/runs/46864170546/artifacts/15595607299), anterior a #24/#25/#26. Não dizer que contém assistente.
- **9/23 gates completos.** Próximos: CI #25, #26 e #27, integrar sequencialmente e reconciliar mudanças concorrentes, gerar prévia integrada atualizada; teste físico Windows 11, áudio audível, diálogos, documentário narrado e auditoria de distribuição ainda necessários. Assistente é solução intermediária para evitar configuração manual de MLT, não runtime mínimo redistribuível F3.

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

Plano definitivo: [execução até v1.0](../docs/PLANO_ENTREGA_AUTOMAKE.md), [gates verificáveis](../planning/marcos.json), [ADR playback](../docs/ADR-002-PLAYER-PREVIEW.md). CI de gates [46842363475](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363475) aprovado; F0 3/3, F1 2/5, F2 1/5, F3 0/5, F4 0/5. **Próximo trabalho técnico exato:** [#7 playback com áudio](https://github.com/nestarasup-sys/AutoMake/issues/7), seguido de relink GUI e documentário de 3 minutos. **CodeQL Python aprovado** no [CI 46842917119](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842917119). Alertas existentes devem ser inspecionados na guia Security; job aprovado não garante código livre de vulnerabilidades.


## NOVO PLANO EXECUTIVO — 02/12/2026

**Meta de verdade:** baixar AutoMake no Windows 11, importar roteiro JSON, relinkar mídia, editar timeline, assistir com áudio e exportar MP4, sem comandos técnicos.

- [Plano de entrega até v1.0](../docs/PLANO_ENTREGA_AUTOMAKE.md)
- [GitHub/ChatGPT: pesquisa e uso](../docs/GITHUB_E_CHATGPT_PARA_AUTOMAKE.md)
- [Gates de aceite](../planning/marcos.json); [CI de saúde 46842363475](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363475): 6/23 com evidência; release 1.0 BLOQUEADA
- [52 testes Python aprovados](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363365), em Windows e Linux
- [Licença MIT própria](../LICENSE) e [decisão técnica](../docs/ADR-001-ARQUITETURA-E-LICENCA.md); dependências externas mantêm próprias licenças
- Issues: [#7 playback](https://github.com/nestarasup-sys/AutoMake/issues/7), [#8 relink Qt](https://github.com/nestarasup-sys/AutoMake/issues/8), [#9 documentário real](https://github.com/nestarasup-sys/AutoMake/issues/9), [#10 pacote Windows](https://github.com/nestarasup-sys/AutoMake/issues/10) e [#11 export 1080p](https://github.com/nestarasup-sys/AutoMake/issues/11).

**Prioridade P0 imediatamente a seguir:** playback contínuo com áudio sincronizado e seek rápido. Fazer uma issue/entrega por vez, provar com CI Windows e teste manual da interface. Não declarar software pronto só com protótipo e vídeo sintético.


**Objetivo deste arquivo:** permitir que outro chat/agente retome o desenvolvimento imediatamente, sem depender do histórico da conversa. É a fonte de continuidade; consulte também o código e o CI, que têm precedência sobre afirmações históricas. **Atualizado em 02/12/2026.**

## CONTEXTO ATUAL VALIDADO — 02/12/2026 (ler primeiro)

- **Auditoria de 47 arquivos anteriores** e mapa de riscos em [docs/AUDITORIA-INTEGRAL-2026-12-02.md](../docs/AUDITORIA-INTEGRAL-2026-12-02.md).
- **Quadros de preview gerados pelo próprio AutoMake + MLT** aprovados no [CI 46839275588](https://github.com/nestarasup-sys/AutoMake/actions/runs/46839275588). `FramePreviewAdapter` produz PNG por quadro, `TimelinePanel.qml` exibe faixas, zoom, cursor e arrasto horizontal. **Não é playback contínuo; arrasto não foi validado manualmente.**
- **QText + título com propriedade fade-in** implementados, renderização de título visível validada no [CI 46839867684](https://github.com/nestarasup-sys/AutoMake/actions/runs/46839867684). Falta verificar a curva de fade com precisão.
- **Narração automática do JSON** em Python e C++ sem duplicar voz explícita. CI importou `examples/peixes-desaparecidos.json`, conferiu 4 clipes, 3 avisos de mídia ausente e exportou MP4 com título: [CI 46840469465](https://github.com/nestarasup-sys/AutoMake/actions/runs/46840469465).
- **47 testes Python aprovados** com `jsonschema==4.26.0` (MIT, somente dev/CI), Linux/Windows e Python 3.11/3.13: [CI 46840707890](https://github.com/nestarasup-sys/AutoMake/actions/runs/46840707890).
- Código permanece desktop Windows, Qt6/C++20, motor MLT externo sob licença original, offline, com 21 fontes comunitárias verificadas no catálogo anterior.
- **Próxima ação recomendada:** playback contínuo com áudio e cache de frames; teste manual da timeline arrastável; shapes, gráficos/infográficos 2D, legendas temporizadas e export equivalente; auditoria das licenças de distribuição.

**Trate o restante deste documento como histórico cronológico; o código e o último CI têm prioridade.**

## ATUALIZAÇÃO DE SUCESSÃO MAIS RECENTE — TIMELINE BÁSICA APROVADA

**EDIÇÃO BÁSICA CONFIRMADA EM CI WINDOWS:** [execução 46837310603](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837310603) passou. `AutoMake.exe --edit-smoke` moveu o clipe "overlay" de frame 30 para 25, desfez, refez, reabriu o projeto e comprovou o valor persistido; na mesma execução, `--render-project` exportou MP4 com **90 quadros, 3,008 segundos e vídeo+áudio**. Também passou o smoke de UI e empacotamento da [execução Qt 46837305710](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837305710).

A edição QML possui mover início ±1s, aparar fim ±1s, excluir, desfazer e refazer com salvamento atômico `QSaveFile`. Ainda faltam drag-and-drop, transições, preview e render de textos/gráficos/3D. **36 testes Python passaram** em Windows/Linux no [CI 46836799622](https://github.com/nestarasup-sys/AutoMake/actions/runs/46836799622).

**PRÓXIMA TAREFA IMEDIATA:** integrar player de preview e seeking por frame; depois implementar seleção visual e drag-and-drop de clipes preservando a estrutura JSON e undo/redo. Corrigir texto, gráficos e 3D no render por camadas de animação/presets. Para referência, o exportador funcional está em `app/src/VideoEngineAdapter.cpp` e `MltProjectWriter.cpp`.

## ATUALIZAÇÃO RECENTE — RENDER PELO APP (02/12/2026)

- **Primeiro MP4 exportado pelo AutoMake.exe, não apenas pelo melt externo:** [GitHub Actions 46836689757](https://github.com/nestarasup-sys/AutoMake/actions/runs/46836689757) passou. O C++/Qt converte projeto JSON para XML MLT, executa `melt.exe` por `QProcess` e gera vídeo+áudio, 90 frames e duração 3,008s verificados por FFprobe.
- Código: `app/src/MltProjectWriter.{h,cpp}`, `app/src/VideoEngineAdapter.{h,cpp}`; QML tem configuração de executável MLT e botão de exportação experimental; CLI `--render-project <projeto> <saida.mp4> <melt.exe>`.
- **Não é ainda um editor pronto:** sem player de preview contínuo, efeitos 2D/3D complexos, textos/gráficos renderizados, timeline drag/drop. Exportador atual só aceita vídeo/imagem/áudio, recusa outros tipos explicitamente e exige runtime MLT confiável instalado/separado.
- Novo código de edição básica: `ProjectController` agora suporta mover início/aparar duração/excluir/undo/redo com salvamento JSON atômico, botões QML. Teste `--edit-smoke` verificou persistência do ajuste e passou no [CI 46837310603](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837310603).
- **Próxima prioridade exata:** confirmar CI de edição; corrigir falhas; desenvolver preview/seek de quadros e depois timeline visual drag/drop e texto/2D.

## ESTADO VERIFICADO MAIS RECENTE — RODADA DE 02/12/2026

**TODOS OS QUATRO PACOTES DE FONTE DERAM CERTO:** [GitHub Actions — execução 46834017139](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834017139) concluiu com sucesso o checkout/verificação SHA de **21 bibliotecas**, empacotadas como `AutoMake-deps-core` (~55 MB), `AutoMake-deps-media` (~6 MB), `AutoMake-deps-graphics` (~344 MB) e `AutoMake-deps-ai` (~84 MB). Os ZIPs temporários expiram em **09/12/2026**. O Blender é o 22º item no catálogo e permanece intencionalmente fora dos downloads automáticos (código imenso; ferramenta 3D externa).

**PRIMEIRO RENDER MLT FUNCIONOU:** [GitHub Actions — execução 46834362739](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834362739) concluiu com sucesso, verificou SHA-256 do Shotcut portátil oficial Windows v26.11.15, encontrou `melt.exe` e gerou `AutoMake-MLT-primeiro-MP4` (cor sólida, sem áudio). **Isso é um teste de motor externo, não a implementação de player/export dentro do AutoMake.** Artefato temporário.

**SUCESSÃO E GOVERNANÇA CRIADAS:** `AGENTS.md`, este arquivo e [docs/DEPENDENCIAS-E-REUSO.md](../docs/DEPENDENCIAS-E-REUSO.md), além do gerenciador `tools/manage_dependencies.py`, testes de catálogo, workflow de download em quatro grupos e smoke de render MLT Windows.

**PRÓXIMA TAREFA CONCRETA:** a prova MLT com duas faixas e áudio passou externamente. Implementar `VideoEngineAdapter`, preview/seek/export integrados no Qt e timeline real, com verificação adicional de duração e FPS. A licença de cada componente deve ser auditada antes de redistribuição. **Não declarar as 21 bibliotecas integradas; somente as fontes foram baixadas e verificadas.**

### Fechamento técnico da rodada (confirmado no CI)

- **21/21 fontes automáticas baixadas e empacotadas com sucesso** na [execução 46834017139](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834017139): quatro pacotes, `core` 55 MB, `media` 6 MB, `graphics` 344 MB e `ai` 84 MB, temporários até 09/12/2026; 22º item **Blender** está intencionalmente fora do download automático.
- **30 testes Python aprovados** no GitHub Actions (Python 3.11 e 3.13, Linux e Windows), incluindo importador, relink, catálogo e gerador da fixture MLT.
- **Primeiro MP4 básico MLT** e **segundo MP4 multifaixa MLT** aprovados via runtime oficial Shotcut/MLT no Windows: [run 46834362739](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834362739) e [run 46834728409](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834728409). Segundo arquivo tem duas faixas visuais e uma trilha WAV sintetizada, com verificações de container; artefato `AutoMake-MLT-prova-3faixas` temporário até 09/12/2026.
- A prova é via **`melt.exe` externo**, ainda **não** conecta MLT ao Qt nem gera vídeo diretamente pela timeline AutoMake.
- Código da fixture: `tools/generate_mlt_fixture.py`; testes: `tests/test_mlt_fixture.py`; documento: `docs/MLT_POC.md`; issue principal do backend: `#2`.
- **PRÓXIMA TAREFA CONCRETA ATUALIZADA:** desenvolver `VideoEngineAdapter` e integração inicial do MLT no aplicativo Qt (preview, posição em frames, áudio, export), preservando formato JSON próprio; testar com CI Windows. Depois adicionar controles de timeline, seleção e undo/redo. Não gastar mais tempo clonando bibliotecas sem integrar.

## PROMPT PARA O PRÓXIMO CHAT (COPIAR E COLAR)

> Você é o principal programador do projeto **AutoMake**, no repositório público `https://github.com/nestarasup-sys/AutoMake`. O proprietário autorizou trabalhar diretamente no repositório, implementar funcionalidades e reaproveitar bibliotecas gratuitas/open source com responsabilidade técnica.
>
> **Primeiro leia `AGENTS.md` e `handoff/CONTEXTO_SUCESSAO.md` na branch `main`.** Depois leia `docs/STATUS.md`, `docs/ROADMAP.md`, `docs/ARCHITECTURE.md`, `docs/DEPENDENCIAS-E-REUSO.md` e `deps/dependencies.lock.json`. Verifique commits, issues e execuções do GitHub Actions em tempo real. Não afirme que algo funciona apenas porque está documentado.
>
> Continue diretamente a **próxima tarefa técnica inacabada**, sem refazer arquitetura ou repetir perguntas respondidas: os 21 downloads e um render MLT externo multifaixa já foram validados. Agora desenvolva `VideoEngineAdapter` e conecte MLT ao aplicativo Qt com preview/seek/export, construa timeline editável e preserve a importação JSON e placeholders; libopenshot permanece concorrente. Faça commits/testes, atualize status e este arquivo, apresente os resultados e sugira próximos passos. **Não trabalhe em segundo plano nem prometa que continuará após a resposta.**
>
> Trabalhe em português brasileiro. Seu código e documentação são públicos: não exponha segredos, credenciais nem dados pessoais. Observe licenças de cada dependência.

## VISÃO E REQUISITOS CONFIRMADOS PELO PROPRIETÁRIO

- AutoMake será um editor desktop **Windows 11 Pro**, com hardware inicial **AMD Ryzen** e **GPU AMD**, inteiramente gratuito/local na primeira fase. Eventual infraestrutura online/IA em nuvem, só depois se valer a pena.
- Estilo **CapCut**: tela inicial com projetos recentes, temas claro/escuro, timeline de múltiplas faixas, qualquer elemento editável manualmente.
- O usuário escreve roteiro completo. Uma IA externa cria **JSON** com cenas, tempos, camadas, transições, movimentos e keyframes; o editor importa e cria novo projeto.
- O editor busca arquivos de mídia nas pastas explicitamente autorizadas do PC, sem escolher substituições automáticas. **Arquivo não encontrado vira placeholder visível com alerta, mantendo duração e posição.**
- Foco em vídeos explicativos e documentários narrados sem apresentador: animais, peixes, rios, mapas, gráficos, texto animado, desenhos, B-roll e cenas 2D/3D.
- Voz: importar narração externa (ex. ElevenLabs) e gerar voz local gratuita quando licenças/qualidade permitirem, com sincronização automática futura.
- Animações via parâmetros JSON e biblioteca de presets reaproveitáveis, editáveis. 3D gratuito é objetivo amplo; inicialmente pode renderizar externamente pelo Blender.
- O usuário delegou autonomia técnica para escolher boas tecnologias, bibliotecas open source e trabalhar no GitHub. **Não confundir essa autorização com obrigação de incorporar indiscriminadamente bibliotecas incompatíveis.**

## LINKS OFICIAIS E ORGANIZAÇÃO

- **GitHub público (fonte do código):** https://github.com/nestarasup-sys/AutoMake (branch `main`).
- **CI:** https://github.com/nestarasup-sys/AutoMake/actions .
- **Issues principais:** https://github.com/nestarasup-sys/AutoMake/issues/1 (Windows), https://github.com/nestarasup-sys/AutoMake/issues/2 (motor de vídeo), https://github.com/nestarasup-sys/AutoMake/issues/3 (timeline), https://github.com/nestarasup-sys/AutoMake/issues/4 (dependências/licenças).
- **Drive, para documentação complementar:** https://drive.google.com/drive/folders/1MyeT0dU4Vn8GrJYE1LuAbcJYPRwUdsPj .
- **Documento geral:** https://docs.google.com/document/d/1Rf1AXiQcbN2J7S4IFO_GMjhf1UR35rbPcsioLd-Yr6E/edit
- **Arquitetura anterior no Drive:** https://docs.google.com/document/d/1nZPJsqGHayy2Q8R7A61ArSywE0VS-GuWjg_IcJx7Arc/edit
- **Relatório técnico no Drive:** https://docs.google.com/document/d/1LArqLA0s0X9FqcnqntKTcj81H6SvtqBWUnCRyNWxN1o/edit
- Diretórios: `app/` C++/Qt/QML; `tools/` importador e relink Python; `tests/`; `examples/`; `schemas/`; `deps/` (catálogo e pins); `scripts/` (downloads), `.github/workflows/`, `docs/`, `handoff/`.

## O QUE ESTAVA REALMENTE IMPLEMENTADO ANTES DA RODADA DE DEPENDÊNCIAS

- Interface inicial C++20/Qt 6/QML: tela de projetos, alternância claro/escuro, abrir/importar JSON, lista visual de clipes e avisos; **não é editor completo**.
- Importador de referência Python: roteiro JSON v1, cenas, organização em frames, validações de paths e IDs, geração de projeto editável `project.automake.json` e placeholders. Relink de mídias por nome exato com CLI.
- 13 testes Python locais e workflow de CI em Windows/Linux com execuções aprovadas. Consulte CI para estado atual após novas alterações.
- Build C++/Qt Windows MSVC 2022 aprovado e teste automatizado de inicialização da UI aprovado: https://github.com/nestarasup-sys/AutoMake/actions/runs/46831249087 .
- Artefato provisório da interface Windows foi disponibilizado no CI por 14 dias, não um editor de vídeo funcional.
- MLT v7.42.0 e libopenshot v1.1.1 foram **baixados e conferidos por tags** via GitHub Actions Windows: https://github.com/nestarasup-sys/AutoMake/actions/runs/46832724386 .
- **Ainda NÃO implementado:** player/preview real, renderizador/export MP4, timeline arrastável, undo/redo, SQLite, indexação semântica, narração/TTS, animações completas 2D/3D, aceleração AMD e instalador final.

## ARQUITETURA DECIDIDA

- Código principal **C++20 + Qt 6/QML/Qt Quick**. Não Java como base.
- Construir UI e formato de projeto próprios; **não** copiar interfaces GPL de editores existentes.
- **MLT Framework é o primeiro candidato para motor de vídeo**, com libopenshot como alternativa caso integração, desempenho ou licença exijam. Não declarar motor final antes de prova de composição/render.
- FFmpeg para transcodificação, codecs, proxies/metadata; distribuição final depende das opções de licença do build.
- ProjectManager e TimelineModel próprios, independentes do backend de render. Dados da IA (`automake-script.json`) diferentes do arquivo de projeto editável (`project.automake.json`).
- Frames inteiros, FPS racional, salvamento atômico, mensagens claras de erro, mídia local autorizada.
- Módulos 2D via Qt, Manim externo opcional; 3D via importação glTF/GLB e Blender externo; voz via Windows SAPI e tecnologias locais opcionais.

## NOVA RODADA DE BIBLIOTECAS — FONTES E LICENÇAS

- Catálogo com **22 candidatos** (núcleo, mídia/áudio, gráficos, IA e Blender externo pesado) em `deps/dependencies.lock.json`. Cada entrada tem repositório, tag/ref, SHA fixo, licença reportada e flag de revisão.
- Script moderno de download/validação: `tools/manage_dependencies.py` (se já publicado — consulte a árvore e CI); clones sempre em `external/`, pasta ignorada pelo Git.
- Script histórico para quatro componentes: `scripts/obter-componentes.ps1`. Não remover sem migrar documentação/workflow.
- Licenças **GPL**, `NOASSERTION` e vozes/modelos têm risco de distribuição/ligação. **Baixar fontes não equivale a adicionar ao binário.** Evitar instalar e compilar 22 dependências automaticamente em toda build.
- **Blender** é grande e deve ser instalado como aplicação separada; não clonar todo o projeto para CI normal. **Não executar scripts arbitrários do JSON do usuário nem de fontes não auditadas.**
- O CI de downloads gerou com sucesso quatro pacotes temporários no run 46834017139. Verificar se ainda não expiraram em futuras sessões.

## PRÓXIMOS TRABALHOS EM ORDEM

1. **Concluir rodada de dependências:** validar manifest de SHAs e licenças; executar CI de download em grupos; corrigir falhas; registrar links aos artefatos/execuções com data de validade. Não misturar automaticamente fontes de terceiros ao código do AutoMake.
2. **Spike do MLT no Windows:** compilar/binarizar MLT e dependências existentes; criar um exemplo determinístico com 2 vídeos + áudio; executar seek e export MP4; verificar duração e FPS. Caso trave, medir libopenshot em prova equivalente.
3. **VideoEngineAdapter:** contrato C++ de carregamento, preview, seeking, efeitos simples, áudio, exportação e erros. Isolar backend real do estado do projeto.
4. **Timeline Qt editável:** seleção, clipes multifaixa, drag/drop, corte e undo/redo, salvamento/reabertura sem deslocamento.
5. **Relink na interface:** ferramentas para localizar arquivos faltantes sem substituição automática.
6. **Animações e sincronização:** keyframes 2D, presets, gráficos, legendas, voz, 3D externo.
7. **Produção:** proxies, render GPU AMD quando suportado, testes em hardware, instalador, revisão de licenças.

## COMO O AGENTE DEVE OPERAR

- Ao iniciar nova sessão: ler este arquivo e `AGENTS.md`, depois verificar **GitHub Actions**, commits recentes, árvore, issues e documentos atualizados.
- Preferir GitHub conectado para editar; nunca adivinhar que um commit ocorreu. Fazer commit, ler de volta a árvore/arquivo e verificar CI.
- Atualizar este handoff e `docs/STATUS.md` depois de cada entrega; registrar **o que foi realmente executado** e o que está apenas previsto.
- Exigir sucesso dos testes Python e de compilação Windows relevantes, registrar comando e links.
- Se a conexão Github estiver sem permissão de escrita, descrever limitação e não prometer publicação fictícia.
- Se CI externo estiver pendente, dizer que está pendente, não prometer conclusão posterior automaticamente.
- Não alterar código ou arquivos de outros repositórios do proprietário.

## SINAL PARA O PRÓXIMO CHAT

**Ação concreta inicial:** verifique a última execução da workflow de download de dependências (se existir) e avance com um teste real de composição/render no MLT Windows, enquanto preserva a importação JSON e a timeline própria. Atualize este arquivo ao final.

### Continuação planejada depois desta entrega

A [issue #5 — Player de preview e seeking](https://github.com/nestarasup-sys/AutoMake/issues/5) detalha a próxima implementação, baseada na exportação que já funciona. Também foi corrigido nos controles QML o passo de 1 segundo para usar o FPS racional de cada projeto, em vez de fixar 30 quadros; confirmar CI Windows da revisão em https://github.com/nestarasup-sys/AutoMake/actions antes de declarar essa última correção aprovada. Priorizar preview de vídeo e áudio, playhead, seeking preciso e, depois, drag-and-drop da timeline; manter `project.automake.json` como fonte editável e preservar placeholders.

## Fechamento CI da correção FPS — 02/12/2026

A última revisão da branch `main` inclui `ProjectController.frameStep`: os botões de deslocar/aparar **1 segundo** agora usam a taxa racional de frames do projeto (24/30/60 etc.) e não mais 30 quadros fixos. Foram verificados dois workflows Windows na mesma revisão:

- [QT Windows 46837970975](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837970975) — compilação MSVC/Qt6, smoke de abertura QML e pacote portátil `AutoMake-Windows-prototipo` **aprovados**, artefato temporário até 16/12/2026.
- [Exportação MLT 46837971066](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837971066) — C++/Qt, teste edição/undo/redo/reabertura e export MP4 com vídeo/áudio **aprovados**, artefato temporário até 09/12/2026.

O próximo desenvolvimento é a [issue #5 — preview/seek por frames](https://github.com/nestarasup-sys/AutoMake/issues/5), seguida de arrastar-e-soltar na timeline e renderização de gráficos/textos/3D. O backend permanece dependente do `melt.exe` externo escolhido pelo usuário e não foi testado na GPU AMD física.
