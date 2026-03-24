$ErrorActionPreference = "Stop"

Write-Host "=== CP Setup (Windows) ==="

# Install MSYS2 + GCC via winget if not present
$MSYS2 = "C:\msys64"
if (-not (Test-Path "$MSYS2\usr\bin\bash.exe")) {
    Write-Host "Installing MSYS2..."
    winget install --id MSYS2.MSYS2 -e --accept-source-agreements --accept-package-agreements
    if (-not (Test-Path $MSYS2)) {
        $MSYS2 = "$env:USERPROFILE\msys64"
    }
}

# Install GCC in MSYS2
$GXX = "$MSYS2\mingw64\bin\g++.exe"
if (-not (Test-Path $GXX)) {
    Write-Host "Installing GCC via MSYS2..."
    & "$MSYS2\usr\bin\bash.exe" -lc "pacman -S --noconfirm mingw-w64-x86_64-gcc"
}

if (-not (Test-Path $GXX)) {
    Write-Host "g++ not found at $GXX — install manually: pacman -S mingw-w64-x86_64-gcc"
    exit 1
}
Write-Host "Using: $GXX"

# Add to PATH if not present
$mingwBin = "$MSYS2\mingw64\bin"
if ($env:PATH -notlike "*$mingwBin*") {
    [System.Environment]::SetEnvironmentVariable("PATH", "$env:PATH;$mingwBin", "User")
    $env:PATH += ";$mingwBin"
    Write-Host "Added $mingwBin to PATH"
}

# Precompile bits/stdc++.h
Write-Host "Precompiling bits/stdc++.h..."
$headerSearch = Get-ChildItem -Path "$MSYS2\mingw64\include" -Recurse -Filter "stdc++.h" -ErrorAction SilentlyContinue |
    Where-Object { $_.FullName -like "*bits*" } | Select-Object -First 1
if ($headerSearch) {
    $stdc = $headerSearch.FullName
    & $GXX -std=c++17 -O2 -x c++-header $stdc -o "$stdc.gch"
    Write-Host "Precompiled: $stdc.gch"
}

# Install Sublime Text
if (-not (Get-Command "subl" -ErrorAction SilentlyContinue)) {
    Write-Host "Installing Sublime Text..."
    winget install --id SublimeHQ.SublimeText.4 -e --accept-source-agreements --accept-package-agreements
}

# Setup ~/cp
$cpDir = "$env:USERPROFILE\cp"
Write-Host "Setting up $cpDir..."
New-Item -ItemType Directory -Force -Path $cpDir | Out-Null
Copy-Item "cp\template.cpp" -Destination $cpDir -Force
foreach ($f in @("input.txt", "output.txt", "error.txt")) {
    if (-not (Test-Path "$cpDir\$f")) {
        New-Item -ItemType File -Path "$cpDir\$f" | Out-Null
    }
}

# Setup Sublime
$sublimeUser = "$env:APPDATA\Sublime Text\Packages\User"
Write-Host "Setting up Sublime Text at $sublimeUser..."
New-Item -ItemType Directory -Force -Path $sublimeUser | Out-Null

Copy-Item "sublime\cp_interactive.py" -Destination $sublimeUser -Force
Copy-Item "sublime\cp_startup.py" -Destination $sublimeUser -Force
Copy-Item "sublime\cp_debug.sublime-snippet" -Destination $sublimeUser -Force
Copy-Item "sublime\cp_template.sublime-snippet" -Destination $sublimeUser -Force
Copy-Item "sublime\Preferences.sublime-settings" -Destination $sublimeUser -Force

# Keybindings — remap super -> ctrl for Windows
$keymap = Get-Content "sublime\Default (OSX).sublime-keymap" -Raw
$keymap = $keymap -replace "super\+", "ctrl+"
Set-Content -Path "$sublimeUser\Default (Windows).sublime-keymap" -Value $keymap

# Update plugin with correct g++ path
Write-Host "Configuring g++ path..."
$plugin = Get-Content "$sublimeUser\cp_interactive.py" -Raw
$gxxEscaped = $GXX -replace "\\", "/"
$plugin = $plugin -replace "/opt/homebrew/bin/g\+\+-15", $gxxEscaped
# Windows doesn't need sysroot
$plugin = $plugin -replace 'SYSROOT = ".*"', 'SYSROOT = ""'
$plugin = $plugin -replace 'f"--sysroot=\{SYSROOT\}" ', '""'
$plugin = $plugin -replace '--sysroot=\{SYSROOT\} ', ''
Set-Content -Path "$sublimeUser\cp_interactive.py" -Value $plugin

# Install Terminus
$terminusDir = "$env:APPDATA\Sublime Text\Packages\Terminus"
if (-not (Test-Path $terminusDir)) {
    Write-Host "Installing Terminus..."
    git clone https://github.com/randy3k/Terminus.git $terminusDir
    $libDir = "$env:APPDATA\Sublime Text\Lib\python38"
    New-Item -ItemType Directory -Force -Path $libDir | Out-Null
    pip install --target $libDir pyte ptyprocess wcwidth 2>$null
}

Write-Host ""
Write-Host "=== Done! ==="
Write-Host "Open Sublime: subl $cpDir"
Write-Host "Ctrl+B       : File I/O (input.txt -> output.txt + error.txt)"
Write-Host "Ctrl+Shift+B : Interactive (Terminus)"
Write-Host "Ctrl+``       : Toggle terminal"
Write-Host "Snippets     : template<Tab>, debug<Tab>"
