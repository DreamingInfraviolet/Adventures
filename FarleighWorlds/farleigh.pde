void drawSea()
{
  println("Drawing sea");
  for (int x = 0; x < width; ++x)
  {
    for (int y = 0; y < height; ++y)
    {
      float scaleFactor = 0.01f;
      set(x, y, color(0, 0, noise(x * scaleFactor, (y + 200) * scaleFactor) * 255));
    }
  }
  println("done");
}

void drawLand()
{
  println("Drawing land");
  for (int x = 0; x < width; ++x)
  {
    for (int y = 0; y < height; ++y)
    {
      if (waterHeight < get(x, y))
      {
        set(x, y, white);
      }
    }
  }
  println("done");
}

void setup()
{
  size(800,800);
  background(150);
  drawSea();
  loadPixels();
  drawLand();
  noLoop();
}

void draw()
{

}