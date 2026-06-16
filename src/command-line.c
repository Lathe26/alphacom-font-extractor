/**
 * @file command-line.c
 * @brief Command-line argument parsing and handling implementations.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "command-line.h"
#include "general-constants.h"

#define OPTPARSE_IMPLEMENTATION
#define OPTPARSE_API static
#include "optparse.h"

// See H file for function documentation.
void print_help() {
    // TODO: overhaul this help text to be more descriptive and useful.
    printf( "Usage: alphacom-font-extractor -i <filename> [options]\n"
            "\n"
            "Extracts font data from Alphacom printer firmware files and displays it.\n"
            "\n"
            "Specifically, this program is known to work with Alphacom printers such as\n"
            "the Alphacom 40, Sprinter 40, Alphacom 20, and early models of the\n"
            "Alphacom 42.  It is not compatible with the Alphacom VP42.  It may be\n"
            "compatible with other printers.  Firmware that has been extracted from these\n"
            "printers is typically 2KB in size.  Font data starts at a byte offset within\n"
            "the firmware that differs from printer model to model.  The --scan-for-font\n"
            "option can be used to automatically detect potential starting points for font\n"
            "data.\n"
            "\n"
            "Each ASCII letter is composed of 40 pixels.  It is organized in the firmware\n"
            "in 5 columns of 8 pixels each.  ASCII letters range from the space character\n"
            "to the tilde.\n"
            "\n"
            "Options:\n");
    printf( "   -i, --input-file <filename>\n"
            "      Input firmware filename (required).  Use '-' as the filename to read\n"
            "      the firmware data from standard input instead.\n");
    printf( "   -o, --output-file <filename>\n"
            "      Output filename (optional).  Default is to print to standard output.\n");
    printf( "   -f, --start-offset <offset>\n"
            "      Starting offset in bytes from the start of the input file for the font\n"
            "      data.  Offset format can be in decimal, hexadecimal (0x prefix), binary\n"
            "      (0b prefix), or octal (0 prefix).  Typically, --start-offset or\n"
            "      --start-address is required.\n");
    printf( "   -d, --start-address <address>\n"
            "      Starting address of the font data.  This value should be greater than\n"
            "      or equal to 0x%3.3x.  Address can be specified in hexadecimal, decimal,\n"
            "      octal, or binary; similar to --start-offset.  Typically, --start-offset\n"
            "      or --start-address is required.\n", INPUT_ADDRESS_OFFSET);
    printf( "   -l, --letters-per-line <num>\n"
            "      Number of letters to display per line (default: %d)\n", DEFAULT_LETTERS_PER_LINE);
    printf( "   -m, --first-letter <char>\n"
            "      First letter to extract (default: '%c')\n", LETTER_FIRST);
    printf( "   -n, --last-letter <char>\n"
            "      Last letter to extract (default: '%c')\n", LETTER_LAST);
    printf( "   -s, --scan-for-font\n"
            "      Scan for potential starting points for font data and report matching\n"
            "      offsets and addresses.  Use this to find values for later invocations\n"
            "      that use --start-offset or --start-address.\n");
    printf( "   -u, --unicode\n"
            "      Display the font using Unicode characters instead of ASCII.\n");
}

// See H file for function documentation.
int parse_command_line(char** argv,
                       struct cmdline_options* program_options,
                       bool is_unicode_supported)
{
    if( argv == NULL || program_options == NULL ) {
        fprintf(stderr, "Error: argv and program_options must not be NULL.\n");
        return EXIT_FAILURE;
    };

    struct optparse_long longopts[] = {
        {"input-file",          'i', OPTPARSE_REQUIRED},
        {"output-file",         'o', OPTPARSE_REQUIRED},
        {"help",                'h', OPTPARSE_NONE},
        {"unicode",             'u', OPTPARSE_NONE},
        {"letters-per-line",    'l', OPTPARSE_REQUIRED},
        {"start-offset",        'f', OPTPARSE_REQUIRED},
        {"start-address",       'd', OPTPARSE_REQUIRED},
        {"first-letter",        'm', OPTPARSE_REQUIRED},
        {"last-letter",         'n', OPTPARSE_REQUIRED},
        {"scan-for-font",       's', OPTPARSE_NONE},
        {0}
    };

    // Set the default values for the program options.
    *program_options = (struct cmdline_options) {0};
    program_options->input_file = NULL;
    program_options->output_file = NULL;
    program_options->printed_zero = DEFAULT_PRINTED_ZERO;
    program_options->printed_one = DEFAULT_PRINTED_ONE;
    program_options->letters_per_line = DEFAULT_LETTERS_PER_LINE;
    program_options->start_offset = -1;
    program_options->first_letter = LETTER_FIRST;
    program_options->last_letter = LETTER_LAST;
    program_options->do_scan_for_font = false;
    int option;
    struct optparse options;
    char* optarg_end;

    // Read in command line arguments, perform cursory validation.
    optparse_init(&options, argv);
    options.permute = 0;
    while ((option = optparse_long(&options, longopts, NULL)) != -1) {
        switch (option) {
            case 'i':
                program_options->input_file = options.optarg;
                break;
            case 'o':
                program_options->output_file = options.optarg;
                break;
            case 'h':
                print_help();
                return EXIT_HELP_REQUESTED;
            case 'u':
                if( !is_unicode_supported ) {
                    fprintf(stderr, "Warning: Unicode is not supported in the current locale.\n");
                }
                else {
                    program_options->printed_one = DEFAULT_PRINTED_ONE_UNICODE;
                };
                break;
            case 'l':
                program_options->letters_per_line = strtoul(options.optarg, &optarg_end, 10);
                if( *optarg_end != '\0' ) {
                    fprintf(stderr, "Error: --letters-per-line must be a valid integer.\n");
                    return EXIT_FAILURE;
                };
                if( program_options->letters_per_line < 1 ) {
                    fprintf(stderr, "Error: --letters-per-line must be 1 or greater.\n");
                    return EXIT_FAILURE;
                };
                break;
            case 'f':
                program_options->start_offset = strtol(options.optarg, &optarg_end, 0);
                if( *optarg_end != '\0' ) {
                    fprintf(stderr, "Error: --start-offset must be a valid integer.\n");
                    return EXIT_FAILURE;
                };
                if( program_options->start_offset < 0 ) {
                    fprintf(stderr, "Error: --start-offset must be 0 or greater.\n");
                    return EXIT_FAILURE;
                };
                break;
            case 'd':
                program_options->start_offset = strtol(options.optarg, &optarg_end, 0)
                                                - INPUT_ADDRESS_OFFSET;
                if( *optarg_end != '\0' ) {
                    fprintf(stderr, "Error: --start-address must be a valid integer.\n");
                    return EXIT_FAILURE;
                };
                if( program_options->start_offset < 0 ) {
                    fprintf(stderr, "Error: --start-address must be %d (0x%3.3x) or greater.\n",
                            INPUT_ADDRESS_OFFSET, INPUT_ADDRESS_OFFSET);
                    return EXIT_FAILURE;
                };
                break;
            case 'm':
                if( strlen(options.optarg) != 1 ) {
                    fprintf(stderr, "Error: --first-letter must be a single character.\n"
                            "To specify a space, use \"--first-letter ' '\".\n");
                    return EXIT_FAILURE;
                };
                if( options.optarg[0] < ' ' || options.optarg[0] > '~' ) {
                    fprintf(stderr, "Error: --first-letter must be a printable ASCII character.\n");
                    return EXIT_FAILURE;
                };
                program_options->first_letter = options.optarg[0];
                break;
            case 'n':
                if( strlen(options.optarg) != 1 ) {
                    fprintf(stderr, "Error: --last-letter must be a single character.\n"
                            "To specify a space, use \"--last-letter ' '\".\n");
                    return EXIT_FAILURE;
                };
                if( options.optarg[0] < ' ' || options.optarg[0] > '~' ) {
                    fprintf(stderr, "Error: --last-letter must be a printable ASCII character.\n");
                    return EXIT_FAILURE;
                };
                program_options->last_letter = options.optarg[0];
                break;
            case 's':
                program_options->do_scan_for_font = true;
                break;
            default:
                fprintf(stderr, "Error: %s\n", options.errmsg);
                return EXIT_FAILURE;
        };
    };

    // Deeper command-line validation
    if( program_options->input_file == NULL ) {
        fprintf(stderr, "Error: --input-file is required.  Use -h for help.\n");
        return EXIT_FAILURE;
    };
    if( program_options->do_scan_for_font == false && program_options->start_offset < 0 ) {
        fprintf(stderr, "Error: --start-offset, --start-address, or --scan-for-font is required.\n"
                        "Use -h for help.\n");
        return EXIT_FAILURE;
    };
    if( program_options->first_letter > program_options->last_letter ) {
        fprintf(stderr, "Error: --first-letter must be less than or equal to --last-letter.\n");
        return EXIT_FAILURE;
    };
    char* trailing_option = optparse_arg(&options);
    if( trailing_option != NULL ) {
        fprintf(stderr, "Error: unrecognized option %s.\n", trailing_option);
        return EXIT_FAILURE;
    };

    return EXIT_SUCCESS;
}
