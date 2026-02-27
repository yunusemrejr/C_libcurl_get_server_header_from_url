# Contributing to HTTP Header Inspector

First off, thank you for considering contributing to HTTP Header Inspector! It's people like you that make this tool better for everyone.

## Code of Conduct

This project and everyone participating in it is governed by respect and professionalism. By participating, you are expected to uphold this standard.

## How Can I Contribute?

### Reporting Bugs

Before creating bug reports, please check the existing issues to avoid duplicates. When you create a bug report, include as many details as possible:

- **Use a clear and descriptive title**
- **Describe the exact steps to reproduce the problem**
- **Provide specific examples** (URLs, commands, etc.)
- **Describe the behavior you observed** and what you expected
- **Include your environment details** (OS, compiler version, libcurl version)

### Suggesting Enhancements

Enhancement suggestions are tracked as GitHub issues. When creating an enhancement suggestion:

- **Use a clear and descriptive title**
- **Provide a detailed description** of the suggested enhancement
- **Explain why this enhancement would be useful**
- **List any alternative solutions** you've considered

### Pull Requests

1. Fork the repository
2. Create a new branch from `main`:
   ```bash
   git checkout -b feature/your-feature-name
   ```
3. Make your changes following the coding standards below
4. Test your changes thoroughly
5. Commit your changes with clear, descriptive messages
6. Push to your fork
7. Submit a pull request

## Coding Standards

### C Code Style

- **Indentation**: Use 4 spaces (no tabs)
- **Line Length**: Keep lines under 100 characters when possible
- **Naming Conventions**:
  - Functions: `snake_case`
  - Variables: `snake_case`
  - Constants/Macros: `UPPER_SNAKE_CASE`
  - Structs: `PascalCase` with typedef
- **Comments**: Use `//` for single-line, `/* */` for multi-line
- **Braces**: Opening brace on same line for functions and control structures

### Example:
```c
// Good
void fetch_headers(Config *config) {
    if (config->verbose) {
        printf("Fetching...\n");
    }
}

// Avoid
void FetchHeaders(Config* config)
{
    if(config->verbose)
    {
        printf("Fetching...\n");
    }
}
```

### Code Quality

- **No warnings**: Code should compile without warnings with `-Wall -Wextra`
- **Memory safety**: Always free allocated memory, check for leaks with valgrind
- **Error handling**: Check return values and handle errors gracefully
- **Documentation**: Add comments for complex logic

### Testing

Before submitting a pull request:

```bash
# Build the project
make clean && make

# Run basic tests
make test

# Test with various URLs
./httpheader https://example.com
./httpheader -j https://api.github.com
./httpheader -n https://google.com

# Check for memory leaks (if valgrind is available)
valgrind --leak-check=full ./httpheader https://example.com
```

## Commit Messages

- Use the present tense ("Add feature" not "Added feature")
- Use the imperative mood ("Move cursor to..." not "Moves cursor to...")
- Limit the first line to 72 characters or less
- Reference issues and pull requests liberally after the first line

### Examples:
```
Add JSON output support for headers

- Implement JSON formatting function
- Add -j/--json command-line flag
- Update documentation with JSON examples

Fixes #123
```

## Development Setup

1. Install dependencies:
   ```bash
   # Debian/Ubuntu
   sudo apt-get install build-essential libcurl4-openssl-dev valgrind
   
   # Fedora/RHEL
   sudo dnf install gcc make libcurl-devel valgrind
   
   # macOS
   brew install curl
   ```

2. Build the project:
   ```bash
   make
   ```

3. Run tests:
   ```bash
   make test
   ```

## Project Structure

```
.
├── main.c                    # Main source code
├── Makefile                  # Build configuration
├── README.md                 # User documentation
├── CONTRIBUTING.md           # This file
├── LICENSE                   # MIT License
├── .gitignore               # Git ignore rules
└── .httpheaderrc.example    # Example config file
```

## Feature Requests

We love feature requests! Here are some ideas we'd like to implement:

- [ ] Configuration file support (~/.httpheaderrc)
- [ ] Support for HTTP/2 and HTTP/3
- [ ] Response time measurement
- [ ] SSL/TLS certificate information
- [ ] Batch processing of multiple URLs
- [ ] Export to different formats (CSV, XML)
- [ ] Interactive mode
- [ ] Header comparison between URLs

Feel free to work on any of these or suggest your own!

## Questions?

Don't hesitate to ask questions by opening an issue with the "question" label.

## License

By contributing, you agree that your contributions will be licensed under the MIT License.

---

Thank you for contributing! 🎉
