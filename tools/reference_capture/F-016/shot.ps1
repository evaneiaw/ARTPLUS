param(
  [int]$X = 0,
  [int]$Y = 0,
  [int]$W = 1920,
  [int]$H = 1080,
  [double]$Scale = 1.0,
  [string]$Out = "shot.png"
)
Add-Type -AssemblyName System.Drawing
$bmp = New-Object System.Drawing.Bitmap $W, $H
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.CopyFromScreen($X, $Y, 0, 0, $bmp.Size)
$g.Dispose()
if ($Scale -ne 1.0) {
  $nw = [int]([math]::Round($W * $Scale))
  $nh = [int]([math]::Round($H * $Scale))
  $big = New-Object System.Drawing.Bitmap $nw, $nh
  $gb = [System.Drawing.Graphics]::FromImage($big)
  $gb.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::NearestNeighbor
  $gb.PixelOffsetMode = [System.Drawing.Drawing2D.PixelOffsetMode]::Half
  $gb.DrawImage($bmp, 0, 0, $nw, $nh)
  $gb.Dispose()
  $bmp.Dispose()
  $bmp = $big
}
$dir = Split-Path -Parent $Out
if ($dir -and -not (Test-Path $dir)) { New-Item -ItemType Directory -Force -Path $dir | Out-Null }
$bmp.Save($Out, [System.Drawing.Imaging.ImageFormat]::Png)
$w2 = $bmp.Width; $h2 = $bmp.Height
$bmp.Dispose()
Write-Output "SAVED $Out ${w2}x${h2}"
