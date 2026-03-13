$ErrorActionPreference = "Stop"

Add-Type -AssemblyName System.Drawing

$root = Split-Path -Parent $PSScriptRoot
$imagePath = Join-Path $root "ESP8266-PowerSwitch\structure.jpg"
$backupPath = Join-Path $root "ESP8266-PowerSwitch\structure.original.jpg"
$tempPath = Join-Path $root "ESP8266-PowerSwitch\structure.updated.jpg"

$image = [System.Drawing.Image]::FromFile($backupPath)
$bitmap = New-Object System.Drawing.Bitmap $image.Width, $image.Height
$graphics = [System.Drawing.Graphics]::FromImage($bitmap)
$graphics.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
$graphics.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
$graphics.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::AntiAliasGridFit
$graphics.DrawImage($image, 0, 0, $image.Width, $image.Height)

$bgBrush = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb(238, 238, 238))
$headingBrush = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb(70, 70, 70))
$subBrush = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb(191, 128, 46))
$linePen = New-Object System.Drawing.Pen ([System.Drawing.Color]::FromArgb(77, 204, 191), 2)

$headingFont = New-Object System.Drawing.Font("Segoe UI", 18, [System.Drawing.FontStyle]::Regular)
$subFont = New-Object System.Drawing.Font("Segoe UI", 10, [System.Drawing.FontStyle]::Regular)

function Cover-Area {
    param([int]$X,[int]$Y,[int]$Width,[int]$Height)
    $graphics.FillRectangle($bgBrush, $X, $Y, $Width, $Height)
}

function Draw-Callout {
    param(
        [int]$X,[int]$Y,[string]$Heading,[string]$Subtext,
        [int]$LineX1,[int]$LineY1,[int]$LineX2,[int]$LineY2
    )
    $graphics.DrawString($Heading, $headingFont, $headingBrush, $X, $Y)
    if ($Subtext) {
        $graphics.DrawString($Subtext, $subFont, $subBrush, $X, $Y + 38)
    }
    $graphics.DrawLine($linePen, $LineX1, $LineY1, $LineX2, $LineY2)
}

Cover-Area 20 120 220 110
Cover-Area 182 70 165 110
Cover-Area 316 30 190 95
Cover-Area 546 8 190 110
Cover-Area 500 520 220 110
Cover-Area 190 625 220 105
Cover-Area 40 705 240 45
Cover-Area 470 485 135 100
Cover-Area 58 688 110 26
Cover-Area 384 125 8 150
Cover-Area 285 520 8 110

Draw-Callout -X 58 -Y 145 -Heading "Standard Socket" -Subtext "Injection-molded faceplate" -LineX1 96 -LineY1 208 -LineX2 96 -LineY2 410
Draw-Callout -X 193 -Y 86 -Heading "Insulated Sleeve" -Subtext "Flame-retardant protection" -LineX1 246 -LineY1 145 -LineX2 246 -LineY2 317
Draw-Callout -X 333 -Y 42 -Heading "Copper Contacts" -Subtext "Reliable conductive hardware" -LineX1 401 -LineY1 102 -LineX2 401 -LineY2 272
Draw-Callout -X 559 -Y 18 -Heading "750C Housing" -Subtext "V0 flame-retardant PC shell" -LineX1 599 -LineY1 78 -LineX2 599 -LineY2 175
Draw-Callout -X 512 -Y 548 -Heading "Quality PCB" -Subtext "Imported components, clean layout" -LineX1 523 -LineY1 536 -LineX2 523 -LineY2 388
Draw-Callout -X 228 -Y 632 -Heading "V0 Fire Button" -Subtext "50,000 safety switch cycles" -LineX1 291 -LineY1 624 -LineX2 291 -LineY2 522
Draw-Callout -X 60 -Y 718 -Heading "Translucent Silicone" -Subtext "Soft-touch finish" -LineX1 118 -LineY1 712 -LineX2 118 -LineY2 560

$encoder = [System.Drawing.Imaging.ImageCodecInfo]::GetImageEncoders() | Where-Object { $_.MimeType -eq "image/jpeg" }
$encoderParams = New-Object System.Drawing.Imaging.EncoderParameters 1
$encoderParams.Param[0] = New-Object System.Drawing.Imaging.EncoderParameter ([System.Drawing.Imaging.Encoder]::Quality, 95L)

$image.Dispose()
$bitmap.Save($tempPath, $encoder, $encoderParams)

$graphics.Dispose()
$bitmap.Dispose()
$bgBrush.Dispose()
$headingBrush.Dispose()
$subBrush.Dispose()
$linePen.Dispose()
$headingFont.Dispose()
$subFont.Dispose()

Move-Item -LiteralPath $tempPath -Destination $imagePath -Force
