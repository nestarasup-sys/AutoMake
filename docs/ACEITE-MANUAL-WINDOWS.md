# Aceite manual em Windows 11 — AutoMake

Este documento é roteiro de validação, não resultado. Não marcar gates como concluídos sem evidência. Usar prévia mais recente aprovada da main, mídia original própria/sintética e pasta descartável; nunca usar a única cópia de projeto importante.

## Identificação do ensaio

- Commit do pacote / URL Actions / checksum SHA-256:
- Windows (versão/build), CPU, GPU, driver, RAM:
- Runtime MLT (versão e procedência); dispositivo de áudio:
- Data do ensaio, resultado de cada passo (PASS / FAIL / NÃO TESTADO):
- Para falhas: sequência, mensagem, arquivo de log sanitizado, captura opcional. Não publicar mídia privada, caminhos de usuário ou credenciais.

## Alpha — interface e playback

1. Extrair pacote completo; abrir AutoMake.exe normalmente. Importar demo/automake-script.json com demo/media e pasta nova/vazia. Confirmar 13 clipes, seis cenas, zero avisos.
2. Configurar melt.exe confiável externo; preparar prévia e reproduzir. Confirmar som audível, vídeo, pausa, retomada e seek. Para o teste de sincronismo usar versão de 180s e referências de áudio/visual alinhadas; registrar discrepância, se observada. Pulsos sintéticos não comprovam voz humana.
3. Selecionar um clipe e arrastar para posição e faixa livres. Conferir tempo/faixa. Aparar pela borda direita; tentar colisão (deve recusar). Desfazer/refazer; salvar, fechar e reabrir. Conferir posições e duração.
4. Preparar preview novamente após alteração. Não reaproveitar proxy antigo como evidência.

## MVP — mídia ausente, edição e export

5. Importar a mesma demo em pasta de projeto diferente, selecionando uma pasta de mídia vazia. Confirmar sete placeholders. Selecionar clipe ausente; cancelar diálogo e verificar que nada mudou. Tentar arquivo de nome diferente e confirmar recusa. Escolher arquivo original; repetir para todos. Conferir zero avisos, duração, posições e undo/redo; fechar/reabrir.
6. Editar título, dividir clipe e exportar MP4 em nome novo; confirmar vídeo e áudio reproduzíveis. Tentar exportar para caminho existente: deve recusar sem alterar arquivo.
7. Repetir com documentário de pelo menos 180s, mídias autorizadas e narração humana própria. Importar, editar, relinkar, assistir, salvar/reabrir e exportar pela interface. Validar resolução, FPS, duração, áudio e sincronismo. Não substituir este teste por render CLI sintético.

## Beta e recuperação

8. Em projeto de teste, fazer duas edições, recuperar a revisão anterior em arquivo novo; comparar e abrir ambas. Testar interrupção abrupta somente sobre cópias descartáveis. Registrar se foi possível recuperar e se a mídia fonte ficou intacta.
9. Em Windows 11 limpo, testar pacote definitivo sem instalação de desenvolvimento. O pacote atual exige MLT externo, logo não satisfaz bundled_runtime. Teste AMD físico e fallback CPU continuam exigidos.

## Critério de decisão

Os resultados de 1–4 alimentam F1; 5–7 alimentam F2; 8–9 alimentam F3. Apenas evidência positiva dos critérios exatos permite editar planning/marcos.json. Falha crítica de crash, perda de dados ou sincronismo bloqueia release. Não confundir build aprovado, smoke headless ou render automatizado com teste manual.
