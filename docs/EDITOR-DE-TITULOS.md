# Edição de títulos importados

Na lista de clipes, **Editar título** abre um diálogo para alterar conteúdo, tamanho de fonte, cor e duração de fade-in. A alteração é declarativa e permanece no JSON do projeto; o render e o preview usam o mesmo MltProjectWriter. Salvar passa pelo histórico de undo/redo e invalida previews. Cancelar não modifica o projeto.

A primeira versão aceita texto não vazio de até 4000 caracteres, tamanho de 8 a 240, cor #RRGGBB e fade de zero ou 2 até a duração em quadros. Estilo de fonte, alinhamento e posicionamento avançados são tarefas futuras. Ao alterar fade pelo diálogo, substitui-se a configuração de animação anterior de propósito.

**Teste proposto:** CLI --title-smoke comprova a rejeição de entradas inválidas, mudança de texto e cor, preservação de duração e posição, undo/redo e reabertura. O workflow compara PNG antes/depois, em um mesmo quadro, e salva as evidências. Teste manual do diálogo ainda é necessário; diferença de hash não é uma inspeção estética.

O objetivo é poder corrigir um título escrito pela IA sem editar JSON à mão nem recriar o vídeo.
