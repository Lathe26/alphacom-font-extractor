#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "unity.h"
#include "process-font.h"

#define TEST_BUFFER_SIZE (INPUT_LENGTH_IN_BYTES + 100)

void setUp(void)
{
    /* Set up code (runs before each test) */
}

void tearDown(void)
{
    /* Tear down code (runs after each test) */
}

// ============================================================================
// Input Validation Tests for extract_font()
// ============================================================================

void test_extract_null_input_data(void)
{
    uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT];
    int result = extract_font(NULL, 100, 0, output_font);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_extract_null_output_font(void)
{
    uint8_t input_data[TEST_BUFFER_SIZE] = {0};
    int result = extract_font(input_data, TEST_BUFFER_SIZE, 0, NULL);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_extract_input_length_exceeds_int32_max(void)
{
    uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT];
    uint8_t dummy_data = 0;
    size_t huge_size = (size_t)INT32_MAX + 1;
    int result = extract_font(&dummy_data, huge_size, 0, output_font);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_extract_input_length_too_small_for_offset(void)
{
    uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT];
    uint8_t input_data[TEST_BUFFER_SIZE] = {0};
    int32_t font_offset = TEST_BUFFER_SIZE - INPUT_LENGTH_IN_BYTES + 1;
    int result = extract_font(input_data, TEST_BUFFER_SIZE, font_offset, output_font);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

// ============================================================================
// Tests for extracting only the input font data, with various offsets for extract_font()
// ============================================================================

void test_extract_minimum_valid_input_zero_offset(void)
{
    // Fill input_data with 0xFF, except where the font data is located use 0x00.
    uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT];
    uint8_t input_data[TEST_BUFFER_SIZE];

    memset(input_data, 0xFF, TEST_BUFFER_SIZE);
    memset(input_data, 0x00, INPUT_LENGTH_IN_BYTES);

    int result = extract_font(input_data, INPUT_LENGTH_IN_BYTES, 0, output_font);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);

    for (int i = 0; i < FONT_LETTER_COUNT; i++) {
        for (int j = 0; j < FONT_ROWS_COUNT; j++) {
            TEST_ASSERT_EQUAL_HEX8(0, output_font[i][j]);
        };
    };
}

void test_extract_valid_nonzero_offset(void)
{
    // Fill input_data with 0xFF, except where the font data is located use 0x00.
    uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT];
    uint8_t input_data[TEST_BUFFER_SIZE];
    int32_t font_offset = (TEST_BUFFER_SIZE - INPUT_LENGTH_IN_BYTES) / 2;

    memset(input_data, 0xFF, TEST_BUFFER_SIZE);
    memset(input_data + font_offset, 0x00, INPUT_LENGTH_IN_BYTES);

    int result = extract_font(input_data, TEST_BUFFER_SIZE, font_offset, output_font);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);

    for (int i = 0; i < FONT_LETTER_COUNT; i++) {
        for (int j = 0; j < FONT_ROWS_COUNT; j++) {
            TEST_ASSERT_EQUAL_HEX8(0, output_font[i][j]);
        };
    };
}

void test_extract_maximum_valid_offset(void)
{
    // Fill input_data with 0xFF, except where the font data is located use 0x00.
    uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT];
    uint8_t input_data[TEST_BUFFER_SIZE];
    int32_t font_offset = TEST_BUFFER_SIZE - INPUT_LENGTH_IN_BYTES;

    memset(input_data, 0xFF, TEST_BUFFER_SIZE);
    memset(input_data + font_offset, 0x00, INPUT_LENGTH_IN_BYTES);

    int result = extract_font(input_data, TEST_BUFFER_SIZE, font_offset, output_font);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
}

// ============================================================================
// Bit Extraction and Mapping Tests for extract_font()
// ============================================================================

void test_extract_bit_position_row_mapping(void)
{
    // Walk setting one bit in the input data in output ROW 0.
    uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT] = {0};
    uint8_t input_data[TEST_BUFFER_SIZE] = {0};

    for (int in_col = 0; in_col < INPUT_COLUMN_COUNT; in_col++) {
        memset(input_data, 0, TEST_BUFFER_SIZE);
        input_data[in_col * INPUT_LETTER_COUNT] = 0x01;

        int result = extract_font(input_data, TEST_BUFFER_SIZE, 0, output_font);
        TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
        TEST_ASSERT_EQUAL_HEX8( 1 << in_col, output_font[0][0] );
    };
}

void test_extract_bit_position_column_mapping(void)
{
    // Walk setting one bit in the input data in output COLUMN 0.
    uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT] = {0};
    uint8_t input_data[TEST_BUFFER_SIZE] = {0};

    for (int row_bit = 0; row_bit < FONT_ROWS_COUNT; row_bit++) {
        memset(input_data, 0, TEST_BUFFER_SIZE);
        input_data[0] = 0x01 << row_bit;

        int result = extract_font(input_data, TEST_BUFFER_SIZE, 0, output_font);
        TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
        TEST_ASSERT_EQUAL_HEX8( 0x01, output_font[0][row_bit]);
    };
}

void test_extract_offset_extraction(void)
{
    uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT] = {0};
    uint8_t input_data[TEST_BUFFER_SIZE] = {0};
    int32_t font_offset = 20;

    input_data[font_offset + 0] = 0x01;

    int result = extract_font(input_data, TEST_BUFFER_SIZE, font_offset, output_font);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);

    TEST_ASSERT_EQUAL_HEX8(0x01, output_font[0][0]);
}

// ============================================================================
// Letter Extraction Tests for extract_font()
// ============================================================================

void test_extract_letter_extraction(void)
{
    // Walk setting one bit in the input data in output COLUMN 0.
    uint8_t output_font[FONT_LETTER_COUNT][FONT_ROWS_COUNT] = {0};
    uint8_t input_data[TEST_BUFFER_SIZE] = {0};

    for (char letter = 0; letter < INPUT_LETTER_COUNT; letter++) {
        // Fill input_data with 0x00, except where the font data is located use 0xFF.
        memset(input_data, 0, TEST_BUFFER_SIZE);
        for(int column = 0; column < INPUT_COLUMN_COUNT; column++) {
            input_data[column * INPUT_LETTER_COUNT + letter] = 0xFF;
        };

        // Extract the font data
        int result = extract_font(input_data, TEST_BUFFER_SIZE, 0, output_font);
        TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);

        // Verify that only the specified letter has non-zero data,
        // and that the other letters are all zero.
        for (int i = 0; i < FONT_LETTER_COUNT; i++) {
            for (int j = 0; j < FONT_ROWS_COUNT; j++) {
                if( i == letter ) {
                    TEST_ASSERT_EQUAL_HEX8(0x1F, output_font[i][j]);
                } else {
                    TEST_ASSERT_EQUAL_HEX8(0x00, output_font[i][j]);
                };
            };
        };
    };
}

// ============================================================================
// Input Validation Tests for scan_for_start_of_font
// ============================================================================

void test_scan_null_input_data(void)
{
    int32_t font_offset = 0;
    int result = scan_for_start_of_font(NULL, 100, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_scan_null_font_offset(void)
{
    uint8_t input_data[TEST_BUFFER_SIZE] = {0};
    int result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, NULL);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_scan_input_length_exceeds_int32_max(void)
{
    uint8_t dummy_data = 0;
    int32_t font_offset = 0;
    size_t huge_size = (size_t)INT32_MAX + 1;
    int result = scan_for_start_of_font(&dummy_data, huge_size, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_scan_negative_initial_font_offset(void)
{
    uint8_t input_data[TEST_BUFFER_SIZE] = {0};
    int32_t font_offset = -1;
    int result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_scan_buffer_too_small_for_space_pattern(void)
{
    uint8_t input_data[INPUT_LENGTH_IN_BYTES - 1];
    int32_t font_offset = 0;

    memset(input_data, 0x00, sizeof(input_data));
    int result = scan_for_start_of_font(input_data, sizeof(input_data), &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

// ============================================================================
// Basic Functional Tests for scan_for_start_of_font
// ============================================================================

void test_scan_find_space_at_offset_zero(void)
{
    uint8_t input_data[TEST_BUFFER_SIZE];
    int32_t font_offset = 0;

    // Fill with 0xFF and place a space (all 0x00) at offset 0
    memset(input_data, 0xFF, TEST_BUFFER_SIZE);
    for (int col = 0; col < INPUT_COLUMN_COUNT; col++) {
        input_data[col * INPUT_LETTER_COUNT] = 0x00;
    }

    int result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(0, font_offset);
}

void test_scan_space_at_maximum_valid_offset(void)
{
    uint8_t input_data[TEST_BUFFER_SIZE];
    int32_t font_offset = 0;
    int32_t max_offset = TEST_BUFFER_SIZE - INPUT_LENGTH_IN_BYTES;

    // Fill with 0xFF and place a space at maximum valid offset
    memset(input_data, 0xFF, TEST_BUFFER_SIZE);
    for (int col = 0; col < INPUT_COLUMN_COUNT; col++) {
        input_data[max_offset + col * INPUT_LETTER_COUNT] = 0x00;
    }

    int result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(max_offset, font_offset);
}

void test_scan_space_not_found(void)
{
    uint8_t input_data[TEST_BUFFER_SIZE];
    int32_t font_offset = 0;

    // Fill with 0xFF (no space character present)
    memset(input_data, 0xFF, TEST_BUFFER_SIZE);

    int result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_scan_find_multiple_spaces_when_multiple_exist(void)
{
    uint8_t input_data[TEST_BUFFER_SIZE];
    int32_t font_offset = 0;

    // Fill with 0xFF and place spaces at two different offsets
    memset(input_data, 0xFF, TEST_BUFFER_SIZE);

    // First space at offset 10
    for (int col = 0; col < INPUT_COLUMN_COUNT; col++) {
        input_data[10 + col * INPUT_LETTER_COUNT] = 0x00;
    }

    // Second space at offset 50
    for (int col = 0; col < INPUT_COLUMN_COUNT; col++) {
        input_data[50 + col * INPUT_LETTER_COUNT] = 0x00;
    }

    // Should find the first one
    int result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(10, font_offset);

    // Should find the second one
    font_offset++;
    result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
    TEST_ASSERT_EQUAL_INT(50, font_offset);

    // Shouldn't find any more
    font_offset++;
    result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

// ============================================================================
// Edge Case Tests for scan_for_start_of_font
// ============================================================================

void test_scan_incomplete_space_pattern_four_bytes(void)
{
    uint8_t input_data[TEST_BUFFER_SIZE];
    int32_t font_offset = 0;

    // Fill with 0xFF and set only 4 of the 5 space bytes to 0x00
    memset(input_data, 0xFF, TEST_BUFFER_SIZE);
    for (int col = 0; col < INPUT_COLUMN_COUNT - 1; col++) {
        input_data[col * INPUT_LETTER_COUNT] = 0x00;
    }
    // Leave the 5th byte as 0xFF

    int result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_scan_space_pattern_with_one_nonzero_byte(void)
{
    uint8_t input_data[TEST_BUFFER_SIZE];
    int32_t font_offset = 0;

    // Fill with 0xFF and set 5 space bytes to 0x00, but corrupt one
    memset(input_data, 0xFF, TEST_BUFFER_SIZE);
    for (int col = 0; col < INPUT_COLUMN_COUNT; col++) {
        input_data[col * INPUT_LETTER_COUNT] = 0x00;
    }
    // Corrupt the middle byte
    input_data[2 * INPUT_LETTER_COUNT] = 0x01;

    int result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_scan_no_space_before_starting_offset(void)
{
    uint8_t input_data[TEST_BUFFER_SIZE];
    int32_t font_offset;

    // Place space at offset 50
    memset(input_data, 0xFF, TEST_BUFFER_SIZE);
    for (int col = 0; col < INPUT_COLUMN_COUNT; col++) {
        input_data[50 + col * INPUT_LETTER_COUNT] = 0x00;
    }

    // Start search from offset 51 (after the space)
    font_offset = 51;
    int result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, &font_offset);
    TEST_ASSERT_EQUAL_INT(EXIT_FAILURE, result);
}

void test_scan_all_offsets_are_matches(void)
{
    uint8_t input_data[TEST_BUFFER_SIZE];

    // Fill input data with 0x00 (all offsets are valid matches)
    memset(input_data, 0x00, TEST_BUFFER_SIZE);

    // Try starting search from various offsets before the space
    int32_t start_offset = 0;
    for(; start_offset <= TEST_BUFFER_SIZE - INPUT_LENGTH_IN_BYTES; ++start_offset) {
        int32_t font_offset = start_offset;
        int result = scan_for_start_of_font(input_data, TEST_BUFFER_SIZE, &font_offset);
        TEST_ASSERT_EQUAL_INT(EXIT_SUCCESS, result);
        TEST_ASSERT_EQUAL_INT(start_offset, font_offset);
    }
}

/* Unity test runner */
int main(void)
{
    UNITY_BEGIN();

    // extract_font() tests
    RUN_TEST(test_extract_null_input_data);
    RUN_TEST(test_extract_null_output_font);
    RUN_TEST(test_extract_input_length_exceeds_int32_max);
    RUN_TEST(test_extract_input_length_too_small_for_offset);
    RUN_TEST(test_extract_minimum_valid_input_zero_offset);
    RUN_TEST(test_extract_valid_nonzero_offset);
    RUN_TEST(test_extract_maximum_valid_offset);
    RUN_TEST(test_extract_bit_position_column_mapping);
    RUN_TEST(test_extract_bit_position_row_mapping);
    RUN_TEST(test_extract_letter_extraction);
    RUN_TEST(test_extract_offset_extraction);

    // scan_for_start_of_font() tests
    RUN_TEST(test_scan_null_input_data);
    RUN_TEST(test_scan_null_font_offset);
    RUN_TEST(test_scan_input_length_exceeds_int32_max);
    RUN_TEST(test_scan_negative_initial_font_offset);
    RUN_TEST(test_scan_find_space_at_offset_zero);
    RUN_TEST(test_scan_space_not_found);
    RUN_TEST(test_scan_space_at_maximum_valid_offset);
    RUN_TEST(test_scan_buffer_too_small_for_space_pattern);
    RUN_TEST(test_scan_incomplete_space_pattern_four_bytes);
    RUN_TEST(test_scan_space_pattern_with_one_nonzero_byte);
    RUN_TEST(test_scan_no_space_before_starting_offset);
    RUN_TEST(test_scan_all_offsets_are_matches);

    return UNITY_END();
}
