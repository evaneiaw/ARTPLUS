$ErrorActionPreference = 'Continue'
$out = Join-Path $env:TEMP 'opencode\f006'
New-Item -ItemType Directory -Force -Path $out | Out-Null
Set-Location 'H:\Desktop\ArtPlus'

function Cap([string]$name, [scriptblock]$sb) {
  $log = Join-Path $out ($name + '.txt')
  Remove-Item $log -ErrorAction SilentlyContinue
  try { & $sb *> $log } catch { "SCRIPT_ERROR: $_" | Out-File -Append -Encoding utf8 $log }
  "EXIT=$LASTEXITCODE" | Out-File -Append -Encoding utf8 $log
}

Cap 'preflight' {
  "== git =="
  git rev-parse --show-toplevel
  git rev-parse --abbrev-ref HEAD
  git log -1 --format=%H
  "== git status =="
  git status --short
}

Cap 'mtimes' {
  "== audit files =="
  Get-ChildItem 'docs\audit\F-006*' | Select-Object LastWriteTime, Length, Name | Sort-Object LastWriteTime | Format-Table -AutoSize | Out-String -Width 200
  "== feature files =="
  Get-ChildItem 'src\document\undo.cpp','src\document\undo.h','src\document\document_save_manager.cpp','src\document\document_save_manager.h','src\document\document_serializer.cpp','src\document\document_model.cpp','src\document\file_dispatcher.cpp','src\document\artplus_open_handler.cpp','tests\unit\test_save_document.cpp','docs\features\F-006.md','rag\evidence\F-006\manifest.json','docs\testing\gates\build.json','docs\testing\gates\F-006.test.json' | Select-Object LastWriteTime, Length, FullName | Sort-Object LastWriteTime | Format-Table -AutoSize | Out-String -Width 250
}

Cap 'artifacts' {
  "== build.json =="
  Get-Content 'docs\testing\gates\build.json' -Raw
  "== F-006.test.json =="
  Get-Content 'docs\testing\gates\F-006.test.json' -Raw
}

Cap 'gate_all' {
  python scripts/gate.py --all
}

Cap 'gate_audit' {
  python scripts/gate.py --feature F-006 --stage audit
}

Cap 'gate_evidence' {
  python scripts/gate.py --feature F-006 --stage evidence
}

Cap 'gate_spec' {
  python scripts/gate.py --feature F-006 --stage spec
}

Cap 'gate_adr' {
  python scripts/gate.py --feature F-006 --stage adr
}

Cap 'gate_code' {
  python scripts/gate.py --feature F-006 --stage code
}

Cap 'gate_test' {
  python scripts/gate.py --feature F-006 --stage test
}

Cap 'emit_token' {
  python scripts/gate.py --feature F-006 --emit-token
}

"DONE" | Out-File -Append -Encoding utf8 (Join-Path $out 'DONE.txt')
