//This is a graveyard for broken or obsolete functions ;)


/*
Buggy version of character deletion code. G++ bug? Working
string version below.

void EraseChars (string& a, bool reverse = false, char c = ' ', ... )
{

//Deletes selected characters. If reverse == true, only keep characters.

int pos = 0;
string characters;

//make vector of chars
va_list arguments;
va_start (arguments, c);

for (int i = 0; i < c; i++)
 {
characters += va_arg (arguments, char);
 }
va_end (arguments);
////

if (!reverse)
{

for (int i = 0; i < characters.size(); i++)
{
pos = a.find (characters[i], pos);
if (pos != string::npos) a.erase (pos, 1);
}
}

else 
{
vector <int> ToKeep;

//Get positions of things to keep.
for (int i = 0; i < characters.size(); i++)
{
pos = a.find (characters[i], pos);
while (pos != string::npos) ToKeep.push_back (a[pos]);
}
//

//delete appropriate stuff
for (int i = 0; i < a.size(); i++)

{
for (int x = 0; x < characters.size(); x++) 
{
if (a[i] == characters[x]) {break; continue;}
}

//If none of the characters to keep:
a.erase (i,1);
}

}


}


//attempt at writing custom string finder. Works, but is slow.
inline int find (const string& str, const string toFind)
{
const int strLen = str.length();
const int toFindLen = toFind.length();
bool found = false;

for (int i = 0; i < strLen; i++)
{
for (int u = 0; u < toFindLen; u++)
{
if (str[i] != toFind[u]) break;
found = true;
}
if (found) {return i;}

}
return string::npos;

}


*/