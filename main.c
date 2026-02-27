#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <getopt.h>
#include <curl/curl.h>

#define VERSION "2.0.0"
#define DEFAULT_URL "https://example.com"
#define MAX_URL_LENGTH 2048

// ANSI color codes for terminal output
#define COLOR_RESET   "\033[0m"
#define COLOR_BOLD    "\033[1m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"

typedef struct {
    char url[MAX_URL_LENGTH];
    bool follow_redirects;
    bool verbose;
    bool quiet;
    bool json_output;
    bool no_color;
    char *custom_method;
    char *custom_headers[10];
    int header_count;
} Config;

// Callback to suppress HTML body output
static size_t suppress_body(void *data, size_t size, size_t nmemb, void *userdata) {
    (void)data;
    (void)userdata;
    return size * nmemb;
}

// Print colored text (respects no_color flag)
void print_colored(const char *color, const char *text, bool no_color) {
    if (no_color) {
        printf("%s", text);
    } else {
        printf("%s%s%s", color, text, COLOR_RESET);
    }
}

// Validate URL format
bool is_valid_url(const char *url) {
    if (!url || strlen(url) == 0) return false;
    if (strlen(url) >= MAX_URL_LENGTH) return false;
    
    // Basic URL validation
    if (strncmp(url, "http://", 7) != 0 && strncmp(url, "https://", 8) != 0) {
        return false;
    }
    return true;
}

// Print usage information
void print_usage(const char *program_name) {
    printf("HTTP Header Inspector v%s\n\n", VERSION);
    printf("Usage: %s [OPTIONS] [URL]\n\n", program_name);
    printf("OPTIONS:\n");
    printf("  -u, --url <URL>          Target URL to inspect (default: %s)\n", DEFAULT_URL);
    printf("  -f, --follow-redirects   Follow HTTP redirects (default: enabled)\n");
    printf("  -n, --no-redirects       Do not follow HTTP redirects\n");
    printf("  -j, --json               Output in JSON format\n");
    printf("  -v, --verbose            Enable verbose output\n");
    printf("  -q, --quiet              Suppress non-essential output\n");
    printf("  -c, --no-color           Disable colored output\n");
    printf("  -X, --request <METHOD>   HTTP method to use (GET, POST, HEAD, etc.)\n");
    printf("  -H, --header <HEADER>    Add custom header (can be used multiple times)\n");
    printf("  -h, --help               Display this help message\n");
    printf("  -V, --version            Display version information\n\n");
    printf("EXAMPLES:\n");
    printf("  %s https://example.com\n", program_name);
    printf("  %s -u https://api.github.com -j\n", program_name);
    printf("  %s -n https://google.com\n", program_name);
    printf("  %s -X POST -H \"Authorization: Bearer token\" https://api.example.com\n\n", program_name);
    printf("For more information, see README.md\n");
}

// Print version information
void print_version() {
    printf("HTTP Header Inspector v%s\n", VERSION);
    printf("Copyright (c) 2022-2026 YUNUS EMRE VURGUN\n");
    printf("Licensed under MIT License\n");
}

// Fetch and display HTTP headers
int fetch_headers(Config *config) {
    CURL *curl;
    CURLcode res;
    struct curl_header *header;
    bool first_json_item = true;
    
    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Error: Failed to initialize CURL\n");
        return 1;
    }

    // Set URL
    curl_easy_setopt(curl, CURLOPT_URL, config->url);
    
    // Set redirect behavior
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, config->follow_redirects ? 1L : 0L);
    
    // Suppress body output
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, suppress_body);
    
    // Set custom method if specified
    if (config->custom_method) {
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, config->custom_method);
    }
    
    // Add custom headers
    struct curl_slist *headers_list = NULL;
    for (int i = 0; i < config->header_count; i++) {
        headers_list = curl_slist_append(headers_list, config->custom_headers[i]);
    }
    if (headers_list) {
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers_list);
    }
    
    // Enable verbose mode if requested
    if (config->verbose) {
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);
    }

    if (!config->quiet && !config->json_output) {
        print_colored(COLOR_CYAN, "Fetching headers from: ", config->no_color);
        print_colored(COLOR_BOLD, config->url, config->no_color);
        printf("\n");
        if (!config->follow_redirects) {
            print_colored(COLOR_YELLOW, "Note: Redirect following is disabled\n", config->no_color);
        }
        printf("\n");
    }

    // Perform the request
    res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        fprintf(stderr, "Error: Request failed - %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        if (headers_list) curl_slist_free_all(headers_list);
        return 1;
    }

    // Get response code
    long response_code;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

    if (config->json_output) {
        printf("{\n");
        printf("  \"url\": \"%s\",\n", config->url);
        printf("  \"status_code\": %ld,\n", response_code);
        printf("  \"follow_redirects\": %s,\n", config->follow_redirects ? "true" : "false");
        printf("  \"headers\": {\n");
    } else {
        print_colored(COLOR_GREEN, "HTTP Status Code: ", config->no_color);
        printf("%ld\n\n", response_code);
        print_colored(COLOR_MAGENTA, "Response Headers:\n", config->no_color);
        print_colored(COLOR_BLUE, "================\n", config->no_color);
    }

    // Iterate through all headers
    struct curl_header *prev = NULL;
    do {
        header = curl_easy_nextheader(curl, CURLH_HEADER, -1, prev);
        if (header) {
            if (config->json_output) {
                if (!first_json_item) printf(",\n");
                printf("    \"%s\": \"%s\"", header->name, header->value);
                first_json_item = false;
            } else {
                print_colored(COLOR_YELLOW, header->name, config->no_color);
                printf(": ");
                print_colored(COLOR_RESET, header->value, config->no_color);
                printf("\n");
            }
            prev = header;
        }
    } while (header);

    if (config->json_output) {
        printf("\n  }\n}\n");
    } else {
        print_colored(COLOR_BLUE, "================\n", config->no_color);
    }

    // Cleanup
    curl_easy_cleanup(curl);
    if (headers_list) curl_slist_free_all(headers_list);
    
    if (!config->quiet && !config->json_output) {
        printf("\n");
        print_colored(COLOR_GREEN, "✓ Successfully retrieved headers\n", config->no_color);
    }

    return 0;
}

int main(int argc, char *argv[]) {
    Config config = {
        .url = "",
        .follow_redirects = true,
        .verbose = false,
        .quiet = false,
        .json_output = false,
        .no_color = false,
        .custom_method = NULL,
        .header_count = 0
    };

    static struct option long_options[] = {
        {"url",              required_argument, 0, 'u'},
        {"follow-redirects", no_argument,       0, 'f'},
        {"no-redirects",     no_argument,       0, 'n'},
        {"json",             no_argument,       0, 'j'},
        {"verbose",          no_argument,       0, 'v'},
        {"quiet",            no_argument,       0, 'q'},
        {"no-color",         no_argument,       0, 'c'},
        {"request",          required_argument, 0, 'X'},
        {"header",           required_argument, 0, 'H'},
        {"help",             no_argument,       0, 'h'},
        {"version",          no_argument,       0, 'V'},
        {0, 0, 0, 0}
    };

    int opt;
    int option_index = 0;

    while ((opt = getopt_long(argc, argv, "u:fnjvqcX:H:hV", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'u':
                strncpy(config.url, optarg, MAX_URL_LENGTH - 1);
                config.url[MAX_URL_LENGTH - 1] = '\0';
                break;
            case 'f':
                config.follow_redirects = true;
                break;
            case 'n':
                config.follow_redirects = false;
                break;
            case 'j':
                config.json_output = true;
                break;
            case 'v':
                config.verbose = true;
                break;
            case 'q':
                config.quiet = true;
                break;
            case 'c':
                config.no_color = true;
                break;
            case 'X':
                config.custom_method = optarg;
                break;
            case 'H':
                if (config.header_count < 10) {
                    config.custom_headers[config.header_count++] = optarg;
                } else {
                    fprintf(stderr, "Warning: Maximum 10 custom headers allowed\n");
                }
                break;
            case 'h':
                print_usage(argv[0]);
                return 0;
            case 'V':
                print_version();
                return 0;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }

    // If URL not set via -u flag, check for positional argument
    if (strlen(config.url) == 0 && optind < argc) {
        strncpy(config.url, argv[optind], MAX_URL_LENGTH - 1);
        config.url[MAX_URL_LENGTH - 1] = '\0';
    }

    // Use default URL if none provided
    if (strlen(config.url) == 0) {
        strncpy(config.url, DEFAULT_URL, MAX_URL_LENGTH - 1);
    }

    // Validate URL
    if (!is_valid_url(config.url)) {
        fprintf(stderr, "Error: Invalid URL format. URL must start with http:// or https://\n");
        return 1;
    }

    // Initialize CURL globally
    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Fetch headers
    int result = fetch_headers(&config);

    // Cleanup CURL globally
    curl_global_cleanup();

    return result;
}