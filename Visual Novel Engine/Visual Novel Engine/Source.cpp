#include <iostream>
#include <string>
#include <vector>

#include <time.h>
#include <sstream>
#include <map>
#include <set>

#include "Scanner.h"
#include "Lexer.h"
#include "Parser.h"
#include "Expression.h"
#include "GameState.h"

using namespace std;

#define START_TIMER cout.precision(5); const clock_t begin_time = clock();
#define END_TIMER std::cout << float(clock() - begin_time) / CLOCKS_PER_SEC<<"\n";


int main()
{

	using namespace Tokens;

	GameState state;
	Parser pars;
	pars.loadFile("test.txt");
	pars.setGameState(state);

	cin.get();
}

/*
To do:
Implement #include searches into scanner.


scene beginning: image "Test";
{

}


*/