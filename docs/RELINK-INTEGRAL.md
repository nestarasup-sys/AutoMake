# Reconexão integral de uma montagem de documentário

Issue #8 / F2. A prova automatizada importa a demo original de seis segundos com a pasta de mídia vazia (sete placeholders), reconecta cada ativo pelo controlador C++ usado pela GUI, testa undo/redo, reabertura e invariância de todas as propriedades dos clipes exceto status/caminho das mídias reconectadas. Finalmente exporta H.264/AAC 1080p, 30 FPS, 180 quadros e valida via FFprobe.

A prova usa os mesmos arquivos originais sintéticos da demo; não substitui o teste manual do diálogo Qt, cancelamento, som audível ou documentário narrado de 180 s. Não fechar o gate relink_gui até esse aceite manual. O teste exige CI aprovado; não presumir sucesso pelo commit.

Próxima ação: conferir o workflow de integração desta PR e, se aprovado, executar o roteiro manual em Windows real com a prévia atual.
