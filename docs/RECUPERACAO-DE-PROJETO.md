# Proteção e recuperação de projeto

O importador C++ e a referência Python passam a exigir uma pasta nova/vazia. Reimportar no mesmo destino é recusado; o roteiro original e a montagem editada não são substituídos. A criação exclusiva protege contra sobrescrita, mas uma interrupção durante a primeira gravação pode deixar um projeto incompleto; nesse caso use outra pasta vazia.

Antes de cada edição/undo/redo, o controlador verifica se o JSON em disco ainda corresponde ao estado carregado e salva os bytes da versão anterior em `<arquivo>.previous.json` via QSaveFile. Se não conseguir gravar essa revisão, cancela a edição. A montagem editada continua usando gravação atômica. O backup é rotativo de **uma revisão**, não histórico ilimitado nem proteção contra perda de disco; não sincroniza entre computadores.

Para recuperar, use **Recuperar revisão anterior** na tela inicial. Selecione o arquivo .previous.json e salve em um novo nome JSON. O original e o backup ficam intactos. O caminho dos ativos continua o do projeto original.

Testes propostos: Python recusa reimportação e pasta não vazia; Windows verifica hash de projeto após recusa, edita uma cópia, recupera a revisão anterior em outro nome e verifica que a versão atual permanece editada. Interrupção abrupta, espaço insuficiente e diálogo real precisam de validação adicional. A recuperação ainda não cumpre sozinha o gate completo de beta.
