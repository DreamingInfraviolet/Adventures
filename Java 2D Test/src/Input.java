
import java.awt.event.KeyEvent;
import java.awt.event.KeyListener;
import java.awt.event.MouseEvent;
import java.awt.event.MouseListener;
import java.awt.MouseInfo;
import java.awt.Point;


public class Input implements KeyListener, MouseListener
{
	Display m_display;
	
	Input() {}
	
	public void setDisplay(Display display) {m_display=display;} //must do!
	
	@Override
	public void keyTyped(KeyEvent e) {
	}

	@Override
	public void keyPressed(KeyEvent e) {
		{
			switch (e.getKeyCode())
			{
			case KeyEvent.VK_D:
			{
				switch (GameState.gameStateClass.presentState())
				{
				case GameState.Type.TILESET:
					GameState.gameStateClass.setPresentState(GameState.Type.GAME);
					break;
				case GameState.Type.GAME:
					GameState.gameStateClass.setPresentState(GameState.Type.TILESET);
					break;
				}
				
			}
				break;
			}
		}
		
	}

	@Override
	public void keyReleased(KeyEvent e) {

	}

	@Override
	public void mouseClicked(MouseEvent arg0) {
		switch (GameState.gameStateClass.presentState())
		{
		case GameState.Type.MENU:
		{
			break;
		}
			
		case GameState.Type.GAME:
		{
			GameState.gameStateClass.tileset().placeTileToPos();
			break;
		}
		
		case GameState.Type.TILESET:
		{
			GameState.gameStateClass.tileset().setSelectedTileFromPos();
			break;
		}
		}
	}

	@Override
	public void mouseEntered(MouseEvent arg0) {
		// TODO Auto-generated method stub
		
	}

	@Override
	public void mouseExited(MouseEvent arg0) {
		// TODO Auto-generated method stub
		
	}

	@Override
	public void mousePressed(MouseEvent arg0) {
		// TODO Auto-generated method stub
		
	}

	@Override
	public void mouseReleased(MouseEvent arg0) {
		// TODO Auto-generated method stub
		
	}

public Point getMousePos()
{
	Point mousePos = MouseInfo.getPointerInfo().getLocation();
	Point screenPos = m_display.getLocationOnScreen();
	
	mousePos.x-=screenPos.x;
	mousePos.y-=screenPos.y;
	
	return mousePos;
}

}
