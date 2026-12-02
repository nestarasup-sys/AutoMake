# Títulos e narração — primeira camada de documentários no AutoMake

**Atualização:** 02/12/2026. O objetivo é transformar instruções narrativas em elementos realmente renderizáveis e editáveis, sem depender de serviços pagos.

## Textos de roteiro na composição MLT

O `MltProjectWriter` está evoluindo para traduzir clipes `type:"text"` em um **producer MLT qtext**, com `text`, `style.fontSize`, `style.color` e um filtro `brightness` com alfa animável quando o roteiro pedir `animation.preset:"fade-in"`. Essa tecnologia já existe no MLT; não é necessário copiar o editor Shotcut.

Fontes originais:
- [MLT qtext — Producer](https://www.mltframework.org/plugins/ProducerQtext/)
- [MLT brightness — Alpha animável](https://mltframework.org/plugins/FilterBrightness/)
- [MLT XML — Representação de producers, filters e transitions](https://mltframework.org/docs/mltxml/)

As propriedades são tratadas como dados. Texto tem comprimento limitado e a cor passa por validação `#RRGGBB`; o projeto não executa scripts externos. Presets diferentes de fade-in serão recusados até existir uma tradução fiel.

**Validação esperada:** gerar dois PNGs pelo mesmo projeto, antes e depois do título, e exigir imagens diferentes mantendo outros clipes estáticos; exportar MP4 com vídeo e áudio. Até o CI confirmar, o comportamento do título é **implementação em validação** e não funcionalidade aprovada.

## Narração raiz declarativa

Um roteiro como:

```json
{
  "narration": {
    "mode": "import",
    "assetId": "voice01",
    "text": "Narração do roteiro.",
    "offsetFrames": 0
  }
}
```

deve criar automaticamente um clipe `type:"audio"` na timeline editável quando a IA não especificar outro clipe de áudio com o mesmo `assetId`.

O importador Python ganhou esta regra:
- A referência deve apontar para uma mídia declarada como `kind:"audio"`.
- `offsetFrames` precisa estar dentro da duração total da montagem.
- Se a mesma mídia já estiver em um elemento de áudio da timeline, **não duplicar**.
- Se o arquivo não estiver numa pasta autorizada, manter `status:"missing"` e um aviso, sem inventar outro áudio.
- A duração da voz placeholder vai do offset ao último quadro do roteiro; ao importar o áudio real, sincronismo e velocidade precisarão de refinamento posterior.

A implementação equivalente em C++/Qt é uma tarefa imediata. A ferramenta `automake_relink.py` continua válida para corrigir caminhos posteriormente.

## Evolução planejada

1. Confirmar título estático e fade-in no render MLT/Windows, com teste de quadro.
2. Garantir paridade de importação Python/C++ com narração automática.
3. Renderizar `shape`, gráficos e overlays 2D com valores JSON explícitos.
4. Gerar narração local via API de voz do Windows quando disponível; áudio externo continua primeira opção.
5. Adicionar legendas por palavra, alinhamento automático com `whisper.cpp` opcional.
6. Integrar presets de câmera/posição/keyframes com paridade entre export e preview.

**Não entregue ainda:** TTS integrado, narração com qualidade humana automática, legendas por palavra, animações 3D e sincronização por fonema.

A [auditoria integral](AUDITORIA-INTEGRAL-2026-12-02.md) registra os motivos e critérios de aceitação.
