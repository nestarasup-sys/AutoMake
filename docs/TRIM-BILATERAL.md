# Corte pela borda esquerda e consistência da edição

A borda esquerda permite encurtar ou restaurar o início de clipes sem animação. Para mídia, o início na timeline e sourceInFrame mudam pelo mesmo delta, o fim permanece fixo e não se permite origem negativa. Texto estático pode ter início deslocado sem sourceInFrame. Animações não são rebaseadas nesta versão. A borda direita já existente passa a limitar/remover fade-in de títulos curtos, evitando projeto que não renderiza. Excluir/dividir/relinkar reconstrói avisos de mídia ausente a partir dos clipes restantes.

Testes CI: mouse na janela Qt Quick (duas bordas, histórico, reabertura), smoke C++ de origem/tempo e invariantes, comparação de quadro remanescente no MLT. A comparação com fixture de cor estática verifica composição, não substitui prova temporal de vídeo dinâmico. Duração real do arquivo de mídia ainda não é medida.
