#include "Lexer.h"

#include <iostream>
#include <cctype>
#include <unordered_map>

Lexer::Lexer(std::istream& input) : input(input) {}

std::vector<Token> Lexer::analyze()
{
    std::vector<Token> tokens;

    Token token;

    while (true)
    {
        Token token = nextToken();

        tokens.push_back(token);

        if (token.type == TokenType::END_OF_FILE)
            break;
    }

    return tokens;
}

std::vector<Token> Lexer::analyze(std::ostream& output)
{
    std::vector<Token> tokens;

    while (true)
    {
        Token token = nextToken();

        tokens.push_back(token);
        writeToken(output, token);

        if (token.type == TokenType::END_OF_FILE)
            break;
    }

    return tokens;
}

Token Lexer::nextToken()
{
    skipWhitespace();

    std::pair<int, int> position = { line, column };

    int current = peekChar();

    if (current == EOF)
    {
        return {
            TokenType::END_OF_FILE,
            -1,
            position
        };
    }

    if (isLetter(current))
    {
        return readIdentifierOrKeyword(position);
    }

    if (isDigit(current))
    {
        return readConstant(position);
    }

    switch (current)
    {
    case '=':
        getChar();
        return { TokenType::ASSIGN, -1, position };

    case ',':
        getChar();
        return { TokenType::COMMA, -1, position };

    case ':':
        getChar();
        return { TokenType::COLON, -1, position };

    case ';':
        getChar();
        return { TokenType::SEMICOLON, -1, position };

    case '+':
        getChar();
        return { TokenType::PLUS, -1, position };

    case '-':
        getChar();
        return { TokenType::MINUS, -1, position };

    case '*':
        getChar();
        return { TokenType::MULTIPLY, -1, position };

    case '(':
        getChar();
        return { TokenType::LEFT_PAREN, -1, position };

    case ')':
        getChar();
        return { TokenType::RIGHT_PAREN, -1, position };

    default:
        getChar();
        return { TokenType::UNKNOWN, -1, position };
    }
}

bool Lexer::isLetter(char c)
{
    return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
}

bool Lexer::isDigit(char c)
{
    return std::isdigit(static_cast<unsigned char>(c));
}

bool Lexer::isSpace(char c)
{
    return std::isspace(static_cast<unsigned char>(c));
}

void Lexer::skipWhitespace()
{
    while (true)
    {
        int current = peekChar();

        if (current == EOF || !isSpace(current))
            return;

        getChar();
    }
}

Token Lexer::readIdentifierOrKeyword(std::pair<int, int> position)
{
    std::string word;

    while (true)
    {
        int current = peekChar();

        if (current == EOF || !isLetter(current))
            break;

        word += static_cast<char>(getChar());
    }

    TokenType keywordType = getKeywordType(word);

    if (keywordType != TokenType::UNKNOWN)
    {
        return {
            keywordType,
            -1,
            position
        };
    }

    int index = identTable.add(word);

    return {
        TokenType::IDENT,
        index,
        position
    };
}

Token Lexer::readConstant(std::pair<int, int> position)
{
    std::string value;

    while (true)
    {
        int current = peekChar();

        if (current == EOF || !isDigit(current))
            break;

        value += static_cast<char>(getChar());
    }

    int index = constTable.add(value);

    return {
        TokenType::CONST,
        index,
        position
    };
}

TokenType Lexer::getKeywordType(const std::string& word) const
{
    static const std::unordered_map<std::string, TokenType> keywords =
    {
        { "VAR", TokenType::VAR },
        { "INTEGER", TokenType::INTEGER },
        { "BEGIN", TokenType::BEGIN },
        { "END", TokenType::END },
        { "READ", TokenType::READ },
        { "WRITE", TokenType::WRITE },
        { "FOR", TokenType::FOR },
        { "TO", TokenType::TO },
        { "DO", TokenType::DO },
        { "END_FOR", TokenType::END_FOR }
    };

    auto iter = keywords.find(word);

    if (iter == keywords.end())
        return TokenType::UNKNOWN;

    return iter->second;
}

int Lexer::getChar()
{
    int current = input.get();

    if (current == '\n')
    {
        ++line;
        column = 1;
    }
    else if (current != EOF)
    {
        ++column;
    }

    return current;
}

int Lexer::peekChar()
{
    return input.peek();
}

void Lexer::writeToken(std::ostream& output, const Token& token)
{
    output << token.pos.first << "." << token.pos.second << " ";

    switch (token.type)
    {
    case TokenType::VAR:
        output << "VAR";
        break;

    case TokenType::INTEGER:
        output << "INTEGER";
        break;

    case TokenType::BEGIN:
        output << "BEGIN";
        break;

    case TokenType::END:
        output << "END";
        break;

    case TokenType::READ:
        output << "READ";
        break;

    case TokenType::WRITE:
        output << "WRITE";
        break;

    case TokenType::FOR:
        output << "FOR";
        break;

    case TokenType::TO:
        output << "TO";
        break;

    case TokenType::DO:
        output << "DO";
        break;

    case TokenType::END_FOR:
        output << "END_FOR";
        break;

    case TokenType::IDENT:
        output << "IDENT(" << token.symbolIndex << ")";
        break;

    case TokenType::CONST:
        output << "CONST(" << token.symbolIndex << ")";
        break;

    case TokenType::ASSIGN:
        output << "ASSIGN";
        break;

    case TokenType::COMMA:
        output << "COMMA";
        break;

    case TokenType::COLON:
        output << "COLON";
        break;

    case TokenType::SEMICOLON:
        output << "SEMICOLON";
        break;

    case TokenType::PLUS:
        output << "PLUS";
        break;

    case TokenType::MINUS:
        output << "MINUS";
        break;

    case TokenType::MULTIPLY:
        output << "MULTIPLY";
        break;

    case TokenType::LEFT_PAREN:
        output << "LEFT_PAREN";
        break;

    case TokenType::RIGHT_PAREN:
        output << "RIGHT_PAREN";
        break;

    case TokenType::END_OF_FILE:
        output << "END_OF_FILE";
        break;

    case TokenType::UNKNOWN:
        output << "UNKNOWN";
        break;
    }

    output << '\n';
}

const IdentTable& Lexer::getIdentTable() const
{
    return identTable;
}

const ConstTable& Lexer::getConstTable() const
{
    return constTable;
}