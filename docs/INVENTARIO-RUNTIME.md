# Inventário binário do runtime de referência

O lock `deps/runtime-windows.lock.json` fixa a versão e SHA-256 do ZIP Windows oficial já utilizado nos testes de MLT. O workflow `runtime-inventory.yml` baixa o ZIP do upstream e verifica a integridade antes de abrir. O inventariador Python lê entradas diretamente, sem extrair ou executar binários, publica apenas nomes relativos, tamanhos, hashes e candidatos a textos de licença. Recusa caminhos de escape, duplicatas sem distinção de maiúsculas, links simbólicos, ZIP criptografado ou acima dos limites. A lista de arquivos não é uma SBOM completa nem comprova as licenças.

A evidência é uma entrada para a auditoria F3: mapear cada binário a versão e fonte correspondente, verificar opções de build e licença efetiva (incluindo Qt, FFmpeg, MLT, libx264 e dependências transitivas), aprovar ou excluir componentes. O relatório marca distributionApproved=false sempre. Não redistribuir o ZIP do Shotcut por este workflow, nem presumir autorização por possuir hashes.

Fontes: [release oficial fixada](https://github.com/mltframework/shotcut/releases/tag/v26.11.15), [licenças MLT](https://mltframework.org/docs/install/), [FFmpeg](https://ffmpeg.org/legal.html), [obrigações Qt LGPL](https://www.qt.io/development/open-source-lgpl-obligations).
