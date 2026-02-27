# Usage Examples

This document provides practical examples of using HTTP Header Inspector in various scenarios.

## Table of Contents
- [Basic Usage](#basic-usage)
- [Security Auditing](#security-auditing)
- [API Development](#api-development)
- [Performance Analysis](#performance-analysis)
- [Automation & Scripting](#automation--scripting)
- [Debugging](#debugging)

## Basic Usage

### Inspect any website
```bash
./httpheader https://example.com
./httpheader https://github.com
./httpheader https://api.github.com
```

### Check with different HTTP methods
```bash
./httpheader -X HEAD https://example.com
./httpheader -X POST https://httpbin.org/post
./httpheader -X OPTIONS https://api.example.com
```

### Disable redirect following
```bash
# See the initial redirect response
./httpheader -n https://google.com
./httpheader -n https://www.github.com
```

## Security Auditing

### Check security headers
```bash
# Look for security-related headers
./httpheader https://example.com | grep -i "security\|x-frame\|x-content\|strict-transport"

# Check Content Security Policy
./httpheader https://github.com | grep -i "content-security-policy"

# Verify HSTS is enabled
./httpheader https://github.com | grep -i "strict-transport-security"
```

### Audit multiple sites
```bash
#!/bin/bash
# security-audit.sh

sites=(
    "https://example.com"
    "https://github.com"
    "https://google.com"
)

for site in "${sites[@]}"; do
    echo "=== Auditing $site ==="
    ./httpheader "$site" | grep -i "x-frame-options\|x-content-type-options\|strict-transport-security\|content-security-policy"
    echo ""
done
```

### Check for information disclosure
```bash
# Check Server header
./httpheader https://example.com | grep -i "^server:"

# Check for version information
./httpheader https://example.com | grep -i "x-powered-by\|x-aspnet-version"
```

## API Development

### Test API endpoints with authentication
```bash
# Bearer token authentication
./httpheader -H "Authorization: Bearer YOUR_TOKEN" https://api.github.com/user

# API key authentication
./httpheader -H "X-API-Key: YOUR_API_KEY" https://api.example.com/endpoint

# Basic authentication (base64 encoded)
./httpheader -H "Authorization: Basic dXNlcjpwYXNz" https://api.example.com
```

### Check API rate limits
```bash
# GitHub API rate limit headers
./httpheader -H "Authorization: token YOUR_GITHUB_TOKEN" https://api.github.com/rate_limit | grep -i "x-ratelimit"

# Get JSON output for parsing
./httpheader -j -H "Authorization: token YOUR_TOKEN" https://api.github.com/user > api_response.json
```

### Test different content types
```bash
# Request JSON
./httpheader -H "Accept: application/json" https://api.example.com

# Request XML
./httpheader -H "Accept: application/xml" https://api.example.com

# Request specific API version
./httpheader -H "Accept: application/vnd.github.v3+json" https://api.github.com
```

### POST requests with custom headers
```bash
./httpheader -X POST \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer TOKEN" \
  https://api.example.com/endpoint
```

## Performance Analysis

### Check caching headers
```bash
# Look for cache-related headers
./httpheader https://example.com | grep -i "cache\|etag\|expires\|age"

# Check CDN headers
./httpheader https://example.com | grep -i "x-cache\|cf-\|x-cdn"
```

### Compare headers before and after CDN
```bash
# Direct origin
./httpheader -n https://origin.example.com > origin_headers.txt

# Through CDN
./httpheader https://www.example.com > cdn_headers.txt

# Compare
diff origin_headers.txt cdn_headers.txt
```

### Monitor header changes
```bash
#!/bin/bash
# monitor-headers.sh

URL="https://example.com"
INTERVAL=300  # 5 minutes

while true; do
    timestamp=$(date +"%Y-%m-%d %H:%M:%S")
    echo "[$timestamp] Checking headers..."
    ./httpheader -j "$URL" > "headers_$(date +%s).json"
    sleep $INTERVAL
done
```

## Automation & Scripting

### JSON output for parsing
```bash
# Get headers as JSON
./httpheader -j https://api.github.com > headers.json

# Parse with jq
./httpheader -j https://api.github.com | jq '.headers["content-type"]'

# Extract specific header
./httpheader -j https://example.com | jq -r '.headers["server"]'
```

### Batch processing
```bash
#!/bin/bash
# batch-check.sh

while IFS= read -r url; do
    echo "Checking: $url"
    ./httpheader -q -j "$url" >> all_headers.json
done < urls.txt
```

### CI/CD integration
```bash
#!/bin/bash
# check-security-headers.sh
# Exit with error if security headers are missing

URL="https://production.example.com"
HEADERS=$(./httpheader -j "$URL")

# Check for required security headers
if ! echo "$HEADERS" | jq -e '.headers["strict-transport-security"]' > /dev/null; then
    echo "ERROR: Missing HSTS header"
    exit 1
fi

if ! echo "$HEADERS" | jq -e '.headers["x-frame-options"]' > /dev/null; then
    echo "ERROR: Missing X-Frame-Options header"
    exit 1
fi

echo "All security headers present"
exit 0
```

### Compare production vs staging
```bash
#!/bin/bash
# compare-environments.sh

PROD_URL="https://production.example.com"
STAGING_URL="https://staging.example.com"

echo "Production headers:"
./httpheader -q "$PROD_URL" > prod.txt

echo "Staging headers:"
./httpheader -q "$STAGING_URL" > staging.txt

echo "Differences:"
diff -u prod.txt staging.txt
```

## Debugging

### Verbose mode for troubleshooting
```bash
# See detailed CURL debug information
./httpheader -v https://example.com
```

### Check redirect chain
```bash
# Follow redirects and see the final destination
./httpheader -f https://bit.ly/shortened-url

# Don't follow redirects to see the redirect response
./httpheader -n https://bit.ly/shortened-url
```

### Test with custom User-Agent
```bash
# Mobile user agent
./httpheader -H "User-Agent: Mozilla/5.0 (iPhone; CPU iPhone OS 14_0 like Mac OS X)" https://example.com

# Bot user agent
./httpheader -H "User-Agent: Googlebot/2.1" https://example.com
```

### Debug CORS issues
```bash
# Preflight request
./httpheader -X OPTIONS \
  -H "Origin: https://example.com" \
  -H "Access-Control-Request-Method: POST" \
  https://api.example.com/endpoint

# Check CORS headers in response
./httpheader https://api.example.com | grep -i "access-control"
```

### Test different protocols
```bash
# HTTP (insecure)
./httpheader http://example.com

# HTTPS (secure)
./httpheader https://example.com
```

## Advanced Examples

### Monitor API health
```bash
#!/bin/bash
# api-health-check.sh

check_endpoint() {
    local url=$1
    local status=$(./httpheader -q -j "$url" | jq -r '.status_code')
    
    if [ "$status" -eq 200 ]; then
        echo "✓ $url is healthy (HTTP $status)"
    else
        echo "✗ $url returned HTTP $status"
        # Send alert here
    fi
}

check_endpoint "https://api.example.com/health"
check_endpoint "https://api.example.com/status"
```

### Extract all header names
```bash
./httpheader -j https://example.com | jq -r '.headers | keys[]'
```

### Count headers
```bash
./httpheader -j https://example.com | jq '.headers | length'
```

### Find servers using specific technology
```bash
#!/bin/bash
# find-nginx-servers.sh

while IFS= read -r url; do
    server=$(./httpheader -q -j "$url" | jq -r '.headers["server"] // "unknown"')
    if echo "$server" | grep -qi "nginx"; then
        echo "$url uses nginx: $server"
    fi
done < urls.txt
```

## Tips & Tricks

### Quiet mode for clean output
```bash
# Only show headers, no extra messages
./httpheader -q https://example.com
```

### Disable colors for piping
```bash
# Better for piping to files or other commands
./httpheader -c https://example.com > headers.txt
```

### Combine multiple options
```bash
# Quiet, JSON, no redirects, no colors
./httpheader -q -j -n -c https://example.com > output.json
```

### Use in shell scripts
```bash
#!/bin/bash

# Check if site is up
if ./httpheader -q https://example.com > /dev/null 2>&1; then
    echo "Site is up"
else
    echo "Site is down"
fi
```

---

For more information, see the [README.md](README.md) file.
