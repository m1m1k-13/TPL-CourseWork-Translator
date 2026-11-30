#pragma once
#include <map>
#include <string>
#include <vector>
#include <cassert>
#include "Token.h"
#include "Parser.h"
#include <variant>
#include <memory>

struct Context {
    const IdentTable& identTable;
    const ConstTable& constTable;
    std::map<std::string, int> varMap;
    Context(const IdentTable& identTable, const ConstTable& constTable);
};



struct Node {
	virtual ~Node() = default;
	virtual int eval(Context&) = 0;
	int line = 0;
};

using NodePtr = std::unique_ptr<Node>;

struct Program : Node {
    NodePtr decls;
    NodePtr body;

    Program(NodePtr d, NodePtr b) : decls(std::move(d)), body(std::move(b)) {}

    int eval(Context& ctx) override;
};

struct VarDecl : Node {
    int eval(Context& ctx) override { return 0; }
};

struct Const : Node {
	int value;
    explicit Const(int v) : value(v) {}
	int eval(Context&) override;
};

struct Ident : Node {
	std::string name;
    explicit Ident(std::string n) : name(std::move(n)) {}
	int eval(Context&) override;
};

struct Assign : Node {
	std::string ident;
	NodePtr expr;
    Assign(std::string id, NodePtr e, int l) : ident(std::move(id)), expr(std::move(e)) { line = l; }
	int eval(Context&) override;
};

struct For : Node {
	std::string var;
	NodePtr from;
	NodePtr to;
	NodePtr body;
    For(std::string v, NodePtr f, NodePtr t, NodePtr b) : var(std::move(v)), from(std::move(f)), to(std::move(t)), body(std::move(b)) {}
	int eval(Context&) override;
};

struct Read : Node {
	std::vector<std::string> idents;
    explicit Read(std::vector<std::string> v) : idents(std::move(v)) {}
	int eval(Context&) override;
};

struct Write : Node {
	std::vector<std::string> idents;
    explicit Write(std::vector<std::string> v) : idents(std::move(v)) {}
	int eval(Context&) override;
};

struct Block : Node {
	std::vector<NodePtr> operations;
    explicit Block(std::vector<NodePtr> ops = {}) : operations(std::move(ops)) {}
	int eval(Context&) override;
};

class NotInitializedVariableError : public std::exception {
public:
	std::string message;
	NotInitializedVariableError(std::string name);
	const char* what() const noexcept override;
};





using Value = std::variant<std::monostate, const Token*, NodePtr>;

inline bool isNone(const Value& v) { return std::holds_alternative<std::monostate>(v); }

inline const Token& tok(const Value& v) { return *std::get<const Token*>(v); }

inline NodePtr take(Value&& v) { return std::move(std::get<NodePtr>(v)); } // забирает узел

struct NameList : Node {
    std::vector<std::string> names;
    explicit NameList(std::vector<std::string> n) : names(std::move(n)) {}
    int eval(Context&) override { assert(false); return 0; }
};

enum class RpnItemKind : uint8_t {
    Var, Const, Op
};

struct RpnItem {
    RpnItemKind kind;
    int id = 0; // Ident: индекс в таблице идентификаторов; Const: значение
    char op = 0; // Op: '+', '-', '/', '@' — унарный минус
};

struct RpnExpr : Node {
    std::vector<RpnItem> rpn;

    RpnExpr(std::vector<RpnItem> r, int l) : rpn(std::move(r)) { line = l; }

    int eval(Context& ctx) override;

    int applyBin(char op, int a, int b) {
        switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        }
    }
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
    TokenType expectedTerminal;
};

struct Frame {
    GrammarSymbol nonTerminal;
    int left;
    std::vector<Value> kids;
};

class AstBuilder {
private:
    const Action ACTIONS[57] = {
        // --- δ: такты с чтением ленты (правая часть начинается с терминала) ---
        {FnKind::EXPAND, GrammarSymbol::VARIABLE_DECLARATION,  5, TokenType::VAR},
        {FnKind::EXPAND, GrammarSymbol::VARIABLE_LIST,         2, TokenType::IDENT},
        {FnKind::EXPAND, GrammarSymbol::VARIABLE_LIST_TAIL,    2, TokenType::COMMA},
        {FnKind::EXPAND, GrammarSymbol::COMPUTATIONS,          3, TokenType::BEGIN},
        {FnKind::EXPAND, GrammarSymbol::ASSIGNMENT,            3, TokenType::IDENT},
        {FnKind::EXPAND, GrammarSymbol::READ_OPERATOR,         4, TokenType::READ},
        {FnKind::EXPAND, GrammarSymbol::WRITE_OPERATOR,        4, TokenType::WRITE},
        {FnKind::EXPAND, GrammarSymbol::LOOP_OPERATOR,         9, TokenType::FOR},
        {FnKind::EXPAND, GrammarSymbol::SUBEXPRESSION,         4, TokenType::LEFT_PAREN},
        {FnKind::LEAF,   GrammarSymbol::UNARY_OPERATOR,        1, TokenType::MINUS},
        {FnKind::LEAF,   GrammarSymbol::BINARY_OPERATOR,       1, TokenType::PLUS},
        {FnKind::LEAF,   GrammarSymbol::BINARY_OPERATOR,       1, TokenType::MINUS},
        {FnKind::LEAF,   GrammarSymbol::BINARY_OPERATOR,       1, TokenType::MULTIPLY},
        {FnKind::LEAF,   GrammarSymbol::IDENTIFIER,            1, TokenType::IDENT},
        {FnKind::LEAF,   GrammarSymbol::CONSTANT,              1, TokenType::CONST},

        // --- δ*: составные такты без чтения ленты ---
        {FnKind::EXPAND_E, GrammarSymbol::PROGRAM,             2, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST,       3, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST,       3, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST,       3, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST,       3, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST_TAIL,  1, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST_TAIL,  1, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST_TAIL,  1, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR_LIST_TAIL,  1, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR,            1, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR,            1, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR,            1, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::OPERATOR,            1, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::EXPRESSION,          2, TokenType::UNKNOWN}, // <Ун.оп.><Подв>
        {FnKind::EXPAND_E, GrammarSymbol::EXPRESSION,          1, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::EXPRESSION,          1, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::EXPRESSION,          1, TokenType::UNKNOWN},
        {FnKind::EXPAND_E, GrammarSymbol::SUBEXPRESSION,       2, TokenType::UNKNOWN}, // IDENT
        {FnKind::EXPAND_E, GrammarSymbol::SUBEXPRESSION,       2, TokenType::UNKNOWN}, // CONST
        {FnKind::EXPAND_E, GrammarSymbol::SUBEXPRESSION_TAIL,  2, TokenType::UNKNOWN}, // +
        {FnKind::EXPAND_E, GrammarSymbol::SUBEXPRESSION_TAIL,  2, TokenType::UNKNOWN}, // -
        {FnKind::EXPAND_E, GrammarSymbol::SUBEXPRESSION_TAIL,  2, TokenType::UNKNOWN}, // *

        // --- δ*: ε-правила (нетерминал стирается) ---
        {FnKind::ERASE, GrammarSymbol::h0, 0, TokenType::UNKNOWN}, // <СП'> по :
        {FnKind::ERASE, GrammarSymbol::h0, 0, TokenType::UNKNOWN}, // <СП'> по )
        {FnKind::ERASE, GrammarSymbol::h0, 0, TokenType::UNKNOWN}, // <СО'> по END
        {FnKind::ERASE, GrammarSymbol::h0, 0, TokenType::UNKNOWN}, // <СО'> по END_FOR
        {FnKind::ERASE, GrammarSymbol::h0, 0, TokenType::UNKNOWN}, // <Подв'> по TO
        {FnKind::ERASE, GrammarSymbol::h0, 0, TokenType::UNKNOWN}, // <Подв'> по DO
        {FnKind::ERASE, GrammarSymbol::h0, 0, TokenType::UNKNOWN}, // <Подв'> по )
        {FnKind::ERASE, GrammarSymbol::h0, 0, TokenType::UNKNOWN}, // <Подв'> по ;

        // --- δ: совпадение терминала с вершиной магазина ---
        {FnKind::MATCH, GrammarSymbol::h0, 0, TokenType::INTEGER},
        {FnKind::MATCH, GrammarSymbol::h0, 0, TokenType::END},
        {FnKind::MATCH, GrammarSymbol::h0, 0, TokenType::COLON},
        {FnKind::MATCH, GrammarSymbol::h0, 0, TokenType::SEMICOLON},
        {FnKind::MATCH, GrammarSymbol::h0, 0, TokenType::ASSIGN},
        {FnKind::MATCH, GrammarSymbol::h0, 0, TokenType::LEFT_PAREN},
        {FnKind::MATCH, GrammarSymbol::h0, 0, TokenType::RIGHT_PAREN},
        {FnKind::MATCH, GrammarSymbol::h0, 0, TokenType::TO},
        {FnKind::MATCH, GrammarSymbol::h0, 0, TokenType::DO},
        {FnKind::MATCH, GrammarSymbol::h0, 0, TokenType::END_FOR},
        {FnKind::MATCH, GrammarSymbol::h0, 0, TokenType::IDENT},

        // --- δ(S0, e, h0) = (S1, e): допуск ---
        {FnKind::ACCEPT, GrammarSymbol::h0, 0, TokenType::UNKNOWN}
    };

    Value root;
    std::vector<Frame> frames;
    int exprDepth = 0;
    std::vector<Token> exprBuffer;
    int pos=0;

    std::vector<Token>& tokens;
    Context context;
    std::vector<int>& rules;

    bool isExpr(GrammarSymbol symbol) {
        return symbol == GrammarSymbol::EXPRESSION || symbol == GrammarSymbol::SUBEXPRESSION || symbol == GrammarSymbol::SUBEXPRESSION_TAIL;
    }

    int getPriority(char op) {
        switch (op) {
        case '@':
            return 3;
        case '*':
            return 2;
        case '+':
            return 1;
        case '-':
            return 1;
        }
    }

    void consume(TokenType expected);

    NodePtr flushExpression(const std::vector<Token>& buffer, int line);

    Value makeLeaf(const Token& token);

    void fill(Value value, int line);

    NodePtr build(GrammarSymbol tag, std::vector<Value> kids, int line);
public:
    AstBuilder(std::vector<Token>& tokens, const IdentTable& identTable, const ConstTable& constTable, std::vector<int>& rules);
    void buildAst();
    void run();
};