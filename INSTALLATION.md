# Installation Guide

## Prerequisites

This application requires:
- A C compiler (GCC, Clang, or similar)
- Make build tool
- libcurl development libraries

## Installation Instructions by Platform

### Debian/Ubuntu Linux
```bash
sudo apt-get update
sudo apt-get install build-essential libcurl4-openssl-dev
cd /path/to/http-header-inspector
make
sudo make install
```

### Fedora/RHEL/Amazon Linux
```bash
sudo dnf install gcc make libcurl-devel
cd /path/to/http-header-inspector
make
sudo make install
```

### macOS
```bash
# Install Xcode Command Line Tools (includes gcc)
xcode-select --install

# Or use Homebrew
brew install curl

cd /path/to/http-header-inspector
make
sudo make install
```

### Alpine Linux
```bash
apk add gcc make musl-dev curl-dev
cd /path/to/http-header-inspector
make
make install
```

## Building

### Using Make (Recommended)
```bash
make                    # Build the application
make test              # Run tests
sudo make install      # Install system-wide
make clean             # Clean build artifacts
```

### Manual Compilation
```bash
gcc -Wall -Wextra -O2 -std=c11 -o httpheader main.c -lcurl
```

### Custom Installation Directory
```bash
make install PREFIX=$HOME/.local
```

## Verifying Installation

After installation, verify it works:
```bash
httpheader --version
httpheader --help
httpheader https://example.com
```

## Troubleshooting

### "curl/curl.h: No such file or directory"
Install libcurl development libraries:
- Debian/Ubuntu: `sudo apt-get install libcurl4-openssl-dev`
- Fedora/RHEL: `sudo dnf install libcurl-devel`
- macOS: `brew install curl`

### "command not found: gcc"
Install a C compiler:
- Debian/Ubuntu: `sudo apt-get install build-essential`
- Fedora/RHEL: `sudo dnf install gcc`
- macOS: `xcode-select --install`

### Permission denied during installation
Use `sudo make install` or install to a user directory:
```bash
make install PREFIX=$HOME/.local
export PATH="$HOME/.local/bin:$PATH"
```

## Uninstallation

```bash
sudo make uninstall
```

Or manually:
```bash
sudo rm /usr/local/bin/httpheader
```
