#pragma once

#include <string>
#include <vector>

/**
 * @brief Абстрактный базовый класс таблицы символов
 */
class SymbolTable
{
public:
    /**
     * @brief Добавляет символ в таблицу
     * @param name Имя символа, добавляемого в таблицу
     * @return Индекс символа в таблице
     */
    virtual int add(const std::string& name) = 0;

    /**
     * @brief Возвращает символ по его индексу
     * @param index Индекс искомого символа в таблице
     * @return Строковое представление символа
     */
    virtual const std::string getByIndex(int index) const = 0;

    /**
     * @brief Возвращает все элементы таблицы
     * @return Константная ссылка на вектор, содержащий все символы таблицы
     */
    virtual const std::vector<std::string>& getAll() const = 0;
};

/**
 * @brief Таблица идентификаторов
 */
class IdentTable : public SymbolTable
{
public:
    /**
     * @brief Добавляет идентификатор в таблицу
     * @param name Имя идентификатора
     * @return Индекс идентификатора в таблице
     */
    int add(const std::string& name) override;

    /**
     * @brief Возвращает идентификатор по его индексу
     * @param index Индекс идентификатора в таблице
     * @return Имя идентификатора
     */
    const std::string getByIndex(int index) const override;

    /**
     * @brief Выполняет поиск идентификатора по имени
     * @param value Имя искомого идентификатора
     * @return Указатель на найденный идентификатор или nullptr, если идентификатор отсутствует в таблице
     */
    const std::string* findByValue(const std::string& value) const;

    /**
     * @brief Возвращает все идентификаторы таблицы
     * @return Константная ссылка на вектор идентификаторов
     */
    const std::vector<std::string>& getAll() const override;

private:
    std::vector<std::string> idents;
};

/**
 * @brief Таблица констант
 */
class ConstTable : public SymbolTable
{
public:
    /**
     * @brief Добавляет константу в таблицу
     * @param name Значение константы в строковом представлении
     * @return Индекс константы в таблице
     */
    int add(const std::string& name) override;

    /**
     * @brief Возвращает константу по ее индексу
     * @param index Индекс константы в таблице
     * @return Строковое представление константы
     */
    const std::string getByIndex(int index) const override;

    const int getIntByIndex(int index) const;

    /**
     * @brief Возвращает все константы таблицы
     * @return Константная ссылка на вектор констант
     */
    const std::vector<std::string>& getAll() const override;

private:
    std::vector<std::string> consts;
};