$ErrorActionPreference = 'Continue'
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$repo = 'H:\Desktop\ArtPlus'
Set-Location $repo
$out = Join-Path $repo 'docs\audit'
$drv = Join-Path $out '_ra_20261128_driver1.txt'
$L = New-Object System.Collections.Generic.List[string]

$L.Add("=== REAUDITORIA F-009/F-010 / run1 @ $(Get-Date -Format o) ===")
$L.Add("GIT_TOP=$(git rev-parse --show-toplevel 2>&1)")
$L.Add("GIT_BRANCH=$(git rev-parse --abbrev-ref HEAD 2>&1)")
$L.Add("GIT_HEAD=$(git log -1 --format=%H 2>&1)")
$L.Add("--- GIT STATUS --short ---")
foreach ($l in (git status --short 2>&1)) { $L.Add([string]$l) }
$L.Add("--- END GIT STATUS ---")

$files = @(
 'src/document/document_model.h','src/document/document_model.cpp',
 'src/document/object_manager.h','src/document/object_manager.cpp',
 'src/prepress/trapping_flag.h','src/prepress/trapping_flag.cpp',
 'src/prepress/trapping.h','src/prepress/trapping.cpp',
 'src/ui/main_window.h','src/ui/main_window.cpp',
 'src/document/document_serializer.cpp',
 'tests/unit/test_main.cpp','tests/unit/test_object_manager.cpp','tests/unit/test_trapping.cpp',
 'CMakeLists.txt',
 'docs/features/F-009.md','docs/features/F-010.md',
 'rag/evidence/F-009/manifest.json','rag/evidence/F-010/manifest.json',
 'docs/testing/gates/build.json','docs/testing/gates/F-009.test.json','docs/testing/gates/F-010.test.json',
 'docs/testing/gates/F-009.xml','docs/testing/gates/F-010.xml',
 'docs/audit/F-009-audit-20261127.md','docs/audit/F-010-audit-20261127b.md'
)
$L.Add("--- MTIMES (arquivos declarados/evidencia/artefatos) ---")
foreach ($f in $files) {
  $p = Join-Path $repo $f
  if (Test-Path -LiteralPath $p) {
    $i = Get-Item -LiteralPath $p
    $L.Add(("{0}  {1}" -f $i.LastWriteTime.ToString('o'), $f))
  } else {
    $L.Add("MISSING  $f")
  }
}

$L.Add("--- HASH DOS BINARIOS DE REFERENCIA (v24.03.10017) ---")
$bins = @(
 'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\ArtPro+.exe',
 'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\PDFObjectLayer.dll'
)
foreach ($b in $bins) {
  if (Test-Path -LiteralPath $b) {
    $L.Add(("{0}  {1}" -f (Get-FileHash -Algorithm SHA256 -LiteralPath $b).Hash, $b))
  } else { $L.Add("MISSING  $b") }
}
foreach ($fid in @('F-009','F-010')) {
  $mp = Join-Path $repo ("rag\evidence\$fid\manifest.json")
  if (Test-Path -LiteralPath $mp) {
    $m = Get-Content -LiteralPath $mp -Raw | ConvertFrom-Json
    $L.Add("MANIFEST $fid binario=$($m.binario) sha256=$($m.sha256)")
  }
}

$L.Add("--- XML JUnit x .test.json (sha256) ---")
foreach ($fid in @('F-009','F-010')) {
  $x = Join-Path $repo "docs\testing\gates\$fid.xml"
  $j = Join-Path $repo "docs\testing\gates\$fid.test.json"
  if ((Test-Path -LiteralPath $x) -and (Test-Path -LiteralPath $j)) {
    $real = (Get-FileHash -Algorithm SHA256 -LiteralPath $x).Hash
    $rec = (Get-Content -LiteralPath $j -Raw | ConvertFrom-Json).xml_sha256
    $L.Add("$fid XML_REAL=$real JSON_RECORDED=$rec MATCH=$($real -eq $rec)")
  } else { $L.Add("$fid XML ou TEST_JSON ausente") }
}

if (Test-Path -LiteralPath (Join-Path $repo 'docs\testing\gates\build.json')) {
  $L.Add("BUILD_JSON=" + ((Get-Content -LiteralPath (Join-Path $repo 'docs\testing\gates\build.json') -Raw) -replace "\r?\n", ' '))
}

function Gate([string]$name, [string]$argline) {
  $f = Join-Path $out ("_ra_" + $name + ".txt")
  $cmd = 'set PYTHONIOENCODING=utf-8&& python scripts\gate.py ' + $argline + ' > "' + $f + '" 2>&1'
  cmd /c $cmd | Out-Null
  $code = $LASTEXITCODE
  $script:L.Add("STEP $name :: python scripts/gate.py $argline => exit $code (saida: docs/audit/_ra_$name.txt)")
  return $code
}

# 1) Build incremental na arvore de auditoria (build_audit; build/ compartilhado intocado)
$L.Add("--- BUILD ---")
$bcmd = 'set ARTPLUS_GATE_BUILD_DIR=build_audit&& set PYTHONIOENCODING=utf-8&& python scripts\gate.py --build > "' + (Join-Path $out '_ra_build.txt') + '" 2>&1'
cmd /c $bcmd | Out-Null
$L.Add("STEP build :: ARTPLUS_GATE_BUILD_DIR=build_audit python scripts/gate.py --build => exit $LASTEXITCODE")

# 2) Testes CTest por feature (mesma arvore de auditoria)
$L.Add("--- TESTES ---")
$t1 = 'set ARTPLUS_GATE_BUILD_DIR=build_audit&& set PYTHONIOENCODING=utf-8&& python scripts\gate.py --feature F-009 --run-test > "' + (Join-Path $out '_ra_runtest009.txt') + '" 2>&1'
cmd /c $t1 | Out-Null
$L.Add("STEP runtest009 :: ARTPLUS_GATE_BUILD_DIR=build_audit python scripts/gate.py --feature F-009 --run-test => exit $LASTEXITCODE")
$t2 = 'set ARTPLUS_GATE_BUILD_DIR=build_audit&& set PYTHONIOENCODING=utf-8&& python scripts\gate.py --feature F-010 --run-test > "' + (Join-Path $out '_ra_runtest010.txt') + '" 2>&1'
cmd /c $t2 | Out-Null
$L.Add("STEP runtest010 :: ARTPLUS_GATE_BUILD_DIR=build_audit python scripts/gate.py --feature F-010 --run-test => exit $LASTEXITCODE")

# 3) Gates de etapa
$L.Add("--- GATES DE ETAPA ---")
Gate 'all' '--all' | Out-Null
foreach ($fid in @('F-009','F-010')) {
  foreach ($st in @('evidence','spec','adr','code','test')) {
    Gate (($fid -replace '-','') + '_' + $st) ("--feature $fid --stage $st") | Out-Null
  }
  Gate (($fid -replace '-','') + '_audit_pre') ("--feature $fid --stage audit") | Out-Null
}

# 4) Tokens medidos nesta sessao (antes dos laudos; nao dependem do laudo)
$L.Add("--- TOKENS ---")
Gate 'token009' '--feature F-009 --emit-token' | Out-Null
Gate 'token010' '--feature F-010 --emit-token' | Out-Null

$L.Add("=== FIM run1 @ $(Get-Date -Format o) ===")
$L | Out-File -Encoding utf8 $drv
