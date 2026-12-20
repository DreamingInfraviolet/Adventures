
public class Util
{
	static float clamp (float x, float min, float max)
	{
		return (x<min) ? min : ((x>max) ? max : x);
	}
	static int clamp (int x, int min, int max)
	{
		return (x<min) ? min : ((x>max) ? max : x);
	}
	static byte clamp (byte x, byte min, byte max)
	{
		return (x<min) ? min : ((x>max) ? max : x); 
	}
}
