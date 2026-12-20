#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "MiscFunctionsDrak.h"
#include <random>
#include <iomanip>
#include <locale>
#include <sstream>
#include <time.h>

#define RESET {if (file.is_open()) file.close(); file.open ("options.let", ios::out | ios::trunc); file.close();}

using namespace std;
string stemp;
int input;
bool btemp;
bool saved = false;



int operate2 (int& a, int& b, char operator1, int max)
{
if (operator1 == '/' && b == 0) b++;


if (operator1 == '/')
{
int randOffset = 0;
while (a% b !=0)
{
srand ((unsigned)time(0)+rand()%(99+randOffset)+4); randOffset+=rand()%20;
a = rand ()%(max*10);
}

}


if (operator1 == '+') return a+b;
if (operator1 == '-') return a-b;
if (operator1 == '*') return a*b;
if (operator1 == '/') return a/b;

return -99997;
}

int operate3 (int& a, int& b, int& c, char operator1, char operator2, int max)
{
if (operator1 == '/' && b == 0) b++;
if (operator2 == '/' && c == 0) c++;


if (operator2 == '/')
{
int randOffset = 0;
while (b% c !=0)
{
srand ((unsigned)time(0)+rand()%(99+randOffset)+6); randOffset+=rand()%20;
b = rand ()%(max*10);
cout << b << ' ';
}

}


if (operator1 == '/')
{
int randOffset = 0;
while (a% b !=0)
{
srand ((unsigned)time(0)+rand()%(99+randOffset)+1); randOffset+=rand()%20;
a = rand ()%(max*10);
}

}




if (operator1 == '+' && operator2 == '+') return a+b+c;
if (operator1 == '-' && operator2 == '+') return a-b+c;
if (operator1 == '*' && operator2 == '+') return a*b+c;
if (operator1 == '/' && operator2 == '+') return a/b+c;

if (operator1 == '+' && operator2 == '-') return a+b-c;
if (operator1 == '-' && operator2 == '-') return a-b-c;
if (operator1 == '*' && operator2 == '-') return a*b-c;
if (operator1 == '/' && operator2 == '-') return a/b-c;

if (operator1 == '+' && operator2 == '*') return a+b*c;
if (operator1 == '-' && operator2 == '*') return a-b*c;
if (operator1 == '*' && operator2 == '*') return a*b*c;
if (operator1 == '/' && operator2 == '*') return a/b*c;

if (operator1 == '+' && operator2 == '/') return a+b/c;
if (operator1 == '-' && operator2 == '/') return a-b/c;
if (operator1 == '*' && operator2 == '/') return a*b/c;
if (operator1 == '/' && operator2 == '/') return a/b/c;

return -99998;
}

int operate4 (int& a, int& b, int& c, int& d, char operator1, char operator2, char operator3, int max)
{
if (operator1 == '/' && b == 0) b++;
if (operator2 == '/' && c == 0) c++;
if (operator3 == '/' && d == 0) d++;




if (operator3 == '/')
{
int randOffset = 0;
while (c% d !=0)
{
srand ((unsigned)time(0)+rand()%(99+randOffset)+1); randOffset+=rand()%20;
c = rand ()%(max*10);
}

}


if (operator2 == '/')
{
int randOffset = 0;
while (b% c !=0)
{
srand ((unsigned)time(0)+rand()%(99+randOffset)+2); randOffset+=rand()%20;
b = rand ()%(max*10);
}

}


if (operator1 == '/')
{
int randOffset = 0;
while (a% b !=0)
{
srand ((unsigned)time(0)+rand()%(99+randOffset)+3); randOffset+=rand()%20;
a = rand ()%(max*10);
}

}









if (operator1 == '+' && operator2 == '+' && operator3 == '+') return a+b+c+d;
if (operator1 == '-' && operator2 == '+' && operator3 == '+') return a-b+c+d;
if (operator1 == '*' && operator2 == '+' && operator3 == '+') return a*b+c+d;
if (operator1 == '/' && operator2 == '+' && operator3 == '+') return a/b+c+d;


if (operator1 == '+' && operator2 == '-' && operator3 == '+') return a+b-c+d;
if (operator1 == '-' && operator2 == '-' && operator3 == '+') return a-b-c+d;
if (operator1 == '*' && operator2 == '-' && operator3 == '+') return a*b-c+d;
if (operator1 == '/' && operator2 == '-' && operator3 == '+') return a/b-c+d;

if (operator1 == '+' && operator2 == '*' && operator3 == '+') return a+b*c+d;
if (operator1 == '-' && operator2 == '*' && operator3 == '+') return a-b*c+d;
if (operator1 == '*' && operator2 == '*' && operator3 == '+') return a*b*c+d;
if (operator1 == '/' && operator2 == '*' && operator3 == '+') return a/b*c+d;


if (operator1 == '+' && operator2 == '/' && operator3 == '+') return a+b/c+d;
if (operator1 == '-' && operator2 == '/' && operator3 == '+') return a-b/c+d;
if (operator1 == '*' && operator2 == '/' && operator3 == '+') return a*b/c+d;
if (operator1 == '/' && operator2 == '/' && operator3 == '+') return a/b/c+d;



if (operator1 == '+' && operator2 == '+' && operator3 == '-') return a+b+c-d;
if (operator1 == '-' && operator2 == '+' && operator3 == '-') return a-b+c-d;
if (operator1 == '*' && operator2 == '+' && operator3 == '-') return a*b+c-d;
if (operator1 == '/' && operator2 == '+' && operator3 == '-') return a/b+c-d;

if (operator1 == '+' && operator2 == '-' && operator3 == '-') return a+b-c-d;
if (operator1 == '-' && operator2 == '-' && operator3 == '-') return a-b-c-d;
if (operator1 == '*' && operator2 == '-' && operator3 == '-') return a*b-c-d;
if (operator1 == '/' && operator2 == '-' && operator3 == '-') return a/b-c-d;

if (operator1 == '+' && operator2 == '*' && operator3 == '-') return a+b*c-d;
if (operator1 == '-' && operator2 == '*' && operator3 == '-') return a-b*c-d;
if (operator1 == '*' && operator2 == '*' && operator3 == '-') return a*b*c-d;
if (operator1 == '/' && operator2 == '*' && operator3 == '-') return a/b*c-d;

if (operator1 == '+' && operator2 == '/' && operator3 == '-') return a+b/c-d;
if (operator1 == '-' && operator2 == '/' && operator3 == '-') return a-b/c-d;
if (operator1 == '*' && operator2 == '/' && operator3 == '-') return a*b/c-d;
if (operator1 == '/' && operator2 == '/' && operator3 == '-') return a/b/c-d;



if (operator1 == '+' && operator2 == '+' && operator3 == '*') return a+b+c*d;
if (operator1 == '-' && operator2 == '+' && operator3 == '*') return a-b+c*d;
if (operator1 == '*' && operator2 == '+' && operator3 == '*') return a*b+c*d;
if (operator1 == '/' && operator2 == '+' && operator3 == '*') return a/b+c*d;

if (operator1 == '+' && operator2 == '-' && operator3 == '*') return a+b-c*d;
if (operator1 == '-' && operator2 == '-' && operator3 == '*') return a-b-c*d;
if (operator1 == '*' && operator2 == '-' && operator3 == '*') return a*b-c*d;
if (operator1 == '/' && operator2 == '-' && operator3 == '*') return a/b-c*d;

if (operator1 == '+' && operator2 == '*' && operator3 == '*') return a+b*c*d;
if (operator1 == '-' && operator2 == '*' && operator3 == '*') return a-b*c*d;
if (operator1 == '*' && operator2 == '*' && operator3 == '*') return a*b*c*d;
if (operator1 == '/' && operator2 == '*' && operator3 == '*') return a/b*c*d;

if (operator1 == '+' && operator2 == '/' && operator3 == '*') return a+b/c*d;
if (operator1 == '-' && operator2 == '/' && operator3 == '*') return a-b/c*d;
if (operator1 == '*' && operator2 == '/' && operator3 == '*') return a*b/c*d;
if (operator1 == '/' && operator2 == '/' && operator3 == '*') return a/b/c*d;



if (operator1 == '+' && operator2 == '+' && operator3 == '/') return a+b+c/d;
if (operator1 == '-' && operator2 == '+' && operator3 == '/') return a-b+c/d;
if (operator1 == '*' && operator2 == '+' && operator3 == '/') return a*b+c/d;
if (operator1 == '/' && operator2 == '+' && operator3 == '/') return a/b+c/d;

if (operator1 == '+' && operator2 == '-' && operator3 == '/') return a+b-c/d;
if (operator1 == '-' && operator2 == '-' && operator3 == '/') return a-b-c/d;
if (operator1 == '*' && operator2 == '-' && operator3 == '/') return a*b-c/d;
if (operator1 == '/' && operator2 == '-' && operator3 == '/') return a/b-c/d;

if (operator1 == '+' && operator2 == '*' && operator3 == '/') return a+b*c/d;
if (operator1 == '-' && operator2 == '*' && operator3 == '/') return a-b*c/d;
if (operator1 == '*' && operator2 == '*' && operator3 == '/') return a*b*c/d;
if (operator1 == '/' && operator2 == '*' && operator3 == '/') return a/b*c/d;

if (operator1 == '+' && operator2 == '/' && operator3 == '/') return a+b/c/d;
if (operator1 == '-' && operator2 == '/' && operator3 == '/') return a-b/c/d;
if (operator1 == '*' && operator2 == '/' && operator3 == '/') return a*b/c/d;
if (operator1 == '/' && operator2 == '/' && operator3 == '/') return a/b/c/d;

return -99999;
}


int main ()
{
//main start to avoid using loop
restart:


btemp = false;

 //here to retry opening the file
beginning:

fstream file ("options.let", ios::in | ios::out);
//RESET; //reset file

if (!file) {

//Try to create it and retry. If still doesnt work, quit.
if (btemp == false) {
cout << "Couldn't open options.let. Creating it and retrying :3\n\n";
btemp = true;
file.close();
file.open("options.let", ios::out);
file.close();
goto beginning;}

else {ErrorMessage ("Could not open/create options.let ;.;"); return 0;}
            }

file.close();
//Done preparing file.


string operators;
int maxNumber;

//Get operators if not in file
file.open ("options.let", ios::in);
if (!file) {ErrorMessage ("Error using the file O.O Restarting.\n\n"); goto restart;}
getline (file, stemp);
file.close();
if (stemp.size() == 0)
{
cout << "Please write the operators you wish to be tested on :3\n(possible operators: +, -, *, /)\nExample: \"-+*\"\n\n: ";

cin >> operators;
EraseChars (operators, true, "+-*/");
DeleteDuplicates (operators);

cout << "Up to what number should the questions be?\n(e.g. if you choose 10, the biggest question type you might receive would be 10*10*10+10)\n\n(NOTE: if the answer is not a whole number, round to the neareat integer\n\n: ";
cin >> maxNumber;
cout << "\n\n";

cout << "\n\nWould you like to save this selection? \nYou can delete options.let to reset the settings. \n(I implemented an automatic deletion feature, but it wouldnt be efficient to use in this >.>)\n\ny/n\n";
//if so, save choices.
input = GetInput ("y", "n");
file.open ("options.let", ios::out);
if (!file) {ErrorMessage ("Error using the file O.O Restarting.\n\n"); goto restart;}

//Save:
if (input == 1) 
{file << operators << '\n' << maxNumber;}
file.close();
}

//Load:
else {
operators = stemp;
file.open ("options.let", ios::in);
if (!file) {ErrorMessage ("Error using the file O.O Restarting.\n\n"); goto restart;}
getline (file, stemp);
getline (file, stemp);
file.close();
istringstream(stemp) >> maxNumber;
}


//Got operators and stuff :3

bool divide = false, multiply = false, add = false, subtract = false;
for (int i = 0; i < operators.size(); i++)
{
if (operators[i] == '*') multiply = true;
else if (operators[i] == '/') divide = true;
else if (operators[i] == '+') add = true;
else if (operators[i] == '-') subtract = true;
}


//Got the operators done, and the max value :3


again:


cout << "How many questions would you like to ask?\n\n: ";
int noOfQuestions, totalQuestions;
cin >> noOfQuestions;
totalQuestions = noOfQuestions;
cout << "\n\n";

int randOffset = 0;
int score = 0;
int answer;
int num1, num2, num3, num4, result;
int op1 = -1, op2 = -1, op3 = -1;
int numChances;
bool useNum3, useNum4, correct;

//Main question loop c:
for (int question = 0; question < noOfQuestions; question++)
{
//Determine how many numbers.
srand ((unsigned)time (0) + randOffset); randOffset +=rand()%20+9;
numChances = 1 + rand() % 100;
useNum3 = false; useNum4 = false;
if (numChances >=75) useNum3 = true;
if (numChances >=50) useNum4 = true;
//

//Determine random operators.
srand ((unsigned) time (0) + randOffset); randOffset+=rand()%20*2;
op1 = rand() % (int)operators.size();
srand ((unsigned) time (0) + randOffset); randOffset+=rand()%20+1;
if (useNum3)
{
srand ((unsigned) time (0) + randOffset); randOffset+=rand()%20-2;
op2 = rand() % (int)operators.size();
}

if (useNum4)
{
srand ((unsigned) time (0) + randOffset); randOffset+=rand()%20+8;
op3 = rand() % (int)operators.size();
}




do
{
//Determine number values.
srand ((unsigned) time (0) + randOffset); randOffset+=rand()%20;
num1 = 1 + rand() % maxNumber+2;
srand ((unsigned) time (0) + randOffset); randOffset+=rand()%20;
num2 = 1 + rand() % maxNumber+3;
srand ((unsigned) time (0) + randOffset); randOffset+=rand()%20;
num3 = 1 + rand() % maxNumber+4;
srand ((unsigned) time (0) + randOffset); randOffset+=rand()%20+6;
num4 = 1 + rand() % maxNumber;

//
}

while ((operators[op1] == '/' && (num1%num2 !=0 || num1==num2)) || (operators[op2] == '/' && (num2%num3 !=0 || num2==num3)) || (operators[op3] == '/' && (num3%num4 !=0 || num3 == num4))); //check to ensure divisibility


//Get answer and fix if 0 division.
if (useNum4) result = operate4 (num1,num2,num3,num4, operators[op1], operators[op2], operators[op3], maxNumber);
else if (useNum3) result = operate3 (num1,num2,num3, operators[op1], operators[op2], maxNumber);
else result = operate2 (num1, num2, operators[op1], maxNumber);


//Print question.
if (useNum4) cout << num1 << ' ' << operators[op1] << ' ' << num2 <<' ' << operators[op2] << ' ' << num3 << ' ' << operators[op3] << ' ' << num4 <<"= ";
else if (useNum3) cout << num1 << ' ' << operators[op1] << ' ' << num2 <<' ' << operators[op2] << ' ' << num3  <<"= ";
else cout << num1 << ' ' << operators[op1] << ' ' << num2 <<"= ";

while (true)
{
do
{cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.clear();  cin >> answer;} while (!cin);
cout << "\n\n";
if (answer != result)
{correct = false;
cout << "Wrong answer! Try again.\n\n";
}
else break;
}

cout << "Correct!\n\n";

if (correct) {score++; correct = true;}

op1 = 0; op2 = 0; op3 = 0;
}


cout << "\n\nDone! Your score is: " << score << " (" <<((double) score / (double)totalQuestions  * 100) << "%)\n\nRetry? y/n: ";

input = GetInput ("y", "n");
if (input == 1) goto again;
else return 0;
}