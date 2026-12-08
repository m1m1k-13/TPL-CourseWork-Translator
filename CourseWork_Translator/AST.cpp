#include "AST.h"
#include <iostream>
#include <regex>

int Const::eval(Context&)
{
	return value;
}

int Ident::eval(Context& ctx)
{
	if (ctx.varMap.contains(name)) {
		return ctx.varMap[name];
	}
	else throw NotInitializedVariableError(name);
}

int Assign::eval(Context& ctx)
{
	ctx.varMap[ident] = expr->eval(ctx);
	return 0;
}

int For::eval(Context& ctx)
{
	ctx.varMap[var] = from->eval(ctx);
	while (ctx.varMap[var] < to->eval(ctx)) {
		body->eval(ctx);
		ctx.varMap[var]++;
	}
	return 0;
}

int Read::eval(Context& ctx)
{
	for (auto ident : idents) {
		std::cout << ident << " = ";
		std::string input;
		std::cin >> input;
		if (!std::regex_match(input, std::regex("^-?[0-9]+$")))
			throw std::invalid_argument("Ошибка! Введенное значение переменной не соответствует типу INTEGER");
		ctx.varMap[ident] = std::stoi(input);
	}
	return 0;
}

int Write::eval(Context& ctx)
{
	if (ctx.varMap.contains(idents[0])) {
		std::cout << idents[0] << " = " << ctx.varMap[idents[0]];
	}
	else throw NotInitializedVariableError(idents[0]);
	for (int i = 1; i < idents.size(); i++) {
		if (ctx.varMap.contains(idents[i])) {
			std::cout << ", " << idents[i] << " = " << ctx.varMap[idents[i]];
		}
		else throw NotInitializedVariableError(idents[i]);
	}
	std::cout << '\n';
	return 0;
}

int Block::eval(Context& ctx)
{
	for (auto &operation : operations) {
		operation->eval(ctx);
	}
	return 0;
}

int Program::eval(Context& ctx)
{
	decls->eval(ctx);
	return body->eval(ctx);
}

int RpnExpr::eval(Context& ctx)
{
	std::vector<int> stack;
	for (const auto& it : rpn) {
		switch (it.kind) {
		case RpnItemKind::Var:
			if (ctx.varMap.contains(ctx.identTable.getByIndex(it.id))) {
				stack.push_back(ctx.varMap[ctx.identTable.getByIndex(it.id)]);
			}
			else throw NotInitializedVariableError(ctx.identTable.getByIndex(it.id));
			break;
		case RpnItemKind::Const:
			stack.push_back(it.id);
			break;
		case RpnItemKind::Op:
			if (it.op == '@') {
				stack.back() = -stack.back();
				break;
			}
			int b = stack.back();
			stack.pop_back();
			int a = stack.back();
			stack.pop_back();
			stack.push_back(applyBin(it.op, a, b));
			break;
		}
	}
	return stack.back();
}

std::vector<std::string> namesOf(Value&& value) {
	if (isNone(value)) return {};
	auto node = take(std::move(value));
	return std::move(static_cast<NameList&>(*node).names);
}

Block blockOf(Value&& value) {
	auto node = take(std::move(value));
	return std::move(static_cast<Block&>(*node));
}

char opChar(const Token& t) {
	switch (t.type) {
	case TokenType::PLUS:     return '+';
	case TokenType::MINUS:    return '-';
	case TokenType::MULTIPLY: return '*';
	}
	throw std::logic_error("не знак операции");
}

template<class T, class... Args>
NodePtr mk(Args&&... args) { return std::make_unique<T>(std::forward<Args>(args)...); }

static std::vector<std::string> merge(Context& ctx, const Token& id, Value&& tail) {
	auto out = namesOf(std::move(tail));
	out.insert(out.begin(), ctx.identTable.getByIndex(id.symbolIndex));
	return out;
}

NotInitializedVariableError::NotInitializedVariableError(std::string name) {
	this->message = "ОШИБКА! Неинициализированная переменная " + name;
}

const char* NotInitializedVariableError::what() const noexcept {
	return message.c_str();
}

void AstBuilder::consume(TokenType expected)
{
	const Token& token = tokens[pos];
	if (token.type != expected) throw SyntaxError(token);
	pos++;
	if (exprDepth > 0) exprBuffer.push_back(token);   // собрать, пока мы внутри выражения
	fill(Value(&token), token.pos.first);
}

NodePtr AstBuilder::flushExpression(const std::vector<Token>& buffer, int line)
{
	std::vector<RpnItem> out;
	std::vector<char> ops;

	auto popOps = [&](char cur) { // выгрузка в выход с проверкой приоритета
		while (!ops.empty() && ops.back() != '(' && getPriority(ops.back()) >= getPriority(cur)) {
			out.push_back({ RpnItemKind::Op, 0, ops.back() });
			ops.pop_back();
		}
	};

	for (size_t i = 0; i < buffer.size(); ++i) {
		const Token& token = buffer[i];
		switch (token.type) {
		case TokenType::IDENT:
			out.push_back({ RpnItemKind::Var, token.symbolIndex, 0 });
			break;
		case TokenType::CONST:
			out.push_back({ RpnItemKind::Const, context.constTable.getIntByIndex(token.symbolIndex), 0 });
			break;
		case TokenType::LEFT_PAREN:
			ops.push_back('(');
			break;
		case TokenType::RIGHT_PAREN:
			while (ops.back() != '(') {
				out.push_back({ RpnItemKind::Op, 0, ops.back() });
				ops.pop_back();
			}
			ops.pop_back(); // обе скобки отбрасываются
			break;
		default: { // операция
			char c = opChar(token); // '+' / '-' / '/'
			if (c == '-' && (i == 0 || buffer[i - 1].type == TokenType::LEFT_PAREN || buffer[i - 1].type == TokenType::PLUS || buffer[i - 1].type == TokenType::MINUS || buffer[i - 1].type == TokenType::MULTIPLY)) {
				c = '@'; // унарный по контексту
			}
			popOps(c);
			ops.push_back(c);
		}
		}
	}
	while (!ops.empty()) { // хвост стека — в выход
		out.push_back({ RpnItemKind::Op, 0, ops.back() });
		ops.pop_back();
	}
	return mk<RpnExpr>(std::move(out), buffer.front().pos.first);
}

Value AstBuilder::makeLeaf(const Token& token)
{
	switch (token.type) {
		case TokenType::IDENT:
			return mk<Ident>(context.identTable.getByIndex(token.symbolIndex));
		case TokenType::CONST:
			return mk<Const>(context.constTable.getIntByIndex(token.symbolIndex));
	default:
		return &token;
	}
}

void AstBuilder::fill(Value value, int line)
{
	if (frames.empty()) { root = take(std::move(value)); return; }
	Frame& frame = frames.back();
	frame.kids.push_back(std::move(value));
	if (--frame.left != 0) return;

	GrammarSymbol tag = frame.nonTerminal;
	std::vector<Value> kids = std::move(frame.kids);
	frames.pop_back();

	NodePtr result;
	if (isExpr(tag)) {
		exprDepth--;
		if (tag == GrammarSymbol::EXPRESSION && exprDepth == 0) {
			result = flushExpression(exprBuffer, line);
			exprBuffer.clear();
		}
	}
	else {
		result = build(tag, std::move(kids), line);
	}
	fill(result ? NodePtr(std::move(result)) : Value(std::monostate{}), line);
}

NodePtr AstBuilder::build(GrammarSymbol tag, std::vector<Value> kids, int line)
{
	switch (tag) {
	case GrammarSymbol::PROGRAM:                        // [ОП, ОВыч]
		return mk<Program>(take(std::move(kids[0])), take(std::move(kids[1])));

	case GrammarSymbol::VARIABLE_DECLARATION:           // [VAR, СП, :, INTEGER, ;]
		//return mk<VarDecl>(namesOf(std::move(kids[1])));
		return mk<VarDecl>();

	case GrammarSymbol::VARIABLE_LIST: {                // [IDENT, СП']
		auto ids = namesOf(std::move(kids[1]));
		ids.insert(ids.begin(), context.identTable.getByIndex(tok(kids[0]).symbolIndex));
		return mk<NameList>(std::move(ids));
	}
	case GrammarSymbol::VARIABLE_LIST_TAIL:             // [',', СП]
		return mk<NameList>(namesOf(std::move(kids[1])));

	case GrammarSymbol::COMPUTATIONS:                   // [BEGIN, СО, END]
		return isNone(kids[1]) ? mk<Block>() : take(std::move(kids[1]));

	case GrammarSymbol::OPERATOR_LIST: {                // [О, ';', СО'] — уплощение
		std::vector<NodePtr> operations;
		operations.push_back(take(std::move(kids[0])));
		if (!isNone(kids[2])) {
			for (auto& operation : blockOf(std::move(kids[2])).operations) {
				operations.push_back(std::move(operation));
			}
		}
		return mk<Block>(std::move(operations));
	}
	case GrammarSymbol::OPERATOR_LIST_TAIL:             // [СО] — непустой хвост
		return take(std::move(kids[0]));

	case GrammarSymbol::OPERATOR:                       // [X] — проброс
		return take(std::move(kids[0]));

	case GrammarSymbol::ASSIGNMENT:                     // [IDENT, '=', Выр]
		return mk<Assign>(context.identTable.getByIndex(tok(kids[0]).symbolIndex), take(std::move(kids[2])), tok(kids[0]).pos.first);

	case GrammarSymbol::READ_OPERATOR:                  // [READ, (, СП, )]
		return mk<Read>(namesOf(std::move(kids[2])));
	case GrammarSymbol::WRITE_OPERATOR:                 // [WRITE, (, СП, )]
		return mk<Write>(namesOf(std::move(kids[2])));

	case GrammarSymbol::LOOP_OPERATOR:                  // [FOR, IDENT, =, E1, TO, E2, DO, СО, END_FOR]
		return mk<For>(context.identTable.getByIndex(tok(kids[1]).symbolIndex), take(std::move(kids[3])), take(std::move(kids[5])), take(std::move(kids[7])));

	}
}

AstBuilder::AstBuilder(std::vector<Token>& tokens, const IdentTable& identTable, const ConstTable& constTable, std::vector<int>& rules) : tokens(tokens), rules(rules), context(identTable, constTable)
{
}

void AstBuilder::buildAst()
{
	for (int rule : rules) {                     // rules — выход парсера
		const Action& action = ACTIONS[rule-1];         // ACT — диспетчер
		switch (action.kind) {
		case FnKind::EXPAND:                  // правило начинается с терминала
			frames.push_back({ action.nonTerminal, action.slots, {} });
			if (isExpr(action.nonTerminal)) ++exprDepth;
			consume(action.expectedTerminal);      // первый токен — в слот 0
			break;
		case FnKind::EXPAND_E:                // правило без ведущего терминала
			frames.push_back({ action.nonTerminal, action.slots, {} });
			if (isExpr(action.nonTerminal)) ++exprDepth;
			break;
		case FnKind::LEAF:                    // операнд/знак — сразу в слот
		case FnKind::MATCH:
			consume(action.expectedTerminal);
			break;
		case FnKind::ERASE:                   // ε-ветка — пустое значение в слот
			fill(Value(std::monostate{}), 0);
			break;
		case FnKind::ACCEPT:
			assert(frames.empty() && pos == tokens.size() - 1);
			return;
		}
	}
	throw std::logic_error("ACCEPT не встретился");
}

void AstBuilder::run()
{
	take(std::move(root))->eval(context);
}

Context::Context(const IdentTable& identTable, const ConstTable& constTable) : identTable(identTable), constTable(constTable)
{
	this->varMap = std::map<std::string, int>{};
}
