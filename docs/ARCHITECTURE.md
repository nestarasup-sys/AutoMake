# Arquitetura técnica — AutoMake

**Estado:** proposta de arquitetura + protótipo inicial. Não existe ainda um motor de vídeo integrado.

## Produto

AutoMake será um editor Windows 11 com visual de timeline, inspirado na experiência de uso do CapCut, especializado em criar projetos editáveis a partir de JSON declarativo gerado por IA. A IA descreve as cenas; o programa encontra as mídias nas pastas locais autorizadas, monta clipes/legendas/gráficos e preserva placeholders quando arquivos faltam. O usuário sempre pode editar os elementos.

### Decisão fundamental

Não escrever todo o pipeline de vídeo do zero, nem fazer fork completo da interface do Shotcut/Kdenlive/OpenShot. O código do produto será próprio e incorporará bibliotecas especializadas com compatibilidade de licença verificada.

## Stack

| Camada | Tecnologia e decisão |
| --- | --- |
| Aplicativo | C++20, Qt 6/QML/Qt Quick |
| Desktop | Windows 11 Pro x64; Ryzen/Radeon |
| Motor de vídeo | **MLT v7.42.0** como primeira prova; **libopenshot v1.1.1** como concorrente |
| FFmpeg | Metadados, proxies, composição/encoder conforme motor escolhido |
| Banco local | SQLite para catálogo e projetos recentes (futuro) |
| JSON | Contrato versionado `schemaVersion: 1.0.0`; `JSON Schema 2020-12` ainda incompleto |
| 2D | Qt Quick e keyframes com interpolação (futuro) |
| 3D | Importação glTF/GLB, render Blender externo (futuro) |
| Voz | TTS local gratuito sujeito a licença dos modelos; importar WAV/MP3 |
| GitHub CI | Python unittest Windows/Linux; smoke build Qt/Windows |

A implantação inicial é **offline e gratuita**, sem serviços pagos obrigatórios. Online/IA em nuvem permanece extensível para o futuro, não dependência central.

## Componentes previstos

```
AutoMake
 ├── AppShell                # interface inicial, preferências, recente
 ├── ProjectManager          # criar / abrir / salvar / migrar
 ├── ScriptImporter          # JSON declarativo -> projeto editável
 ├── AssetResolver           # pastas autorizadas -> arquivo exato ou placeholder
 ├── TimelineModel           # faixas, clipes, seleção, undo/redo
 ├── VideoEngineAdapter      # libopenshot ou MLT por baixo da mesma API
 ├── Animation2D             # textos, gráficos, efeitos e keyframes
 ├── Animation3D             # cenas e cache de Blender
 ├── NarrationService        # TTS ou WAV/MP3 e alinhamento
 ├── ExportService           # renderização MP4 e aceleração se suportada
 └── JobQueue                # tarefas longas sem bloquear a UI
```

Os componentes parcialmente implementados incluem interface, importação, resolução de mídias, edição básica, preview por PNG e export MP4 por processo MLT. Reprodução contínua com áudio e distribuição legal do runtime ainda faltam.

## Dois tipos diferentes de JSON

**Roteiro JSON importado:** contém instruções da IA. Não é código executável, não permite chamadas arbitrárias a shell/Python e não pode acessar caminhos fora dos diretórios de mídia autorizados.

**Projeto `project.automake.json`:** estado da edição, independente do motor de vídeo, com posicionamento em frames, faixas, fontes e metadados. Deve sobreviver a mudanças de motor e a futuras migrações de versão.

## Estratégia para arquivos ausentes

1. Resolver apenas nomes/caminhos exatos em pastas liberadas pelo usuário.
2. Se não encontrado, manter clipe com início/duração e `status: missing`.
3. Avisar sobre o arquivo e permitir substituição/reconexão manual.
4. Nunca trocar automaticamente por arquivo parecido.
5. O protótipo já possui reconexão por CLI: `tools/automake_relink.py`. Interface gráfica ainda pendente.

## Precisão da timeline

Usar número inteiro de frames e FPS racional, por exemplo `{"num":30000,"den":1001}`. A timeline do projeto deve ser desacoplada dos tipos de dados próprios do motor de vídeo. Isso facilita salvar/reabrir sem desalinhar áudio e cenas.

## Segurança

- JSON é somente dados, não comando executável.
- Limitar tamanho, quantidade de elementos e tempo de processamento.
- Normalizar nomes de mídia, bloquear path traversal (`..`) e links simbólicos que saiam das pastas autorizadas.
- Nunca escanear todo o computador sem uma escolha explícita de pastas.
- Salvar projetos atomicamente, evitar corromper a edição no caso de interrupção.

## Etapas de implementação

1. **Validar Qt no Windows:** compilar protótipo e corrigir build/QML.
2. **Provar motor de vídeo:** MLT; se não atingir qualidade, testar libopenshot.
3. **Timeline editável:** cortar/mover/selecionar, undo/redo, projeto salvo.
4. **Importação madura:** schema completo, mídia local, indexador, relink na UI.
5. **Animações:** keyframes 2D, presets, gráficos, textos.
6. **Áudio e 3D:** narração local, sincronização, Blender.
7. **Produto distribuível:** GPU AMD, export 1080p/4K, testes de performance, instalador, conformidade com licenças.

## Critérios mínimos para o motor

- Compor no mínimo dois vídeos e uma faixa de áudio.
- Seek preciso e reprodução contínua.
- Exportar MP4 com sincronismo e duração corretos.
- Testar 24/30/60 fps em Windows 11/MSVC.
- Enquadrar 2D e, posteriormente, 3D sem diferenças entre preview e exportação.
- Verificar comportamento com GPU AMD e fallback por CPU.

## Referências

- [OpenShot libopenshot](https://github.com/OpenShot/libopenshot)
- [MLT](https://github.com/mltframework/mlt)
- [Shotcut](https://github.com/mltframework/shotcut)
- [Kdenlive](https://github.com/KDE/kdenlive)
- [Qt](https://doc.qt.io/qt-6/)
- [FFmpeg](https://ffmpeg.org/)
- [Blender](https://www.blender.org/)
- [JSON Schema Draft 2020-12](https://json-schema.org/draft/2020-12)

Documentação detalhada e decisões do produto também estão no Drive, na pasta `Projeto Editor AutoMake/01_Documentacao`. Este arquivo resume a arquitetura dentro do repositório.

## Fonte de verdade para dependências

A seleção de componentes da comunidade é controlada em [dependencies.lock.json](../deps/dependencies.lock.json), incluindo SHA e risco de licença. O download de fontes ocorre em grupos via GitHub Actions e não equivale a integração, build nem distribuição. Leia [DEPENDENCIAS-E-REUSO.md](DEPENDENCIAS-E-REUSO.md) antes de incorporar qualquer componente.
