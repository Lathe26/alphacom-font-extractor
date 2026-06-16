#include <stdlib.h>
#include <string.h>

#include "unity.h"
#include "command-line.h"
#include "general-constants.h"

void setUp(void)
{
    /* Set up code (runs before each test) */
}

void tearDown(void)
{
    /* Tear down code (runs after each test) */
}

// Null / invalid args tests

void test_null_argv(void)
{
    struct cmdline_options options = { 0 };
    int result = parse_command_line(NULL, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_null_options(void)
{
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", NULL };
    int result = parse_command_line(argv, NULL, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

// Missing required args tests

void test_no_args(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_missing_start_offset(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_missing_input_file(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-f", "0", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

// Minimal valid parse tests

void test_minimal_valid(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_STRING("f.bin", options.input_file);
    TEST_ASSERT_EQUAL_INT(0, options.start_offset);
}

void test_default_values(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(DEFAULT_PRINTED_ZERO, options.printed_zero);
    TEST_ASSERT_EQUAL_INT(DEFAULT_PRINTED_ONE, options.printed_one);
    TEST_ASSERT_EQUAL_INT(DEFAULT_LETTERS_PER_LINE, options.letters_per_line);
    TEST_ASSERT_EQUAL_INT(LETTER_FIRST, options.first_letter);
    TEST_ASSERT_EQUAL_INT(LETTER_LAST, options.last_letter);
    TEST_ASSERT_NULL(options.output_file);
}

// Individual option tests

void test_output_file(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-o", "out.txt", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_STRING("out.txt", options.output_file);
}

void test_unicode_flag_success(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-u", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(DEFAULT_PRINTED_ONE_UNICODE, options.printed_one);
}

void test_unicode_flag_ignored(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-u", NULL };
    int result = parse_command_line(argv, &options, false);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(DEFAULT_PRINTED_ONE, options.printed_one);
}

void test_letters_per_line(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-l", "8", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(8, options.letters_per_line);
}

void test_letters_per_line_invalid_format(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-l", "8abc", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_letters_per_line_out_of_range(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-l", "0", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_start_offset_valid(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "100", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(100, options.start_offset);
}

void test_start_offset_valid_hex(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0x64", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(100, options.start_offset);
}

void test_start_offset_negative(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "-1", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_start_offset_invalid(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "100abc", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_start_address_valid(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-d", "0x900", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(0x900 - INPUT_ADDRESS_OFFSET, options.start_offset);
}

void test_start_address_valid_dec(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-d", "2304", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(0x900 - INPUT_ADDRESS_OFFSET, options.start_offset);
}

void test_start_address_too_low(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-d", "0x7FF", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_start_address_invalid(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-d", "0x900xyz", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_first_letter(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-m", "a", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT('a', options.first_letter);
}

void test_first_letter_multichar(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-m", "ab", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_first_letter_too_low(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-m", "\x1f", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_first_letter_too_high(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-m", "\x7f", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_last_letter(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-n", "z", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT('z', options.last_letter);
}

void test_last_letter_multichar(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-n", "zz", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_last_letter_too_low(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-n", "\x1f", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_last_letter_too_high(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-n", "\x7f", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_help_flag(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-h", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_HELP_REQUESTED, result);
}

void test_long_options(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "--input-file", "f.bin", "--start-offset", "0", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_STRING("f.bin", options.input_file);
    TEST_ASSERT_EQUAL_INT(0, options.start_offset);
}

// Deeper validation tests

void test_first_letter_after_last(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-m", "z", "-n", "a", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_first_letter_same_as_last(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "-m", "z", "-n", "z", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_STRING("f.bin", options.input_file);
    TEST_ASSERT_EQUAL_INT(0, options.start_offset);
    TEST_ASSERT_EQUAL_INT('z', options.first_letter);
    TEST_ASSERT_EQUAL_INT('z', options.last_letter);
}

void test_trailing_unrecognized(void)
{
    struct cmdline_options options = { 0 };
    char* argv[] = { "program", "-i", "f.bin", "-f", "0", "extra", NULL };
    int result = parse_command_line(argv, &options, true);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

/* Unity test runner */
int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_null_argv);
    RUN_TEST(test_null_options);
    RUN_TEST(test_no_args);
    RUN_TEST(test_missing_start_offset);
    RUN_TEST(test_missing_input_file);
    RUN_TEST(test_minimal_valid);
    RUN_TEST(test_default_values);
    RUN_TEST(test_output_file);
    RUN_TEST(test_unicode_flag_success);
    RUN_TEST(test_unicode_flag_ignored);
    RUN_TEST(test_letters_per_line);
    RUN_TEST(test_letters_per_line_invalid_format);
    RUN_TEST(test_letters_per_line_out_of_range);
    RUN_TEST(test_start_offset_valid);
    RUN_TEST(test_start_offset_valid_hex);
    RUN_TEST(test_start_offset_negative);
    RUN_TEST(test_start_offset_invalid);
    RUN_TEST(test_start_address_valid);
    RUN_TEST(test_start_address_valid_dec);
    RUN_TEST(test_start_address_too_low);
    RUN_TEST(test_start_address_invalid);
    RUN_TEST(test_first_letter);
    RUN_TEST(test_first_letter_multichar);
    RUN_TEST(test_first_letter_too_low);
    RUN_TEST(test_first_letter_too_high);
    RUN_TEST(test_last_letter);
    RUN_TEST(test_last_letter_multichar);
    RUN_TEST(test_last_letter_too_low);
    RUN_TEST(test_last_letter_too_high);
    RUN_TEST(test_first_letter_after_last);
    RUN_TEST(test_help_flag);
    RUN_TEST(test_long_options);
    RUN_TEST(test_first_letter_same_as_last);
    RUN_TEST(test_trailing_unrecognized);
    return UNITY_END();
}
