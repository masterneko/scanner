// a small simple syntax capable of tokenising expressions such as 1 + 2, x = 5 
// stores line and column numbers on each token
// using the Scanner class to assist with parsing
#include <vector>
#include <string>
#include <string_view>
#include <sstream>
#include <iostream>
#include "scanner.h"

#define PRINT_PREFIX __FILE__ ": "

class Token
{
public:
    enum Type
    {
        IDENTIFIER,
        EQUALS,
        NUMBER,
        PLUS
    };

    Type type;
    std::string contents;
    size_t line, col;

    Token(Type type, std::string_view contents, size_t line, size_t col)
    :
    type(type),
    contents(contents),
    line(line),
    col(col)
    {
    }

    bool operator==(const Token& other) const
    {
        return type == other.type
            && contents == other.contents
            && line == other.line
            && col == other.col;
    }
};

struct LexerError
{
    std::string message;
    size_t line, col;

    bool operator==(const LexerError& other) const
    {
        return message == other.message
            && line == other.line
            && col == other.col;
    }
};

struct LexerOutput
{
    std::vector<Token> tokens;
    std::vector<LexerError> errors;

    bool operator==(const LexerOutput& other) const
    {
        return tokens == other.tokens
            && errors == other.errors;
    }
};

// Lexer tokeniser
LexerOutput lex(std::string_view expr)
{
    LexerOutput output;
    Scanner scan(expr);

    while (scan)
    {
        Scanner::iterator begin_it = scan.current();

        // WHITESPACE
        if (scan.skip_char(" \n")) continue; // don't care about space

        // IDENTIFIERS
        while (scan.skip_char('A', 'Z') || scan.skip_char('a', 'z'));

        if (begin_it != scan.current())
        {
            auto location = begin_it.get_location();

            output.tokens.push_back(Token(Token::IDENTIFIER, begin_it.slice(), location.line, location.column));

            continue;
        }
        
        // EQUALS SIGN
        if (scan.skip_char('='))
        {
            auto location = begin_it.get_location();

            output.tokens.push_back(Token(Token::EQUALS, begin_it.slice(), location.line, location.column));

            continue;
        }

        // NUMBER
        while (scan.skip_char('0', '9'));

        if (begin_it != scan.current())
        {
            auto location = begin_it.get_location();

            output.tokens.push_back(Token(Token::NUMBER, begin_it.slice(), location.line, location.column));

            continue;
        }

        // PLUS SIGN
        if (scan.skip_char('+'))
        {
            auto location = begin_it.get_location();

            output.tokens.push_back(Token(Token::PLUS, begin_it.slice(), location.line, location.column));

            continue;
        }

        // *EVERYTHING ELSE
        scan++;

        auto location = begin_it.get_location();

        output.errors.push_back({"Unidentified character", location.line, location.column});
    }

    return output;
}

// Printing functions

std::ostream& operator<<(std::ostream& os, const Token& token)
{
    return os << token.type << " "
              << token.contents << " "
              << token.line << " "
              << token.col;
}

std::ostream& operator<<(std::ostream& os, const LexerError& error)
{
    return os << error.message
              << " at line " << error.line
              << " col " << error.col;
}

std::ostream& operator<<(std::ostream& os, const LexerOutput& output)
{
    for (const auto& error : output.errors)
    {
        os << error << '\n';
    }

    for (const auto& token : output.tokens)
    {
        os << token << '\n';
    }

    return os;
}

// Testing code

struct TestCase
{
    std::string_view description;
    std::string_view expr;
    LexerOutput expected_output;
};

bool test_lex(TestCase test)
{
    std::cout << PRINT_PREFIX "[TESTING] " << test.description << std::endl;

    LexerOutput actual_output = lex(test.expr);

    if (actual_output == test.expected_output)
    {
        std::cout << PRINT_PREFIX "PASS" << std::endl;

        return true;
    }

    std::cout << PRINT_PREFIX "FAIL\n";
    std::cout << PRINT_PREFIX "EXPECTED:\n" << test.expected_output;
    std::cout << PRINT_PREFIX "ACTUAL:\n" << actual_output;
    std::cout.flush();

    return false;
}

std::vector<TestCase> test_cases =
{
    {
        "Basic expression",
        "x = 10 + 20",
        {
            {
                {Token::IDENTIFIER, "x", 1, 1},
                {Token::EQUALS, "=", 1, 3},
                {Token::NUMBER, "10", 1, 5},
                {Token::PLUS, "+", 1, 8},
                {Token::NUMBER, "20", 1, 10}
            },
            {
            }
        }
    },
    {
        "Unidentified characters",
        "x = 10 @@+ 20",
        {
            {
                {Token::IDENTIFIER, "x", 1, 1},
                {Token::EQUALS, "=", 1, 3},
                {Token::NUMBER, "10", 1, 5},
                {Token::PLUS, "+", 1, 10},
                {Token::NUMBER, "20", 1, 12}
            },
            {
                {"Unidentified character", 1, 8},
                {"Unidentified character", 1, 9}
            }
        }
    },
    {
        "Multiple identifiers",
        "hello world",
        {
            {
                {Token::IDENTIFIER, "hello", 1, 1},
                {Token::IDENTIFIER, "world", 1, 7}
            },
            {
            }
        }
    }
};

int main()
{
    size_t passed = 0;
    size_t failed = 0;

    for (const auto& test_case : test_cases)
    {
        if (test_lex(test_case))
        {
            passed++;
        }
        else
        {
            failed++;
        }
    }

    std::cout << PRINT_PREFIX "[SUMMARY] " << passed << " passed, " << failed << " failed." << std::endl;

    return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
