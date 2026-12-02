# Bibliotecas prontas da comunidade — seleção AutoMake

Pesquisa realizada em **02/12/2026**. O objetivo é aproveitar projetos mantidos pela comunidade sem copiar o editor inteiro. Links são para os projetos originais; **não** há código de terceiros incorporado neste repositório. A integração real será medida por testes no Windows 11.

## Escolhas por prioridade

| Componente pronto | Repositório | Licença informada | Uso previsto | Decisão |
| --- | --- | --- | --- | --- |
| MLT Framework | https://github.com/mltframework/mlt | LGPL-2.1 (núcleo; plugins podem variar) | Motor de vídeo, montagem de faixas, filtros, transições, export | **Prova de conceito A**, versão `v7.42.0` |
| libopenshot | https://github.com/OpenShot/libopenshot | LGPL-3.0-or-later | Motor alternativo, timeline/keyframes e composição | **Prova de conceito B**, versão `v1.1.1` |
| FFmpeg | https://github.com/FFmpeg/FFmpeg | LGPL ou GPL conforme configuração | Leitura, proxies, codificação e MP4 | Essencial; integrar após auditar build/licenças |
| OpenTimelineIO | https://github.com/AcademySoftwareFoundation/OpenTimelineIO | Apache-2.0 | Importação/exportação e intercâmbio com outras timelines | Adotar como **intercâmbio futuro**, não como motor de vídeo |
| Qt Quick Timeline | https://github.com/qt/qtquicktimeline | Qt: verificar licença por módulo | Keyframes e interpolação de animações QML | Aproveitar no editor 2D; **não é timeline multifaixa de edição** |
| Manim Community | https://github.com/ManimCommunity/manim | MIT | Gráficos explicativos/infográficos e movimentos complexos 2D | Plugin opcional futuro, executado fora do processo |
| Blender | https://github.com/blender/blender | GPL-2.0-or-later | Cenas 3D, movimentos de câmera, render intermediário | Processador externo opcional futuro |
| whisper.cpp | https://github.com/ggml-org/whisper.cpp | MIT | Transcrição e alinhamento de narração/legendas offline | Integração futura, versão `v1.9.6` |
| Piper atual | https://github.com/OHF-Voice/piper1-gpl | GPL-3.0-or-later no motor, vozes têm licenças próprias | TTS local neural | Avaliar sem embutir agora; riscos de licença por voz |
| Windows Speech API | https://learn.microsoft.com/en-us/previous-versions/windows/desktop/ee431810(v=vs.85) | API de plataforma Windows | Voz robótica/gratuita com vozes já instaladas | **Primeira opção de narração básica offline** |

## Comparação dos motores: não reinventar tudo

### MLT: melhor primeira hipótese
- É um motor de edição não linear real, não um editor inteiro, utilizado por Shotcut e Kdenlive.
- A versão `v7.42.0` saiu em outubro de 2026; notas relatam correções de compatibilidade MSVC, módulos de GPU e trabalho com arquivos no Windows.
- Pode concentrar composição de faixas e efeitos sem precisarmos escrever uma engine própria.
- Ainda é necessário montar prova de conceito Windows/MSVC com faixas, áudio e exportação, antes de defini-lo como motor final.

### libopenshot: concorrente forte
- API de vídeo em C++, composição, keyframes e formato JSON próprio. Suporte Qt5/Qt6 nas instruções oficiais.
- A versão `v1.1.1` foi publicada em novembro de 2026.
- Pode oferecer integração mais simples para as cenas animadas, mas requer biblioteca de áudio própria e demais dependências.
- Não confundir JSON do OpenShot com `automake-script.json`. Continuar usando adaptador e formato de projeto independente.

**Decisão de engenharia atualizada:** testar **MLT primeiro**, com **libopenshot em paralelo** como plano B. A interface C++20/Qt6 existente permanece. Não substituir o motor antes da prova real no Windows.

## Ferramentas extras com ganho imediato

1. **Voz básica gratuita:** usar vozes instaladas no Windows via API SAPI/WinRT, sem depender de nuvem. Qualidade e disponibilidade da voz pt-BR variam por sistema.
2. **Aceleração AMD:** estudar suporte AMF do FFmpeg após detectar as capacidades reais da GPU. Não pressupor que toda a timeline rode na GPU.
3. **Textos e gráficos animados:** para efeitos simples, usar keyframes nativos Qt Quick; para animações documentais elaboradas, plugin Manim por templates fixos e render de clipes intermediários.
4. **3D:** Blender em processo separado apenas quando necessário; salvar parâmetros no projeto AutoMake, não executar scripts Python arbitrários vindos do JSON.
5. **Narração e legendas:** whisper.cpp reconhece fala, **não** gera voz. Piper gera voz, mas as licenças do motor e dos modelos devem ser analisadas separadamente.

## O que NÃO recomendamos copiar

- **Shotcut** (https://github.com/mltframework/shotcut) e **Kdenlive** (https://github.com/KDE/kdenlive): projetos GPL e complexos; usar como referência de fluxo de edição e composição, não copiar a UI.
- **Olive** (https://github.com/olive-editor/olive): excelente referência de arquitetura gráfica, mas o repositório principal teve última atividade em dezembro de 2024 na consulta feita; não é a escolha para motor principal.
- **Qt Advanced Docking System** (https://github.com/githubuser0xFFFF/Qt-Advanced-Docking-System): útil para interfaces Qt Widgets, mas AutoMake atualmente usa Qt Quick/QML; evitar introduzir QWidget sem necessidade.
- **Piper antigo** (https://github.com/rhasspy/piper): foi arquivado em 2025; não basear novo desenvolvimento nessa cópia.

## Como obter os códigos originais

No Windows com Git instalado, rode **por sua própria escolha** (não executa scripts de terceiros):

```powershell
./scripts/obter-componentes.ps1 -Componente mlt
./scripts/obter-componentes.ps1 -Componente libopenshot
./scripts/obter-componentes.ps1 -Componente whisper
```

O script baixa um clone superficial da **tag oficial indicada** em `external/` (ignorado pelo Git). Ele apenas baixa/checkout, sem compilar ou executar código externo. Ele exibe o hash do commit obtido; a tag sozinha não é garantia criptográfica e será fixada por SHA após a prova de conceito. Dependências de terceiros continuam distribuídas sob suas próprias licenças.

Para versões de produção, não usar automaticamente o branch `main` de bibliotecas externas. Testar versões estáveis, registrar o SHA e revisar notas de segurança.

## Critérios de aceitação antes da escolha final

1. Construir em Windows 11 x64/MSVC/Qt6.
2. Abrir vídeo, áudio e imagem; compor **duas faixas simultâneas**.
3. Exibir preview com seek, cortes e sincronismo a 24/30/60 fps.
4. Exportar MP4 e verificar quadros, duração e áudio.
5. Abrir novamente o projeto sem desalinhar a timeline.
6. Testar no Ryzen e GPU AMD reais; medir CPU/RAM/tempo de renderização.
7. Conferir licença de cada biblioteca, plugin, codec e arquivo de voz antes da distribuição.

### Fontes consultadas
- https://mltframework.org/
- https://github.com/mltframework/mlt/releases/tag/v7.42.0
- https://github.com/OpenShot/libopenshot/releases/tag/v1.1.1
- https://www.openshot.org/libopenshot/
- https://github.com/AcademySoftwareFoundation/OpenTimelineIO
- https://github.com/ManimCommunity/manim
- https://docs.manim.community/en/stable/installation/windows.html
- https://github.com/OHF-Voice/piper1-gpl/blob/main/docs/LICENSING.md
- https://ffmpeg.org/legal.html
- https://github.com/GPUOpen-LibrariesAndSDKs/AMF/wiki/FFmpeg-and-AMF-HW-Acceleration
