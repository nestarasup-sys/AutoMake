# Exportação não destrutiva

Proposta para o AutoMake: recusar destinos existentes, inclusive links simbólicos, e gerar o MP4 primeiro em pasta temporária exclusiva no mesmo volume do destino. Apenas depois de o MLT terminar com sucesso e produzir um arquivo não vazio, mover para o nome final por QFile::rename, que recusa sobrescrita. Se outra aplicação criar o destino durante o render, falhar sem substituir esse arquivo. Cancelamento/falha remove arquivos temporários; crash abrupto pode deixar uma pasta .automake-render-* residual. Não apagar essas pastas indiscriminadamente em próximas inicializações.

**Decisão de UX:** inicialmente, escolha um novo nome para cada exportação. Não implementar substituição silenciosa nem liberar sobrescrita de um arquivo fonte. Esta política prioriza a proteção das mídias locais.

A integração verifica que exportar sobre um vídeo de entrada e sobre o MP4 já criado retorna erro sem mudar seu SHA-256; também verifica ausência de pastas temporárias após sucesso normal. FFprobe continua verificando o arquivo final; tamanho de arquivo sozinho não demonstra integridade. O teste de cancelamento manual e simulação de falta de espaço continuam pendentes.
