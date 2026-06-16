/**
 * @file command-line.h
 * @brief Command-line argument parsing and handling declarations.
 */

#ifndef COMMAND_LINE_H
#define COMMAND_LINE_H

#include <stdbool.h>
#include <stdint.h>
#include <wchar.h>
#include "general-constants.h"

/**
 * @defgroup CommandLineDefaults Default Values
 * @brief Default values for command-line options.
 * @{
 */

/** @brief Default character displayed for binary zero bits. */
#define DEFAULT_PRINTED_ZERO L'.'

/** @brief Default character displayed for binary one bits. */
#define DEFAULT_PRINTED_ONE L'#'

/** @brief Default character displayed for binary one bits when in Unicode mode. */
#define DEFAULT_PRINTED_ONE_UNICODE L'\x2588'

/** @brief Default number of font characters to display per line. */
#define DEFAULT_LETTERS_PER_LINE 16

/** @} */

/**
 * @brief Stores parsed command-line options and their values.
 */
struct cmdline_options {
    /** @brief Path to the input binary file containing font data. */
    char* input_file;

    /** @brief Path to optional output file. */
    char* output_file;

    /** @brief Character to display for binary zero bits. */
    wchar_t printed_zero;

    /** @brief Character to display for binary one bits. */
    wchar_t printed_one;

    /** @brief Number of font characters to display per line. */
    uint32_t letters_per_line;

    /** @brief Byte offset in the input file where font data starts. */
    int32_t start_offset;

    /** @brief First character (ASCII value) to extract and display. */
    char first_letter;

    /** @brief Last character (ASCII value) to extract and display. */
    char last_letter;

    /** @brief Enable scanning mode to search for font data automatically. */
    bool do_scan_for_font;
};

/**
 * @brief Prints help information and usage instructions to standard output.
 */
void print_help();

/**
 * @brief Parses command-line arguments and populates options structure.
 *
 * Validates all command-line arguments and performs range/type checking.
 * If parsing succeeds, populates the cmdline_options structure with parsed values
 * and defaults. If the user requests help or an error occurs, returns an error code.
 *
 * @param argv                  Command-line arguments array (from main).
 * @param program_options       Pointer to cmdline_options structure to populate.
 * @param is_unicode_supported  Whether the system locale supports Unicode output.
 *
 * @return EXIT_SUCCESS on successful parsing, EXIT_FAILURE on failure,
 *         or EXIT_HELP_REQUESTED if help was requested.
 */
int parse_command_line(char** argv,
                       struct cmdline_options* program_options,
                       bool is_unicode_supported);


#endif // COMMAND_LINE_H