param([string]$In,[string]$Out,[int]$X,[int]$Y,[int]$W,[int]$H,[int]$Scale=3)
Add-Type -AssemblyName System.Drawing
$img = [System.Drawing.Image]::FromFile($In)
$crop = New-Object System.Drawing.Bitmap($W, $H)
$gc = [System.Drawing.Graphics]::FromImage($crop)
$dstR = New-Object System.Drawing.Rectangle(0, 0, $W, $H)
$srcR = New-Object System.Drawing.Rectangle($X, $Y, $W, $H)
$gc.DrawImage($img, $dstR, $srcR, [System.Drawing.GraphicsUnit]::Pixel)
$gc.Dispose()
$big = New-Object System.Drawing.Bitmap(($W*$Scale), ($H*$Scale))
$gb = [System.Drawing.Graphics]::FromImage($big)
$gb.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::NearestNeighbor
$gb.DrawImage($crop, 0, 0, ($W*$Scale), ($H*$Scale))
$gb.Dispose()
$big.Save($Out, [System.Drawing.Imaging.ImageFormat]::Png)
$img.Dispose(); $crop.Dispose(); $big.Dispose()
Write-Output "CROP|$Out|${W}x${H}x$Scale"
