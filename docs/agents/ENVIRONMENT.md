# Ambiente ArtPlus — Configuração Canônica (v24.03.10017)

Este documento contém a única fonte de verdade para todos os caminhos e versões de ferramentas e artefatos de referência do projeto ArtPlus. **Todos os agentes devem consultar este documento ou scripts de descoberta automática em vez de manter caminhos codificados.**

## 1. Configuração do Sistema
- **Raiz do Repositório:** `H:\Desktop\ArtPlus`
- **Branch Canônica:** `master`
- **Versão Referência ArtPro+:** `v24.03.10017`
- **Caminho ArtPro+ Ref:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows`
- **Versão Histórica ArtPro+:** `v25.03.116` (`C:\Esko\bg_prog_artpro+_v250`)

## 2. Ferramentas de Engenharia Reversa
- **Ghidra:** `H:\Desktop\ArtPlus\tools\ghidra_12.2_PUBLIC` (Requer JDK 25: `C:\Program Files\Eclipse Adoptium\jdk-25.0.5.8-hotspot`)
- **REA CLI:** `C:\Users\Evanei\.local\share\opencode\rea-side` (Usa Node 26.13.1: `C:\Users\Evanei\.local\share\opencode\node-v26.13.1\node.exe`)
- **PC-Control:** MCP `desktop-control-mcp` 0.1.0 (requer `mcp<2` instalado).

## 3. Toolchain de Build
- **CMake:** Kitware absoluto: `C:\Users\Evanei\AppData\Local\Microsoft\WinGet\Packages\Kitware.CMake_Microsoft.Winget.Source_8wekyb3d8bbwe\cmake-4.4.4-windows-x86_64\bin\cmake.exe`
- **Qt:** `C:/Qt/6.8.3/mingw_64` (Qt 6.8.3, MinGW 64-bit/MSVCRT)
- **Kit MinGW compatível:** `C:/Qt/Tools/mingw1310_64/bin/` — `g++.exe`, `mingw32-make.exe` e `windres.exe` (GCC 13.1.0/MSVCRT)
- **Deploy Qt:** `windeployqt.exe` de `C:/Qt/6.8.3/mingw_64/bin`; o pós-build do target `ArtPlus` implanta DLLs, plugins e runtime do compilador.
- **Preset:** `mingw-msvcrt` → `release-mingw`

## 4. Diretórios de Trabalho e Artefatos
- **Build único:** `src/build/` (sobrescrito a cada compilação; nunca dois builds ao mesmo tempo)
- **Scripts de Gate:** `scripts/` (Inclui `gate.py`, `check_version.py`, `preflight.py`)
- **Logs de Build:** `docs/testing/gates/logs/`
- **Raiz do Projeto:** `H:\Desktop\ArtPlus`
