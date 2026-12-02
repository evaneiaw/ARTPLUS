$repo = 'H:\Desktop\ArtPlus'
$out = Join-Path $repo 'docs\audit\_proc.txt'
$lines = @()
$lines += "NOW=$(Get-Date -Format o)"
$lines += "LOG_MTIME=$((Get-Item (Join-Path $repo 'docs\audit\_f014_gate.log')).LastWriteTime.ToString('o'))"
$p = Get-Process python -ErrorAction SilentlyContinue
if ($p) { foreach ($q in $p) { $lines += "PYTHON pid=$($q.Id) cpu=$($q.CPU) start=$($q.StartTime.ToString('o'))" } } else { $lines += 'PYTHON none' }
$ps = Get-Process powershell -ErrorAction SilentlyContinue
if ($ps) { foreach ($q in $ps) { $lines += "PS pid=$($q.Id) cpu=$($q.CPU) start=$($q.StartTime.ToString('o'))" } } else { $lines += 'PS none' }
$lines | Out-File -Encoding utf8 $out
