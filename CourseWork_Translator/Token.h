#pragma once

#include <string>
#include <tuple>

/**
 * @brief Ключевое слово лексемы
 */
enum class TokenType
{
    END_OF_FILE = -1,
    UNKNOWN,

    VAR,
    INTEGER,
    BEGIN,
    END,
    READ,
    WRITE,
    FOR,
    TO,
    DO,
    END_FOR,

    IDENT,
    CONST,

    ASSIGN = '=',
    COMMA = ',',
    COLON = ':',
    SEMICOLON = ';',

    PLUS = '+',
    MINUS = '-',
    MULTIPLY = '*',

    LEFT_PAREN = '(',
    RIGHT_PAREN = ')'
};

/**
 * @brief Структура лексемы
 */
struct Token
{
    TokenType type;
    int symbolIndex = -1;
    std::pair<int, int> pos;
};