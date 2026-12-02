# Inventário binário do runtime de referência

O lock `deps/runtime-windows.lock.json` fixa a versão e SHA-256 do ZIP Windows oficial já utilizado nos testes de MLT. O workflow `runtime-inventory.yml` baixa o ZIP do upstream e verifica a integridade antes de abrir. O inventariador Python lê entradas diretamente, sem extrair ou executar binários, publica apenas nomes relativos, tamanhos, hashes e candidatos a textos de licença. Recusa caminhos de escape, duplicatas sem distinção de maiúsculas, links simbólicos, ZIP criptografado ou acima dos limites. A lista de arquivos não é uma SBOM completa nem comprova as licenças.

A evidência é uma entrada para a auditoria F3: mapear cada binário a versão e fonte correspondente, verificar opções de build e licença efetiva (incluindo Qt, FFmpeg, MLT, libx264 e dependências transitivas), aprovar ou excluir componentes. O relatório marca distributionApproved=false sempre. Não redistribuir o ZIP do Shotcut por este workflow, nem presumir autorização por possuir hashes.

Fontes: [release oficial fixada](https://github.com/mltframework/shotcut/releases/tag/v26.11.15), [licenças MLT](https://mltframework.org/docs/install/), [FFmpeg](https://ffmpeg.org/legal.html), [obrigações Qt LGPL](https://www.qt.io/development/open-source-lgpl-obligations).

## Triagem real — ZIP de referência v26.11.15

Dados do artefato JSON [15595375089](https://github.com/nestarasup-sys/AutoMake/actions/runs/46862391393/artifacts/15595375089), inspecionado em 02/12/2026. Agrupamento exclusivo por nomes/pastas, não por licença confirmada:

| Família candidata | Binários | Bytes |
|---|---:|---:|
| Frei0r | 176 | 10227799 |
| Qt/QML | 116 | 89986848 |
| Outras dependências (individualmente pendentes) | 99 | 222200693 |
| LADSPA | 96 | 3662348 |
| Módulos MLT | 26 | 15588469 |
| FFmpeg | 10 | 33076536 |
| IA/voz (nomes candidatos) | 8 | 49660670 |
| MLT core/CLI | 3 | 903239 |
| Ferramentas Shotcut | 2 | 11621448 |
| Total | 536 | 436928050 |

Três candidatos a materiais de licença: `Shotcut/COPYING.txt`, `Shotcut/LICENSE`, `Shotcut/share/shotcut/elements/sounds/License - GDC Game Audio.pdf`. Não inferir que cubram todos os binários. Excluir módulos sem uso só depois de construir uma lista de dependências transitivas e verificar testes; não remover DLLs aleatoriamente. Prioridade: MLT core, módulos usados pelo writer (core, XML, avformat, Qt, mix, qtext, qimage, volume), FFmpeg e codecs, Qt, dependências transitivas; mapear a versão/build e fontes correspondentes. A triagem gera relatório reprodutível `runtime-triage.json` e deixa todos os grupos em unreviewed.
