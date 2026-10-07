#pragma once

#include <fstream>
#include <string>

/**
 * @brief Класс для открытия входного файла программы
 *
 * Использует путь, переданный через командную строку,
 * либо путь по умолчанию при запуске из среды разработки
 */
class InputFile
{
private:
    static const std::string DEFAULT_PATH;

    std::string filePath;
    std::ifstream file;

public:
    /**
     * @brief Конструктор
     * @param argc Количество аргументов командной строки
     * @param argv Массив аргументов командной строки
     */
    InputFile(int argc, char* argv[]);

    /**
     * @brief Возвращает поток входного файла
     */
    std::istream& stream();

    /**
     * @brief Возвращает используемый путь к файлу
     */
    const std::string& path() const;

    /**
     * @brief Проверяет успешность открытия файла
     */
    bool isOpen() const;
};