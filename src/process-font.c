/**
 * @file process-font.c
 * @brief Font extraction and rendering implementations.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <wchar.h>
#include <limits.h>

#include "process-font.h"

/**
 * @brief Returns the minimum of two characters.
 * @param a First character value.
 * @param b Second character value.
 * @return The smaller of the two character values.
 */
static inline char min_char(char a, char b) {
    return a < b ? a : b;
}

// See H file for function documentation.
int extract_font(uint8_t const* input_data,
                 size_t input_length,
                 int32_t font_offset,
                 uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT])
{
    // Input validation
    if (input_data == NULL || output_font == NULL) {
        fprintf(stderr, "Error: input data and output font must not be NULL.\n");
        return EXIT_FAILURE;
    };
    if( input_length > INT32_MAX ) {
        fprintf(stderr, "Error: input data is too large (exceeds %d bytes).\n", INT32_MAX);
        return EXIT_FAILURE;
    };
    if( input_length < (size_t)(font_offset) + INPUT_LENGTH_IN_BYTES ) {
        fprintf(stderr, "Error: input data is too small (%zu bytes) for the "
                "specified font offset (%d).\n",
            input_length, font_offset);
        return EXIT_FAILURE;
    };

    // Initialize the output font
    memset(output_font, 0, FONT_LETTER_COUNT * FONT_ROWS_COUNT);

    // Finally extract the font data
    for(int letter_index = 0; letter_index < INPUT_LETTER_COUNT; ++letter_index) {
        for(int in_column_index = 0; in_column_index < INPUT_COLUMN_COUNT; ++in_column_index) {
            // Organization of the bits:
            // 1. Input columns 0 to 4 represent bits 0 to 4 in the output font rows, respectivly.
            // 2. A single input column byte has bits 0 to 7 represent output font rows 0 to 7,
            // respectively, where row 0 of the output font is the top row to be displayed.
            uint8_t in_column_data = input_data[font_offset +
                                     (in_column_index * INPUT_LETTER_COUNT) + letter_index];
            for(int out_row_index = 0; out_row_index < FONT_ROWS_COUNT; ++out_row_index) {
                uint8_t bit = (in_column_data >> out_row_index) & 0x01;
                output_font[letter_index][out_row_index] |= (bit << in_column_index);
            };
        };
    };

    return EXIT_SUCCESS;
}

// See H file for function documentation.
int print_font(uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT],
               struct cmdline_options const* options)
{
    if( output_font == NULL || options == NULL ) {
        fprintf(stderr, "Error: output font and options must not be NULL.\n");
        return EXIT_FAILURE;
    };

    // Handle whether output goes to stdout or to a file.
    FILE* output = stdout;
    if( options->output_file != NULL ) {
        output = fopen(options->output_file, "w");
        if( output == NULL ) {
            fprintf(stderr, "Error: Could not open output file '%s' for writing.\n", options->output_file);
            return EXIT_FAILURE;
        };
    };

    char printed_zero[MB_LEN_MAX+1] = {0};
    char printed_one[MB_LEN_MAX+1] = {0};
    wctomb(printed_zero, options->printed_zero);
    wctomb(printed_one, options->printed_one);

    int font_letter_count = options->last_letter - options->first_letter + 1;
    int batch_count = font_letter_count / options->letters_per_line + 
                      ((font_letter_count % options->letters_per_line) ? 1 : 0);

    // Note: Theoretically, it would be more performant to print the entire font into a buffer
    // and not call fprintf(), putc(), and fputs() so many times, but the current implementation
    // is adequate for the small amount of text being printed.
    for(int batch_index = 0; batch_index < batch_count; ++batch_index) {
        // Setup printing a single batch of letters...
        char first_letter = (char)(options->first_letter + batch_index * options->letters_per_line);
        char last_letter = min_char((char)(first_letter + options->letters_per_line - 1),
                                    options->last_letter);

        // Print both header rows for the current batch of letters.
        for(char current_letter = first_letter; current_letter <= last_letter; ++current_letter) {
            fprintf(output, "  %c   ", current_letter);
        };
        putc('\n', output);
        for(char current_letter = first_letter; current_letter <= last_letter; ++current_letter) {
            fprintf(output, " $%2.2X  ", current_letter);
        };
        putc('\n', output);

        // Print the pixel rows for the current batch of letters.
        for(int row_index = 0; row_index < FONT_ROWS_COUNT; ++row_index) {
            for(char current_letter = first_letter;
                current_letter <= last_letter;
                ++current_letter)
            {
                uint8_t row_data = output_font[current_letter - LETTER_FIRST][row_index];
                for(int bit_index = FONT_COLUMN_COUNT-1; bit_index >= 0; --bit_index) {
                    char* printed_char = (row_data & (1 << bit_index)) ?
                                          printed_one :
                                          printed_zero;
                    fputs(printed_char, output);
                };
                putc(' ', output);
            };
            putc('\n', output);
        };
        putc('\n', output);
    };

    if( output != stdout ) {
        fclose(output);
    };
    return EXIT_SUCCESS;
}

int scan_for_start_of_font(uint8_t const* input_data,
                           size_t input_length,
                           int32_t* font_offset)
{
    if( input_data == NULL || font_offset == NULL ) {
        fprintf(stderr, "Error: input data and font offset must not be NULL.\n");
        return EXIT_FAILURE;
    };
    if( input_length > INT32_MAX ) {
        fprintf(stderr, "Error: input data is too large (exceeds %d bytes).\n", INT32_MAX);
        return EXIT_FAILURE;
    };
    if( *font_offset < 0 ) {
        fprintf(stderr, "Error: font offset must be greater than 0.\n");
        return EXIT_FAILURE;
    };

    // Scan for the start of the font data, which is defined as a space character (all 0x00 data).
    for(int32_t offset = *font_offset;
        offset <= (int32_t)(input_length - INPUT_LENGTH_IN_BYTES);
        ++offset)
    {
        if( input_data[offset + 0 * INPUT_LETTER_COUNT] == 0x00 &&
            input_data[offset + 1 * INPUT_LETTER_COUNT] == 0x00 &&
            input_data[offset + 2 * INPUT_LETTER_COUNT] == 0x00 &&
            input_data[offset + 3 * INPUT_LETTER_COUNT] == 0x00 &&
            input_data[offset + 4 * INPUT_LETTER_COUNT] == 0x00)
        {
            *font_offset = offset;
            return EXIT_SUCCESS;
        };
    };

    return EXIT_FAILURE;
}

// See H file for function documentation.
int print_start_of_fonts(uint8_t const* input_data, size_t input_length,
                         struct cmdline_options const* options)
{
    if( input_data == NULL || options == NULL ) {
        fprintf(stderr, "Error: input data and options must not be NULL.\n");
        return EXIT_FAILURE;
    };

    // Handle whether output goes to stdout or to a file.
    FILE* output = stdout;
    if( options->output_file != NULL ) {
        output = fopen(options->output_file, "w");
        if( output == NULL ) {
            fprintf(stderr, "Error: Could not open output file '%s' for writing.\n", options->output_file);
            return EXIT_FAILURE;
        };
    };

    int32_t font_offset = 0;
    bool found_first_match = false;
    int result = EXIT_FAILURE;

    do {
        result = scan_for_start_of_font(input_data, input_length, &font_offset);
        if( result != EXIT_SUCCESS ) {
            break;
        };

        if( found_first_match == false ) {
            fprintf(output, "Potential start of font data found at locations:\n");
        found_first_match = true;
        };
        fprintf(output, "   offset %d (0x%3.3X), address %d (0x%3.3X)\n",
                font_offset, font_offset, font_offset + INPUT_ADDRESS_OFFSET,
                font_offset + INPUT_ADDRESS_OFFSET);
        ++font_offset; // Increment the offset to continue searching for additional matches.
    } while( true );

    if( !found_first_match ) {
        fprintf(output, "No potential start of font data found.\n");
    };

    if( output != stdout ) {
        fclose(output);
    };
    return EXIT_SUCCESS;
}
