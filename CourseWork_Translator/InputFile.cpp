#include "InputFile.h"

#include <stdexcept>

const std::string InputFile::DEFAULT_PATH = "../Tests/Program.cw";

InputFile::InputFile(int argc, char* argv[])
{
    if (argc == 2)
        filePath = argv[1];
    else
        filePath = DEFAULT_PATH;

    file.open(filePath);

    if (!file.is_open())
        throw std::runtime_error("Не удалось открыть файл: " + filePath);
}

std::istream& InputFile::stream()
{
    return file;
}

const std::string& InputFile::path() const
{
    return filePath;
}

bool InputFile::isOpen() const
{
    return file.is_open();
}