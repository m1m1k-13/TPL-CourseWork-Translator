#pragma once

#include <istream>
#include <string>
#include <vector>

#include "Token.h"
#include "SymbolTables.h"

/**
 * @brief Лексический анализатор исходной программы
 */
class Lexer
{
private:
    std::istream& input;

    IdentTable identTable;
    ConstTable constTable;

    int line = 1;
    int column = 1;

public:
    /**
     * @brief Конструктор лексического анализатора
     * @param input Входной поток с исходной программой
     */
    explicit Lexer(std::istream& input);

    /**
     * @brief Выполняет полный лексический анализ
     * @return Последовательность лексем
     */
    std::vector<Token> analyze();

    /**
     * @brief Выполняет полный лексический анализ
     * @param output Поток вывода лексем
     * @return Последовательность лексем
     */
    std::vector<Token> analyze(std::ostream& output);

    /**
     * @brief Получает следующую лексему из входного потока
     * @return Распознанная лексема
     */
    Token nextToken();

    /**
     * @brief Возвращает таблицу идентификаторов.
     * @return Константная ссылка на таблицу идентификаторов.
     */
    const IdentTable& getIdentTable() const;

    /**
     * @brief Возвращает таблицу констант.
     * @return Константная ссылка на таблицу констант.
     */
    const ConstTable& getConstTable() const;

private:
    /**
     * @brief Записывает лексему в поток
     * @param output Поток вывода
     * @param token Лексема для записи
     */
    static void writeToken(std::ostream& output, const Token& token);

    /**
     * @brief Проверяет на букву
     */
    static bool isLetter(char c);

    /**
     * @brief Проверяет на цифру
     */
    static bool isDigit(char c);

    /**
     * @brief Проверяет на пробел
     */
    static bool isSpace(char c);

    /**
     * @brief Пропускает пробельные символы
     */
    void skipWhitespace();

    /**
     * @brief Считывает идентификатор или ключевое слово
     * @param position Начальная позиция лексемы
     * @return Распознанная лексема
     */
    Token readIdentifierOrKeyword(std::pair<int, int> position);

    /**
     * @brief Считывает целочисленную константу
     * @param position Начальная позиция лексемы
     * @return Распознанная лексема
     */
    Token readConstant(std::pair<int, int> position);

    /**
     * @brief Возвращает тип ключевого слова
     * @param word Строка, которую необходимо проверить
     * @return Соответствующий тип ключевого слова или UNKNOWN, если строка не является ключевым словом.
     */
    TokenType getKeywordType(const std::string& word) const;

    /**
     * @brief Считывает следующий символ из входного потока
     * @return Считанный символ или EOF при достижении конца файла
     */
    int getChar();

    /**
     * @brief Возвращает следующий символ без его извлечения из потока
     * @return Следующий символ или EOF при достижении конца файла
     */
    int peekChar();
};