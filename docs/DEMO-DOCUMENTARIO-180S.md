# Montagem de referência — aceitação do editor

## Gerar mídia original de teste

```powershell
python tools/generate_documentary_demo.py --output demo-180s --fps 30 --seconds 180
```

Gera seis cenas, seis PNGs procedurais, títulos, uma faixa WAV de pulsos sintéticos e roteiro JSON em 1080p/30 fps. Nenhum download, nenhuma imagem de terceiros. O WAV de teste **não é narração humana**; para testar material real, use `--narration-wav caminho.wav` com voz própria/licenciada de pelo menos 180 s. Use uma pasta vazia; o gerador recusa sobrescrever arquivos.

## Procedimento manual no Windows

1. Abra AutoMake e configure o runtime MLT confiável.
2. Importe `demo-180s/automake-script.json`, selecione `demo-180s/media` e uma nova pasta de projeto.
3. Confira 13 clipes e ausência de avisos. Prepare a prévia e reproduza; escute os pulsos e verifique os seis títulos.
4. Pause, busque 60 s, mova um título para outra faixa, apare sua borda, desfaça/refaça. Prepare a prévia de novo.
5. Feche, reabra, exporte MP4. Registre o hardware, versão/commit, comportamento do mouse, tempo de preparação e quaisquer erros.
6. Valide o MP4 sem interpretar a existência do arquivo como sucesso:

```powershell
python tools/verify_documentary_export.py --ffprobe C:\MLT\ffprobe.exe --video export.mp4 --expected demo-180s/expected.json --report relatorio.json
```

O verificador exige H.264, AAC, resolução, FPS, contagem exata de frames e duração. Não verifica sincronismo perceptual ou qualidade editorial. Se a edição mudar duração total, ajuste o caso de teste explicitamente.

## Perfis
O gerador aceita 24, 30 e 60 fps, de 6 a 180 segundos, sempre 1920x1080. Use clipes de 6 segundos para regressões rápidas e o projeto de 180 segundos para aceitação. O workflow de render longo é uma prova técnica automatizada; **não substitui o documentário de três minutos com voz real produzido inteiramente pela interface**, nem prova GPU AMD física. Gate F2 permanece pendente.

## Verificação automatizada

O [workflow de documentário 1080p](../.github/workflows/documentary-probe.yml) compila o AutoMake em Windows e testa 24 fps/6 s, 30 fps/180 s e 60 fps/6 s. Ele usa a CLI do aplicativo, não a interação manual; os resultados não demonstram por si só o sincronismo percebido ou a usabilidade no PC do usuário. O limite atual de 300 s do render CLI pode impedir a prova de 180 s em runners lentos, devendo ser tratado como limitação a medir e corrigir, não como prova de que a timeline esteja errada.
