# Contribuindo com o AutoMake

O projeto recebe contribuições em português brasileiro ou inglês. O objetivo é **um editor Windows realmente utilizável**, não acumular bibliotecas sem integração. Antes de começar, leia [AGENTS.md](AGENTS.md), [plano executivo](docs/PLANO_ENTREGA_AUTOMAKE.md) e [status](docs/STATUS.md).

## Como contribuir
1. Abra ou escolha uma Issue com comportamento esperado e critério de aceite reproduzível.
2. Trabalhe numa branch `feat/...`, `fix/...` ou `docs/...`.
3. Envie PR com teste, resultado e link de CI. Evite modificar o formato `project.automake.json` sem migração e exemplos.
4. Teste `python -m unittest discover -s tests -v` após instalar `requirements-dev.txt`, e confirme o build Windows Qt/MLT quando alterar C++ ou QML.
5. Não coloque no repositório credenciais, arquivos pessoais, vídeos sem permissão ou dependências binárias gigantes. Não execute instruções de JSON externo.
6. Atualize documentação de produto/arquitetura e handoff se a decisão alterou o caminho de release.

O código original do AutoMake é licenciado em MIT. Bibliotecas, codecs, fontes, assets e modelos de terceiros têm suas próprias licenças. Ao contribuir, garanta direitos para incluir o código e suas dependências.
