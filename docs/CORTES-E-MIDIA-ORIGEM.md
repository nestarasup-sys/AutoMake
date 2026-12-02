# Divisão de clipes e ponto inicial da mídia

Mudança proposta nesta branch: `sourceInFrame` (padrão zero) indica o primeiro quadro da mídia no FPS do projeto, separado de `timelineStartFrame`. O writer MLT usa `entry in=sourceInFrame out=sourceInFrame+durationFrames-1`. Dividir um vídeo/áudio/imagem sem animação no cursor cria dois clipes com IDs distintos, duração total preservada e continuidade de leitura. Texto animado e keyframes não são divididos nesta implementação.

O comando `--split-smoke` valida posição, fonte, undo/redo e reabertura. O workflow MLT exporta a cópia dividida e verifica 90 quadros. A contagem de frames não prova continuidade pixel a pixel em uma fonte que muda; um teste com conteúdo temporal distinto é necessário antes de considerar a divisão plenamente validada. O corte pela interface ainda requer teste manual.

O schema v1 aceita o campo opcional; arquivos antigos continuam com offset zero. Limite de origem de 5 milhões de quadros. A edição não garante que o arquivo físico tenha duração suficiente, que é responsabilidade de validação de mídia futura.
