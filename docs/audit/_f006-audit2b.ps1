$ErrorActionPreference = 'Continue'
$log = 'C:\Users\Evanei\AppData\Local\Temp\opencode\f006-audit2b.log'
$utf8 = New-Object System.Text.UTF8Encoding($false)
function W([string]$s) { [System.IO.File]::AppendAllText($log, $s + "`r`n", $utf8) }
if (Test-Path $log) { Remove-Item $log -Force }
Set-Location 'H:\Desktop\ArtPlus'
W "=== MTIMES ==="
foreach ($f in @('src/build/CTestTestfile.cmake','src/build/F-006-e10-ctest-env.txt','CMakeLists.txt','src/build/test_save_document.exe')) {
  if (Test-Path $f) { $i = Get-Item $f; W ("FILE " + $f + " | " + $i.LastWriteTime.ToString('o') + " | " + $i.Length) } else { W "MISSING $f" }
}
W "=== GIT DIFF CMakeLists (filtered) ==="
$d = & git diff -U2 -- CMakeLists.txt 2>&1
foreach ($l in $d) { if ($l -match 'System32|SaveDocumentTests|add_test|ENVIRONMENT') { W ([string]$l) } }
W "=== HALT ==="
$h = & python scripts/gate.py --halt 2>&1
$c = $LASTEXITCODE
foreach ($l in $h) { W ([string]$l) }
W ("EXIT_HALT=" + $c)
W "=== DONE ==="
