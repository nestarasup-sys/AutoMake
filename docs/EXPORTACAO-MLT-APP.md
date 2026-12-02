# Exportação MP4 experimental pelo AutoMake (C++/Qt + MLT)

**Status:** implementação inicial conectada à interface Qt, com **primeira exportação MP4 aprovada no CI Windows em 02/12/2026**. A disponibilidade e qualidade de renderização devem ser avaliadas pelos resultados mais recentes do [teste de integração Windows](https://github.com/nestarasup-sys/AutoMake/actions/workflows/mlt-app-integration.yml). Não é um editor completo.

## Arquitetura da exportação

```
project.automake.json
         |
         v
MltProjectWriter (Qt/C++, valida dados)
         |
         v
XML temporário MLT (producers, playlists, faixas, transições)
         |
         v
VideoEngineAdapter (Qt/QProcess, sem shell)
         |
         v
melt.exe externo -> MP4 H.264 + AAC
```

- `MltProjectWriter` lê somente o formato de projeto versionado v0.1.0, sem alterar o projeto original.
- Arquivos ausentes continuam presentes na timeline, mas viram lacunas neutras na exportação; não se substituem automaticamente por outra mídia.
- Exportação inicial: vídeo, imagens e áudio que já tenham um `resolvedPath` local válido.
- Tipos ainda não suportados (texto, shape e 3D) ou sobreposições na mesma faixa **são recusados com erro explícito**, para não gerar silenciosamente um vídeo incorreto.
- Faixas separadas recebem transformação de composição MLT; o motor é executado como processo local `QProcess`, sem passar por shell.
- A integração **não distribui** Shotcut nem copia sua interface GPL. O usuário escolhe um `melt.exe` de instalação MLT/Shotcut confiável.
- O adaptador foi isolado para permitir backend alternativo (libopenshot) sem alterar o arquivo `project.automake.json`.

## Testando manualmente no Windows

1. Baixe a versão portátil oficial do Shotcut em https://shotcut.org/download/ ou no [GitHub oficial](https://github.com/mltframework/shotcut/releases). As dependências e licenças são do projeto original. Não baixe executáveis desconhecidos.
2. Extraia o runtime em uma pasta local e localize `melt.exe`.
3. Abra o AutoMake, selecione **Configurar MLT** e aponte para o `melt.exe`.
4. Crie/abra um projeto com somente vídeos, imagens e áudios locais disponíveis (sem elementos não suportados).
5. Use **Exportar MP4** e selecione o destino. O status será exibido; é possível cancelar o processo.
6. Se algum arquivo estiver faltando, mantenha o placeholder e faça relink da mídia antes de exportar, se desejar que ela apareça no vídeo.

## Modo de teste automatizado

O executável suporta uma opção de comando para testes reprodutíveis:

```powershell
AutoMake.exe --render-project "C:\Projetos\MeuProjeto\project.automake.json" "C:\Videos\teste.mp4" "C:\Shotcut\melt.exe"
```

O [workflow MLT do aplicativo](../.github/workflows/mlt-app-integration.yml) gera duas mídias de cor sintética, sintetiza uma faixa WAV e cria um projeto de 90 frames a 30 fps. Em seguida invoca o **AutoMake.exe** (não apenas melt.exe), verifica que o MP4 contém vídeo e áudio via `ffprobe`, duração aproximada de 3s e contagem de quadros quando disponível.

O teste acima **não** comprova que a pré-visualização interativa já funciona. Também não mede desempenho da GPU AMD real.

## Limites de segurança e qualidade

- Não executar comandos do JSON: somente lista fixa de argumentos para `melt.exe`.
- Não passar caminhos por `cmd.exe` ou PowerShell. Todos os caminhos de clipes devem existir localmente.
- O usuário escolhe o executável externo; deve confiar no fornecedor e fazer download da fonte oficial.
- A versão inicial recusa clipes sobrepostos na mesma faixa. Normalizar o modelo e adicionar transições complexas depois.
- Não embutir runtime Shotcut/MLT GPL em instalador do AutoMake sem auditoria das licenças e distribuição adequadas.
- O export não implementa presets de texto, gráficos, animações 2D/3D, keyframes avançados nem preview de múltiplas faixas.
- Cancele a renderização se necessário; arquivos de saída parcialmente gerados devem ser verificados antes de utilizá-los.

## Próximos passos

1. Fazer o teste de exportação Qt/MLT Windows passar e guardar evidência do MP4.
2. Obter/prover runtime MLT pela distribuição oficial, com instalação/licença revisada.
3. Criar monitor de preview e seeking por frames do mesmo backend.
4. Introduzir modelo de timeline editável com drag-and-drop, undo/redo e salvamento.
5. Renderizar textos, animações e gráficos com qualidade comparável entre preview e exportação.

## Evidência de integração nativa aprovada

A execução [46836689757](https://github.com/nestarasup-sys/AutoMake/actions/runs/46836689757) concluiu com sucesso todas as etapas: compilou Qt/C++, verificou checksum do runtime MLT, gerou ativos de teste, exportou através do **AutoMake.exe** e confirmou no FFprobe 90 frames, vídeo + áudio, duração de **3,008 segundos**. Artefato temporário `AutoMake-Qt-MLT-export-MP4`. Isso valida o primeiro caminho de exportação, não o preview ou recursos animados avançados.

## Edição persistente integrada com export (teste 46837310603)

A workflow do aplicativo moveu o clipe `overlay` do quadro 30 para 25 usando o controlador C++, desfez/refez a ação, verificou persistência ao reabrir `project.automake.json` e exportou MP4 a partir do projeto editado. [Execução aprovada](https://github.com/nestarasup-sys/AutoMake/actions/runs/46837310603). A UI dispõe de botões para mover/aparar/excluir e de desfazer/refazer, mas não tem ainda drag/drop de clipes nem preview ao vivo.
