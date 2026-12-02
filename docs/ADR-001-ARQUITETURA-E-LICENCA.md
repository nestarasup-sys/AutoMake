# ADR-001 — Arquitetura e licença escolhidas para a primeira versão
**Decidido:** 02/12/2026 • **Estado:** adotado; requisitos de distribuição de terceiros ainda em auditoria.

## Decisão central
**Não recomeçar do zero e não fazer fork de um editor completo.** Continuar o AutoMake existente em C++20/Qt6/QML e usar **MLT + FFmpeg** como motor sob `VideoEngineAdapter`. Manter armazenamento em `project.automake.json` editável e scripts importados separados do formato salvo.

### Por quê
- Qt já compila em Windows/MSVC e tem protótipo QML com timeline.
- MLT já produziu MP4 real via `AutoMake.exe` e preview por quadros no CI.
- Fazer fork de Shotcut/Kdenlive adicionaria grande custo de manutenção e decisões GPL que não ajudam o MVP.
- Trocar para Java, Electron ou Rust nesta fase jogaria fora validações e não resolveria os maiores bloqueios: preview com áudio e distribuição de runtime.

## Backend de vídeo
F1: substituir render por frame (nova instância `melt.exe`) com consumer/decoding persistente para áudio/vídeo em Qt. Manter export via MLT; medir latência e sincronismo. Não obrigar aceleração AMD para sucesso funcional, mas fornecer fallback CPU.

F2: projeto JSON fonte da verdade, UI e engine mostram os mesmos efeitos. Faixas de voz, texto, imagem e placeholders têm contratos separados.

F3: incluir runtime/deps dentro do pacote Windows após licença/perfil de build e notices auditados; o usuário **não** deverá baixar Shotcut só para usar AutoMake beta.

## Licenciamento
Código original AutoMake: **MIT**, para facilitar forks, colaboradores e opções comerciais futuras; não é declaração de licença para Qt/MLT/FFmpeg, modelos de voz, fontes, vídeos, imagens ou terceiros. Ao redistribuir GPL/LGPL é necessário cumprir obrigações conforme a construção real; possibilidade de não embutir módulos inadequados. O repositório antes era público sem licença; MIT passa a autorizar reutilização dos arquivos originais, sujeito a direitos de terceiros.

## Não incluídos na promessa de MVP
IA local avançada, 3D nativo completo, geração de modelos, animação de personagem, editor equivalente ao CapCut inteiro, mercado de plugins, streaming e render distribuído. Essas funções seguem no backlog V2, não bloqueiam um documentário narrado editável.

## Revisão desta decisão
Reconsiderar MLT apenas se prova reproduzível Windows revelar falhas graves de áudio/preview/export e a alternativa libopenshot demonstrar melhora real; uma decisão escrita não substitui benchmark. Reconsiderar licença de distribuição após inventário binário e parecer técnico/jurídico quando necessário.
