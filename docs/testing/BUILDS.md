# Inventário de builds (read-only — feito em 2026-11-25, sem alterações de nenhum tipo)

> **Importante de ler antes de deletar qualquer diretório:** a regra de ouro (AGENTS.md 10.7)
> proíbe `Remove-Item -Recurse -Force build` em árvore compartilhada. Manda-se isolamento por
> variável: `ARTPLUS_GATE_BUILD_DIR=<dir> python scripts/gate.py --build`.
> O diretório `build/` é compartilhado entre sessões — não o tratam como seu.

## Tabela consolidada

| Diretório | Caminho | Tamanho aprox. | Última gravação (dir) | ArtPlus.exe | CMakeCache.txt | Build type | Propósito | Estado |
|---|---|---|---|---|---|---|---|---|
| `build` | `H:\Desktop\ArtPlus\build` | ~313 MB | 2026-11-25 20:43 | Sim (~1.66 MB, gravado 11/24 18:59) | Sim (11/24 17:42) | Release | **Canônico** (ver §Anexo: presets) | Presente, válido |
| `build_f006` | `H:\Desktop\ArtPlus\build_f006` | ~154.82 MB | 2026-11-24 13:30 | Sim (13:30, 11/24) | Sim (11/24 10:00) | Release | Por-feature (F-006) | Presente, válido |
| `build_core_gate` | `H:\Desktop\ArtPlus\build_core_gate` | ~154.93 MB | 2026-11-24 14:11 | Sim (14:11) | Sim (11:12) | Release | Core / gate | Presente, válido |
| `build_f008` | `H:\Desktop\ArtPlus\build_f008` | ~184.71 MB | 2026-11-25 20:30 | Sim (~1.64 MB, gravado 11/24 14:07) | Sim (07:43) | Release | Por-feature (F-008) | Presente, válido |
| `build_audit_f006` | `H:\Desktop\ArtPlus\build_audit_f006` | ~104.14 MB | 2026-11-24 09:56 | Sim (09:44) | Sim (09:31) | Release | Auditoria (F-006) | Presente, válido |
| `build_diag_f005` | `H:\Desktop\ArtPlus\build_diag_f005` | ~133.07 MB | 2026-11-23 21:02 | **Não** | Sim (20:59) | *(vazio — sem `CMAKE_BUILD_TYPE`)* | Diagnóstico (F-005) | **Obsoleto** |
| `ui/build` (extra) | `H:\Desktop\ArtPlus\ui\build` | ~270.79 MB | 2026-11-25 20:32 | Sim (2.27 MB, 11/24 07:08) | Sim (06:36) | Release | **Interface (Qt, `ui/`)** | Presente, válido |

## Comandos de uso / regeneração

Convenção observada: `ARTPLUS_GATE_BUILD_DIR` ativa build isolado (`scripts/gate.py` usa o
valor de `BUILD_DIR_NAME = os.environ.get("ARTPLUS_GATE_BUILD_DIR") or "build"`).

```powershell
# Build do core (preseto): cria e reconstrói src/ mesmo
& 'C:\Users\Evanei\AppData\Local\Microsoft\WinGet\Packages\Kitware.CMake_Microsoft.Winget.Source_8wekyb3d8bbwe\cmake-4.4.4-windows-x86_64\bin\cmake.exe' --preset mingw-msvcrt
& $cmake --build --preset release-mingw        # Release + ArtPlus.exe em build/
ctest --preset unit-tests
```

```powershell
# Build isolado de feature (gate)
$env:ARTPLUS_GATE_BUILD_DIR = 'build_f006'
& $cmake --build build_f006 --target ArtPlus
python scripts/gate.py --feature F-006 --run-test
```

```powershell
# Build do exe da interface (separado — user nota: interface = ui/build)
Get-ChildItem 'H:\Desktop\ArtPlus\ui\build\ArtPlus.exe'
```

## Diagnóstico

1. **Obsoleto: `build_diag_f005`** — sem `ArtPlus.exe`, `CMAKE_BUILD_TYPE` vazio (não é
   Release) e o último write foi o mais antigo (2026-11-23 21:02). Candidato aapagar após
   confirmar com o orquestrador — é ~133 MB retirados do disco se tiver valor nenhum.
2. **Canônico (por convenção): `build/`** — é o `binaryDir` do preset
   `mingw-msvcrt` (`CMakePresets.json`) e o default de `gate.py`
   (`BUILD_DIR_NAME ... or "build"`). Note que `build` também é o build compartilhado:
   outras sessões têm `build.json`/gate em andamento nele (10.7).
3. **Outros válidos:** `build_f008` (última gravação dos arquivos de alvo, nv 25 20:30),
   `build_f006`, `build_core_gate` e `build_audit_f006` — todos com Release + ArtPlus.exe
   e cache atualizado; válidos por features/auditoria, não prefira a menos que pediram.
4. **`ui/build`** — build da interface Qt separado (o exe tem 2,27 MB vs ~1.64 MB dos core).

## Anexo — como os dados foram obtidos (read-only)

```powershell
Get-ChildItem -LiteralPath 'H:\Desktop\ArtPlus' -Directory -Filter 'build*'
# por diretório: Get-Item; sizes via Get-ChildItem -Recurse -File | Measure-Object -Property Length -Sum
Select-String -Path 'CMakeCache.txt' -Pattern 'CMAKE_BUILD_TYPE:|CMAKE_CXX_COMPILER:|CMAKE_PREFIX_PATH:|CMAKE_GENERATOR:'
# redeclaração de status via python scripts/gate.py --inventory
```

WIP observado em `git status` (outros arquivos modificados, ex.: `M CMakeLists.txt`) —
não mexido, preservado conforme AGENTS.md 10.4.
