# Dependências e reaproveitamento da comunidade — AutoMake

**Data: 02/12/2026 · Estado: seleção e download de fontes, não integração de motores.**

Objetivo: reaproveitar o máximo de software gratuito útil, sem trazer 20 engines para a aplicação nem vincular código de licenças incompatíveis. `deps/dependencies.lock.json` é o **catálogo versionado** e única fonte das referências exatas. Cada `sha` tem 40 caracteres e foi observado na API oficial do GitHub nessa data.

## Regra de engenharia

1. **Núcleo:** priorizar MLT, libopenshot (alternativa), FFmpeg, libass e OpenTimelineIO para avaliação. Nenhum deles é incorporado ao binário atualmente.
2. **Módulos opcionais:** áudio, processamento gráfico, 3D, narração e IA local. Carregar somente quando a função demandar e após teste/licença.
3. **Clones de fonte:** em `external/<id>`, **ignorado pelo Git**. O script não executa, compila, instala ou vincula código baixado.
4. **Blender:** enorme e completo, usar aplicativo/binário externo sob instalação separada. Está registrado no catálogo com `download:false`; clonagem só se o desenvolvedor passar `--include-heavy` explicitamente.
5. **Licenças:** etiquetas são **informações iniciais reportadas**, não autorização jurídica. GPL, NOASSERTION e modelos de voz exigem revisão antes de embutir ou redistribuir. Pacotes temporários do CI contêm as licenças existentes nas fontes upstream; não têm licença própria substitutiva.
6. **Pins imutáveis:** cada checkout deve produzir exatamente a SHA do manifest. Se o upstream mover a branch/tag, o download deve **falhar**, não atualizar silenciosamente. Atualizações exigem revisão + novo commit do lock.

## Inventário (22 candidatos)

| ID | Grupo | Upstream oficial | Ref / SHA fixada | Licença reportada | Obtenção |
| --- | --- | --- | --- | --- | --- |
| `mlt` | core | [mltframework/mlt](https://github.com/mltframework/mlt) | `v7.42.0` / `11e84ecf42e1` | LGPL-2.1 ⚠ revisão | Fonte clonável |
| `libopenshot` | core | [OpenShot/libopenshot](https://github.com/OpenShot/libopenshot) | `v1.1.1` / `cf0b398c7ff9` | LGPL-3.0 ⚠ revisão | Fonte clonável |
| `ffmpeg` | core | [FFmpeg/FFmpeg](https://github.com/FFmpeg/FFmpeg) | `master` / `34ea6f715f24` | NOASSERTION ⚠ revisão | Fonte clonável |
| `opentimelineio` | core | [AcademySoftwareFoundation/OpenTimelineIO](https://github.com/AcademySoftwareFoundation/OpenTimelineIO) | `main` / `363d71e8a986` | Apache-2.0 | Fonte clonável |
| `libass` | core | [libass/libass](https://github.com/libass/libass) | `0.17.5` / `4a05d8127f52` | ISC | Fonte clonável |
| `libsndfile` | media | [libsndfile/libsndfile](https://github.com/libsndfile/libsndfile) | `1.2.2` / `72f6af15e8f8` | LGPL-2.1 ⚠ revisão | Fonte clonável |
| `opus` | media | [xiph/opus](https://github.com/xiph/opus) | `v1.5.2` / `ddbe48383984` | NOASSERTION ⚠ revisão | Fonte clonável |
| `vidstab` | media | [georgmartius/vid.stab](https://github.com/georgmartius/vid.stab) | `v1.1.2` / `92bc0b0f369f` | NOASSERTION ⚠ revisão | Fonte clonável |
| `rubberband` | media | [breakfastquay/rubberband](https://github.com/breakfastquay/rubberband) | `default` / `e4296ac80b11` | GPL-2.0 ⚠ revisão | Fonte clonável |
| `soxr` | media | [chirlu/soxr](https://github.com/chirlu/soxr) | `master` / `945b592b7047` | NOASSERTION ⚠ revisão | Fonte clonável |
| `libplacebo` | graphics | [haasn/libplacebo](https://github.com/haasn/libplacebo) | `v7.387.0` / `275f7dea2792` | LGPL-2.1 ⚠ revisão | Fonte clonável |
| `opencv` | graphics | [opencv/opencv](https://github.com/opencv/opencv) | `5.1.0` / `e4f78fbcf1a7` | Apache-2.0 | Fonte clonável |
| `opencolorio` | graphics | [AcademySoftwareFoundation/OpenColorIO](https://github.com/AcademySoftwareFoundation/OpenColorIO) | `v2.6.0` / `10a43ec1df03` | BSD-3-Clause | Fonte clonável |
| `openimageio` | graphics | [AcademySoftwareFoundation/OpenImageIO](https://github.com/AcademySoftwareFoundation/OpenImageIO) | `v3.2.3.0` / `3b65ccf4fcc1` | Apache-2.0 | Fonte clonável |
| `openexr` | graphics | [AcademySoftwareFoundation/openexr](https://github.com/AcademySoftwareFoundation/openexr) | `v3.5.5` / `486e238dd28b` | BSD-3-Clause | Fonte clonável |
| `assimp` | graphics | [assimp/assimp](https://github.com/assimp/assimp) | `v6.0.6` / `a79ff6bbce54` | NOASSERTION ⚠ revisão | Fonte clonável |
| `directxtex` | graphics | [microsoft/DirectXTex](https://github.com/microsoft/DirectXTex) | `may2026` / `4feb3e11a020` | MIT | Fonte clonável |
| `manim` | ai | [ManimCommunity/manim](https://github.com/ManimCommunity/manim) | `v0.22.1` / `16ea443e2a5f` | MIT | Fonte clonável |
| `whisper` | ai | [ggml-org/whisper.cpp](https://github.com/ggml-org/whisper.cpp) | `v1.9.6` / `96ec4d9823e9` | MIT | Fonte clonável |
| `llama` | ai | [ggml-org/llama.cpp](https://github.com/ggml-org/llama.cpp) | `v1.1.0` / `171527522610` | MIT | Fonte clonável |
| `piper` | ai | [OHF-Voice/piper1-gpl](https://github.com/OHF-Voice/piper1-gpl) | `v1.8.0` / `639388b6317f` | GPL-3.0 ⚠ revisão | Fonte clonável |
| `blender` | heavy | [blender/blender](https://github.com/blender/blender) | `main` / `fd3895131164` | NOASSERTION ⚠ revisão | Manual, fora do CI |

## Download seguro e reproduzível no Windows

Requer Git for Windows e Python 3.11+:

```powershell
python tools/manage_dependencies.py validate
python tools/manage_dependencies.py list
python tools/manage_dependencies.py download --group core --destination external
python tools/manage_dependencies.py download --group media --destination external
python tools/manage_dependencies.py download --group graphics --destination external
python tools/manage_dependencies.py download --group ai --destination external
```

Para baixar apenas um componente, use `--name mlt` ou outro ID do catálogo. Por padrão o script não sobrescreve pastas já existentes; isso evita perder mudanças e bloquear atualizações silenciosas. Para repetir uma obtenção, exclua conscientemente **somente** a pasta `external/<id>` correspondente depois de salvar seu trabalho.

A opção `--strip-git` remove o histórico local após comparar SHA, indicada **somente** quando o objetivo é empacotar o código-fonte como artefato sem histórico. Use `--include-heavy --name blender` apenas se desejar baixar o código gigante do Blender e tiver espaço/disponibilidade; é desnecessário para desenvolver o editor inicial.

## Pacotes gerados pelo GitHub Actions

Workflow: [Catálogo e pacotes de fontes open source](../.github/workflows/dependency-bundles.yml).

- Valida pins e roda testes offline do catálogo.
- Em runners Windows x64, baixa cada grupo separadamente.
- Confere commit esperado, gera `AUTOMAKE_SOURCE_INFO.json` por projeto.
- Remove as pastas .git e gera ZIP de **fontes**, não de instaladores, plugins funcionais, modelos ou bibliotecas pré-compiladas.
- Publica artefatos temporários `AutoMake-deps-core`, `AutoMake-deps-media`, `AutoMake-deps-graphics`, `AutoMake-deps-ai` por 7 dias, **se** a execução terminar com sucesso.
- Para baixar, abra a execução no GitHub Actions e selecione o artefato. Arquivos não são enviados ao repositório Git nem instalados automaticamente no aplicativo.

**Importante:** execuções com status queued/in progress não garantem que o ZIP exista. Verificar cada job e o artifact antes de reportar resultado.

## Próxima prova de conceito que realmente importa

Escolher MLT (prova A) e construir C++/Qt/MLT ou aplicação mínima de processamento que comprove: duas faixas com clipes, áudio contínuo, seek, render MP4 1080p e tempos em frames exatos. Medir CPU, RAM, estabilidade e compatibilidade do pipeline FFmpeg/MLT no Windows. Fazer avaliação equivalente de libopenshot só se necessária. **Somente depois** disso integrar a engine em `VideoEngineAdapter`.

## Notas de segurança

- Dependência clonada não é confiável só porque está no GitHub. Não executar `setup.py`, CMake, scripts de instalação ou pós-build sem inspeção.
- Não carregar código arbitrário descrito no JSON gerado pela IA. Usar apenas operações declarativas permitidas e modelos fixos.
- Repositório público: não colocar token GitHub, credencial, modelos privados ou dados da máquina.
- Não habilitar plugins que realizem download indiscriminado de mídia com direitos autorais; fonte autorizada é o computador do usuário.
- Conferir licenças específicas de codecs distribuídos, módulos e vozes antes do lançamento.

## Documentos relacionados

- [Arquitetura](ARCHITECTURE.md)
- [Estado real](STATUS.md)
- [Roteiro](ROADMAP.md)
- [Handoff para novos chats](../handoff/CONTEXTO_SUCESSAO.md)
