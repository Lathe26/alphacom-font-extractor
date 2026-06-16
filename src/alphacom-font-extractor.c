/**
 * @file alphacom-font-extractor.c
 * @brief Main entry point for the Alphacom Font Extractor program.
 *
 * Orchestrates font extraction workflow: parsing command-line arguments, loading input files,
 * extracting font data, and rendering the results.
 */

#include <stdlib.h>
#include <stdio.h>
#include <locale.h>
#include <string.h>
#ifdef _WIN32
    #include <io.h>
#endif
#include <fcntl.h>
#include "command-line.h"
#include "process-font.h"

uint8_t* read_file(const char* filename, size_t* file_size);

/**
 * @brief Application entry point.
 *
 * Supports two modes:
 * - **Normal mode**: Extracts font data from a specified offset and renders it to console.
 * - **Scan mode**: Searches the input file for potential font data and reports matching offsets.
 *
 * @param argc  Number of command-line arguments.
 * @param argv  Array of command-line argument strings.
 *
 * @return EXIT_SUCCESS (0) if the program completed successfully or if help was requested,
 *         EXIT_FAILURE (1) on error.
 */
int main(int argc, char** argv) {

    (void)argc; // Unused parameter

    // Different OSes use different locale names for UTF-8 support.
    bool is_unicode_supported = false;
    if (setlocale(LC_ALL, "en_US.UTF-8") ||
        setlocale(LC_ALL, ".UTF-8") ||
        setlocale(LC_ALL, "C.UTF-8") ||
        setlocale(LC_ALL, "")) {
        is_unicode_supported = true;
    };

    // Process command line arguments
    struct cmdline_options options;
    int result = parse_command_line(argv, &options, is_unicode_supported);
    if( result != EXIT_SUCCESS ) {
        // If result was < EXIT_SUCCESS (such as for printing help),
        // then return success and exit, other return failure code and exit.
        result = (result < EXIT_SUCCESS) ? EXIT_SUCCESS : result;
        return result;
    };

    size_t file_size = 0;
    uint8_t* file_data = read_file(options.input_file, &file_size);
    if( file_data == NULL ) {
        goto out;
    };

    // Check to see if we're in scan-for-font mode, and if so perform the scan and exit.
    if( options.do_scan_for_font ) {
        result = print_start_of_fonts(file_data, file_size, &options);
        goto out;
    };

    // Extract font data
    uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT];
    result = extract_font(file_data, file_size, options.start_offset, output_font);
    if( result != EXIT_SUCCESS ) {
        goto out;
    };

    result = print_font(output_font, &options);

out:
    if( file_data != NULL ) {
        free(file_data);
        file_data = NULL;
    };

    return result;
}

/**
 * @brief Reads an entire binary file into memory.
 *
 * @important The caller is responsible for freeing the returned buffer with free().
 *
 * @param filename  Path to the file to read.  Pass "-" to read from standard input (stdin).
 * @param file_size On return, contains the file size in bytes.
 *
 * @return Pointer to allocated buffer containing file data on success, or NULL on failure.
 *         Sets file_size to the file size on success.  On failure, errror messages are printed
 *         to stderr.
 */
uint8_t* read_file(const char* filename, size_t* file_size) {
    // Validate input parameters, bail early if invalid.
    if (file_size == NULL) {
        fprintf(stderr, "Error: file_size must not be NULL.\n");
        return NULL;
    };
    *file_size = 0; // Initialize file_size to 0 in case of early return.

    if (filename == NULL) {
        fprintf(stderr, "Error: filename must not be NULL.\n");
        return NULL;
    };

    FILE* file = NULL;
    bool is_stdin = (strcmp(filename, "-") == 0);
    bool did_succeed = false;
    uint8_t* buffer = NULL;

    if( is_stdin ) {
        // Enable binary mode for stdin.
#ifdef _WIN32
        _setmode(_fileno(stdin), _O_BINARY);
#else // !_WIN32
        if (freopen(NULL, "rb", stdin) == NULL) {
            perror("Error: unable to switch stdin to binary mode");
            return NULL;
        };
#endif // _WIN32

        file = stdin;
        *file_size = STDIN_MAX_SIZE;

        buffer = (uint8_t*)malloc(*file_size);
        if (buffer == NULL) {
            fprintf(stderr, "Error: Could not allocate memory for input buffer.\n");
            goto out;
        };

        size_t bytes_read = fread(buffer, 1, *file_size, file);
        if( bytes_read == 0 ) {
            fprintf(stderr, "Error: Could not read any data from standard input.\n");
            goto out;
        };
        if( bytes_read >= STDIN_MAX_SIZE && feof(file) == 0 ) {
            // Continue processing the truncated data, but warn the user.
            fprintf(stderr, "Warning: standard input is limited to %d bytes.  Data is truncated.\n",
                    STDIN_MAX_SIZE);
        };

        did_succeed = true;
        *file_size = bytes_read;
    } else {
        file = fopen(filename, "rb");
        if (file == NULL) {
            fprintf(stderr, "Error: Could not open file '%s' for reading.\n", filename);
            goto out;
        };

        fseek(file, 0, SEEK_END);
        *file_size = ftell(file);
        fseek(file, 0, SEEK_SET);

        buffer = (uint8_t*)malloc(*file_size);
        if (buffer == NULL) {
            fprintf(stderr, "Error: Could not allocate memory for input buffer.\n");
            goto out;
        };

        size_t bytes_read = fread(buffer, 1, *file_size, file);
        if (bytes_read != *file_size) {
            fprintf(stderr, "Error: Could not read entire file '%s'.\n", filename);
            goto out;
        };

        did_succeed = true;
    };

out:
    if(!did_succeed) {
        *file_size = 0;
        free(buffer);
        buffer = NULL;
    };
    if(file != NULL && !is_stdin) {
        fclose(file);
    };

    return buffer;
}
