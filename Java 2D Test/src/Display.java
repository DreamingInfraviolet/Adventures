import java.awt.Canvas;

import javax.swing.JFrame;

import java.awt.Dimension;
import java.awt.Graphics;
import java.awt.event.KeyListener;
import java.awt.event.MouseListener;
import java.awt.image.BufferedImage;
import java.awt.image.BufferStrategy;
import java.awt.image.DataBufferByte;

public class Display extends Canvas
{
	private static final long serialVersionUID = 1L;
	
	private final JFrame m_frame;
	private final Bitmap m_framebuffer;
	private final BufferedImage m_displayImage;
	private final byte [] m_displayComponents;
	private final BufferStrategy m_bufferStrategy;
	private final Graphics m_graphics;
	
	private float m_halfScreenwf;
	private float m_halfScreenhf;
	
	public Display(int width, int height, String title, Input input)
	{
		Dimension size = new Dimension (width,height);
		
		m_halfScreenwf=(float)width/2.f;
		m_halfScreenhf=(float)height/2.f;
		
		setPreferredSize(size);
		setMinimumSize(size);
		setMaximumSize(size);
		
		m_framebuffer = new Bitmap(width,height);
		m_displayImage = new BufferedImage(width,height,BufferedImage.TYPE_3BYTE_BGR);
		m_displayComponents = ((DataBufferByte)(m_displayImage.getRaster().getDataBuffer())).getData();
		
		Bitmap.setShade((byte)0);
		
		
		m_frame = new JFrame();
		m_frame.add(this);
		m_frame.pack();
		m_frame.setResizable(false);
		m_frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
		m_frame.setLocationRelativeTo(null);
		m_frame.setTitle(title);
		m_frame.setVisible(true);
		
		addKeyListener((KeyListener)input);
		addMouseListener((MouseListener)input);
		setFocusable(true);
		
		createBufferStrategy(1);
		m_bufferStrategy = getBufferStrategy();
		m_graphics = m_bufferStrategy.getDrawGraphics();
	}
	
	public void clear()
	{
		m_framebuffer.clear();
	}
	
	public void flip()
	{
		m_framebuffer.copyToByteArrayBGR(m_displayComponents);
		m_graphics.drawImage(m_displayImage,0,0, m_framebuffer.width(), m_framebuffer.height(), null);
		m_bufferStrategy.show();
	}
	
	public void setPixel (int x, int y, byte r, byte g, byte b)
	{
		m_framebuffer.setPixel(x, y, r, g, b);
	}
	public void setPixel(int x, int y, byte r, byte g, byte b, float a)
	{
		m_framebuffer.setPixel(x, y, r, g, b, a);
	}
	
	public void setPixelRelative (float x, float y, byte r, byte g, byte b, float a)
	{
		m_framebuffer.setPixelRelative(x,y, m_halfScreenwf,m_halfScreenhf,r,g,b,a);
	}
	public void setPixelRelative (float x, float y, byte r, byte g, byte b)
	{
		m_framebuffer.setPixelRelative(x,y, m_halfScreenwf,m_halfScreenhf,r,g,b);
	}

	public void draw (Bitmap img)
	{
		m_framebuffer.blitTo (img,null,null);
	}
	
	public Bitmap framebuffer() {return m_framebuffer;}
}