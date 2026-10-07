#pragma once

#include <vector>
#include <stack>
#include <stdexcept>

#include "Token.h"
#include "SymbolTables.h"

/**
 * @brief Алфавит магазина
 */
enum class GrammarSymbol
{
    // Маркер дна
    h0 = -1,

    // Терминалы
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
    ASSIGN,
    COMMA,
    COLON,
    SEMICOLON,
    PLUS,
    MINUS,
    MULTIPLY,
    LEFT_PAREN,
    RIGHT_PAREN,

    // Нетерминалы
    PROGRAM,
    VARIABLE_DECLARATION,
    VARIABLE_LIST,
    VARIABLE_LIST_TAIL,
    COMPUTATIONS,
    STATEMENT_LIST,
    STATEMENT_LIST_TAIL,
    STATEMENT,
    ASSIGNMENT,
    READ_STATEMENT,
    WRITE_STATEMENT,
    LOOP_STATEMENT,
    EXPRESSION,
    SUBEXPRESSION,
    SUBEXPRESSION_TAIL,
    UNARY_OPERATOR,
    BINARY_OPERATOR,
    OPERAND,
    IDENTIFIER,
    IDENTIFIER_TAIL,
    CONSTANT,
    CONSTANT_TAIL
};

/**
 * @brief Синтаксический анализатор
 */
class Parser
{
private:
    std::stack<GrammarSymbol> stack;
    const std::vector<Token>& tokens;

    const IdentTable& identTable;
    const ConstTable& constTable;

public:
    /**
     * @brief Конструктор синтаксического анализатора
     * @param tokens Последовательность лексем
     */
    explicit Parser(const std::vector<Token>& tokens, const IdentTable& idents, const ConstTable& consts);

    /**
     * @brief Выполняет синтаксический анализ
     */
    void parse();

    /**
     * @brief Выполняет синтаксический анализ
     * @param output Поток вывода правил
     */
    void parse(std::ostream& output);

private:
    /**
     * @brief Выполняет печать правил
     * @param output Поток вывода правил
     */
    static void writeRules(std::ostream& output);

    /**
     * @brief Выводит синтаксическую ошибку
     * @param message Текст ошибки
     */
    void syntaxError(const std::string& message) const;
};