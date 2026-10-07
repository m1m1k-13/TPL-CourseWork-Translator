#include "Parser.h"

Parser::Parser(const std::vector<Token>& tokens, const IdentTable& idents, const ConstTable& consts) : tokens(tokens), identTable(idents), constTable(consts) {}

void Parser::parse()
{

}

void Parser::parse(std::ostream& output)
{

}

void Parser::syntaxError(const std::string& message) const
{

}

void Parser::writeRules(std::ostream& output)
{

}