$ErrorActionPreference = 'Continue'
$log = 'C:\Users\Evanei\AppData\Local\Temp\opencode\f006-audit2-final2.log'
$utf8 = New-Object System.Text.UTF8Encoding($false)
function W([string]$s) { [System.IO.File]::AppendAllText($log, $s + "`r`n", $utf8) }
if (Test-Path $log) { Remove-Item $log -Force }
Set-Location 'H:\Desktop\ArtPlus'
W ("REPORT_MTIME=" + (Get-Item 'docs/audit/F-006-audit-2.md').LastWriteTime.ToString('o'))
$o = & python scripts/gate.py --feature F-006 --stage audit 2>&1
$c = $LASTEXITCODE
foreach ($l in $o) { W ([string]$l) }
W ("EXIT_AUDIT_FINAL2=" + $c)
