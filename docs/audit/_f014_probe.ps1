$ErrorActionPreference = 'Continue'
$repo = 'H:\Desktop\ArtPlus'
Set-Location $repo
$log = Join-Path $repo 'docs\audit\_f014_gate.log'
"=== AUDIT SESSION $(Get-Date -Format o) ===" | Out-File -Encoding utf8 $log
"PWD=$((Get-Location).Path)" | Out-File -Append -Encoding utf8 $log

$py = (Get-Command python -ErrorAction SilentlyContinue)
if ($py) { $pyExe = $py.Source } else {
  $py2 = (Get-Command py -ErrorAction SilentlyContinue)
  if ($py2) { $pyExe = $py2.Source } else { $pyExe = 'python' }
}
"PYTHON=$pyExe" | Out-File -Append -Encoding utf8 $log

function RunStep([string]$label, [string[]]$argv) {
  "`n### $label" | Out-File -Append -Encoding utf8 $log
  "`$ python $($argv -join ' ')" | Out-File -Append -Encoding utf8 $log
  $out = & $pyExe @argv 2>&1 | Out-String
  $code = $LASTEXITCODE
  $out | Out-File -Append -Encoding utf8 $log
  "EXIT_CODE=$code" | Out-File -Append -Encoding utf8 $log
}

"`n### git-baseline" | Out-File -Append -Encoding utf8 $log
"HEAD_BRANCH=$(& git rev-parse --abbrev-ref HEAD)" | Out-File -Append -Encoding utf8 $log
"HEAD_COMMIT=$(& git rev-parse HEAD)" | Out-File -Append -Encoding utf8 $log
RunStep 'gate-build' @('scripts/gate.py','--build')
RunStep 'gate-stage-evidence' @('scripts/gate.py','--feature','F-014','--stage','evidence')
RunStep 'gate-stage-spec' @('scripts/gate.py','--feature','F-014','--stage','spec')
RunStep 'gate-stage-adr' @('scripts/gate.py','--feature','F-014','--stage','adr')
RunStep 'gate-stage-code' @('scripts/gate.py','--feature','F-014','--stage','code')
RunStep 'gate-stage-test' @('scripts/gate.py','--feature','F-014','--stage','test')
RunStep 'gate-run-test' @('scripts/gate.py','--feature','F-014','--run-test')
RunStep 'gate-emit-token' @('scripts/gate.py','--feature','F-014','--emit-token')

"`n=== DONE $(Get-Date -Format o) ===" | Out-File -Append -Encoding utf8 $log
