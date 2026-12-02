param(
  [Parameter(Mandatory=$true)][string]$Menu,
  [string]$Sub = '',
  [string]$Out = ''
)
# Expande um menu de topo do ArtPro+ via UIA, despeja os itens (nome|habilitado|y)
# e captura a JANELA do app. Nao clica em itens (nenhuma acao e executada).
Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes
$p = Get-Process -Name 'ArtPro+' -ErrorAction SilentlyContinue |
     Where-Object { $_.MainWindowTitle -ne '' } | Select-Object -First 1
if (-not $p) { Write-Output 'NO_ARTPRO'; exit 2 }
# localizar a JANELA PRINCIPAL (maior janela ArtPro+), nao o popup de menu
$desk = [System.Windows.Automation.AutomationElement]::RootElement
$condW = New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty, [System.Windows.Automation.ControlType]::Window)
$wins = $desk.FindAll([System.Windows.Automation.TreeScope]::Children, $condW)
$root = $null; $bestArea = 0
foreach ($w in $wins) {
  if ($w.Current.ProcessId -ne $p.Id) { continue }
  $r = $w.Current.BoundingRectangle
  if (($r.Width * $r.Height) -gt $bestArea) { $bestArea = $r.Width * $r.Height; $root = $w }
}
if (-not $root) { Write-Output 'NO_ARTPRO_WINDOW'; exit 2 }

function Find-Name($rootEl, $name, $type) {
  $cond = New-Object System.Windows.Automation.AndCondition(
    (New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::NameProperty, $name)),
    (New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty, $type)))
  return $rootEl.FindFirst([System.Windows.Automation.TreeScope]::Descendants, $cond)
}
function Dump-Items($rootEl, $label) {
  $cond = New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty, [System.Windows.Automation.ControlType]::MenuItem)
  $all = $rootEl.FindAll([System.Windows.Automation.TreeScope]::Descendants, $cond)
  Write-Output "ITEMS|$label|count=$($all.Count)"
  foreach ($e in $all) {
    $r = $e.Current.BoundingRectangle
    if ($r.Y -lt 40) { continue }
    if ($e.Current.IsOffscreen) { continue }
    $acc = ''
    try {
      $k = $e.GetCurrentPattern([System.Windows.Automation.InvokePattern]::Pattern)
      $acc = 'invoke'
    } catch { $acc = 'expand-only' }
    Write-Output ("ITEM|{0}|enabled={1}|y={2}|x={3}|{4}" -f $e.Current.Name, $e.Current.IsEnabled, [int]$r.Y, [int]$r.X, $acc)
  }
}

# fecha qualquer menu aberto antes de expandir o alvo
Add-Type -AssemblyName System.Windows.Forms
[System.Windows.Forms.SendKeys]::SendWait('{ESC}{ESC}')
Start-Sleep -Milliseconds 350

$menuEl = Find-Name $root $Menu ([System.Windows.Automation.ControlType]::MenuItem)
if (-not $menuEl) { Write-Output 'NO_MENU'; exit 3 }
$ec = $menuEl.GetCurrentPattern([System.Windows.Automation.ExpandCollapsePattern]::Pattern)
$ec.Expand()
Start-Sleep -Milliseconds 700
Dump-Items $root $Menu

if ($Sub -ne '') {
  $subEl = Find-Name $root $Sub ([System.Windows.Automation.ControlType]::MenuItem)
  if (-not $subEl) { Write-Output "NO_SUB:$Sub" } else {
    $sec = $subEl.GetCurrentPattern([System.Windows.Automation.ExpandCollapsePattern]::Pattern)
    $sec.Expand()
    Start-Sleep -Milliseconds 900
    Dump-Items $root "$Menu > $Sub"
  }
}
if ($Out -ne '') { & "$PSScriptRoot\win_capture.ps1" -Out $Out }
