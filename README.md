# HTTP Header Inspector 🔍

A modern, professional command-line tool for inspecting HTTP response headers. Built with C and libcurl for maximum performance and portability.

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Version](https://img.shields.io/badge/version-2.0.0-blue.svg)](https://github.com/yourusername/http-header-inspector)

## Features ✨

- 🚀 **Fast & Lightweight** - Written in C for optimal performance
- 🎨 **Colored Output** - Beautiful, readable terminal output with ANSI colors
- 📊 **JSON Support** - Export headers in JSON format for scripting and automation
- 🔄 **Redirect Control** - Choose whether to follow HTTP redirects
- 🛠️ **Custom Headers** - Add custom HTTP headers to your requests
- 🎯 **Multiple HTTP Methods** - Support for GET, POST, HEAD, PUT, DELETE, etc.
- 📝 **Verbose Mode** - Detailed debugging information when needed
- 🎭 **Quiet Mode** - Minimal output for scripting
- ⚡ **Easy to Use** - Simple command-line interface with sensible defaults

## Installation 📦

### Prerequisites

- GCC or Clang compiler
- libcurl development libraries
- Make (optional, for easier building)

#### Install dependencies on Debian/Ubuntu:
```bash
sudo apt-get update
sudo apt-get install build-essential libcurl4-openssl-dev
```

#### Install dependencies on Fedora/RHEL/Amazon Linux:
```bash
sudo dnf install gcc make libcurl-devel
```

#### Install dependencies on macOS:
```bash
brew install curl
```

### Build from Source

```bash
# Clone the repository
git clone https://github.com/yourusername/http-header-inspector.git
cd http-header-inspector

# Build using Make
make

# Or compile directly
gcc -Wall -Wextra -O2 -std=c11 -o httpheader main.c -lcurl

# Optional: Install system-wide
sudo make install
```

## Usage 🚀

### Basic Usage

```bash
# Inspect headers from a URL
./httpheader https://example.com

# Using the -u flag
./httpheader -u https://api.github.com

# Get help
./httpheader --help

# Check version
./httpheader --version
```

### Advanced Examples

```bash
# Disable redirect following
./httpheader -n https://google.com

# Output in JSON format
./httpheader -j https://api.github.com

# Use custom HTTP method
./httpheader -X POST https://httpbin.org/post

# Add custom headers
./httpheader -H "Authorization: Bearer YOUR_TOKEN" https://api.example.com

# Multiple custom headers
./httpheader -H "Accept: application/json" -H "User-Agent: MyApp/1.0" https://api.example.com

# Verbose mode for debugging
./httpheader -v https://example.com

# Quiet mode (minimal output)
./httpheader -q https://example.com

# Disable colored output
./httpheader -c https://example.com

# Combine multiple options
./httpheader -j -n -H "Accept: application/json" https://api.github.com
```

### Scripting Examples

```bash
# Save headers to a file
./httpheader -j https://example.com > headers.json

# Check if a server supports a specific header
./httpheader https://example.com | grep -i "content-security-policy"

# Get just the status code
./httpheader -q https://example.com 2>/dev/null | grep "HTTP Status Code"

# Monitor headers from multiple URLs
for url in https://example.com https://github.com https://google.com; do
    echo "Checking $url..."
    ./httpheader -q "$url"
    echo ""
done
```

## Command-Line Options 📋

| Option | Long Form | Description |
|--------|-----------|-------------|
| `-u <URL>` | `--url <URL>` | Target URL to inspect (default: https://example.com) |
| `-f` | `--follow-redirects` | Follow HTTP redirects (enabled by default) |
| `-n` | `--no-redirects` | Do not follow HTTP redirects |
| `-j` | `--json` | Output in JSON format |
| `-v` | `--verbose` | Enable verbose output |
| `-q` | `--quiet` | Suppress non-essential output |
| `-c` | `--no-color` | Disable colored output |
| `-X <METHOD>` | `--request <METHOD>` | HTTP method to use (GET, POST, HEAD, etc.) |
| `-H <HEADER>` | `--header <HEADER>` | Add custom header (can be used multiple times) |
| `-h` | `--help` | Display help message |
| `-V` | `--version` | Display version information |

## Output Examples 📺

### Standard Output
```
Fetching headers from: https://example.com

HTTP Status Code: 200

Response Headers:
================
Age: 590239
Cache-Control: max-age=604800
Content-Type: text/html; charset=UTF-8
Date: Fri, 27 Feb 2026 12:00:00 GMT
Etag: "3147526947+ident"
Expires: Fri, 06 Mar 2026 12:00:00 GMT
Last-Modified: Thu, 17 Oct 2019 07:18:26 GMT
Server: ECS (dcb/7F83)
Vary: Accept-Encoding
X-Cache: HIT
Content-Length: 1256
================

✓ Successfully retrieved headers
```

### JSON Output
```json
{
  "url": "https://example.com",
  "status_code": 200,
  "follow_redirects": true,
  "headers": {
    "Age": "590239",
    "Cache-Control": "max-age=604800",
    "Content-Type": "text/html; charset=UTF-8",
    "Date": "Fri, 27 Feb 2026 12:00:00 GMT",
    "Etag": "\"3147526947+ident\"",
    "Expires": "Fri, 06 Mar 2026 12:00:00 GMT",
    "Last-Modified": "Thu, 17 Oct 2019 07:18:26 GMT",
    "Server": "ECS (dcb/7F83)",
    "Vary": "Accept-Encoding",
    "X-Cache": "HIT",
    "Content-Length": "1256"
  }
}
```

## Use Cases 💡

- **Security Auditing** - Check security headers (CSP, HSTS, X-Frame-Options, etc.)
- **API Development** - Inspect API response headers during development
- **Performance Analysis** - Analyze caching headers and CDN behavior
- **Debugging** - Troubleshoot HTTP issues and redirects
- **Automation** - Integrate into CI/CD pipelines for header validation
- **Monitoring** - Track changes in server configurations over time

## Development 🛠️

### Project Structure
```
.
├── main.c          # Main source code
├── Makefile        # Build configuration
├── README.md       # This file
└── LICENSE         # MIT License
```

### Building for Development
```bash
# Build with debug symbols
gcc -Wall -Wextra -g -std=c11 -o httpheader main.c -lcurl

# Run with valgrind for memory leak detection
valgrind --leak-check=full ./httpheader https://example.com
```

### Running Tests
```bash
make test
```

## Contributing 🤝

Contributions are welcome! Please feel free to submit a Pull Request. For major changes, please open an issue first to discuss what you would like to change.

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## Troubleshooting 🔧

### Common Issues

**Error: "curl/curl.h: No such file or directory"**
- Install libcurl development libraries (see Installation section)

**Error: "undefined reference to curl_easy_init"**
- Make sure to link with `-lcurl` flag

**Permission denied when installing**
- Use `sudo make install` or install to a user directory: `make install PREFIX=~/.local`

**Colors not showing in terminal**
- Some terminals don't support ANSI colors. Use `-c` flag to disable colors

## License 📄

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Author ✍️

**YUNUS EMRE VURGUN**

## Changelog 📝

### Version 2.0.0 (2026-02-27)
- Complete rewrite with modern C practices
- Added command-line argument parsing
- Added JSON output support
- Added colored terminal output
- Added custom header support
- Added multiple HTTP method support
- Added verbose and quiet modes
- Improved error handling and validation
- Added comprehensive documentation
- Added Makefile for easy building

### Version 1.0.0 (2022)
- Initial release
- Basic header inspection functionality

## Acknowledgments 🙏

- Built with [libcurl](https://curl.se/libcurl/) - the multiprotocol file transfer library
- Inspired by tools like `curl`, `httpie`, and `wget`

---

**Made with ❤️ for the developer community**
