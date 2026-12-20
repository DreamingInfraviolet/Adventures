
public class GameState
{
	public static GameState gameStateClass;
	
	static class Type
	{
		static final public int MENU = 0;
		static final public int GAME = 1;
		static final public int TILESET = 2;
	}
	
	private int m_presentState;
	private Tileset m_tileset;
	
	GameState (Tileset tileset)
	{
		gameStateClass=this;
		m_presentState = Type.GAME;
		m_tileset = tileset;
	}
	
	public int presentState() {return m_presentState;}
	public void setPresentState(int s) {m_presentState=s;}
	public Tileset tileset () {return m_tileset;}
}
