#include "parser.h"
#include "unity.h"

#include <string.h>

typedef struct {
    const char *input;
    int valid;
    const char *verb;
    const char *object;
} ParserCase;

#define VALID_CASE(input, verb, object) {input, 1, verb, object}
#define INVALID_CASE(input) {input, 0, "", ""}
#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

static void assert_parser_cases(const ParserCase *cases, size_t count)
{
    for (size_t i = 0; i < count; i++) {
        // Arrange
        const ParserCase *test_case = &cases[i];

        // Act
        Command result = parse_input(test_case->input);

        // Assert
        TEST_ASSERT_EQUAL_INT(test_case->valid, result.valid);
        TEST_ASSERT_EQUAL_STRING(test_case->verb, result.verb);
        TEST_ASSERT_EQUAL_STRING(test_case->object, result.object);
    }
}

void setUp(void)
{
}

void tearDown(void)
{
}

// Platná slovesa a jejich úplný slovník
void test_valid_commands(void)
{
    // Arrange
    static const ParserCase cases[] = {
        VALID_CASE("look", "look", ""),
        VALID_CASE("inventory", "inventory", ""),
        VALID_CASE("save", "save", ""),
        VALID_CASE("restore", "restore", ""),
        VALID_CASE("help", "help", ""),
        VALID_CASE("quit", "quit", ""),
        VALID_CASE("take passport", "take", "passport"),
        VALID_CASE("drop passport", "drop", "passport"),
        VALID_CASE("use passport", "use", "passport"),
        VALID_CASE("open passport", "open", "passport"),
        VALID_CASE("read passport", "read", "passport"),
    };

    // Act
    assert_parser_cases(cases, ARRAY_COUNT(cases));
}

// Zkrácené i úplné příkazy pro všechny směry
void test_direction_shortcuts(void)
{
    // Arrange
    static const ParserCase cases[] = {
        VALID_CASE("north", "go", "north"),
        VALID_CASE("south", "go", "south"),
        VALID_CASE("east", "go", "east"),
        VALID_CASE("west", "go", "west"),
        VALID_CASE("go north", "go", "north"),
        VALID_CASE("go south", "go", "south"),
        VALID_CASE("go east", "go", "east"),
        VALID_CASE("go west", "go", "west"),
        INVALID_CASE("n"),
    };

    // Act
    assert_parser_cases(cases, ARRAY_COUNT(cases));
}

// Ořez mezer a nových řádků, tabulátory a velikost písmen
void test_whitespace_and_case(void)
{
    // Arrange
    static const ParserCase cases[] = {
        VALID_CASE(" \tTAKE   PaSsPoRt \r\n", "take", "passport"),
        VALID_CASE("  LOOK  ", "look", ""),
        VALID_CASE("take\tpassport", "take", "passport"),
        VALID_CASE("\n\ntake passport\n\n", "take", "passport"),
    };

    // Act
    assert_parser_cases(cases, ARRAY_COUNT(cases));
}

// Neplatné, neúplné a nepodporované vstupy
void test_invalid_inputs(void)
{
    // Arrange
    static const ParserCase cases[] = {
        INVALID_CASE("dance"),
        INVALID_CASE("go upward"),
        INVALID_CASE("take"),
        INVALID_CASE(NULL),
        INVALID_CASE(""),
        INVALID_CASE(" \t  "),
        INVALID_CASE("čau"),
        INVALID_CASE("vezmi pas"),
        INVALID_CASE("take pás"),
        INVALID_CASE("take passport!@#"),
        INVALID_CASE("take pas!"),
        INVALID_CASE("take passport now please"),
        INVALID_CASE("look passport"),
        INVALID_CASE("123"),
        INVALID_CASE("take 123"),
        INVALID_CASE("go 1"),
    };

    // Act
    assert_parser_cases(cases, ARRAY_COUNT(cases));
}

// Hraniční délky slov a extrémně dlouhé vstupy
void test_edge_cases_and_overflow(void)
{
    // Arrange
    char long_unspaced[10001];
    char long_spaced[10001];
    const char prefix[] = "take passport ";
    const size_t prefix_length = sizeof(prefix) - 1;

    memset(long_unspaced, 'a', sizeof(long_unspaced) - 1);
    long_unspaced[sizeof(long_unspaced) - 1] = '\0';

    memcpy(long_spaced, prefix, prefix_length);
    for (size_t i = prefix_length; i < sizeof(long_spaced) - 1; i += 2) {
        long_spaced[i] = 'a';
        long_spaced[i + 1] = ' ';
    }
    long_spaced[sizeof(long_spaced) - 1] = '\0';

    static const ParserCase fixed_cases[] = {
        VALID_CASE("take abcdefghijk", "take", "abcdefghijk"),
        INVALID_CASE("take passport1234"),
        INVALID_CASE("take abcdefghijklmno"),
    };

    // Act
    assert_parser_cases(fixed_cases, ARRAY_COUNT(fixed_cases));

    const ParserCase long_cases[] = {
        INVALID_CASE(long_unspaced),
        INVALID_CASE(long_spaced),
    };
    assert_parser_cases(long_cases, ARRAY_COUNT(long_cases));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_valid_commands);
    RUN_TEST(test_direction_shortcuts);
    RUN_TEST(test_whitespace_and_case);
    RUN_TEST(test_invalid_inputs);
    RUN_TEST(test_edge_cases_and_overflow);
    return UNITY_END();
}
