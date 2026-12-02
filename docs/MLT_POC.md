# Prova de conceito MLT — render Windows sem código copiado do Shotcut

**Estado em 02/12/2026:** ambos os testes passaram: MP4 básico de cor sólida e composição externa MLT com **duas faixas de vídeo + uma faixa WAV**, verificada no GitHub Actions Windows. Isso ainda não está integrado ao editor Qt.

## Motivação

Antes de construir a timeline completa, comprovar que é possível gerar um vídeo em um motor open source já existente (MLT) usando instruções de composição. O AutoMake manterá sua interface própria e seu formato JSON separado do XML MLT.

## Dependência temporária de prova

O pacote portátil oficial **Shotcut Windows x64 v26.11.15** contém um runtime funcional do MLT e `melt.exe`, utilizado **apenas no GitHub Actions para a prova de conceito**, sem redistribuí-lo dentro do AutoMake.

- Fonte: https://github.com/mltframework/shotcut/releases/tag/v26.11.15
- Arquivo: `shotcut-win64-26.11.15.zip`
- SHA256 verificado no CI: `d704c12a8ce6d1fbe1a13155578ee5cf36b749a26503500cce38d8e68f900b0d`
- Licenças: Shotcut é GPL, componentes como MLT/FFmpeg têm obrigações próprias. Não copiar UI do Shotcut nem redistribuir o binário empacotado sem revisão.

## Execuções

- **Render de cor sólida com `melt.exe`:** https://github.com/nestarasup-sys/AutoMake/actions/runs/46834362739 — sucesso, arquivo temporário `AutoMake-MLT-primeiro-MP4`.
- **Pipeline multifaixa validado:** [execução 46834728409](https://github.com/nestarasup-sys/AutoMake/actions/runs/46834728409) — sucesso, artefato `AutoMake-MLT-prova-3faixas` com MP4, XML e WAV; [workflow](../.github/workflows/mlt-render-probe.yml).

## Fixture multifaixa

A função Python `build_fixture()` gera:

- Vídeo principal: fundo vermelho, quadros 0–89.
- Sobreposição: azul nos quadros 30–89, aplicando `qtblend`.
- Áudio: tom WAV sintetizado localmente, de 3 segundos a 44,1 kHz.
- Perfil: 640x360, 30 fps, 90 quadros totais.
- Arquivo XML declarativo `automake-multitrack.mlt` e dados esperados `expected.json`.

O XML reflete o modelo MLT: producers -> playlists -> tractor/multitrack -> transitions -> consumer MP4. Baseado na documentação oficial: https://mltframework.org/docs/mltxml/ .

## Testes

- Gerador testado com `python -m unittest discover -s tests -p test_mlt_fixture.py -v`.
- O workflow Windows baixa o runtime oficial, verifica SHA256, cria a fixture, usa `melt.exe` e confirma que o MP4 foi criado. No render multifaixa, confere trilhas de vídeo/áudio via ffprobe quando encontrado, ou por identificadores de trilha `vide`/`soun` no contêiner.
- **Não considerar** que a UI AutoMake tem player, timeline ou exportação só por passar este teste.

## Próximo salto

1. A prova multifaixa já passou. Acrescentar verificação precisa de duração/frames e codecs com ffprobe, em vez de somente stream-presence; testar também vídeo real.
2. Adicionar `VideoEngineAdapter` C++ em `app/src` para encapsular o backend.
3. Criar uma tradução determinística de um subconjunto do JSON AutoMake para um projeto MLT, sem execução de scripts arbitrários.
4. Integrar preview, seek e export ao app Qt com UI de progresso.
5. Verificar visualmente e automaticamente duração, faixas, perfil e áudio; testar no hardware AMD do proprietário.

O objetivo é **reaproveitar o motor**, não copiar o editor Shotcut completo.
