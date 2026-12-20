#pragma once
#include<string>
#include <sstream>

template<class T>
void deletePtr(T*& ptr)
{
	if(ptr)
		delete ptr;
	ptr = NULL;
}

std::wstring stringToWstring(const std::string& str);

std::string stringFromStrLen(const char* str, size_t length);

enum class Format {Dec, Hex};

template<class T> std::string toString(T num, Format format = Format::Dec)
{
	std::ostringstream oss;

	switch (format)
	{
	case Enum::Dec:
		oss << num;
		break;
	case Enum::Hex:
		oss << std::hex << num;
		break;
	}

	return oss.str();
}

std::string& toLowerCase(std::string& str);