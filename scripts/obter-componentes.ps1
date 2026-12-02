<#
.SYNOPSIS
Baixa codigo-fonte de componentes comunitarios do AutoMake.

.DESCRIPTION
Nao instala dependencias no Windows, nao compila e nao executa codigos clonados.
Faz checkout de tags publicadas nos repositorios originais em external/.
Para dependencia de producao, registrar SHA exato e auditar licencas.

.EXAMPLE
.\scripts\obter-componentes.ps1 -Componente mlt
.EXAMPLE
.\scripts\obter-componentes.ps1 -Componente libopenshot
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)]
    [ValidateSet("mlt", "libopenshot", "whisper", "manim")]
    [string] $Componente
)

$ErrorActionPreference = "Stop"

$fontes = @{
    "mlt" = @{
        url = "https://github.com/mltframework/mlt.git"
        tag = "v7.42.0"
        license = "LGPL-2.1 (nucleo)"
    }
    "libopenshot" = @{
        url = "https://github.com/OpenShot/libopenshot.git"
        tag = "v1.1.1"
        license = "LGPL-3.0-or-later"
    }
    "whisper" = @{
        url = "https://github.com/ggml-org/whisper.cpp.git"
        tag = "v1.9.6"
        license = "MIT"
    }
    "manim" = @{
        url = "https://github.com/ManimCommunity/manim.git"
        tag = "v0.22.1"
        license = "MIT"
    }
}

$origem = $fontes[$Componente]
$projetoRaiz = Split-Path -Parent $PSScriptRoot
$pastaExterna = Join-Path $projetoRaiz "external"
$destino = Join-Path $pastaExterna $Componente

if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
    throw "Git nao encontrado. Instale Git for Windows antes de continuar."
}
if (Test-Path -LiteralPath $destino) {
    throw "A pasta $destino ja existe. Para preservar seus arquivos, nao sera sobrescrita."
}

New-Item -ItemType Directory -Force -Path $pastaExterna | Out-Null

Write-Host "Baixando $Componente da fonte oficial: $($origem.url)"
Write-Host "Versao selecionada: $($origem.tag)"
Write-Host "Licenca informada: $($origem.license)"
Write-Host "Destino: $destino"

& git clone --depth 1 --single-branch --branch $origem.tag $origem.url $destino
if ($LASTEXITCODE -ne 0) {
    throw "Falha ao clonar o repositorio. Confira rede, tag e permissoes."
}

$sha = (& git -C $destino rev-parse HEAD).Trim()
if ($LASTEXITCODE -ne 0) {
    throw "Nao foi possivel verificar o commit do checkout."
}

Write-Host ""
Write-Host "Download concluido. SHA do commit: $sha"
Write-Host "Nao foi feito build nem instalacao. Leia a licenca e os requisitos upstream antes de integrar."
