# Compilar e testar AutoMake no Windows 11

Este guia serve para o **protótipo de interface** em C++20/Qt 6/QML. Ele **não** contém ainda decodificação de vídeo, timeline editável por arrastar ou exportação MP4.

## Requisitos

- Windows 11 x64
- Visual Studio 2022 Build Tools com C++ desktop e Windows SDK
- CMake 3.21 ou superior
- Qt 6.8.3 para MSVC 2022 x64, com módulos Qt Quick / QML / Quick Controls 2

O repositório usa Qt pelo seu instalador oficial, respeitando os termos aplicáveis da licença Qt.

## Compilação

No PowerShell, na raiz do repositório:

```powershell
cmake -S app -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH="C:/Qt/6.8.3/msvc2022_64"
cmake --build build --config Release --parallel
```

Ajuste o caminho do Qt à instalação local. O arquivo inicial deve ficar em `build/Release/AutoMake.exe`.

Para iniciar em uma instalação de desenvolvimento, execute com as DLLs do Qt acessíveis no PATH. Para empacotar e incluir dependências no diretório `dist`, use `windeployqt`.

## Teste de inicialização automatizado

```powershell
$env:QT_QPA_PLATFORM = "offscreen"
$env:QT_QUICK_BACKEND = "software"
./build/Release/AutoMake.exe --smoke-test
```

Este teste verifica a carga da interface QML e encerra automaticamente. **Não comprova** funcionamento de codecs, reprodução, renderização, sincronização nem compatibilidade da GPU AMD.

## GitHub Actions

O workflow [Qt Windows](../.github/workflows/qt-windows.yml) configura a compilação MSVC, executa o teste acima e tenta empacotar um artefato portátil de protótipo com `windeployqt`. Confira sempre o resultado real em [Actions](https://github.com/nestarasup-sys/AutoMake/actions), sem presumir sucesso.

Quando a execução terminar sem erros, abra o workflow correspondente e baixe **AutoMake-Windows-prototipo** na seção *Artifacts*. Extraia o ZIP inteiro antes de executar o EXE.

## Relink de mídias — CLI

```powershell
python tools/automake_import.py examples/peixes-desaparecidos.json --media-dir examples --output-dir AutoMakeProjects/Demo
python tools/automake_relink.py AutoMakeProjects/Demo/project.automake.json --media-dir "D:/MeusVideos"
```

A segunda etapa só procura nomes exatos em pastas informadas pelo usuário e preserva a posição dos clipes.

## Licenças e manutenção

A futura distribuição de componentes Qt/FFmpeg/libopenshot/MLT/Blender deve cumprir suas licenças respectivas. O repositório não possui ainda licença de reutilização geral do código. Toda compilação publicada deve ser marcada claramente como **protótipo** até haver motor de vídeo real.

## Artefato de prévia já validado no CI

A execução [46831249087](https://github.com/nestarasup-sys/AutoMake/actions/runs/46831249087) passou no Windows 2022, incluindo compilação C++, teste headless de inicialização da interface e `windeployqt`. A prévia `AutoMake-Windows-prototipo` foi publicada na seção Artifacts com validade até **16/12/2026**. Não é instalador comercial nem versão com edição/exportação de vídeo.
