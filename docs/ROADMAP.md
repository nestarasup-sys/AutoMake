# Roteiro do AutoMake

**Status:** protótipo, sem motor de vídeo integrado.

- [x] Especificação arquitetural inicial
- [x] Importador JSON de referência e exemplos
- [x] Protótipo de interface C++/Qt/QML
- [x] Testes unitários do importador
- [x] Workflow GitHub Actions (execução no GitHub a verificar)
- [ ] Compilação do aplicativo no Windows 11 com Qt 6 e MSVC
- [ ] Spike libopenshot para reprodução, seek, faixas, áudio e exportação MP4
- [ ] Benchmark MLT como alternativa ao libopenshot
- [ ] Timeline editável: seleção, arrastar, aparar, desfazer/refazer
- [ ] Salvamento confiável, autosave e recuperação
- [ ] Catálogo de mídias SQLite, miniaturas, proxies e relink
- [ ] Textos, gráficos, transições e keyframes 2D
- [ ] Narração local e sincronização com cenas
- [ ] 3D com modelos externos e Blender
- [ ] GPU AMD, renderização e instalador
- [ ] Revisão de licenças e testes de qualidade

## Aceite do motor de vídeo

1. Exibir duas faixas simultâneas e reproduzir uma trilha de áudio.
2. Seeking consistente a 24/30/60 FPS.
3. Exportar MP4 com duração e sincronização corretas.
4. Salvar e reabrir o mesmo projeto sem deslocar frames.
5. Compilar de forma reproduzível no Windows 11 x64.

A integração com libopenshot/MLT só será declarada concluída após os testes.

## Avanço de implementação

- [x] Ferramenta CLI para reconectar arquivos ausentes sem deslocar clipes
- [x] Quatro testes para relink e segurança, totalizando 13 testes locais
- [ ] Integrar o relink ao painel de mídias da interface Qt
- [ ] Validar o build Windows da interface em GitHub Actions

## Reaproveitamento de bibliotecas existentes

- [x] Pesquisar projetos open source e confirmar licenças principais
- [x] Selecionar MLT v7.42.0 para primeiro teste, libopenshot v1.1.1 como alternativa
- [x] Criar script de checkout dos códigos oficiais no Windows
- [x] Verificar downloads dos dois motores via GitHub Actions
- [ ] Compilar dependências completas e integrar primeiro motor com `VideoEngineAdapter`
- [ ] Testar vídeo, seek, transições e export MP4 em Windows
- [ ] Criar integração opcional de gráficos com Manim e narração Windows SAPI
