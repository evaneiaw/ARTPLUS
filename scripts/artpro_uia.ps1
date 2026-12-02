param(
  [string]$Menu = 'File',
  [string]$Item = '',
  [string]$Out = ''
)
Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes
$p = Get-Process | Where-Object { $_.MainWindowTitle -like '*ArtPro+*' } | Select-Object -First 1
if (-not $p) { Write-Output 'NO_ARTPRO'; exit 2 }
$root = [System.Windows.Automation.AutomationElement]::FromHandle($p.MainWindowHandle)

function Find-Name($rootEl, $name, $type) {
  if ($null -eq $type) {
    $cond = New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::NameProperty, $name)
  } else {
    $cond = New-Object System.Windows.Automation.AndCondition(
      (New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::NameProperty, $name)),
      (New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty, $type)))
  }
  return $rootEl.FindFirst([System.Windows.Automation.TreeScope]::Descendants, $cond)
}

$menuEl = Find-Name $root $Menu ([System.Windows.Automation.ControlType]::MenuItem)
if (-not $menuEl) { Write-Output 'NO_MENU'; exit 3 }
$ec = $menuEl.GetCurrentPattern([System.Windows.Automation.ExpandCollapsePattern]::Pattern)
$ec.Expand()
Start-Sleep -Milliseconds 800

if ($Item -ne '') {
  $itemEl = Find-Name $root $Item ([System.Windows.Automation.ControlType]::MenuItem)
  if (-not $itemEl) { Write-Output 'NO_ITEM'; exit 4 }
  Write-Output ("ITEM|" + $itemEl.Current.Name + "|enabled=" + $itemEl.Current.IsEnabled)
  $ip = $itemEl.GetCurrentPattern([System.Windows.Automation.InvokePattern]::Pattern)
  $ip.Invoke()
  Start-Sleep -Milliseconds 1200
}
if ($Out -ne '') {
  Start-Sleep -Milliseconds 400
  $r = $root.Current.BoundingRectangle
  Add-Type -AssemblyName System.Drawing
  $bmp = New-Object System.Drawing.Bitmap([int]$r.Width, [int]$r.Height)
  $g = [System.Drawing.Graphics]::FromImage($bmp)
  $g.CopyFromScreen([int]$r.X, [int]$r.Y, 0, 0, (New-Object System.Drawing.Size([int]$r.Width, [int]$r.Height)))
  $bmp.Save($Out, [System.Drawing.Imaging.ImageFormat]::Png)
  $g.Dispose(); $bmp.Dispose()
  Write-Output ("SHOT|" + $Out)
}
