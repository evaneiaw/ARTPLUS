# Auditoria F-006 (reauditoria) - coleta de evidencia executavel.
# Nao roda build/cmake. Roda gate --all, --emit-token, --stage audit e o
# binario de teste ja compilado em src/build/test_save_document.exe.
$ErrorActionPreference = 'Continue'
$log = 'C:\Users\Evanei\AppData\Local\Temp\opencode\f006-audit2.log'
$utf8 = New-Object System.Text.UTF8Encoding($false)
function W([string]$s) { [System.IO.File]::AppendAllText($log, $s + "`r`n", $utf8) }

if (Test-Path $log) { Remove-Item $log -Force }
Set-Location 'H:\Desktop\ArtPlus'

W "=== HOST ==="
W ("NOW=" + (Get-Date -Format o))
W ("CWD=" + (Get-Location).Path)
W ("PY=" + ((& python --version 2>&1) -join ' '))

W "=== GIT ==="
W ("BRANCH=" + ((& git rev-parse --abbrev-ref HEAD 2>&1) -join ' '))
W ("HEAD=" + ((& git rev-parse HEAD 2>&1) -join ' '))
$gs = & git status --short 2>&1
if ($gs) { foreach ($l in $gs) { W ("STATUS " + $l) } } else { W "STATUS <clean>" }

W "=== ARTIFACTS (mtime | size | sha256) ==="
$files = @(
  'docs/testing/gates/build.json',
  'docs/testing/gates/F-006.test.json',
  'docs/testing/gates/F-006.xml',
  'docs/features/F-006.md',
  'rag/evidence/F-006/manifest.json',
  'src/document/document_serializer.cpp',
  'src/document/document_save_manager.cpp',
  'src/document/undo.cpp',
  'src/document/undo.h',
  'tests/unit/test_save_document.cpp',
  'src/build/test_save_document.exe',
  'CMakeLists.txt'
)
foreach ($f in $files) {
  if (Test-Path $f) {
    $i = Get-Item $f
    $h = (Get-FileHash $f -Algorithm SHA256).Hash
    W ("FILE " + $f + " | " + $i.LastWriteTime.ToString('o') + " | " + $i.Length + " | " + $h)
  } else {
    W ("MISSING " + $f)
  }
}

W "=== BINARY HASH (Document.dll v240) ==="
$bin = 'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\Document.dll'
if (Test-Path $bin) {
  $bi = Get-Item $bin
  W ("BIN " + $bin + " | " + $bi.Length + " | " + (Get-FileHash $bin -Algorithm SHA256).Hash)
} else { W "BIN MISSING" }

W "=== GATE ALL ==="
$o = & python scripts/gate.py --all 2>&1
$c = $LASTEXITCODE
foreach ($l in $o) { W ([string]$l) }
W ("EXIT_ALL=" + $c)

W "=== EMIT TOKEN ==="
$o = & python scripts/gate.py --feature F-006 --emit-token 2>&1
$c = $LASTEXITCODE
foreach ($l in $o) { W ([string]$l) }
W ("EXIT_TOKEN=" + $c)

W "=== STAGE AUDIT (pre-laudo) ==="
$o = & python scripts/gate.py --feature F-006 --stage audit 2>&1
$c = $LASTEXITCODE
foreach ($l in $o) { W ([string]$l) }
W ("EXIT_AUDIT_PRE=" + $c)

W "=== UNIT BINARY (direct, no ctest) ==="
$env:PATH = 'C:/Qt/6.8.3/mingw_64/bin;C:/Windows/System32;C:/Windows;' + $env:PATH
$o = & 'H:\Desktop\ArtPlus\src\build\test_save_document.exe' -v1 2>&1
$c = $LASTEXITCODE
foreach ($l in $o) { W ([string]$l) }
W ("EXIT_UNIT=" + $c)

W "=== DONE ==="
W ("END=" + (Get-Date -Format o))
