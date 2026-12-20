
public class Rect
{
int x,y;
int width,height;

public Rect(){}
public Rect(int x, int y, int width, int height)
{
	this.x=x;
	this.y=y;
	this.width=width;
	this.height=height;
}

public void set (Rect rect)
{
	x=rect.x;
	y=rect.y;
	width=rect.width;
	height=rect.height;
}

public void set (int x, int y, int width, int height)
{
	this.x=x;
	this.y=y;
	this.width=width;
	this.height=height;
}
}
