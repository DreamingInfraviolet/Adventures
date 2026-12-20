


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
 
int colour = FromRGB (r,g,b);

//Main loop. check to make sure its in range. do while needed.
for (int t = start_x; t != end_x; t ++)
{
for (int q = start_y; q != end_y; q++)
{
//SetPixel (t, q, r,g,b);
SetPixel (t,q,colour);
}

}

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

int colour = FromRGB (r,g,b);

//Main loop. check to make sure its in range. do while needed.
for (int t = start_x; t != end_x; t ++)
{
for (int q = start_y; q != end_y; q++)
{
//SetPixel (t, q, r,g,b);
SetPixel (t,q,colour);
}
}

}



//Draw line


void DrawLine (line& Line, Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)

{
bool Vertex = (vert_size == 0) ? false : true;


if (Line.x1 == Line.x2 && Line.y1 == Line.y2)
{
if (!Vertex) {SetPixel (Line.x1, Line.y1, r, g, b); }
else {DrawVertex (Line.x1, Line.y1, r,g,b, vert_size);}
}

if (Vertex == true)
{
DrawVertex (Line.x1, Line.y1, r,g,b, vert_size);
DrawVertex (Line.x2, Line.y2, r,g,b, vert_size);
}

    double x = Line.x2 - Line.x1;
    double y = Line.y2 - Line.y1;
    double length = sqrt( x*x + y*y );
    double addx = x / length;
    double addy = y / length;

    x = Line.x1;
    y = Line.y1;

Uint colour = FromRGB (r,g,b);

    for (int  i = 0; i < length; i += 1)
   {
        SetPixel (x, y, colour);

        x += addx;
        y += addy;
    }
    

}






//Draw line
//possible optimisations: Use SDL colour value fpr setpixel. convert just once.
template <class custType>
void DrawLine (custType& x1, custType& y1, custType& x2, custType& y2, Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)

{
bool Vertex = (vert_size == 0) ? false : true;


if (x1 == x2 && y1 == y2)
{
if (!Vertex) {SetPixel (x1, y1, r, g, b); }
else {DrawVertex (x1, y1, r,g,b, vert_size);}
}

else {
if (Vertex == true)
{
DrawVertex (x1, y1, r,g,b, vert_size);
DrawVertex (x2, y2, r,g,b, vert_size);
}

    double x = x2 - x1;
    double y = y2 - y1;
    double length = sqrt( x*x + y*y );
    double addx = x / length;
    double addy = y / length;

    x = x1;
    y = y1;
Uint colour = FromRGB (r,g,b);
    for (double i = 0; i < length; i += 1)
   {
        SetPixel (x, y, colour);

        x += addx;
        y += addy;
    }
}

}







void DrawTriangleWireframe (triangle2D& Triangle, Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)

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


void DrawTriangleWireframe (double& x1,double& y1, double& x2, double& y2, double& x3, double& y3, Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)

{
DrawLine (x1, y1, x2, y2, r,g,b);
DrawLine (x2, y2, x3, y3, r,g,b);
DrawLine (x3, y3, x1, y1, r,g,b);

if (vert_size != 0)
{
DrawVertex (x1, y1, r,g,b, vert_size);
DrawVertex (x2, y2, r,g,b, vert_size);
DrawVertex (x3, y3, r,g,b, vert_size);
}
}





void DrawTriangle (typeTri x1, typeTri y1, typeTri x2, typeTri y2, typeTri x3, typeTri y3, Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)

{
bool Vertex = (vert_size == 0) ? false : true;

if (x1 == x2 && y1 == y2 && x2 == x3 && y2 == y3)
{
if (!Vertex) {SetPixel (x1, y1, r, g, b); }
else {DrawVertex (x1, y1, r,g,b, vert_size);}
}

else 
{
if (Vertex == true)
{
DrawVertex (x1, y1, r,g,b, vert_size);
DrawVertex (x2, y2, r,g,b, vert_size);
DrawVertex (x3, y3, r,g,b, vert_size);
}
}

//Get bounding box.
typeZ xmin,xmax,ymin,ymax;

if (y1 <= y2 && y1 <= y3)
{
ymin = y1;
if (y2 <= y3) {ymax = y3;}
else {ymax = y2;}
}

else if (y2 < y1 && y2 <= y3)
{
ymin = y2;
if (y1 <= y3) {ymax = y3;}
else {ymax = y1;}
}

else
{
ymin = y3;
if (y1 <= y2) {ymax = y2;}
else {ymax = y1;}
}

if (x1 <= x2 && x1 <= x3)
{
xmin = x1;
if (x2 <= x3) {xmax = x3;}
else {xmax = x2;}
}

else if (x2 < x1 && x2 <= x3)
{
xmin = x2;
if (x1 <= x3) {xmax = x3;}
else {xmax = x1;}
}

else
{
xmin = x3;
if (x1 <= x2) {xmax = x2;}
else {xmax = x1;}
}
//////Done getting bounding box.


    // Deltas
    const typeZ Dx12 = x1 - x2;
    const typeZ Dx23 = x2 - x3;
    const typeZ  Dx31 = x3 - x1;

   const typeZ Dy12 = y1 - y2;
   const typeZ  Dy23 = y2 - y3;
   const typeZ  Dy31 = y3 - y1;


    // Constant part of half-edge functions
    typeZ C1 = Dy12 * x1 - Dx12 * y1;
    typeZ C2 = Dy23 * x2 - Dx23 * y2;
    typeZ C3 = Dy31 * x3 - Dx31 * y3;

    // Fixed-point deltas
    const typeZ FDX12 = Dx12 << 4;
    const typeZ FDX23 = Dx23 << 4;
    const typeZ FDX31 = Dx31 << 4;

    const typeZ FDY12 = Dy12 << 4;
    const typeZ FDY23 = Dy23 << 4;
    const typeZ FDY31 = Dy31 << 4;


    typeZ Cy1 = C1 + Dx12 * (ymin << 4)- Dy12 * (xmin<<4);
    typeZ Cy2 = C2 + Dx23 * (ymin << 4)- Dy23 * (xmin<<4);
    typeZ Cy3 = C3 + Dx31 * (ymin << 4)- Dy31 * (xmin<<4);


    // Correct for fill convention
    if(Dy12 < 0 || (Dy12 == 0 && Dx12 > 0)) C1++;
    if(Dy23 < 0 || (Dy23 == 0 && Dx23 > 0)) C2++;
    if(Dy31 < 0 || (Dy31 == 0 && Dx31 > 0)) C3++;

        // Start value for horizontal scan
        typeZ Cx1 = Cy1;
        typeZ Cx2 = Cy2;
        typeZ Cx3 = Cy3;


        Uint colour = FromRGB (r,g,b);


/*

const int q = 8; //Block size. must be 2^n

StartingPoint [q][[q][3];

int BlockType [q*q][3]; //0 = not covered. 1 = partially. 2 = fully.

int locationx = minx, locationy = miny;
for (int i = 0; i < q; i++)
{//row
for int r = 0; r < q; r++)
{//column
StartingPoint [i][r][0] = locationx;
StartingPoint [i][r][1] = locationy;


StartingPoint [i][r][2] = 
}
}
*/

for (typeTri py = ymin; py <= ymax; py++)
{
        // Start value for horizontal scan
        Cx1 = Cy1;
        Cx2 = Cy2;
        Cx3 = Cy3;


for (typeTri px = ymin; px <= ymax; px++)
{
//for each pixel:
if (Cx1 > 0 && Cx2 > 0 && Cx3 > 0)
{
SetPixel (px,py,colour);
}

            Cx1 -= Dy12;
            Cx2 -= Dy23;
            Cx3 -= Dy31;

}

        Cy1 += Dx12;
        Cy2 += Dx23;
        Cy3 += Dx31;


}
}


/*

More optimised, but doesnt work. 
void DrawTriangle (double x1, double y1, double x2, double y2, double x3, double y3, Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)

{
bool Vertex = (vert_size == 0) ? false : true;

if (x1 == x2 && y1 == y2 && x2 == x3 && y2 == y3)
{
if (!Vertex) {SetPixel (x1, y1, r, g, b); }
else {DrawVertex (x1, y1, r,g,b, vert_size);}
}

else 
{
if (Vertex == true)
{
DrawVertex (x1, y1, r,g,b, vert_size);
DrawVertex (x2, y2, r,g,b, vert_size);
DrawVertex (x3, y3, r,g,b, vert_size);
}

int x_1,y_1,x_2,y_2,x_3,y_3;

if (y1 <= y2 && y1 <= y3)
{
x_1 = x1; y_1 = y1;

if (y2 <= y3) {x_2 = x2; y_2 = y2; x_3 = x3; y_3 = y3;}
else {x_2 = x3; y_2 = y3; x_3 = x2; y_3 = y2;}
}

else if (y2 < y1 && y2 <= y3)
{
x_1 = x2; y_1 = y2;

if (y1 <= y3) {x_2 = x1; y_2= y1; x_3 = x3; y_3 = y3;}
else {x_2 = x3; y_2 = y3; x_3 = x1; y_3 = y1;}
}

else
{
x_1 = x3; y_1 = y3;

if (y1 <= y2) {x_2 = x1; y_2 = y1; x_3 = x2; y_3 = y2;}
else {x_2 = x2; y_2 = y2; x_3 = x1; y_3 = y1;}
}

//Finished sorting the points!! Seems to work correctly.

//Middle point: (k,y_2)
double SlopeOfMain = (y_3 - y_1)/(x_3 - x_1); //must test for 0 too!

//double k = (y_2 - y_1) / SlopeOfMain + x_1; // got k!!

double change_xA = (y_2 - y_1) / (x_2 - x_1);
double xmin,xmax;

short direction = ((x_3 - x_1)*(y_2 - y_1) - (y_3 - y_1)*(x_2-x_1)) > 0? -1:1;

Log << direction;
for (int i = y_1; i < y_2; i++)
{
xmin = (x_1 + (change_xA * i));
xmax = (x_1 + (SlopeOfMain * i));
//Log << xmin << " " << xmax << "\n";
for  (int t = xmin; t != xmax; t+=direction)
{
SetPixel (i,t,r,g,b);
}
}

change_xA = (y_3 - y_2) / (x_3 - x_2);
/*
for (int i = y_2; i <= y_3; i++)
{
xmin = (x_2 + (change_xA * i));
xmax = (x_1 + (SlopeOfMain * i));
for (int t = xmin; (direction ==-1) ? t >= xmax:t<=xmax; t+=direction)
{
SetPixel (i,t,r,g,b);
Log << xmin << " " << xmax << "\n";
}
}
}
}
*/