
#include <string>
#include "Lexer.h"
#include "Scanner.h"
#include "Functions.h"

bool Lexer::match(const char str[])
{
	unsigned size = 0;
	char* ptr = scanner->pointer();
	bool matching = true;
	for (unsigned i = 0; str[i] != '\0'; ++i)
	{
		if (*ptr == SC::END)
			return false;
		else if (tolower(*ptr) != str[i])
		{
			matching = false;
			++ptr;
			break;
		}
		else
		{
			++ptr;
			++size;
		}
	}
	matching = (isPrimitiveToken(*ptr)) ? matching : false;
	if (matching)
		scanner->next(size - 1);
	return matching;
}

bool Lexer::isPrimitiveToken(char c)
{
	return ((c > 57 && c<63) || (c>31 && c < 48 && c != 35 && c != 36) || c == '^' || c == '|' || c == '[' || c == ']' || c == SC::END);
}



Token Lexer::peek()
{
	if (tokens[index].first != Tokens::END)
	{
		return tokens[index].first;
	}
	else
		return Tokens::UNDEF;
}

Token Lexer::next()
{
	using namespace Tokens;
	token = tokens[index].first;
	if (token == NAME || token == FUNCTION || token == QUOTE || token == NUMBER)
		++strIndex;
	++index;
	return token;
}

Token Lexer::back()
{
	--index;
	if (index == 0)
	{
		++index;
		token = Tokens::UNDEF;
	}
	else
	{
		token = tokens[index - 1].first;
	}
	using namespace Tokens;
	if (token == NAME || token == FUNCTION || token == QUOTE || token == NUMBER)
		--strIndex;
	return token;
}

std::string Lexer::getString()
{
	return scanner->substring(strings[strIndex - 1].first, strings[strIndex - 1].second);
};

unsigned Lexer::getLine()
{
	unsigned currentScanIndex = scanner->index;
	scanner->index = tokens[index].second;
	unsigned out = scanner->getLine();
	scanner->index = currentScanIndex;
	return out;
}

Lexer::Lexer()
{
	index = 0;
	strIndex = 0;
	token = Tokens::UNDEF;
	scanner = nullptr;
}

bool Lexer::loadFile(const char path[])
{
	scanner = new Scanner();
	return scanner->load(path);
}

Lexer::~Lexer()
{
	if (scanner != nullptr)
		delete scanner;
}

bool Lexer::process()
{
	using namespace std;
	using namespace Tokens;
	scanner->reset();
	while (scanner->c != SC::END)
	{
		unsigned startIndex = scanner->getIndex();
		unsigned endIndex = startIndex;
		//////////////////////////////////////////////////////
		char c = scanner->next(); 

		if (c == SC::END)
		{
			break;
		}

		if (isalpha(c))
		{
			switch (c)
			{
			case 'f':
				if (match("false"))
				{
					tokens.push_back(make_pair(FALSE, scanner->index));
				}
				else
					goto NOALMATCH;
				break;
			case 'e':
				if (match("else"))
				{
					tokens.push_back(make_pair(ELSE, scanner->index));
				}
				else
					goto NOALMATCH;
				break;
			case 's':
				if (match("scene"))
				{
					tokens.push_back(make_pair(SCENE, scanner->index));
				}
				else
					goto NOALMATCH;
				break;
			case 'c':
				if (match("choice"))
				{
					tokens.push_back(make_pair(CHOICE, scanner->index));
				}
				else
					goto NOALMATCH;
				break;
			case 'i':
				if (match("if"))
				{
					tokens.push_back(make_pair(IF, scanner->index));
				}
				else if (match("image"))
				{
					tokens.push_back(make_pair(IMAGE, scanner->index));
				}
				else
					goto NOALMATCH;
				break;
			case 'g':
				if (match("goto"))
				{
					tokens.push_back(make_pair(GOTO, scanner->index));
				}
				else
					goto NOALMATCH;
				break;
			case 'm':
				if (match("menu"))
				{
					tokens.push_back(make_pair(MENU, scanner->index));
				}
				else
					goto NOALMATCH;
				break;
			case 'n':
				if (match("new"))
				{
					tokens.push_back(make_pair(NEW, scanner->index));
				}
				else
					goto NOALMATCH;
				break;
			case 't':
				if (match("true"))
				{
					tokens.push_back(make_pair(TRUE, scanner->index));
				}
				else if (match("then"))
				{
					tokens.push_back(make_pair(THEN, scanner->index));
				}
				else
					goto NOALMATCH;
				break;
			default:
			{
				   NOALMATCH:
					   unsigned startpos = scanner->index - 1, endpos;
					   for (unsigned i = 0;; ++i)
					   {
						   if (!isalnum(scanner->c))
						   {
							   if (isPrimitiveToken(scanner->c))
							   {
								   scanner->back();
								   break;
							   }
							   else
							   {
								   Error("Invalid character?\n", scanner->getLine());
								   return false;
							   }
						   }
						   else
						   {
							   scanner->next();
						   }
					   }
					   endpos = scanner->index;

					   if (endpos > startpos)
					   {
						   if (Functions::functions.count(scanner->substring(startpos, endpos))) //Check if function
							   tokens.push_back(make_pair(FUNCTION, scanner->index));
						   else
							   tokens.push_back(make_pair(NAME, scanner->index));

						   strings.push_back(make_pair(startpos, endpos));
					   }
			}
			}


		}

		else if (isdigit(c)) //Create number
		{
			unsigned startpos = scanner->index - 1, endpos; //For substring
			tokens.push_back(make_pair(NUMBER, scanner->index));
			for (;;)
			{
				if (!isdigit(scanner->c)) //If not digit, check for '.'
				{
					if (scanner->c == '.')
					{
						if (!isdigit(scanner->next())) //If not decimal point
						{
							scanner->back(2);
							break;
						}
						else
							scanner->back(); //If decimal point, just continue
					}
					if (isPrimitiveToken(scanner->c))
					{
						scanner->back(); //Points at last char, because final index is one step ahead.
						break;
					}
					else
					{
						Error("Invalid character?\n", scanner->getLine()); //if digit, add
						return false;
					}
				}
				else
				{
					scanner->next();
				}
			}
			endpos = scanner->index;

			if (endpos > startpos)
				strings.push_back(make_pair(startpos, endpos));
			else
				tokens.pop_back();
		}


		else
		{
			switch (c)
			{
			case ' ':
			{
						//...
						continue;
			}
				break;
			case '!':
			{
						tokens.push_back(make_pair(NOT, scanner->index));
			}
				break;
			case '"':
			{
						tokens.push_back(make_pair(QUOTE, scanner->index));
						char* ptr = scanner->pointer();
						unsigned startpos = scanner->index - 1, endpos;
						while (*ptr != SC::END)
						{
							++ptr;
							if (*ptr == '"')
							{
								if (*(ptr - 1) != '\\')
								{
									break;
								}
							}
						}
						if (*ptr == SC::END)
						{
							Error("End of file reached before matching ' \" ' was found.\n", scanner->getLine());
							return false;
						}
						else
						{
							endpos = scanner->index;
							scanner->next(endpos - startpos + 1);
							strings.push_back(make_pair(startpos, endpos));
						}
			}
				break;
			case '%':
			{
						tokens.push_back(make_pair(MOD, scanner->index));
			}
				break;
			case '[':
			{
						tokens.push_back(make_pair(SECTION, scanner->index));
						char* ptr = scanner->pointer();
						unsigned startpos = scanner->index - 1, endpos;
						while (*ptr != SC::END)
						{
							++ptr;
							if (*ptr == ']')
							{
								break;
							}
						}
						if (*ptr == SC::END)
						{
							Error("End of file reached before matching ' \" ' was found.\n", scanner->getLine());
							return false;
						}
						else
						{
							endpos = scanner->index;
							scanner->next(endpos - startpos + 1);
							strings.push_back(make_pair(startpos, endpos));
						}
						break;
			}
			case '{':
			{
						tokens.push_back(make_pair(OPENSEC, scanner->index));
			}
			case '}':
			{
						tokens.push_back(make_pair(CLOSESEC, scanner->index));
			}
				break;
			case ',':
			{
						tokens.push_back(make_pair(COMMA, scanner->index));
			}
				break;
			case '.':
			{
						tokens.push_back(make_pair(PERIOD, scanner->index));
			}
				break;
			case ':':
			{
						tokens.push_back(make_pair(COLON, scanner->index));
			}
				break;
			case ';':
			{
						tokens.push_back(make_pair(SEMICOLON, scanner->index));
			}
				break;
			case '(':
			{
						tokens.push_back(make_pair(OPENPAR, scanner->index));
			}
				break;
			case ')':
			{
						tokens.push_back(make_pair(CLOSEPAR, scanner->index));
			}
				break;
			case '#':
			{
						tokens.push_back(make_pair(GLOBALDIRECTIVE, scanner->index));
			}
				break;


			case '\'':
			{
						 tokens.push_back(make_pair(QUOTE, scanner->index));
						 char* ptr = scanner->pointer();
						 unsigned startpos = scanner->index - 1, endpos;

						 while (*ptr != SC::END)
						 {
							 ++ptr;
							 if (*ptr == '\'')
							 {
								 if (*(ptr - 1) != '\\')
								 {
									 break;
								 }
							 }
						 }
						 if (*ptr == SC::END)
						 {
							 Error("End of file reached before matching ' \' ' was found.\n", scanner->getLine());
							 return false;
						 }
						 else
						 {
							 endpos = scanner->index;
							 scanner->next(endpos - startpos + 1);
							 strings.push_back(make_pair(startpos, endpos));
						 }
			}
				break;
			case '&':
			{
						tokens.push_back(make_pair(AND, scanner->index));
			}
				break;
			case '|':
			{
						tokens.push_back(make_pair(OR, scanner->index));
			}
				break;
			case '^':
			{
						tokens.push_back(make_pair(POW, scanner->index));
			}
				break;
			case '/':
			{
						char c = scanner->next();
						if (c == '/')
						{
							unsigned offset = 1;
							char* ptr = scanner->pointer();
							while (*ptr != SC::END)
							{
								++ptr;
								if (*ptr == '\n')
								{
									break;
								}
								++offset;
							}
							scanner->next(offset - 1);
						}
						else if (c == '*')
						{
							unsigned offset = 1;
							char* ptr = scanner->pointer();
							while (*ptr != SC::END)
							{
								++ptr;
								if (*ptr == '/')
								{
									if (*(ptr - 1) == '*')
									{
										break;
									}
								}
								++offset;
							}
							if (*ptr == SC::END)
							{
								Error("End of file reached before matching ' */ ' was found.\n", scanner->getLine());
								return false;
							}
							else
							{

								scanner->next(offset + 1);
							}
						}
						else
						{
							scanner->back();
							tokens.push_back(make_pair(DIV, scanner->index));
						}
			}
				break;
			case '*':
			{
						tokens.push_back(make_pair(MULT, scanner->index));
			}
				break;
			case '+':
			{
						tokens.push_back(make_pair(PLUS, scanner->index));
			}
				break;
			case '-':
			{
						if (scanner->next() == '>')
						{
							tokens.push_back(make_pair(SECTIONACCESSOR, scanner->index));
						}
						else
						{
							scanner->back();
							tokens.push_back(make_pair(MINUS, scanner->index));
						}
			}
				break;

			case '<':
			{
						if (scanner->next() == '=')
						{
							tokens.push_back(make_pair(LESSEROREQUAL, scanner->index));
						}
						else
						{
							scanner->back();
							tokens.push_back(make_pair(LESSER, scanner->index));
						}

			}
				break;
			case '>':
			{
						if (scanner->next() == '=')
						{
							tokens.push_back(make_pair(GREATEROREQUAL, scanner->index));
						}
						else
						{
							scanner->back();
							tokens.push_back(make_pair(GREATER, scanner->index));
						}
			}
				break;
			case '=':
			{
						tokens.push_back(make_pair(EQUAL, scanner->index));
			}
				break;
			default:
			{
					   Error("Invalid token!\n", scanner->getLine());
					   return false;
			}
			}
		}

		//////////////////////////////////////////////////////
	}
	tokens.push_back(make_pair(Tokens::END, 0));
	return true;
}