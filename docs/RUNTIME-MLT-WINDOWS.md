# Runtime MLT no Windows — decisão e bloqueios da distribuição

## Decisão desta rodada
O AutoMake continua usando melt.exe externo explicitamente escolhido pelo usuário, preservando o motor separado da UI. O caminho já era persistido; agora será validado na abertura, na seleção e em cada uso (exportação, preview de quadro e proxy). Um arquivo inválido não substitui a configuração anterior. Não procurar/executar candidatos no PATH, não executar binários baixados automaticamente. Nome/caminho válidos não provam a autenticidade do executável.

Para a prévia, obter a versão testada do Shotcut separadamente a partir de https://github.com/mltframework/shotcut/releases/tag/v26.11.15, usando o ZIP oficial x64 cujo SHA-256 fixado no CI é d704c12a8ce6d1fbe1a13155578ee5cf36b749a26503500cce38d8e68f900b0d. Não copiar melt.exe sozinho: requer módulos, DLLs e dados adjacentes. Não desativar proteções do Windows. O usuário escolhe o melt.exe da instalação confiável; o AutoMake não baixa ou instala runtime nesta revisão.

## Caminho F3 (não concluído)
1. Inventariar os binários de uma construção separada e reprodutível de MLT/FFmpeg para Windows, com versões, fontes correspondentes, opções de build, módulos, plugins, codecs e dependências transitivas.
2. Validar serviços utilizados (avformat, composição, texto, imagem, áudio) e H.264/AAC, em particular diferenças de perfis GPL/LGPL. Registrar licenças e obrigações de cada binário, disponibilidade de código-fonte correspondente, avisos, scripts de compilação e eventuais patentes. Não presumir que a licença do framework cobre melt.
3. Avaliar política de distribuição do Qt 6.8.3, Qt Multimedia/FFmpeg e MSVC. Testar pacote em Windows 11 limpo, sem Qt/Shotcut instalados, e Ryzen/Radeon físico, com fallback CPU.
4. Só publicar ZIP beta após aprovação técnica e de licenças. Sem incluir Shotcut inteiro por conveniência; preferir runtime MLT separado com cadeia de dependências auditável. Não considerar este texto uma auditoria jurídica concluída.

## Fontes primárias consultadas
- https://mltframework.org/docs/install/ — módulos com licenças distintas.
- https://github.com/mltframework/mlt_web/blob/master/CopyrightPolicy.md — framework LGPL e ferramentas melt sob GPL; a construção real pode ter obrigações adicionais.
- https://mltframework.org/docs/windowsbuild/ — dependências do build Windows; verificar instruções atuais contra CMake.
- https://shotcut.org/credits/ e https://shotcut.org/FAQ/ — distribuição GPLv3 do Shotcut e dependências.
- https://doc.qt.io/qt-6.8/windows-deployment.html e https://www.qt.io/development/open-source-lgpl-obligations — implantação Qt e obrigações LGPL.
- https://ffmpeg.org/legal.html — opções de build e considerações de licenciamento.
