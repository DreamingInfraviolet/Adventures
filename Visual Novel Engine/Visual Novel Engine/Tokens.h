#pragma once
typedef unsigned char Token;

namespace Tokens
{
	const Token IF = 0;
	const Token ELSE = 1;
	const Token NAME = 2;
	const Token QUOTE = 3;
	const Token SECTIONACCESSOR = 4;
	const Token OPENPAR = 5;
	const Token CLOSEPAR = 6;
	const Token SECTION = 7;
	const Token TRUE = 8;
	const Token FALSE = 9;
	const Token PERIOD = 10;
	const Token COMMA = 11;
	const Token COLON = 12;
	const Token SEMICOLON = 13;
	const Token CHOICE = 14;
	const Token SCENE = 15;
	const Token IMAGE = 16;
	const Token GOTO = 17;
	const Token MENU = 18;
	const Token NEW = 19;
	const Token LESSER = 20;
	const Token GREATER = 21;
	const Token EQUAL = 22;
	const Token LESSEROREQUAL = 23;
	const Token GREATEROREQUAL = 24;
	const Token AND = 25;
	const Token OR = 26;
	const Token POW = 27;
	const Token DIV = 28;
	const Token MULT = 29;
	const Token PLUS = 30;
	const Token MINUS = 31;
	const Token MOD = 32;
	const Token NOT = 33;
	const Token END = 34;
	const Token UNDEF = 35;
	const Token NUMBER = 36;
	const Token FUNCTION = 37;
	const Token OPENSEC = 38;
	const Token CLOSESEC = 39;
	const Token GLOBALDIRECTIVE = 40;
	const Token THEN = 41;
	//Not used in lexer:
	const Token EXPRESSION = 45;
}