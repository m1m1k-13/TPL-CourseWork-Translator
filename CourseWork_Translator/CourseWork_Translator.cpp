// CourseWork_Translator.cpp:
// Курсовая работа по по дисциплине
// «Теория языков программирования и методы трансляции»
// Тема: Разработка транслятора
// Выполнили ст. гр. 24ВП2: Аникин А., Ковалев И.

#include <iostream>
#include <string>

#include "InputFile.h"
#include "Lexer.h"
#include "Parser.h"
#include "AST.h"

int main(int argc, char* argv[])
{
    setlocale(LC_ALL, "");

    try
    {
        InputFile input(argc, argv);

        std::cout << "ФАЙЛ ПРОГРАММОЧКИ: " << input.path() << "\n\n";

        std::cout << "--- ЛЕКСИЧЕСКИЙ АНАЛИЗ ---" << std::endl;
        Lexer lexer(input.stream());
        auto tokens = lexer.analyze(std::cout);

        std::cout << std::endl;

        std::cout << "--- СИНТАКСИЧЕСКИЙ АНАЛИЗ ---" << std::endl;
        Parser parser(tokens, lexer.getIdentTable(), lexer.getConstTable());
        auto rules = parser.parse(std::cout);

        std::cout << std::endl;

        std::cout << "--- ПОСТРОЕНИЕ AST И ЗАПУСК ---" << std::endl;
        AstBuilder ast(tokens, lexer.getIdentTable(), lexer.getConstTable(), rules);
        ast.buildAst();
        ast.run();

        std::cout << "\nДо свидания! Не поминайте лихом!\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}