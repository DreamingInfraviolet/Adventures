import std.stdio;
import display;
import filesystem;


void main() 
{ 
    

	int width = 900;
	int height = 700;

	Display display = new Display();
	display.initialise(width,height);

	VertexData data = loadObject("ActualCube1x1.vmf");

	writeln (loadString("test.txt"));

	while (display.run)
	{
		display.frame();
	}
	
	

	display.shutdown();
	
	
	

}
