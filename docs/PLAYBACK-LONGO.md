# Teste de reprodução prolongada

O smoke de três segundos já comprovou proxy + pausa + seek + retomada e buffers de áudio. Este teste separado usa o roteiro de 180 segundos / 30 fps e reproduz **até EndOfMedia**, sem acelerar o relógio. Requer a mesma composição MLT da exportação, ao menos 4320 dos 5400 quadros (tolerância de 20% a descartes no runner), posição final >=179 s, relógio de reprodução entre 175 e 240 s e ao menos 171 s de áudio PCM decodificado. Registra timestamps finais quando fornecidos pelo backend. Não aceita só metadados.

O runner headless não possui necessariamente dispositivo de som. Buffers de áudio e timestamps demonstram decodificação, mas não provam áudio audível, sincronismo perceptual, qualidade de edição manual ou desempenho na GPU AMD. A prova de 180 s pode falhar por tempo de renderização, configuração Qt/MLT, consumo de memória ou recursos do runner; investigar logs sem diminuir o aceite.

Execução: AutoMake.exe --playback-long <projeto.json> <melt.exe>. O job de 30 FPS executa o teste depois de validar o MP4. O gate long_preview não deve ser marcado antes do CI concluir e da revisão das evidências.
