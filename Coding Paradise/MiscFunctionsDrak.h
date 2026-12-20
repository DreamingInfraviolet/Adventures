#pragma once

#include <vector>
#include <string>
#include <iostream>
#include <cstdarg>

using namespace std;

inline void eraseChars (string& a, bool reverse = false, string characters = "")
{

//Deletes selected characters. If reverse == true, only keep characters.

int pos = 0;

if (!reverse)
{

for (unsigned int i = 0; i < characters.length(); i++)
{
while (true)
{
pos = a.find (characters[i], pos);
if (pos != string::npos) a.erase (pos, 1);
else break;
}

pos = 0; //reset for next char

}
}

else
{
//delete appropriate stuff

unsigned int i = 0;
int lastpos = 0;

while (i < a.length())
{
int wut = a.length();
bool keep = false;
for (unsigned int x = 0; x < characters.length(); x++) 
{
if (a[i] == characters[x]) {keep = true;}

}

if (!keep)
{a.erase (i,1);
i = lastpos;}
else {
lastpos = i;
i++;
}

}

}


}



void ErrorMessage (string message)
{
cout << "\n\n\n" << message << "\n\n";
cin.get();
}



int GetInput (string a = "", string b ="", string c = "", string d = "")
{
string input;

while (true)
{
cin >> input;
input[0] = tolower(input[0]);
for (unsigned int i = 1; i < (input.length()); i ++) {input[i] = tolower (input [i]);}

if (a != "" && input == a) {return 1;}
if (b != "" && input == b) {return 2;}
if (c != "" && input == c) {return 3;}
if (d != "" && input == d) {return 4;}

}
}


template <class T>
void DeleteDuplicates (T& list)
{
unsigned int LastPos = 0;

for (unsigned int i = 0; i < list.size(); i++)
{

for (unsigned int x = i; x < list.size(); x++)
{
 if ((list[i] == list[x]) && (i != x))
 {
 list.erase(x,1);
 i = LastPos;
break;
 }
}
LastPos = i;
}

}


template <class t>
void iround (t& number)
{
number =  (int(number) > (number - 0.5)) ? int(number):int(number++);
}

template <class T>
int min (T a, ...)
{
va_list values;

va_start (values, a);

T prevNumber;
T currentNumber;

prevNumber = va_arg (values, T);
for (int i = 0; i < a; i++)
{
currentNumber = va_arg (values, T);
if (prevNumber > currentNumber) prevNumber = currentNumber;
}
va_end(values);
return prevNumber;
}


template <class T>
int max (T a, ...)
{
va_list values;

va_start (values, a);

T prevNumber;
T currentNumber;

prevNumber = va_arg (values, T);
for (int i = 0; i < a; i++)
{
currentNumber = va_arg (values, T);
if (prevNumber < currentNumber) prevNumber = currentNumber;
}
va_end(values);
return prevNumber;
}


template <class T>
int avg (T a, ...)
{
va_list values;

va_start (values, a);

T total = 0;
int count = 0;

for (int i = 0; i < a; i++)
{
count ++;
total += va_arg (values, T);
}
va_end(values);
return ((double)total / double (count));
}


void toLowerCase_void (string& text)
{
for (int i = 0; i < text.length(); i++)
{
text[i] = tolower (text[i]);
}
if (text[text.length()-1] != '\0') text += '\0';
}

string toLowerCase (string text)
{
for (int i = 0; i < text.length(); i++)
{
text[i] = tolower (text[i]);
}
if (text[text.length()-1] != '\0') text += '\0';

return text;
}

//. = same, (a,b) = difference
void debugStringCompare (const string& s1, const string& s2)
{
unsigned maxLength = (s1.length()>s2.length())? s1.length():s2.length();

for (unsigned i = 0; i < maxLength; i++)
{
if (s1.length() >=i && s2.length() >=i)
{
if (s1[i]==s2[i]) cout << '.';
else cout << '('<<s1[i]<<','<<s2[i]<<')';
}

else if (s1.length()<i) cout << "*s2*" << s2[i];
else cout << "*s1*" << s1[i];
}

cout << "\nSizes: s1: "<< s1.length() << "   s2: " << s2.length();
cout << "\ns1 is ";
if (s1[s1.length()-1] == '\0') cout << "null terminated.";
else cout <<"Not null terminated.";
cout << "\ns2 is ";
if (s2[s2.length()-1] == '\0') cout << "null terminated.";
else cout <<"Not null terminated.";
}