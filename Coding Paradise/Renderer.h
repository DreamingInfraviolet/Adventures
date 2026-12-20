


void DrawVertex (vertex2D Vertex, Uint8 r, Uint8 g, Uint8 b, int size = 2)
{
int start_x = Vertex.x - size;
if (start_x < 0) start_x = 0;
else if (start_x > SCREEN_WIDTH)  start_x = SCREEN_WIDTH;

int start_y = Vertex.y - size;
if (start_y  < 0) start_y = 0;
else if (start_y > SCREEN_HEIGHT)  start_y = SCREEN_HEIGHT;

int end_x = Vertex.x + size;
if (end_x < 0) end_x = 0;
else if (end_x > SCREEN_WIDTH)  end_x = SCREEN_WIDTH;

int end_y = Vertex.y + size;
if (end_y  < 0) end_y = 0;
else if (end_y > SCREEN_WIDTH)  end_y = SCREEN_HEIGHT;


SDL_LockSurface (screen);
//Main loop. check to make sure its in range. do while needed.
for (int t = start_x; t != end_x; t ++)
{
for (int q = start_y; q != end_y; q++)
{
//SetPixel (t, q, r,g,b);
SetPixel (t,q,r,g,b);
}

}

SDL_UnlockSurface (screen);
}



void DrawVertex (int x,int y, Uint8 r, Uint8 g, Uint8 b, int size = 2)
{
int start_x = x - size;
if (start_x < 0) start_x = 0;
else if (start_x > SCREEN_WIDTH)  start_x = SCREEN_WIDTH;

int start_y = y - size;
if (start_y  < 0) start_y = 0;
else if (start_y > SCREEN_HEIGHT)  start_y = SCREEN_HEIGHT;

int end_x = x + size;
if (end_x < 0) end_x = 0;
else if (end_x > SCREEN_WIDTH)  end_x = SCREEN_WIDTH;

int end_y = y + size;
if (end_y  < 0) end_y = 0;
else if (end_y > SCREEN_WIDTH)  end_y = SCREEN_HEIGHT;



//Main loop. check to make sure its in range. do while needed.
for (int t = start_x; t != end_x; t ++)
{
for (int q = start_y; q != end_y; q++)
{
//SetPixel (t, q, r,g,b);
SetPixel (t,q,r,g,b);
}
SDL_UnlockSurface (screen);
}

}



//Draw line


void DrawLine (line Line, Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)

{
bool Vertex = (vert_size == 0) ? false : true;
SDL_LockSurface(screen);
Log << "Drawing line' \n";

if (Line.x1 == Line.x2 && Line.y1 == Line.y2)
{
if (!Vertex){ SetPixel (Line.x1, Line.y1, r, g, b); }
else {DrawVertex (Line.x1, Line.y1, r,g,b, vert_size);}
}

else if (Line.x1 == Line.x2)
{
//Get smaller y.
int ymin, ymax;
double m = (Line.y2 - Line.y1) / (Line.x2 - Line.x1), y;

if (Line.y1 < Line.y2)
{ymin = Line.y1; ymax = Line.y2;}
else
{ymin = Line.y2; ymax = Line.y1;}


for (int f = ymin; f < ymax; f++)
{
y = m * (f - Line.x1) + Line.y1;
SetPixel ((int)f, (int)y, r,g,b);
}

if (Vertex)
{
DrawVertex (Line.x1, Line.y1, r,g,b, vert_size);
DrawVertex (Line.x2, Line.y2, r,g,b, vert_size);
}


}

else 
{
if (Vertex)
{
DrawVertex (Line.x1, Line.y1, r,g,b, vert_size);
DrawVertex (Line.x2, Line.y2, r,g,b, vert_size);
}


double m =double( (Line.y2 - Line.y1)) / double((Line.x1 - Line.x2));
//work from left to right
double xmin, xmax;
int y;

if (Line.x1 < Line.x2)
{xmin = Line.x1; xmax = Line.x2;}
else
{xmin = Line.x2; xmax = Line.x1;}

//draw line
for (int f = xmin; f <= xmax; f++)
{
y =  m * ((f - Line.x1) + Line.y1);
SetPixel (f, y, r, g, b);
}
}

SDL_UnlockSurface (screen);
}






//Draw line
//possible optimisations: Use SDL colour value fpr setpixel. convert just once.

void DrawLine (double x1, double y1, double x2, double y2, Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)

{
bool Vertex = (vert_size == 0) ? false : true;

SDL_LockSurface(screen);
Log << "Drawing line' \n";

if (x1 == x2 && y1 == y2)
{
if (!Vertex) {SetPixel (x1, y1, r, g, b); }
else {DrawVertex (x1, y1, r,g,b, vert_size);}
}

else if (x1 == x2)
{
//Get smaller y.
int ymin, ymax;

if (y1 < y2)
{ymin = y1; ymax = y2;}
else
{ymin = y2; ymax = y1;}


for (int f = ymin; f < ymax; f++)
{
SetPixel (x1, f, r,g,b);
}


}

else 
{
if (Vertex == true)
{
DrawVertex (x1, y1, r,g,b, vert_size);
DrawVertex (x2, y2, r,g,b, vert_size);
}


double m = (y2 - y1) / (x1 -x2);
//work from left to right
double xmin, xmax;
int y;

if (x1 < x2)
{xmin = x1; xmax = x2;}
else
{xmin = x2; xmax = x1;}

//draw line
for (double f = xmin; f <= xmax; f++)
{
y =   m * ((f - x1) + y1);
SetPixel (f, y, r, g, b);
}
}

SDL_UnlockSurface (screen);
}







void DrawTriangleWireframe (triangle2D Triangle, Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)

{
DrawLine (Triangle.x1, Triangle.y1, Triangle.x2, Triangle.y2, r,g,b);
DrawLine (Triangle.x2, Triangle.y2, Triangle.x3, Triangle.y3, r,g,b);
DrawLine (Triangle.x3, Triangle.y3, Triangle.x1, Triangle.y2, r,g,b);
if (vert_size != 0)

{
DrawVertex (Triangle.x1, Triangle.y1, r,g,b, vert_size);
DrawVertex (Triangle.x2, Triangle.y2, r,g,b, vert_size);
DrawVertex (Triangle.x3, Triangle.y3, r,g,b, vert_size);
}


}