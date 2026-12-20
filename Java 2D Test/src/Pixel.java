
public class Pixel
{
	public byte r,g,b;
	float a;
	
	public Pixel()
	{
		r=0;
		g=0;
		b=0;
		a=1;
	}
	public Pixel(byte r, byte g, byte b, float a)
	{
		this.r=r;
		this.g=g;
		this.b=b;
		this.a=a;
	}
	
	public void set(byte r, byte g, byte b)
	{
		this.r=r;
		this.g=g;
		this.b=b;
		this.a=1.f;
	}
	
	public void set(byte r, byte g, byte b, float a)
	{
		this.r=r;
		this.g=g;
		this.b=b;
		this.a=a;
	}
	
	public void set(Pixel px)
	{
		this.r=px.r;
		this.g=px.g;
		this.b=px.b;
		this.a=px.a;
	}
	
	public void clear(byte colour)
	{
		this.r=colour;
		this.g=colour;
		this.b=colour;
		this.a=1;
	}
	

}
