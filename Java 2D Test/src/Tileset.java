import java.awt.Point;


public class Tileset
{
	private Bitmap m_tileset;
private int m_xCountResolution, m_yCountResolution; //number of tiles in image
private int m_xTiles, m_yTiles; //Number of tiles in scene
private int m_tiles [][];

private int m_cursorTilePosXSelect, m_cursorTilePosYSelect; //for tile selection
private int m_cursorTilePosXPlace, m_cursorTilePosYPlace; //for tile selection
private int m_selectedTile;


public Tileset(int width, int height, int xTiles, int yTiles)
{
	m_xTiles=xTiles;
	m_yTiles=yTiles;
	m_tiles = new int [m_xTiles][m_yTiles];
	m_selectedTile=0;
}

public void load (String path, int xCount, int yCount)
{
	m_tileset = new Bitmap(path);
	if (m_tileset==null) return;
	m_xCountResolution=xCount;
	m_yCountResolution=yCount;
}

public void drawToTarget (Bitmap target)
{
	Rect sourceRect = new Rect();
	Rect targetRect = new Rect();
	
	int xDstDelta = (target.width()/m_xTiles);
	int yDstDelta = (target.height()/m_yTiles);
	
	for (int yDst=0; yDst < m_yTiles; ++yDst)
	{
		for (int xDst = 0; xDst < m_xTiles; ++xDst)
		{
			int thisTile = m_tiles[xDst][yDst];

			//Convert to tile space:
			int ySrc = thisTile/m_xCountResolution;
			int xSrc = thisTile - (ySrc)*m_xCountResolution; //mod
			
			//Convert to pixel space:
			ySrc*=(m_tileset.width()/m_yCountResolution);
			xSrc*=(m_tileset.height()/m_xCountResolution);
			
			sourceRect.set(xSrc, ySrc, m_tileset.width() /m_xCountResolution,
					 					m_tileset.height()/m_yCountResolution);
			
			
			targetRect.set(xDst*xDstDelta, yDst*yDstDelta, xDstDelta,  yDstDelta);
			
			
			target.blitTo(m_tileset, sourceRect, targetRect);
		}
	}
}

public Bitmap tileset() {return m_tileset;}
public int cursorTilePosXSelect() {return m_cursorTilePosXSelect;}
public int cursorTilePosYSelect() {return m_cursorTilePosYSelect;}
public int selectedTile() {return m_selectedTile;}

public void setSelectedTileFromPos ()
{
	m_selectedTile=m_cursorTilePosXSelect+m_xCountResolution*m_cursorTilePosYSelect;
	System.out.println (m_selectedTile);
}

public void placeTileToPos ()
{
	m_tiles[m_cursorTilePosXPlace][m_cursorTilePosYPlace] = m_selectedTile;
}

public void handleTileSelection(Bitmap target, Point mousePos)
{
	int wOverX = target.width()/m_xCountResolution;
	int hOverY = target.height()/m_yCountResolution;
	m_cursorTilePosXSelect = (mousePos.x/wOverX);
	m_cursorTilePosYSelect = (mousePos.y/hOverY);

	
	target.drawSelectionRectangle(new Rect(m_cursorTilePosXSelect*wOverX, m_cursorTilePosYSelect*hOverY,
			target.width()/m_xCountResolution,target.height()/m_yCountResolution));
}

public void handleTilePlacement(Bitmap target, Point mousePos)
{
	int wOverX = target.width()/m_xTiles;
	int hOverY = target.height()/m_yTiles;
	m_cursorTilePosXPlace = (mousePos.x/wOverX);
	m_cursorTilePosYPlace = (mousePos.y/hOverY);
	
	
	target.drawPlacementRectangle(new Rect(m_cursorTilePosXPlace*wOverX, m_cursorTilePosYPlace*hOverY,
			target.width()/m_xTiles,target.height()/m_yTiles));
}

}