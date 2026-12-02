# Teste automatizado de gestos da timeline

O build CI separado usa AUTOMAKE_GUI_TESTS=ON e Qt Test para enviar eventos de mouse à janela Qt Quick real: selecionar clipe, mover em tempo/faixa, aparar pela borda, clicar em desfazer/refazer e ajustar zoom. A fixture é temporária, com um clipe de texto e sem arquivos pessoais. Verifica persistência reabrindo o projeto. O executável de distribuição é compilado sem Qt Test.

A interface também ganha barras de rolagem, ajuste de zoom à duração e limpeza de seleção/posição ao trocar projeto. O zoom mínimo passa a acomodar projetos longos.

Este smoke offscreen não substitui os testes manuais no Windows físico: ergonomia, DPI, áudio e diálogos continuam pendentes. Não marcar mouse_edit_confirmed como concluído apenas por CI.
