Add-Type -AssemblyName System.Drawing
Add-Type -AssemblyName System.Windows.Forms
$bmp = New-Object System.Drawing.Bitmap(1920,1080)
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.CopyFromScreen(0,0,0,0,(New-Object System.Drawing.Size(1920,1080)))
$bmp.Save('H:\Desktop\ArtPlus\tools\reference_capture\F-018\shots\shot-initial.png', [System.Drawing.Imaging.ImageFormat]::Png)
Write-Host "Screenshot saved"
