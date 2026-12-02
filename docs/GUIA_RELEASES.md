# Política de prévia, beta e release — AutoMake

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
