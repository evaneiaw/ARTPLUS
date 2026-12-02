$ErrorActionPreference = 'Continue'
$repo = 'H:\Desktop\ArtPlus'
Set-Location $repo
$log = Join-Path $repo 'docs\audit\_f014_gate2.log'
"=== AUDIT SESSION 2 $(Get-Date -Format o) ===" | Out-File -Encoding utf8 $log
$pyExe = (Get-Command python).Source

function RunStep([string]$label, [string[]]$argv) {
  "`n### $label" | Out-File -Append -Encoding utf8 $log
  "`$ python $($argv -join ' ')" | Out-File -Append -Encoding utf8 $log
  $out = & $pyExe @argv 2>&1 | Out-String
  $code = $LASTEXITCODE
  $out | Out-File -Append -Encoding utf8 $log
  "EXIT_CODE=$code" | Out-File -Append -Encoding utf8 $log
}

"`n### sha256-do-binario" | Out-File -Append -Encoding utf8 $log
$bin = 'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\ArtPro+.exe'
if (Test-Path $bin) {
  "REAL_SHA256=$((Get-FileHash -Algorithm SHA256 $bin).Hash)" | Out-File -Append -Encoding utf8 $log
  "REAL_SIZE=$((Get-Item $bin).Length)" | Out-File -Append -Encoding utf8 $log
} else {
  'BINARIO AUSENTE' | Out-File -Append -Encoding utf8 $log
}
"MANIFEST_SHA256=$((Get-Content (Join-Path $repo 'rag\evidence\F-014\manifest.json') -Raw | ConvertFrom-Json).sha256)" | Out-File -Append -Encoding utf8 $log

RunStep 'gate-stage-test-after-fix' @('scripts/gate.py','--feature','F-014','--stage','test')
RunStep 'gate-emit-token-confirm' @('scripts/gate.py','--feature','F-014','--emit-token')
RunStep 'gate-stage-audit' @('scripts/gate.py','--feature','F-014','--stage','audit')

"`n=== DONE $(Get-Date -Format o) ===" | Out-File -Append -Encoding utf8 $log
