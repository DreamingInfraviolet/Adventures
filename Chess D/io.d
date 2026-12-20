module io;
import std.stdio;

void InformOut (string message)
{
writeln(":- " ~ message);
}

void ErrorOut (string message)
{
writeln("Error: " ~ message);
}

void warningOut (string message)
{
writeln("Warning: " ~ message);
}