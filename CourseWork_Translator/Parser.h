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
    READ_OPERATOR,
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

    Action ACTIONS[57] = {
        // --- δ: такты с чтением ленты (правая часть начинается с терминала) ---
        {FnKind::EXPAND, GrammarSymbol::VARIABLE_DECLARATION,  5, GrammarSymbol::VAR},
        {FnKind::EXPAND, GrammarSymbol::VARIABLE_LIST,         2, GrammarSymbol::IDENT},
        {FnKind::EXPAND, GrammarSymbol::VARIABLE_LIST_TAIL,    2, GrammarSymbol::COMMA},
        {FnKind::EXPAND, GrammarSymbol::COMPUTATIONS,          3, GrammarSymbol::BEGIN},
        {FnKind::EXPAND, GrammarSymbol::ASSIGNMENT,            3, GrammarSymbol::IDENT},
        {FnKind::EXPAND, GrammarSymbol::READ_OPERATOR,         4, GrammarSymbol::READ},
        {FnKind::EXPAND, GrammarSymbol::WRITE_OPERATOR,        4, GrammarSymbol::WRITE},
        {FnKind::EXPAND, GrammarSymbol::LOOP_OPERATOR,         9, GrammarSymbol::FOR},
        {FnKind::EXPAND, GrammarSymbol::SUBEXPRESSION,         4, GrammarSymbol::LEFT_PAREN},
        {FnKind::LEAF,   GrammarSymbol::UNARY_OPERATOR,        1, GrammarSymbol::MINUS},
        {FnKind::LEAF,   GrammarSymbol::BINARY_OPERATOR,       1, GrammarSymbol::PLUS},
        {FnKind::LEAF,   GrammarSymbol::BINARY_OPERATOR,       1, GrammarSymbol::MINUS},
        {FnKind::LEAF,   GrammarSymbol::BINARY_OPERATOR,       1, GrammarSymbol::MULTIPLY},
        {FnKind::LEAF,   GrammarSymbol::IDENTIFIER,            1, GrammarSymbol::IDENT},
        {FnKind::LEAF,   GrammarSymbol::CONSTANT,              1, GrammarSymbol::CONST},

        // --- δ*: составные такты без чтения ленты ---
        {FnKind::EXPAND_E, GrammarSymbol::PROGRAM,             2, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST,       3, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST,       3, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST,       3, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST,       3, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST_TAIL,  1, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST_TAIL,  1, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST_TAIL,  1, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST_TAIL,  1, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR,            1, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR,            1, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR,            1, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR,            1, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::EXPRESSION,          2, GrammarSymbol::h0}, // <Ун.оп.><Подв>
        {FnKind::EXPAND_E, GrammarSymbol::EXPRESSION,          1, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::EXPRESSION,          1, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::EXPRESSION,          1, GrammarSymbol::h0},
        {FnKind::EXPAND_E, GrammarSymbol::SUBEXPRESSION,       2, GrammarSymbol::h0}, // IDENT
        {FnKind::EXPAND_E, GrammarSymbol::SUBEXPRESSION,       2, GrammarSymbol::h0}, // CONST
        {FnKind::EXPAND_E, GrammarSymbol::SUBEXPRESSION_TAIL,  2, GrammarSymbol::h0}, // +
        {FnKind::EXPAND_E, GrammarSymbol::SUBEXPRESSION_TAIL,  2, GrammarSymbol::h0}, // -
        {FnKind::EXPAND_E, GrammarSymbol::SUBEXPRESSION_TAIL,  2, GrammarSymbol::h0}, // *

        // --- δ*: ε-правила (нетерминал стирается) ---
        {FnKind::ERASE, GrammarSymbol::h0, 0, GrammarSymbol::h0}, // <СП'> по :
        {FnKind::ERASE, GrammarSymbol::h0, 0, GrammarSymbol::h0}, // <СП'> по )
        {FnKind::ERASE, GrammarSymbol::h0, 0, GrammarSymbol::h0}, // <СО'> по END
        {FnKind::ERASE, GrammarSymbol::h0, 0, GrammarSymbol::h0}, // <СО'> по END_FOR
        {FnKind::ERASE, GrammarSymbol::h0, 0, GrammarSymbol::h0}, // <Подв'> по TO
        {FnKind::ERASE, GrammarSymbol::h0, 0, GrammarSymbol::h0}, // <Подв'> по DO
        {FnKind::ERASE, GrammarSymbol::h0, 0, GrammarSymbol::h0}, // <Подв'> по )
        {FnKind::ERASE, GrammarSymbol::h0, 0, GrammarSymbol::h0}, // <Подв'> по ;

        // --- δ: совпадение терминала с вершиной магазина ---
        {FnKind::MATCH, GrammarSymbol::h0, 0, GrammarSymbol::INTEGER},
        {FnKind::MATCH, GrammarSymbol::h0, 0, GrammarSymbol::END},
        {FnKind::MATCH, GrammarSymbol::h0, 0, GrammarSymbol::COLON},
        {FnKind::MATCH, GrammarSymbol::h0, 0, GrammarSymbol::SEMICOLON},
        {FnKind::MATCH, GrammarSymbol::h0, 0, GrammarSymbol::ASSIGN},
        {FnKind::MATCH, GrammarSymbol::h0, 0, GrammarSymbol::LEFT_PAREN},
        {FnKind::MATCH, GrammarSymbol::h0, 0, GrammarSymbol::RIGHT_PAREN},
        {FnKind::MATCH, GrammarSymbol::h0, 0, GrammarSymbol::TO},
        {FnKind::MATCH, GrammarSymbol::h0, 0, GrammarSymbol::DO},
        {FnKind::MATCH, GrammarSymbol::h0, 0, GrammarSymbol::END_FOR},
        {FnKind::MATCH, GrammarSymbol::h0, 0, GrammarSymbol::IDENT},

        // --- δ(S0, e, h0) = (S1, e): допуск ---
        {FnKind::ACCEPT, GrammarSymbol::h0, 0, GrammarSymbol::h0}
    };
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

enum class FnKind : uint8_t {
    EXPAND,
    EXPAND_E,
    ERASE,
    MATCH,
    ACCEPT,
    LEAF
};

struct Action {
    FnKind kind;
    GrammarSymbol nonTerminal;
    int slots;
    GrammarSymbol expectedTerminal;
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

class NotInitializedVariableError : public std::exception {
public:
    std::string message;
    NotInitializedVariableError(Token token);
    const char* what() const noexcept override;
};