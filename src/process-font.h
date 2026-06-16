/**
 * @file process-font.h
 * @brief Font extraction and rendering declarations.
 */

#ifndef PROCESS_FONT_H
#define PROCESS_FONT_H

#include <stdint.h>
#include "general-constants.h"
#include "command-line.h"

/**
 * @defgroup FontDataLayout Font Data Layout Constants
 * @brief Defines the layout and organization of font data in memory.
 * @{
 */

/** @brief Number of input columns per character (each character has 5 bytes in input format). */
#define INPUT_COLUMN_COUNT      5

/** @brief Total bytes required to store all input font data (94 characters × 5 bytes). */
#define INPUT_LENGTH_IN_BYTES   ( INPUT_LETTER_COUNT * INPUT_COLUMN_COUNT )

/** @brief Total number of displayable characters in the font (94: space to tilde). */
#define FONT_LETTER_COUNT     INPUT_LETTER_COUNT

/** @brief Number of rows (height) in each font glyph (8 pixels). */
#define FONT_ROWS_COUNT       8

/** @brief Number of columns (width) in each font glyph (5 pixels). */
#define FONT_COLUMN_COUNT     INPUT_COLUMN_COUNT

/** @} */

/**
 * @brief Extracts font bitmap data from input file into structured output format.
 *
 * Reads raw font data from the input buffer at the specified offset and transforms it
 * into a 2D array representing each character's bitmap. The input format has bytes arranged
 * by column, where each column byte contains bits representing pixel rows.
 *
 * The output format is a 2D array where each row is a byte with bits positioned according
 * to the column layout (bits 0-4 for columns 0-4, bits 5-7 unused).
 *
 * @param input_data        Pointer to input buffer, which contains raw font data somewhere within.
 * @param input_length      Total size of input buffer in bytes.
 * @param font_offset       Byte offset in input_data where font data begins.
 * @param output_font       2D array (fixed size) to store extracted font bitmaps.
 *
 * @return EXIT_SUCCESS if font extraction succeeded, else EXIT_FAILURE is returned.
 */
int extract_font(uint8_t const* input_data, size_t input_length, int32_t font_offset,
                 uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT]);

/**
 * @brief Renders extracted font glyphs to console or output file.
 *
 * Rendering format is set by the options structure, such as:
 * - character range from first_letter to last_letter
 * - number of characters per line
 * - whether to output to the console or an output file (latter if output_file is non-NULL)
 * - characters to use for binary zero and one bits (printed_zero and printed_one)
 *
 * @param output_font       2D array containing extracted font bitmaps.
 * @param options           Pointer to cmdline_options specifying display parameters
 *
 * @return EXIT_SUCCESS if printing completed successfully, else EXIT_FAILURE is returned.
 */
int print_font(uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT],
               struct cmdline_options const* options);

/**
 * @brief Scans input buffer from an offset to locate the next potential start of font data.
 *
 * This function uses a heuristic to identify the beginning of font data so false positives are
 * possible.  However, it never produces false negatives (i.e., if font data is present, it will
 * be found).
 *
 * To find all potential font data locations, call this function in a loop.  After finding a match,
 * increment the the returned value in font_offset and call the function again.
 *
 * @param input_data        Pointer to input buffer to scan.
 * @param input_length      Total size of input buffer in bytes.
 * @param font_offset       On input: starting offset to begin scanning from.
 *                          On output: offset where font data was found (if successful).
 *
 * @return EXIT_SUCCESS if font data found, else EXIT_FAILURE is returned.
 */
int scan_for_start_of_font(uint8_t const* input_data, size_t input_length, int32_t* font_offset);

/**
 * @brief Scans input data for potential starting offsets of font data, then prints them.
 *
 * @param input_data        Pointer to input buffer, which might contain raw font data.
 * @param input_length      Total size of input buffer in bytes.
 * @param options           Pointer to cmdline_options specifying display parameters
 *
 * @return EXIT_SUCCESS if printing completed successfully, else EXIT_FAILURE is returned.
 */
int print_start_of_fonts(uint8_t const* input_data, size_t input_length,
                         struct cmdline_options const* options);


#endif // PROCESS_FONT_H