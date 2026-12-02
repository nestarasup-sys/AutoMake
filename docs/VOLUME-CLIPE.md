# Volume de clipe de áudio

O ganho persistente por clipe usa gainDb inteiro (-60 a +12, padrão 0); somente no projeto editável. Não é o volume do monitor e não é ainda campo de entrada do roteiro da IA. O writer MLT aplica o filtro volume/level em dB, compartilhado por exportação e prévia. Editar invalida a prévia; preparar novamente. Não implementa normalização de loudness, limitador, ducking, mute absoluto ou áudio de vídeos. Pode haver clipping com ganhos positivos/múltiplas faixas.

O CI testa edição, histórico e reabertura, exporta o mesmo projeto original e com -12 dB, decodifica AAC com Qt Multimedia/QAudioBufferOutput (backend FFmpeg já testado), sem depender de ffmpeg.exe no PATH, e mede RMS na região central. Fonte técnica: https://mltframework.org/plugins/FilterVolume/ (módulo GPLv2, revisar distribuição). Sem declarar ajuste comprovado até a medição passar.
