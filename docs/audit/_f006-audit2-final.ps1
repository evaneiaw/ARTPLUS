$ErrorActionPreference = 'Continue'
$log = 'C:\Users\Evanei\AppData\Local\Temp\opencode\f006-audit2-final.log'
$utf8 = New-Object System.Text.UTF8Encoding($false)
function W([string]$s) { [System.IO.File]::AppendAllText($log, $s + "`r`n", $utf8) }
if (Test-Path $log) { Remove-Item $log -Force }
Set-Location 'H:\Desktop\ArtPlus'

W "=== MTIMES (antes do gate) ==="
foreach ($f in @('docs/testing/gates/build.json','docs/testing/gates/F-006.test.json','docs/audit/F-006-audit-2.md','src/build/test_save_document.exe')) {
  if (Test-Path $f) { $i = Get-Item $f; W ("FILE " + $f + " | " + $i.LastWriteTime.ToString('o') + " | " + $i.Length) } else { W "MISSING $f" }
}

W "=== EMIT TOKEN (final) ==="
$o = & python scripts/gate.py --feature F-006 --emit-token 2>&1
$c = $LASTEXITCODE
foreach ($l in $o) { W ([string]$l) }
W ("EXIT_TOKEN_FINAL=" + $c)

W "=== STAGE AUDIT (final) ==="
$o = & python scripts/gate.py --feature F-006 --stage audit 2>&1
$c = $LASTEXITCODE
foreach ($l in $o) { W ([string]$l) }
W ("EXIT_AUDIT_FINAL=" + $c)

W "=== MTIMES (depois do gate) ==="
foreach ($f in @('docs/testing/gates/build.json','docs/testing/gates/F-006.test.json','docs/audit/F-006-audit-2.md')) {
  if (Test-Path $f) { $i = Get-Item $f; W ("FILE " + $f + " | " + $i.LastWriteTime.ToString('o') + " | " + $i.Length) }
}
W "=== DONE ==="
