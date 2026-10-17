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
    OPERATOR_LIST,
    OPERATOR_LIST_TAIL,
    OPERATOR,
    ASSIGNMENT,
    READ_OPEARATOR,
    WRITE_OPERATOR,
    LOOP_OPERATOR,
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

    std::vector<int> rules;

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
    void writeRules(std::ostream& output);

    /**
     * @brief Выводит синтаксическую ошибку
     * @param message Текст ошибки
     */
    void syntaxError(const std::string& message) const;
};

/*
* @brief 
*/
class SyntaxError : public std::exception {
public:
    std::string message;
    SyntaxError(Token token);
    const char* what() const noexcept override;
};

class UndeclaredVariableError : public std::exception {
public:
    std::string message;
    UndeclaredVariableError(Token token);
    const char* what() const noexcept override;
};

class NotInitializedVariableError : public std::exception {
public:
    std::string message;
    NotInitializedVariableError(Token token);
    const char* what() const noexcept override;
};