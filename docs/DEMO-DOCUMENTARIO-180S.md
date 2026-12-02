# Montagem de referência — aceitação do editor

## Rodada atual — 1080p comprovado, títulos editáveis e proteção de exportações (02/12/2026)

- Erro MSVC C2139 por classe QAudioDevice incompleta corrigido no [commit ee51ae86](https://github.com/nestarasup-sys/AutoMake/commit/ee51ae86edb6b511e5d3fa397738a6db204bbff0). [Build Qt Windows 46853387099](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853387099) aprovado.
- **Exportação 1080p/24, 30 e 60 FPS aprovada** no [CI 46853492874](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853492874). Os três casos importaram 13 clipes/0 avisos. 24 FPS: 144 quadros/6 s. 30 FPS: 5400 quadros/180,010667 s; render em 60,11 s no runner. 60 FPS: 360 quadros/6 s. Todos H.264/AAC e 1920x1080. Mídia sintética; não é benchmark AMD nem documentário real produzido manualmente pela GUI.
- A normalização dos caminhos Windows comprovou resolução das sete mídias de teste. Gate `1080p_2460` atualizado: **7/23 critérios** (não porcentagem de conclusão do app).
- [CI de integração 46853386834](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853386834) aprovou os passos relink, edição multifaixa, preview por PNG, export MP4, import/export com placeholders e FFprobe. Artefato AutoMake-Qt-MLT-export-MP4 publicado até 09/12/2026. Playback ainda em validação na consulta; não considerar gate completo.
- [PR #13](https://github.com/nestarasup-sys/AutoMake/pull/13) sincronizada com main no commit 1825b8c9, preservando as correções. Antes da sincronização, CI 46848877811 passou os passos de divisão, continuidade visual e export, mas falhou no playback. [58 testes Python na branch](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853824926) aprovados; CI integrado atualizado [46853824898](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853824898) deve ser conferido. Ainda não mergeada.
- [PR #14](https://github.com/nestarasup-sys/AutoMake/pull/14): diálogo para editar título, tamanho, cor e fade-in, com undo/redo, gravação e preview invalidado. [Build Qt aprovado 46853632584](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853632584); teste de hash antes/depois e export [46853632506](https://github.com/nestarasup-sys/AutoMake/actions/runs/46853632506) deve concluir. Teste manual pendente.
- [PR #15](https://github.com/nestarasup-sys/AutoMake/pull/15): exportação não destrutiva com staging temporário no volume do destino, recusa de sobrescrita, limpeza após conclusão/falha normal, teste de hash de mídia fonte e saída existente. Decisão de UX: usar nome novo para exportar. CI [46854053523](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854053523) e [build 46854053530](https://github.com/nestarasup-sys/AutoMake/actions/runs/46854053530) em validação. Não mergeada.
- Próximo: diagnosticar resultado do playback com logs Qt/FFmpeg; corrigir se falhar; sincronizar/validar/integrar PRs uma por vez, resolvendo eventuais conflitos de workflow e controlador. Testes GUI no Windows e áudio audível/sincronismo seguem pendentes. Não aumentar gates além da evidência disponível.


## Correções após resultados de CI — 02/12/2026

- [CI 46848088853](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848088853) chegou ao teste de playback (os passos anteriores, incluindo relink e edição multifaixa, foram concluídos); falhou no timeout do teste, código 53. Sem logs detalhados Qt na saída do programa GUI Windows. **Playback não aprovado.**
- [CI 46848475887](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848475887) falhou na checagem de clipes/avisos da importação dos três perfis; o executável retornou 0, mas os requisitos de mídia não foram cumpridos. Não há prova de MP4 1080p desses casos.
- [Commit 04998ec5](https://github.com/nestarasup-sys/AutoMake/commit/04998ec5030e7b6fe1c78130b6cde93ba84e3367): normaliza o caminho canônico com barras Qt e preserva a fronteira da pasta autorizada; instrumenta Qt via stderr em modo CLI; inicia reprodução quando o proxy está pronto, contabiliza buffers e frames após retomar, registra diagnóstico por segundo, mantém exigência de seek/pausa/áudio/vídeo. Permite timeout de render CLI configurável (30–1800 s; padrão 300). O teste longo usa 1200 s. Referências: [QFile](https://doc.qt.io/qt-6.8/qfile.html), [QMediaPlayer](https://doc.qt.io/qt-6.8/qmediaplayer.html).
- Novas execuções: [integração 46849308467](https://github.com/nestarasup-sys/AutoMake/actions/runs/46849308467), [1080p 46849308442](https://github.com/nestarasup-sys/AutoMake/actions/runs/46849308442), [build Windows 46849308439](https://github.com/nestarasup-sys/AutoMake/actions/runs/46849308439). **Ainda sem conclusão na consulta atual.** Não marcar os gates por conjectura.
- [PR #13](https://github.com/nestarasup-sys/AutoMake/pull/13) inclui prova mais forte de continuidade em fonte dinâmica (quadros diferentes antes da divisão, hash do quadro 75 igual após a divisão), [CI Python 46848877683](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848877683) e [build Qt 46848877671](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848877671) aprovados; integração [46848877811](https://github.com/nestarasup-sys/AutoMake/actions/runs/46848877811) ainda deve concluir. Sincronizar a branch com as correções da main antes de integrar, sem sobrescrever alterações. 
- **Progresso canônico permanece 6/23 gates**, pois a aprovação final da reprodução, diálogo/arrasto manual, 1080p e documentário real não foi alcançada. Priorizar diagnóstico e correções; não bloquear trabalho independente esperando CI.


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
