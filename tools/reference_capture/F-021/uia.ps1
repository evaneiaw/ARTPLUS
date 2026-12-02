param(
  [Parameter(Mandatory=$true)][string]$Op,   # windows|dump|invoke|expand|collapse|setvalue|rect
  [string]$Name = '',
  [string]$Type = '',
  [string]$Value = '',
  [string]$Win = '',          # substring do titulo da janela alvo (default: maior janela ArtPro+)
  [string]$Filter = '',
  [int]$MaxDepth = 0
)
# Acesso 100% via UI Automation (nao injeta mouse/teclado: ArtPro+ elevado bloqueia SendInput/UIPI).
Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes
$p = Get-Process -Name 'ArtPro+' -ErrorAction SilentlyContinue |
     Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
if (-not $p) { Write-Output 'NO_ARTPRO'; exit 2 }
$desk = [System.Windows.Automation.AutomationElement]::RootElement
$condW = New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty, [System.Windows.Automation.ControlType]::Window)
$wins = $desk.FindAll([System.Windows.Automation.TreeScope]::Children, $condW)

if ($Op -eq 'windows') {
  foreach ($w in $wins) {
    if ($w.Current.ProcessId -ne $p.Id) { continue }
    $r = $w.Current.BoundingRectangle
    Write-Output ("WIN|{0}|{1}x{2}@{3},{4}|off={5}" -f $w.Current.Name, [int]$r.Width, [int]$r.Height, [int]$r.X, [int]$r.Y, $w.Current.IsOffscreen)
  }
  exit 0
}

# seleciona janela alvo
$root = $null
if ($Win -ne '') {
  foreach ($w in $wins) {
    if ($w.Current.ProcessId -ne $p.Id) { continue }
    if ($w.Current.Name -like "*$Win*") { $root = $w; break }
  }
} else {
  $bestArea = 0
  foreach ($w in $wins) {
    if ($w.Current.ProcessId -ne $p.Id) { continue }
    $r = $w.Current.BoundingRectangle
    if (($r.Width * $r.Height) -gt $bestArea) { $bestArea = $r.Width * $r.Height; $root = $w }
  }
}
if (-not $root) { Write-Output 'NO_WINDOW'; exit 3 }

function Show-Node($e, $depth) {
  $r = $e.Current.BoundingRectangle
  if ($e.Current.IsOffscreen) { return }
  Write-Output ("N|{0}|{1}|en={2}|{3}x{4}@{5},{6}|d={7}" -f $e.Current.Name, $e.Current.ControlType.ProgrammaticName.Replace('ControlType.',''), $e.Current.IsEnabled, [int]$r.Width, [int]$r.Height, [int]$r.X, [int]$r.Y, $depth)
}

if ($Op -eq 'dump') {
  Write-Output ("ROOT|{0}" -f $root.Current.Name)
  $allEl = $root.FindAll([System.Windows.Automation.TreeScope]::Descendants, [System.Windows.Automation.Condition]::TrueCondition)
  foreach ($e in $allEl) {
    $nm = $e.Current.Name
    if ($Filter -ne '' -and ($nm -notlike "*$Filter*")) { continue }
    if ($Type -ne '' -and ($e.Current.ControlType.ProgrammaticName -notlike "*$Type*")) { continue }
    Show-Node $e 0
  }
  exit 0
}

# localiza elemento por nome (+tipo opcional)
$nameCond = New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::NameProperty, $Name)
$cond = $nameCond
if ($Type -ne '') {
  $t = [System.Windows.Automation.AutomationElement]::FindFirst
  $ctCond = New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty, [System.Windows.Automation.ControlType]::$Type)
  $cond = New-Object System.Windows.Automation.AndCondition($nameCond, $ctCond)
}
$el = $root.FindFirst([System.Windows.Automation.TreeScope]::Descendants, $cond)
if (-not $el) { Write-Output "NOT_FOUND|$Name"; exit 4 }

switch ($Op) {
  'rect' {
    $r = $el.Current.BoundingRectangle
    Write-Output ("RECT|{0}|{1}x{2}@{3},{4}|en={5}" -f $el.Current.Name, [int]$r.Width, [int]$r.Height, [int]$r.X, [int]$r.Y, $el.Current.IsEnabled)
  }
  'expand' {
    $ec = $el.GetCurrentPattern([System.Windows.Automation.ExpandCollapsePattern]::Pattern)
    $ec.Expand(); Write-Output "EXPANDED|$Name"
  }
  'collapse' {
    $ec = $el.GetCurrentPattern([System.Windows.Automation.ExpandCollapsePattern]::Pattern)
    $ec.Collapse(); Write-Output "COLLAPSED|$Name"
  }
  'invoke' {
    $ip = $el.GetCurrentPattern([System.Windows.Automation.InvokePattern]::Pattern)
    $ip.Invoke(); Write-Output "INVOKED|$Name"
  }
  'setvalue' {
    $vp = $el.GetCurrentPattern([System.Windows.Automation.ValuePattern]::Pattern)
    $vp.SetValue($Value); Write-Output "SET|$Name|$Value"
  }
}
exit 0
