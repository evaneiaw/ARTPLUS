Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$screen = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
$bitmap = New-Object System.Drawing.Bitmap($screen.Width, $screen.Height)
$graphics = [System.Drawing.Graphics]::FromImage($bitmap)
$graphics.CopyFromScreen(0, 0, 0, 0, $bitmap.Size)
$graphics.Dispose()
$bitmap.Save("H:\Desktop\ArtPlus\tools\reference_capture\F-013\shots\shot-01.png", [System.Drawing.Imaging.ImageFormat]::Png)
$bitmap.Dispose()