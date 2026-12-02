# Política de segurança — AutoMake

**Estado:** protótipo em desenvolvimento, não adequado para abrir arquivos de origem não confiável sem isolamento.

## Relato responsável
Não publique vulnerabilidades exploráveis, tokens ou dados pessoais em uma Issue pública. Caso o mantenedor habilite **Private Vulnerability Reporting** nas configurações Security do GitHub, utilize esse recurso. Se ainda estiver desabilitado, abra uma Issue sem detalhes técnicos sensíveis pedindo um canal privado.

## Escopo inicial de risco
- JSON gerado por IA nunca deve executar comandos; caminhos de mídia limitados às pastas explicitamente autorizadas.
- Não executar programas de terceiros baixados sem verificar origem, checksum e licença.
- Acompanhar dependências Qt/FFmpeg/MLT e versões pinadas; evitar modelos/vozes com licenças desconhecidas.
- Releases exigem compilação Windows + teste de mídia real + inventário de licenças; CI não substitui análise de arquivos maliciosos.
- Nunca copiar segredos para logs GitHub Actions ou documentos públicos.

A política será aprimorada antes de publicar a primeira versão beta.
