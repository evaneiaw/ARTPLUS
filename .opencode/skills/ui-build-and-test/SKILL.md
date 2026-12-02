---
name: ui-build-and-test
description: Compilação Release, testes e validação de execução do código em src/ui.
metadata:
  version: "2"
---

# Build e Testes da UI

**Quando usar:** Após qualquer alteração em `src/ui/**`, antes de declarar tarefa concluída.

**Procedimento:**
1. CMake Kitware absoluto: `$cmake = 'C:\Users\Evanei\AppData\Local\Microsoft\WinGet\Packages\Kitware.CMake_Microsoft.Winget.Source_8wekyb3d8bbwe\cmake-4.4.4-windows-x86_64\bin\cmake.exe'`
2. Configurar preset: `& $cmake --preset mingw-msvcrt`
3. Compilar Release: `& $cmake --build --preset release-mingw`
4. Testar: `ctest --preset unit-tests`

**Critérios de conclusão:** Build 0 erros; testes executados e aprovados.

**Verificações:** Laudo de build (`docs/testing/gates/logs/`) + saída do CTest.

**Erros a evitar:** Declarar sucesso sem compilar, misturar UCRT com MSVCRT, usar CMake errado.
