# Política de prévia, beta e release — AutoMake

## Continuação — prévia portátil e relink integral (02/12/2026)

- A [PR #18](https://github.com/nestarasup-sys/AutoMake/pull/18) passou no [CI 46859579027](https://github.com/nestarasup-sys/AutoMake/actions/runs/46859579027), inclusive inicialização/importação do pacote isolado do PATH de desenvolvimento, ZIP temporário com demo de 6s e inventário de binários. Sincronizada com main em [18c4d1a2](https://github.com/nestarasup-sys/AutoMake/commit/18c4d1a23fcd5b39d014566848584016335bc14d). Python e CodeQL aprovados nessa revisão; [CI portátil 46860461758](https://github.com/nestarasup-sys/AutoMake/actions/runs/46860461758) ainda em andamento na consulta. Não mergeada.
- Enquanto o CI roda, foi criada [PR #19](https://github.com/nestarasup-sys/AutoMake/pull/19), [18d27ccf](https://github.com/nestarasup-sys/AutoMake/commit/18d27ccf955d06136ffcc7d4886c87986ea9d1c3): smoke C++ de relink verifica propriedades de todos os clipes, avisos, undo/redo e reabertura; novo teste importa montagem de 6s com sete placeholders, reconecta mídia original e exporta/valida 1080p H.264/AAC. [Integração 46860682435](https://github.com/nestarasup-sys/AutoMake/actions/runs/46860682435) e [build 46860682792](https://github.com/nestarasup-sys/AutoMake/actions/runs/46860682792) em andamento. Não é teste manual da GUI.
- **9/23 gates permanecem comprovados.** Próxima ação: verificar logs #18 e #19, corrigir falhas e integrar uma por vez se aprovadas, garantindo que não sobrescrevam mudanças da main; gerar pacote integrado e seguir [aceite manual Windows](https://github.com/nestarasup-sys/AutoMake/blob/main/docs/ACEITE-MANUAL-WINDOWS.md). Sem fechar gates de áudio, arrasto, relink ou documentário real sem evidência. MLT externo e auditoria de distribuição continuam pendentes.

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


## Última verificação prática da entrega — 02/12/2026

**Prévia Windows real publicada pelo CI:** [execução 46842605620](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842605620) **aprovada**, 52 testes Python + compilação Qt/MSVC + smoke de GUI + ZIP portátil `AutoMake-preview-Windows`, ~35 MB, com SHA256SUMS e aviso de dependências. O artefato expira em **16/12/2026**. **Não** contém runtime MLT, não é beta nem release 1.0.

Plano definitivo: [execução até v1.0](PLANO_ENTREGA_AUTOMAKE.md), [gates verificáveis](../planning/marcos.json), [ADR playback](ADR-002-PLAYER-PREVIEW.md). CI de gates [46842363475](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842363475) aprovado; F0 3/3, F1 2/5, F2 1/5, F3 0/5, F4 0/5. **Próximo trabalho técnico exato:** [#7 playback com áudio](https://github.com/nestarasup-sys/AutoMake/issues/7), seguido de relink GUI e documentário de 3 minutos. Status de CodeQL Python deve ser conferido no [Actions](https://github.com/nestarasup-sys/AutoMake/actions), não presumido.


## Antes de cada prévia
Execute `python tools/release_health.py`: relatório honesto de gates. Abra **Actions → Preparar prévia Windows (manual) → Run workflow**. O CI compila Qt no Windows, executa Python e smoke QML, prepara ZIP com arquivos do Qt, licença e aviso de **melt.exe externo**, gera SHA256 e publica artefato temporário. **Não é v1.0 e não contém MLT**.

## Primeiro beta distribuível
Resolver inventário real de binários Qt/MLT/FFmpeg/codec e licenças; testar em Windows 11 limpo e AMD real; rodar documentário completo pela GUI. Só depois criar tag `v0.9.0-beta.1` e GitHub **pre-release** com ZIP, SHA256 e notas. GitHub Releases é mais durável que artifacts do Actions.

## Versão 1.0
`python tools/release_health.py --strict` deve retornar 0. Isso é um gate de **declarações auditáveis**, não substitui CI/manual: conferir links de evidência, build reprodutível e testagem de aceitação. Criar tag `v1.0.0`, GitHub Release (não prerelease), ZIP portátil/instalador, licença MIT dos arquivos originais e obrigações das dependências, `SHA256SUMS.txt`, changelog e guia.

## Reversão
Se o instalador crashar ou perder projeto: não apagar tags antigas; marcar Release afetada como desaconselhada e criar patch `vX.Y.Z+1`; preservar backup dos projetos, fornecer instruções de recuperação.

## Atenção
Não há GitHub Release estável criado nesta rodada. O workflow manual disponibiliza **prévia de interface**, sem prometer editor pronto. Para ligar o runtime MLT ao pacote, primeiro cumprir licenças/compatibilidade e provar export sem instalação auxiliar.
