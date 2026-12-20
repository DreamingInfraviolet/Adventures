#include<string>
#include "util.h"
#include <iostream>

#ifdef WIN32
#include <windows.h>
void Error(std::string err)
{
	MessageBox(NULL, (std::wstring(L"Error: ") + stringToWstring(err)).c_str(), L"Error", MB_OK | MB_ICONERROR);
}

void Warning(std::string err)
{
	MessageBox(NULL, (std::wstring(L"Warning: ") + stringToWstring(err)).c_str(), L"Warning", MB_OK | MB_ICONWARNING);
}

void Inform(std::string inf)
{
	std::cout << ":- " << inf << "\n";
}

void ErrorSafe(std::string err)
{
	std::cout << "ERROR: " << err << "\n";
}
#elif
void Error(std::string err)
{
	std::cerr<<string("Error: ") << err.c_str();
}

void Warning(std::string err)
{
	std::cout<<string("Warning: ") << err.c_str();
}

void Inform(std::string inf)
{
	std::cout << ":- " << inf << "\n";
}

void ErrorSafe(std::string err)
{
	Error(err);
}
#endif