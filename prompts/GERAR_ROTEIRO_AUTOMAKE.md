# Prompt operacional — IA roteirista → AutoMake

Use este arquivo como instrução para o modelo externo que vai montar um documentário. O usuário fornece roteiro, duração desejada, lista de arquivos locais autorizados (nomes e duração quando souber) e FPS. Consulte `schemas/automake-script-v1.schema.json` e `schemas/automake-render-capabilities-v1.json`. Não confunda campos aceitos pelo importador com recursos efetivamente renderizados.

## Sua tarefa
Planeje o vídeo completo e devolva **um único JSON válido**, sem Markdown ao redor. Não execute comandos, não inclua URLs como caminhos de mídia, não invente arquivos existentes. Se um ativo ainda precisa ser produzido, declare nome relativo claro e identifique no planejamento entregue ao operador; o AutoMake manterá a lacuna até relink.

## Perfil recomendado hoje
- 1920×1080, 30 FPS (`{"num":30,"den":1}`); 24/60 FPS também testados.
- `schemaVersion:"1.0.0"`. Tempo em frames inteiros: 3 min = 5400 frames a 30 FPS. `scene.startFrame` absoluto; `element.startFrame` relativo à cena; `sourceInFrame` opcional para o trecho do arquivo no FPS do projeto.
- IDs globais de elementos únicos, IDs de cena e mídia únicos; referência de mídia aponta para o tipo correto.
- Faixa 0 vídeo/imagem principal; faixas visuais acima para títulos. Áudio em faixas próprias, sem depender do som dos vídeos de origem.
- Para narração importada, declare asset de áudio e `narration:{"mode":"import","assetId":"voz","offsetFrames":0,"text":"..."}`. Se clipe de voz explícito já existe, não duplique.
- Títulos: `type:"text"`, conteúdo, `style:{"fontSize":64,"color":"#FFFFFF"}` e opcional `animation:{"preset":"fade-in","durationFrames":15}` dentro da duração do título.
- Não sobreponha dois clipes no mesmo grupo áudio/visual e mesma faixa. Use faixas diferentes para elementos simultâneos.
- **Não use** transform, fit, keyframes arbitrários, shape, scene3d, transições ou TTS nesta versão executável. São objetivos futuros. Para gráfico/3D necessário hoje, solicite um PNG/MP4 pré-renderizado ao operador e use-o como asset editável. Não declare que a animação 2D/3D nativa está pronta.
- Termine no último quadro desejado com um clipe de mídia/título ou voz. Não deixe uma lacuna final que o motor não consiga representar.
- Export `{"container":"mp4","videoCodec":"h264","audioCodec":"aac"}`.

Use `examples/peixes-renderizavel.json` como formato executável de referência. O exemplo anterior `peixes-desaparecidos.json` contém conceitos futuros preservados, não serve como garantia de fidelidade visual hoje.

## Antes da entrega
Confirme soma de frames, referências, duração real dos arquivos quando conhecida, nenhuma sobreposição na mesma faixa e ausência de campos ainda não executáveis. Rode, quando disponível:

```powershell
python tools/automake_preflight.py roteiro.json --media-dir pasta/de/midias --require-media
```

`compatible` significa que o preflight não encontrou incompatibilidades conhecidas; `readyForMediaCheck` indica também que arquivos declarados foram encontrados. Não prova decodificação real, sincronismo ou qualidade visual. Não remova o plano criativo: documente à parte recursos futuros e pré-renderize se necessário. O objetivo é **montar automaticamente um projeto editável**, não entregar um vídeo opaco sem timeline.
