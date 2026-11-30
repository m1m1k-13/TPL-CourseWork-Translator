#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>

#include "SymbolTables.h"

int IdentTable::add(const std::string& name)
{
	idents.push_back(name);
	return static_cast<int>(idents.size() - 1);
}

const std::string IdentTable::getByIndex(int index) const
{
	if (index < 0 || index >= idents.size())
		throw std::out_of_range("Identifier index out of range");

	return idents[index];
}

const std::string* IdentTable::findByValue(const std::string& value) const
{
	auto iter = std::find(idents.begin(), idents.end(), value);

	if (iter == idents.end())
		return nullptr;

	return &(*iter);
}

const std::vector<std::string>& IdentTable::getAll() const
{
	return idents;
}

int ConstTable::add(const std::string& name)
{
	consts.push_back(name);
	return static_cast<int>(consts.size() - 1);
}

const std::string ConstTable::getByIndex(int index) const
{
	if (index < 0 || index >= consts.size())
		throw std::out_of_range("Constant index out of range");

	return consts[index];
}

const int ConstTable::getIntByIndex(int index) const
{
	if (index < 0 || index >= consts.size())
		throw std::out_of_range("Constant index out of range");

	return std::stoi(consts[index]);
}

const std::vector<std::string>& ConstTable::getAll() const
{
	return consts;
}