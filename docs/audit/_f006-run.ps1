$ErrorActionPreference = 'Continue'
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$OutputEncoding = [System.Text.Encoding]::UTF8
$env:PYTHONIOENCODING = 'utf-8'
$log = 'C:\Users\Evanei\AppData\Local\Temp\opencode\audit-f006-final.log'
Set-Location 'H:\Desktop\ArtPlus'
"=== START $(Get-Date -Format o) ===" | Out-File -FilePath $log -Encoding utf8
python scripts/gate.py --feature F-006 --stage audit 2>&1 | Out-File -FilePath $log -Append -Encoding utf8
"EXIT_FINAL=$LASTEXITCODE" | Out-File -FilePath $log -Append -Encoding utf8
"=== END $(Get-Date -Format o) ===" | Out-File -FilePath $log -Append -Encoding utf8
