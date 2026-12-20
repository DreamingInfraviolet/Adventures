#include <iostream>

class MemoryField
{
char* memory;
unsigned size;

public:

void reserve (unsigned extraSize)
{
if (size == 0)
{
memory = new char [extraSize];
size = extraSize;
}

else
{
size+= extraSize;
char* newMem = new char [size];
strcpy (newMem, memory);
delete [] memory;
memory = newMem;
}
}


};
int main ()
{
char* yo;
while (true) yo = new char;
std::cout << *yo;
}