/**
 * @file general-constants.h
 * @brief Global constants used throughout the Alphacom Font Extractor application.
 *
 * Defines exit codes, character ranges, and data layout constants for font extraction operations.
 */

#ifndef GENERAL_CONSTANTS_H
#define GENERAL_CONSTANTS_H

/**
 * @defgroup ExitCodes Exit Codes
 * @brief Standard exit codes returned by the application.
 * @{
 */

/** @brief Successful program execution. */
#define EXIT_SUCCESS 0

/** @brief General failure or error occurred during execution. */
#define EXIT_FAILURE 1

/** @brief User requested help information (e.g., via --help option). */
#define EXIT_HELP_REQUESTED -1

/** @} */

/**
 * @defgroup CharacterConstants Character Range Constants
 * @brief Defines the supported character range for font extraction.
 * @{
 */

/** @brief First character in the supported ASCII range (space character). */
#define LETTER_FIRST ' '

/** @brief Last character in the supported ASCII range (tilde character). */
#define LETTER_LAST  '~'

/** @brief Total number of characters in the supported range (94 characters from space to tilde). */
#define INPUT_LETTER_COUNT      (LETTER_LAST - LETTER_FIRST + 1)

/** @brief Memory address offset for font data in the input file. */
#define INPUT_ADDRESS_OFFSET    0x800

/** @brief Maximum size for standard input buffer. */
#define STDIN_MAX_SIZE 65536

/** @} */

#endif // GENERAL_CONSTANTS_H