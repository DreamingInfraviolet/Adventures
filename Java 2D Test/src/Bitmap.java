
/**
 * RBGA Format.
 * @author Me
 *
 */

import java.awt.image.BufferedImage;
import java.awt.image.DataBufferByte;

import javax.imageio.*;

import java.io.File;
import java.io.IOException;

public class Bitmap
{
	private static byte s_shade;
	
	private int m_width, m_height;
	int m_pixelCount;
	private Pixel m_data [];
	
	public Bitmap(int width, int height)
	{
		m_height=height;
		m_width=width;
		m_pixelCount=m_width*m_height;
		m_data= new Pixel[m_pixelCount];
		for (int i = 0; i < m_data.length; ++i)
			m_data[i] = new Pixel();
	}
	
	public Bitmap(String path)
	{
		fromFile (path);
	}
	
	public void clear ()
	{
		for (Pixel px:m_data)
		{
			px.clear(s_shade);
		}
	}
	
	public void setPixel (int x, int y, byte r, byte g, byte b)
	{
		if (x<0||x>m_width||y<0||y>m_height) return;
		m_data[x+y*m_width].set(r, g, b);
	}
	public void setPixel(int x, int y, byte r, byte g, byte b, float a)
	{
		if (x<0||x>m_width||y<0||y>m_height) return;
		m_data[x+y*m_width].set(r, g, b, a);
	}
	
	public void setPixel (int x, int y, Pixel px)
	{
		if (x<0||x>m_width||y<0||y>m_height) return;
		m_data[x+y*m_width].set(px);
	}

	public Pixel getPixel(int x, int y)
	{
		return m_data[x+y*m_width];
	}
	
	public static void setShade(byte shade)
	{
		s_shade=shade;
	}
	
	public void copyToByteArrayBGR(byte[] dest)
	{
		for (int i = 0; i < m_data.length; ++i)
		{
			dest[i*3] = m_data[i].b;
			dest[i*3+1] = m_data[i].g;
			dest[i*3+2] = m_data[i].r;
		}
	}
	
	public void copyFromByteArrayBGR(byte[] source)
	{
		m_data = new Pixel [source.length/3];
		for (int i = 0; i < m_data.length; ++i)
			m_data[i] = new Pixel(source[i*3+2], source[i*3+1], source[i*3], (char)255);
	}

	public void setPixelRelative (float x, float y, float halfScreenw, float halfScreenh, byte r, byte g, byte b)
	{
		
		setPixelRelative(x,y, halfScreenw,halfScreenh,r,g,b,1.f);
	}
	
	public void setPixelRelative (float x, float y, float halfScreenw, float halfScreenh, byte r, byte g, byte b, float a)
	{
		x = Util.clamp((int)(x*halfScreenw+halfScreenw), 0, m_width-1);
		y = Util.clamp((int)(y*halfScreenh+halfScreenh), 0, m_height-1);
		
		m_data[(int)(x+y*m_width)].set(r,g,b,a);
	}
	
	//range [0,1]
	public Pixel getPixelRelative01 (float x, float y)
	{
		int absolutex = Util.clamp((int)(m_width*x), 0, m_width-1);
		int absolutey = Util.clamp((int)(m_height*y), 0, m_height-1);
		return m_data[absolutex+absolutey*m_width];

	}
	
	public int height() {return m_height;}
	public int width() {return m_width;}
	
	public void fromFile (String path)
	{
		BufferedImage imgIn = null;
		try
		{
			imgIn = ImageIO.read(new File(path));
		}
		catch (IOException e)
		{
			System.out.println ("Could not open image: " + e.getMessage());
			return;
		}
		byte data [] = ((DataBufferByte)(imgIn.getRaster().getDataBuffer())).getData();
		
		m_width = imgIn.getWidth();
		m_height = imgIn.getHeight();
		m_data = new Pixel[m_pixelCount];
		copyFromByteArrayBGR (data);
	}
	
	public void blitTo (Bitmap image, Rect sourceRect, Rect targetRect)
	{
		if (sourceRect==null)
			sourceRect = new Rect(0,0,image.width(), image.height());
		if (targetRect==null)
			targetRect= new Rect(0,0,m_width,m_height);
		
		
		float sx = (float)sourceRect.x/image.width();
		float sy;
		float defaultY = (float)sourceRect.y/image.height();

		float deltaSx = ((float)sourceRect.width/targetRect.width)/image.width();
		float deltaSy = ((float)sourceRect.height/targetRect.height)/image.height();
		
		int endX = targetRect.x+targetRect.width, endY=targetRect.y+targetRect.height;
		
		for (int tx = targetRect.x; tx < endX; ++tx)
		{
			sy = defaultY;
			for (int ty = targetRect.y; ty < endY; ++ty)
			{
				m_data[tx+ty*m_width].set(image.getPixelRelative01(sx,sy));
				
				sy+=deltaSy;
			}
			sx+=deltaSx;
		}
	}
	
	public void drawSelectionRectangle(Rect rect)
	{
		int posx=rect.x, posy=rect.y;
		
		for (int i = 0; i < rect.width; ++i)
		{
			for (int j = 0; j < rect.height; ++j)
			{
				int index = Math.min(posx+i+(posy+j)*m_width,m_pixelCount-1) ;
				m_data[index].g=0;
				m_data[index].b=0;
			}
		}
	}

	public void drawPlacementRectangle(Rect rect)
	{
		int posx=rect.x, posy=rect.y;
		
		for (int i = 0; i < rect.width; ++i)
		{
			for (int j = 0; j < rect.height; ++j)
			{
				int index = Math.min(posx+i+(posy+j)*m_width,m_pixelCount-1) ;
				m_data[index].g= Util.clamp((byte)(m_data[index].g+50), (byte)(-128), (byte)(127));
				m_data[index].r=0;
			}
		}
	}

}
