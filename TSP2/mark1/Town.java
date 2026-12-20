public class Town 
{
	private final String name;
	private final double x;
	private final double y;
	
	public Town(String name, double x, double y)
	{
		this.name = name;
		this.x = x;
		this.y = y;
	}
	
	public String getname()
	{
		return this.name;
	}
	public double getx()
	{
		return this.x;
	}
	public double gety()
	{
		return this.y;
	}
}
