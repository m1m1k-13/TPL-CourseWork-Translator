#include "Parser.h"
#include <iostream>

Parser::Parser(const std::vector<Token>& tokens, const IdentTable& idents, const ConstTable& consts) : tokens(tokens), identTable(idents), constTable(consts) {
	this->stack = std::stack<GrammarSymbol>();
	stack.push(GrammarSymbol::h0);
	stack.push(GrammarSymbol::PROGRAM);
}

void Parser::parse()
{
	rules = std::vector<int>();
	int token_reader = 0;
	while (!stack.empty()) {
		int rule_key = (int)tokens[token_reader].type*100 + (int)stack.top();

		stack.pop();
		switch (rule_key) {
		//ГРУППА 1
		case 122: //δ(S0, VAR, <Объявление переменных>) = (S0, ; INTEGER : <Cписок переменных>)
			token_reader++;
			stack.push(GrammarSymbol::SEMICOLON);
			stack.push(GrammarSymbol::INTEGER);
			stack.push(GrammarSymbol::COLON);
			stack.push(GrammarSymbol::VARIABLE_LIST);
			rules.push_back(1);
			break;
		case 1123: //δ(S0, IDENT, <Список переменных>) = (S0, <Список переменных’>)
			token_reader++;
			stack.push(GrammarSymbol::VARIABLE_LIST_TAIL);
			rules.push_back(999);
			break;
		case 4424: //δ(S0, ,, <Список переменных’>) = (S0, <Список переменных>)
			token_reader++;
			stack.push(GrammarSymbol::VARIABLE_LIST);
			rules.push_back(2);
			break;
		case 325: //δ(S0, BEGIN, <Описание вычислений>) = (S0, END <Cписок операторов>)
			token_reader++;
			stack.push(GrammarSymbol::END);
			stack.push(GrammarSymbol::OPERATOR_LIST);
			rules.push_back(3);
			break;
		case 1129: //δ(S0, IDENT, <Присваивание>) = (S0, <Выражение> =)
			token_reader++;
			stack.push(GrammarSymbol::EXPRESSION);
			stack.push(GrammarSymbol::ASSIGN);
			rules.push_back(999);
			break;
		case 530: //δ(S0, READ, <Оператор чтения>) = (S0, ) <Список переменных> ()
			token_reader++;
			stack.push(GrammarSymbol::RIGHT_PAREN);
			stack.push(GrammarSymbol::VARIABLE_LIST);
			stack.push(GrammarSymbol::LEFT_PAREN);
			rules.push_back(4);
			break;
		case 631: //δ(S0, WRITE, <Оператор вывода>) = (S0, ) <Список переменных> ()
			token_reader++;
			stack.push(GrammarSymbol::RIGHT_PAREN);
			stack.push(GrammarSymbol::VARIABLE_LIST);
			stack.push(GrammarSymbol::LEFT_PAREN);
			rules.push_back(5);
			break;
		case 732: //δ(S0, FOR, <Оператор цикла>) = (S0, END_FOR <Список операторов> DO <Выражение> TO <Выражение> = <Идент>)
			token_reader++;
			stack.push(GrammarSymbol::END_FOR);
			stack.push(GrammarSymbol::OPERATOR_LIST);
			stack.push(GrammarSymbol::DO);
			stack.push(GrammarSymbol::EXPRESSION);
			stack.push(GrammarSymbol::TO);
			stack.push(GrammarSymbol::EXPRESSION);
			stack.push(GrammarSymbol::ASSIGN);
			stack.push(GrammarSymbol::IDENT);
			rules.push_back(6);
			break;
		case 4034: //δ(S0, (, <Подвыражение>) = (S0, <Подвыражение’> ) <Выражение>)
			token_reader++;
			stack.push(GrammarSymbol::SUBEXPRESSION_TAIL);
			stack.push(GrammarSymbol::RIGHT_PAREN);
			stack.push(GrammarSymbol::EXPRESSION);
			rules.push_back(7);
			break;
		case 4536: //δ(S0, -, <Ун.оп>) = (S0, e)
			token_reader++;
			rules.push_back(8);
			break;
		case 4337: //δ(S0, +, <Бин.оп.>) = (S0, e)
			token_reader++;
			rules.push_back(9);
			break;
		case 4537: //δ(S0, -, <Бин.оп.>) = (S0, e)
			token_reader++;
			rules.push_back(10);
			break;
		case 4237: //δ(S0, *, <Бин.оп.>) = (S0, e)
			token_reader++;
			rules.push_back(11);
			break;
		case 1138://δ(S0, IDENT, <Операнд>) = (S0, e)
			token_reader++;
			rules.push_back(12);
			break;
		case 1238://δ(S0, CONST, <Операнд>) = (S0, e)
			token_reader++;
			rules.push_back(13);
			break;
		
		//ГРУППА 2
		case 121: //δ*(S0, VAR, <Программа>) = (S0, <Описание  вычислений><Объявление  переменных>)
			stack.push(GrammarSymbol::COMPUTATIONS);
			stack.push(GrammarSymbol::VARIABLE_DECLARATION);
			rules.push_back(14);
			break;
		case 1126: //δ*(S0, IDENT, <Список операторов>) = (S0, <Список операторов’>;<Оператор>)
			stack.push(GrammarSymbol::VARIABLE_LIST_TAIL);
			stack.push(GrammarSymbol::SEMICOLON);
			stack.push(GrammarSymbol::OPERATOR);
			rules.push_back(15);
			break;
		case 526: //δ*(S0, READ, <Список операторов>) = (S0, <Список операторов’>;<Оператор>)
			stack.push(GrammarSymbol::OPERATOR_LIST_TAIL);
			stack.push(GrammarSymbol::OPERATOR);
			rules.push_back(17);
			break;
		case 626: //δ*(S0, WRITE, <Список операторов>) = (S0, <Список операторов’>;<Оператор>)
			stack.push(GrammarSymbol::OPERATOR_LIST_TAIL);
			stack.push(GrammarSymbol::OPERATOR);
			rules.push_back(18);
			break;
		case 726: //δ*(S0, FOR, <Список операторов>) = (S0, <Список операторов’>;<Оператор>)
			stack.push(GrammarSymbol::OPERATOR_LIST_TAIL);
			stack.push(GrammarSymbol::OPERATOR);
			rules.push_back(19);
			break;
		case 1127: //δ*(S0, IDENT, <Список операторов’>) = (S0, <Список операторов>)
			stack.push(GrammarSymbol::OPERATOR_LIST);
			rules.push_back(20);
			break;
		case 527: //δ*(S0, READ, <Список операторов’>) = (S0, <Список операторов>)
			stack.push(GrammarSymbol::OPERATOR_LIST);
			rules.push_back(21);
			break;
		case 627: //δ*(S0, WRITE, <Список операторов’>) = (S0, <Список операторов>)
			stack.push(GrammarSymbol::OPERATOR_LIST);
			rules.push_back(22);
			break;
		case 727: //δ*(S0, FOR, <Список операторов’>) = (S0, <Список операторов>)
			stack.push(GrammarSymbol::OPERATOR_LIST);
			rules.push_back(23);
			break;
		case 1128: //δ*(S0, IDENT, <Оператор>) = (S0, <Присваивание>)
			stack.push(GrammarSymbol::ASSIGNMENT);
			rules.push_back(24);
			break;
		case 528: //δ*(S0, READ, <Оператор>) = (S0, <Оператор чтения>)
			stack.push(GrammarSymbol::READ_OPEARATOR);
			rules.push_back(25);
			break;
		case 628: //δ*(S0, WRITE, <Оператор>) = (S0, <Оператор вывода>)
			stack.push(GrammarSymbol::WRITE_OPERATOR);
			rules.push_back(26);
			break;
		case 728: //δ*(S0, FOR, <Оператор>) = (S0, <Оператор цикла>)
			stack.push(GrammarSymbol::LOOP_OPERATOR);
			rules.push_back(27);
			break;
		//case : //δ*(S0, буква, <Присваивание>) = (S0, <Выражение> = <Идент>)
		//	stack.push(GrammarSymbol::EXPRESSION);
		//	stack.push(GrammarSymbol::ASSIGN);
		//	stack.push(GrammarSymbol::IDENT);
		//	rules.push_back(28);
		//	break;
		case 4533: //δ*(S0, -, <Выражение>) = (S0, <Подвыражение><Ун.оп.>)
			stack.push(GrammarSymbol::SUBEXPRESSION);
			stack.push(GrammarSymbol::UNARY_OPERATOR);
			rules.push_back(29);
			break;
		case 4033: //δ*(S0, (, <Выражение>) = (S0, <Подвыражение>)
			stack.push(GrammarSymbol::SUBEXPRESSION);
			rules.push_back(30);
			break;
		case 1133: //δ*(S0, IDENT, <Выражение>) = (S0, <Подвыражение>)
			stack.push(GrammarSymbol::SUBEXPRESSION);
			rules.push_back(31);
			break;
		case 1233: //δ*(S0, CONST, <Выражение>) = (S0, <Подвыражение>)
			stack.push(GrammarSymbol::SUBEXPRESSION);
			rules.push_back(32);
			break;
		case 1134: //δ*(S0, IDENT, <Подвыражение>) = (S0, <Подвыражение’><Операнд>)
			stack.push(GrammarSymbol::SUBEXPRESSION_TAIL);
			stack.push(GrammarSymbol::OPERAND);
			rules.push_back(33);
			break;
		case 1234: //δ*(S0, CONST, <Подвыражение>) = (S0, <Подвыражение’><Операнд>)
			stack.push(GrammarSymbol::SUBEXPRESSION_TAIL);
			stack.push(GrammarSymbol::OPERAND);
			rules.push_back(34);
			break;
		case 4335: //δ*(S0, +, <Подвыражение’>) = (S0, <Подвыражение>, <Бин.оп.>)
			stack.push(GrammarSymbol::SUBEXPRESSION);
			stack.push(GrammarSymbol::BINARY_OPERATOR);
			rules.push_back(35);
			break;
		case 4535: //δ*(S0, -, <Подвыражение’>) = (S0, <Подвыражение>, <Бин.оп.>)
			stack.push(GrammarSymbol::SUBEXPRESSION);
			stack.push(GrammarSymbol::BINARY_OPERATOR);
			rules.push_back(36);
			break;
		case 4235: //δ*(S0, *, <Подвыражение’>) = (S0, <Подвыражение>, <Бин.оп.>)
			stack.push(GrammarSymbol::SUBEXPRESSION);
			stack.push(GrammarSymbol::BINARY_OPERATOR);
			rules.push_back(37);
			break;
		//case 1138: //δ*(S0, буква, <Операнд>) = (S0, <Идент>)
		//	stack.push(GrammarSymbol::IDENT);
		//	rules.push_back(38);
		//	break;
		//case 1238: //δ*(S0, цифра, <Операнд>) = (S0, <Конст>)
		//	stack.push(GrammarSymbol::CONST);
		//	rules.push_back(39);
		//	break;
		//case 1140: //δ*(S0, буква, <Идент’>) = (S0, <Идент>)
		//	stack.push(GrammarSymbol::IDENT);
		//	rules.push_back(40);
		//	break;
		//case 1242: //δ*(S0, цифра, <Конст’>) = (S0, <Конст>)
		//	stack.push(GrammarSymbol::CONST);
		//	rules.push_back(41);
		//	break;
		
		//ГРУППА 3
		case 5824: //δ*(S0, :, <Список переменных’>) = (S0, e)
			rules.push_back(42);
			break;
		case 4124: //δ*(S0, ), <Список переменных’>) = (S0, e)
			rules.push_back(43);
			break;
		case 427: //δ*(S0, END, <Список операторов’>) = (S0, e)
			rules.push_back(44);
			break;
		case 1027: //δ*(S0, END_FOR, <Список операторов’>) = (S0, e)
			rules.push_back(45);
			break;
		case 835: //δ*(S0, TO, <Подвыражение’>) = (S0, e
			rules.push_back(46);
			break;
		case 935: //δ*(S0, DO, <Подвыражение’>) = (S0, e)
			rules.push_back(47);
			break;
		case 4135: //δ*(S0, ), <Подвыражение’>) = (S0, e)
			rules.push_back(48);
			break;
		case 5935: //δ*(S0, ;, <Подвыражение’>) = (S0, e)
			rules.push_back(49);
			break;
		//case 4440: //δ*(S0, ,, <Идент’>) = (S0, e)
		//	
		//	rules.push_back(50);
		//	break;
		//case 5840: //δ*(S0, :, <Идент’>) = (S0, e)
		//	
		//	rules.push_back(51);
		//	break;
		//case 4140: //δ*(S0, ), <Идент’>) = (S0, e)
		//	
		//	rules.push_back(52);
		//	break;
		//case 6140: //δ*(S0, =, <Идент’>) = (S0, e)
		//	
		//	rules.push_back(53);
		//	break;
		//case 4340: //δ*(S0, +, , <Идент’>) = (S0, e)
		//	
		//	rules.push_back(54);
		//	break;
		//case 4540: //δ*(S0, -, <Идент’>) = (S0, e)
		//	
		//	rules.push_back(55);
		//	break;
		//case 4240: //δ*(S0, *, <Идент’>) = (S0, e)
		//	
		//	rules.push_back(56);
		//	break;
		//case 840: //δ*(S0, TO, <Идент’>) = (S0, e)
		//	
		//	rules.push_back(57);
		//	break;
		//case 940: //δ*(S0, DO, <Идент’>) = (S0, e)
		//	
		//	rules.push_back(58);
		//	break;
		//case 5940: //δ*(S0, ;, <Идент’>) = (S0, e)
		//	
		//	rules.push_back(59);
		//	break;
		//case 4342: //δ*(S0, +, , <Конст’>) = (S0, e)
		//	
		//	rules.push_back(60);
		//	break;
		//case 4542: //δ*(S0, -, <Конст’>) = (S0, e)
		//	
		//	rules.push_back(61);
		//	break;
		//case 4242: //δ*(S0, *, <Конст’>) = (S0, e)
		//	
		//	rules.push_back(62);
		//	break;
		//case 842: //δ*(S0, TO, <Конст’>) = (S0, e)
		//	
		//	rules.push_back(63);
		//	break;
		//case 942: //δ*(S0, DO, <Конст’>) = (S0, e)
		//	
		//	rules.push_back(64);
		//	break;
		//case 4142: //δ*(S0, ), <Конст’>) = (S0, e)
		//	
		//	rules.push_back(65);
		//	break;
		//case 5942: //δ*(S0, ;, <Конст’>) = (S0, e)
		//	
		//	rules.push_back(66);
		//	break;

		//ГРУППА 4
		case 201: //δ(S0, INTEGER, INTEGER) = (S0, e)
			token_reader++;
			rules.push_back(67);
			break;
		case 403: //δ(S0, END, END) = (S0, e)
			token_reader++;
			rules.push_back(68);
			break;
		case 5814: //δ(S0, :, :) = (S0, e)
			token_reader++;
			rules.push_back(999);
			break;
		case 5915: //δ(S0, ;, ;) = (S0, e)
			token_reader++;
			rules.push_back(69);
			break;
		case 6112: //δ(S0, =, =) = (S0, e)
			token_reader++;
			rules.push_back(70);
			break;
		case 4019: //δ(S0, (, () = (S0, e)
			token_reader++;
			rules.push_back(71);
			break;
		case 4120: //δ(S0, ), )) = (S0, e)
			token_reader++;
			rules.push_back(72);
			break;
		case 807: //δ(S0, TO, TO) = (S0, e)
			token_reader++;
			rules.push_back(73);
			break;
		case 908: //δ(S0, DO, DO) = (S0, e)
			token_reader++;
			rules.push_back(74);
			break;
		case 1009: //δ(S0, END_FOR, END_FOR) = (S0, e)
			token_reader++;
			rules.push_back(75);
			break;
		//ГРУППА 5
		case -101: //δ(S0, e, h0) = (S1, e)
			rules.push_back(76);
			break;
		default:
			throw SyntaxError(tokens[token_reader]);
		}
	}
}

void Parser::parse(std::ostream& output)
{
	try {
		parse();
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
	writeRules(output);
}

void Parser::syntaxError(const std::string& message) const
{
	
}

void Parser::writeRules(std::ostream& output)
{
	if (rules.empty()) {
		output << "Правила не были определены.\n";
		return;
	}
	output << "Правила:";
	for (int i = 0; i < rules.size(); i++) { output << " " << rules[i]; }
	output << '\n';
}

SyntaxError::SyntaxError(Token token) {
	this->message = "СИНТАКСИЧЕСКАЯ ОШИБКА! Неожиданный токен на позиции "+std::to_string(token.pos.first)+','+std::to_string(token.pos.second);
}

const char* SyntaxError::what() const noexcept {
	return message.c_str();
}

UndeclaredVariableError::UndeclaredVariableError(Token token)
{
	this->message = "ОШИБКА! Необъявленная переменная на позиции " + std::to_string(token.pos.first) + ',' + std::to_string(token.pos.second);
}

const char* UndeclaredVariableError::what() const noexcept {
	return message.c_str();
}

NotInitializedVariableError::NotInitializedVariableError(Token token) {
	this->message = "ОШИБКА! Неинициализированная переменная на позиции " + std::to_string(token.pos.first) + ',' + std::to_string(token.pos.second);
}

const char* NotInitializedVariableError::what() const noexcept {
	return message.c_str();
}
