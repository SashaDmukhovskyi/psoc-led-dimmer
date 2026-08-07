param(
    [string]$PortName = "COM3",
    [int]$BaudRate = 115200
)

$ErrorActionPreference = "Stop"

$projectDirectory = Split-Path -Parent $MyInvocation.MyCommand.Path
$logDirectory = Join-Path $projectDirectory "logs"

New-Item `
    -ItemType Directory `
    -Path $logDirectory `
    -Force | Out-Null

$sessionDate = Get-Date -Format "yyyy-MM-dd_HH-mm-ss"
$logFile = Join-Path $logDirectory "psoc_$sessionDate.log"

$serial = [System.IO.Ports.SerialPort]::new(
    $PortName,
    $BaudRate,
    [System.IO.Ports.Parity]::None,
    8,
    [System.IO.Ports.StopBits]::One
)

$serial.ReadTimeout = 250
$serial.NewLine = "`n"

function Write-LogLine {
    param(
        [string]$Message
    )

    $timestamp = Get-Date -Format "yyyy-MM-dd HH:mm:ss.fff"
    $entry = "[$timestamp] $Message"

    Write-Host $entry

    Add-Content `
        -Path $logFile `
        -Value $entry `
        -Encoding UTF8
}

try {
    $serial.Open()
    $serial.DiscardInBuffer()

    Write-LogLine "[LOGGER] UART logger started"
    Write-LogLine "[LOGGER] Port: $PortName, baud rate: $BaudRate"
    Write-LogLine "[LOGGER] File: $logFile"

    $buffer = ""

    while($true) {
        $receivedText = $serial.ReadExisting()

        if($receivedText.Length -gt 0) {
            $buffer += $receivedText

            while($buffer -match "^(.*?)(`r`n|`n|`r)") {
                $line = $matches[1]
                $consumedText = $matches[0]

                $buffer = $buffer.Substring($consumedText.Length)

                if($line.Length -gt 0) {
                    Write-LogLine $line
                }
            }
        }

        Start-Sleep -Milliseconds 50
    }
}
catch {
    if($serial.IsOpen) {
        Write-Host "[LOGGER ERROR] $($_.Exception.Message)" `
            -ForegroundColor Red
    }
    else {
        Write-Host "[LOGGER] Logging stopped"
    }
}
finally {
    if($serial.IsOpen) {
        $serial.Close()
    }

    $serial.Dispose()
    Write-Host "[LOGGER] Serial port closed"
}