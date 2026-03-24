#!/bin/bash
set -e

echo "=== CP Setup ==="

# Detect OS
OS="$(uname -s)"
SUBLIME_USER=""

if [ "$OS" = "Darwin" ]; then
    SUBLIME_USER="$HOME/Library/Application Support/Sublime Text/Packages/User"
    SYSROOT="$(xcrun --show-sdk-path)"

    # Install GCC + Sublime via Homebrew
    if ! command -v brew &>/dev/null; then
        echo "Install Homebrew first: https://brew.sh"
        exit 1
    fi
    brew install gcc
    brew install --cask sublime-text

    # Find g++ version
    GXX=$(ls /opt/homebrew/bin/g++-* 2>/dev/null | sort -V | tail -1)
    if [ -z "$GXX" ]; then
        GXX=$(ls /usr/local/bin/g++-* 2>/dev/null | sort -V | tail -1)
    fi

    # Precompile bits/stdc++.h
    echo "Precompiling bits/stdc++.h..."
    HEADER=$($GXX -print-file-name=include)/../../include/c++
    STDC=$(find "$(dirname $($GXX -print-file-name=libgcc.a))"/../../include -name "stdc++.h" -path "*/bits/*" 2>/dev/null | head -1)
    if [ -n "$STDC" ]; then
        $GXX -std=c++17 -O2 --sysroot="$SYSROOT" -x c++-header "$STDC" -o "${STDC}.gch"
        echo "Precompiled: ${STDC}.gch"
    fi

elif [ "$OS" = "Linux" ]; then
    SUBLIME_USER="$HOME/.config/sublime-text/Packages/User"

    # Install GCC
    if command -v apt &>/dev/null; then
        sudo apt update && sudo apt install -y g++ build-essential
    elif command -v pacman &>/dev/null; then
        sudo pacman -S --noconfirm gcc
    fi

    GXX=$(command -v g++)

    # Precompile bits/stdc++.h
    echo "Precompiling bits/stdc++.h..."
    STDC=$(find /usr/include -name "stdc++.h" -path "*/bits/*" 2>/dev/null | head -1)
    if [ -n "$STDC" ]; then
        $GXX -std=c++17 -O2 -x c++-header "$STDC" -o "${STDC}.gch"
        echo "Precompiled: ${STDC}.gch"
    fi
else
    echo "Unsupported OS: $OS"
    exit 1
fi

if [ -z "$GXX" ]; then
    echo "g++ not found!"
    exit 1
fi
echo "Using: $GXX"

# Setup ~/cp
echo "Setting up ~/cp..."
mkdir -p ~/cp
cp cp/template.cpp ~/cp/
touch ~/cp/input.txt ~/cp/output.txt ~/cp/error.txt

# Setup Sublime
echo "Setting up Sublime Text..."
mkdir -p "$SUBLIME_USER"
cp sublime/cp_interactive.py "$SUBLIME_USER/"
cp sublime/cp_startup.py "$SUBLIME_USER/"
cp sublime/cp_debug.sublime-snippet "$SUBLIME_USER/"
cp sublime/cp_template.sublime-snippet "$SUBLIME_USER/"
cp sublime/Preferences.sublime-settings "$SUBLIME_USER/"

# Keybindings — OS specific
if [ "$OS" = "Darwin" ]; then
    cp "sublime/Default (OSX).sublime-keymap" "$SUBLIME_USER/"
elif [ "$OS" = "Linux" ]; then
    # Remap super -> ctrl for Linux
    sed 's/super+/ctrl+/g' "sublime/Default (OSX).sublime-keymap" > "$SUBLIME_USER/Default (Linux).sublime-keymap"
fi

# Install Terminus
TERMINUS_DIR="$(dirname "$SUBLIME_USER")/Terminus"
if [ ! -d "$TERMINUS_DIR" ]; then
    echo "Installing Terminus..."
    git clone https://github.com/randy3k/Terminus.git "$TERMINUS_DIR"
    pip3 install --target "$(dirname "$SUBLIME_USER")/../Lib/python38" pyte ptyprocess wcwidth 2>/dev/null || true
fi

# Update plugin with correct g++ path
echo "Configuring g++ path: $GXX"
sed -i.bak "s|/opt/homebrew/bin/g++-15|$GXX|g" "$SUBLIME_USER/cp_interactive.py"
rm -f "$SUBLIME_USER/cp_interactive.py.bak"

# Update sysroot
if [ "$OS" = "Darwin" ]; then
    sed -i.bak "s|/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk|$SYSROOT|g" "$SUBLIME_USER/cp_interactive.py"
    rm -f "$SUBLIME_USER/cp_interactive.py.bak"
elif [ "$OS" = "Linux" ]; then
    # Linux doesn't need sysroot
    sed -i.bak 's|--sysroot={SYSROOT} ||g; s|f"--sysroot={SYSROOT}"||g' "$SUBLIME_USER/cp_interactive.py"
    rm -f "$SUBLIME_USER/cp_interactive.py.bak"
fi

echo ""
echo "=== Done! ==="
echo "Open Sublime: subl ~/cp"
echo "Cmd+B       : File I/O (input.txt -> output.txt + error.txt)"
echo "Cmd+Shift+B : Interactive (Terminus)"
echo "Cmd+\`       : Toggle terminal"
echo "Snippets    : template<Tab>, debug<Tab>"
