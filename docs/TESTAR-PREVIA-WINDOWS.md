# Testar a prévia Windows do AutoMake

**Prévia experimental, não é release final.** Windows 11 x64. O ZIP inclui o executável, bibliotecas Qt e um roteiro sintético curto com seis cenas, títulos, imagens e áudio de pulsos. Não contém `melt.exe`; para preparar a prévia e exportar, configure um runtime MLT confiável e compatível. O Qt Multimedia pode incluir DLLs FFmpeg próprias para reprodução.

## Teste sem instalar ferramentas de programação
1. Baixe o artefato de prévia da execução Actions indicada no README/status. Extraia o ZIP inteiro em uma pasta local; não execute de dentro do arquivo compactado.
2. Abra `AutoMake.exe`. Se o Windows sinalizar um binário desconhecido, confira a origem oficial do artefato e o SHA-256; não desative proteções do sistema.
3. Clique em **Abrir demonstração incluída** e escolha uma pasta vazia. Alternativamente, clique em **Importar JSON**; selecione `demo/automake-script.json`, a pasta `demo/media` e uma pasta nova/vazia para o projeto.
4. Confira 13 clipes, seis cenas e zero avisos. Os padrões gráficos e pulsos WAV são sintéticos, não uma narração humana.
5. Use **Preparar motor**, abra o link oficial, baixe e selecione o ZIP portátil Windows x64 indicado; a aplicação verifica e prepara o motor local. Se já tiver MLT, use a opção de selecionar `melt.exe`. Prepare a prévia; reproduza, pause, busque um quadro, ajuste volume e teste a timeline. Depois de editar, prepare outra prévia.
6. Exporte MP4 com um nome novo. Feche/reabra o projeto e confirme a edição preservada.

## Relatar problemas
Anote versão/commit do pacote, Windows, CPU/GPU, erro, etapa e se o áudio era audível. Não envie caminhos pessoais, vídeos privados ou credenciais para uma issue pública.

## Verificação técnica
`BINARY-INVENTORY.json` registra caminhos relativos, tamanho, SHA-256 e metadados de DLLs/EXEs. `SHA256SUMS.txt` acompanha o ZIP. A compilação verifica a inicialização do executável empacotado com o PATH do Qt de desenvolvimento removido e importa a demonstração. Isso ainda **não equivale** a um teste em Windows 11 limpo, não prova todas as dependências redistribuíveis e não encerra a auditoria de licenças. Materiais de licença disponíveis na instalação Qt são copiados, quando presentes; precisam ser revisados antes de release pública estável.

A configuração local `qt.conf` aponta para plugins e módulos QML do próprio pacote; o plugin offscreen é incluído para o smoke headless, enquanto a interface normal usa qwindows. Referências oficiais: [Qt deployment Windows 6.8](https://doc.qt.io/qt-6.8/windows-deployment.html) e [qt.conf](https://doc.qt.io/qt-6/qt-conf.html). A primeira tentativa isolada expirou; a correção foi aprovada no CI 46860461758 e na main 46860929440.

O CI também verifica o ZIP final sem extraí-lo: confere SHA-256 externo, todos os EXEs/DLLs contra o inventário, revisão do código e os arquivos mínimos da demonstração. O relatório `package-verification.json` acompanha o artefato. A verificação não substitui assinatura digital, teste físico ou auditoria de licenças.

### Teste integral do pacote
O workflow da prévia passa a ser disparado também por mudanças do aplicativo na `main`, cancelando builds de pacote anteriores na mesma branch. Antes de publicar, testa o executável empacotado sem o PATH de desenvolvimento do Qt: importa a demo, exporta 1080p30 H.264/AAC com runtime externo oficial verificado por SHA-256 e valida por FFprobe 180 quadros/6 segundos; testa reprodução, pausa, busca e buffers de áudio. O relatório `portable-export-report.json` acompanha o ZIP. Runtime e MP4 de teste ficam fora do pacote, não são redistribuídos. Não comprova áudio audível nem substitui teste em Windows físico.

O cursor funciona mesmo sem motor para permitir edição offline. A lista de recentes pode ser atualizada/removida sem apagar arquivos. Avisos de mídia podem ser consultados, exportação com placeholders exige confirmação, cancelamento limpa arquivos temporários, e há botões para abrir as pastas do projeto e do último MP4. Ctrl+Z/Ctrl+Y (atalhos padrão do sistema) operam no histórico quando o editor está ativo; os diálogos mantêm seu próprio foco.
