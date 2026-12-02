Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes
$p = Get-Process -Name 'ArtPro+' | Where-Object { $_.MainWindowTitle -ne '' } | Select-Object -First 1
$desk = [System.Windows.Automation.AutomationElement]::RootElement
$condW = New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty, [System.Windows.Automation.ControlType]::Window)
$wins = $desk.FindAll([System.Windows.Automation.TreeScope]::Children, $condW)
$root=$null; $best=0
foreach ($w in $wins) { if ($w.Current.ProcessId -ne $p.Id) { continue }; $r=$w.Current.BoundingRectangle; if (($r.Width*$r.Height) -gt $best) { $best=$r.Width*$r.Height; $root=$w } }
function F($rootEl,$name){ $c = New-Object System.Windows.Automation.AndCondition((New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::NameProperty,$name)),(New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty,[System.Windows.Automation.ControlType]::MenuItem))); return $rootEl.FindFirst([System.Windows.Automation.TreeScope]::Descendants,$c) }
$m = F $root 'Prepress'
$m.GetCurrentPattern([System.Windows.Automation.ExpandCollapsePattern]::Pattern).Expand()
Start-Sleep -Milliseconds 600
$d = F $root 'Add Dimensions'
"found=$($d.Current.Name) enabled=$($d.Current.IsEnabled)"
$d.GetCurrentPattern([System.Windows.Automation.InvokePattern]::Pattern).Invoke()
Start-Sleep -Milliseconds 1200
'INVOKED'
