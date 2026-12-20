import java.awt.Point;


public class Source
{
		public static void main (String args [])
		{
			int screenWidth=800, screenHeight=608;
			Tileset tileset = new Tileset(screenWidth,screenHeight,18,14	);
			GameState gameState = new GameState(tileset);
			Input input=new Input(); //initialised in Display
			Display display = new Display(screenWidth,screenHeight, "Test Window", input);
			input.setDisplay(display);
			
			
			boolean run = true;
			
			long previousTime = System.currentTimeMillis();

			
			tileset.load("tileset.jpg", 16, 16);
			
			int fpsPrintControl=0;
			
			while (run)
			{
			long currentTime = System.currentTimeMillis();
			float delta = currentTime-previousTime;
			previousTime = currentTime;
			
			display.clear();
			Point mousePos = input.getMousePos();

			//////////////////////////////////////////////////////////////////
			switch (gameState.presentState())
			{
				case GameState.Type.MENU:
				{
					break;
				}
					
				case GameState.Type.GAME:
				{
					tileset.drawToTarget(display.framebuffer());
					if (mousePos.x>0&&mousePos.x<screenWidth&&mousePos.y>0&&mousePos.y<screenHeight)
					{
						tileset.handleTilePlacement(display.framebuffer(), mousePos);
					}
				}
					break;
					
				case GameState.Type.TILESET:
				{
					display.draw(tileset.tileset());
					if (mousePos.x>0&&mousePos.x<screenWidth&&mousePos.y>0&&mousePos.y<screenHeight)
					{
						tileset.handleTileSelection(display.framebuffer(), mousePos);
					}
					break;
				}
					
			}
			//////////////////////////////////////////////////////////////////
			
			
			
			if (fpsPrintControl==55)
			{
			//	System.out.println((1.0/delta)*1000.0);
				fpsPrintControl=0;
			}
			else
				++fpsPrintControl;
			
			display.flip();
		}
	}

}