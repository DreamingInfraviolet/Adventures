


inline void DrawVertex(Vertex2D Vertex, Uint8 r, Uint8 g, Uint8 b, int size = 2)
{
	int start_x = Vertex.x - size;
	if (start_x < 0)
		start_x = 0;
	else if (start_x > SCREEN_WIDTH)
		start_x = SCREEN_WIDTH;

	int start_y = Vertex.y - size;
	if (start_y < 0)
		start_y = 0;
	else if (start_y > SCREEN_HEIGHT)
		start_y = SCREEN_HEIGHT;

	int end_x = Vertex.x + size;
	if (end_x < 0)
		end_x = 0;
	else if (end_x > SCREEN_WIDTH)
		end_x = SCREEN_WIDTH;

	int end_y = Vertex.y + size;
	if (end_y < 0)
		end_y = 0;
	else if (end_y > SCREEN_WIDTH)
		end_y = SCREEN_HEIGHT;

	int colour = FromRGB(r, g, b);

	// Main loop. check to make sure its in range. do while needed.
	for (int t = start_x; t != end_x; t++)
	{
		for (int q = start_y; q != end_y; q++)
		{
			// SetPixel (t, q, r,g,b);
			SetPixel(t, q, colour);
		}

	}

}



inline void DrawVertex(int x, int y, Uint8 r, Uint8 g, Uint8 b, int size = 2)
{
	int start_x = x - size;
	if (start_x < 0)
		start_x = 0;
	else if (start_x > SCREEN_WIDTH)
		start_x = SCREEN_WIDTH;

	int start_y = y - size;
	if (start_y < 0)
		start_y = 0;
	else if (start_y > SCREEN_HEIGHT)
		start_y = SCREEN_HEIGHT;

	int end_x = x + size;
	if (end_x < 0)
		end_x = 0;
	else if (end_x > SCREEN_WIDTH)
		end_x = SCREEN_WIDTH;

	int end_y = y + size;
	if (end_y < 0)
		end_y = 0;
	else if (end_y > SCREEN_WIDTH)
		end_y = SCREEN_HEIGHT;

	int colour = FromRGB(r, g, b);

	// Main loop. check to make sure its in range. do while needed.
	for (int t = start_x; t != end_x; t++)
	{
		for (int q = start_y; q != end_y; q++)
		{
			// SetPixel (t, q, r,g,b);
			SetPixel(t, q, colour);
		}
	}

}



// Draw line


void DrawLine(Line & line, Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)
{
	bool vertex = (vert_size == 0) ? false : true;


	if (line.x1 == line.x2 && line.y1 == line.y2)
	{
		if (!vertex)
		{
			SetPixel(line.x1, line.y1, r, g, b);
		}
		else
		{
			DrawVertex(line.x1, line.y1, r, g, b, vert_size);
		}
	}

	if (vertex == true)
	{
		DrawVertex(line.x1, line.y1, r, g, b, vert_size);
		DrawVertex(line.x2, line.y2, r, g, b, vert_size);
	}

	double x = line.x2 - line.x1;
	double y = line.y2 - line.y1;
	double length = sqrt(x * x + y * y);
	double addx = x / length;
	double addy = y / length;

	x = line.x1;
	y = line.y1;

	Uint colour = FromRGB(r, g, b);

	for (int i = 0; i < length; i += 1)
	{
		SetPixel(x, y, colour);

		x += addx;
		y += addy;
	}


}






// Draw line
// possible optimisations: Use SDL colour value fpr setpixel. convert just
// once.
template < class custType >
	void DrawLine(custType & x1, custType & y1, custType & x2, custType & y2,
				  Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)
{
	bool Vertex = (vert_size == 0) ? false : true;


	if (x1 == x2 && y1 == y2)
	{
		if (!Vertex)
		{
			SetPixel(x1, y1, r, g, b);
		}
		else
		{
			DrawVertex(x1, y1, r, g, b, vert_size);
		}
	}

	else
	{
		if (Vertex == true)
		{
			DrawVertex(x1, y1, r, g, b, vert_size);
			DrawVertex(x2, y2, r, g, b, vert_size);
		}

		double x = x2 - x1;
		double y = y2 - y1;
		double length = sqrt(x * x + y * y);
		double addx = x / length;
		double addy = y / length;

		x = x1;
		y = y1;
		Uint colour = FromRGB(r, g, b);
		for (double i = 0; i < length; i += 1)
		{
			SetPixel(x, y, colour);

			x += addx;
			y += addy;
		}
	}

}







void DrawTriangleWireframe(Triangle2D & Triangle, Uint8 r, Uint8 g, Uint8 b,
						   int vert_size = 0)
{
	DrawLine(Triangle.x1, Triangle.y1, Triangle.x2, Triangle.y2, r, g, b);
	DrawLine(Triangle.x2, Triangle.y2, Triangle.x3, Triangle.y3, r, g, b);
	DrawLine(Triangle.x3, Triangle.y3, Triangle.x1, Triangle.y2, r, g, b);
	if (vert_size != 0)

	{
		DrawVertex(Triangle.x1, Triangle.y1, r, g, b, vert_size);
		DrawVertex(Triangle.x2, Triangle.y2, r, g, b, vert_size);
		DrawVertex(Triangle.x3, Triangle.y3, r, g, b, vert_size);
	}
}


void DrawTriangleWireframe(double &x1, double &y1, double &x2, double &y2,
						   double &x3, double &y3, Uint8 r, Uint8 g, Uint8 b,
						   int vert_size = 0)
{
	DrawLine(x1, y1, x2, y2, r, g, b);
	DrawLine(x2, y2, x3, y3, r, g, b);
	DrawLine(x3, y3, x1, y1, r, g, b);

	if (vert_size != 0)
	{
		DrawVertex(x1, y1, r, g, b, vert_size);
		DrawVertex(x2, y2, r, g, b, vert_size);
		DrawVertex(x3, y3, r, g, b, vert_size);
	}
}




inline void DrawTriangle(typeTri X1, typeTri Y1, typeTri X2, typeTri Y2,
						 typeTri X3, typeTri Y3, Uint8 r, Uint8 g, Uint8 b,
						 int vert_size = 0)
{
	if (X1 == X2)
		X2++;
	if (X3 == X2)
		X3++;

	// Deltas
	const int DX12 = X1 - X2;
	const int DX23 = X2 - X3;
	const int DX31 = X3 - X1;

	const int DY12 = Y1 - Y2;
	const int DY23 = Y2 - Y3;
	const int DY31 = Y3 - Y1;

	// Fixed-point deltas
	const int FDX12 = DX12 << 4;
	const int FDX23 = DX23 << 4;
	const int FDX31 = DX31 << 4;

	const int FDY12 = DY12 << 4;
	const int FDY23 = DY23 << 4;
	const int FDY31 = DY31 << 4;

	// Bounding rectangle
	int minx = (min(X1, X2, X3) + 0xF) >> 4;
	int maxx = (max(X1, X2, X3) + 0xF) >> 4;
	int miny = (min(Y1, Y2, Y3) + 0xF) >> 4;
	int maxy = (max(Y1, Y2, Y3) + 0xF) >> 4;

	// Block size, standard 8x8 (must be power of two)
	const int q = 8;

	// Start in corner of 8x8 block
	minx &= ~(q - 1);
	miny &= ~(q - 1);

	// Half-edge constants
	int C1 = DY12 * X1 - DX12 * Y1;
	int C2 = DY23 * X2 - DX23 * Y2;
	int C3 = DY31 * X3 - DX31 * Y3;

	// Correct for fill convention
	if (DY12 < 0 || (DY12 == 0 && DX12 > 0))
		C1++;
	if (DY23 < 0 || (DY23 == 0 && DX23 > 0))
		C2++;
	if (DY31 < 0 || (DY31 == 0 && DX31 > 0))
		C3++;

	Uint colour = FromRGB(r, g, b);

	// Corners of block
	int x0;
	int x1;
	int y0;
	int y1;


	// Loop through blocks
	for (int y = miny; y < maxy; y += q)
	{
		for (int x = minx; x < maxx; x += q)
		{
			// Corners of block
			x0 = x << 4;
			x1 = (x + q - 1) << 4;
			y0 = y << 4;
			y1 = (y + q - 1) << 4;

			// Evaluate half-space functions
			bool a00 = C1 + DX12 * y0 - DY12 * x0 > 0;
			bool a10 = C1 + DX12 * y0 - DY12 * x1 > 0;
			bool a01 = C1 + DX12 * y1 - DY12 * x0 > 0;
			bool a11 = C1 + DX12 * y1 - DY12 * x1 > 0;
			int a = (a00 << 0) | (a10 << 1) | (a01 << 2) | (a11 << 3);

			bool b00 = C2 + DX23 * y0 - DY23 * x0 > 0;
			bool b10 = C2 + DX23 * y0 - DY23 * x1 > 0;
			bool b01 = C2 + DX23 * y1 - DY23 * x0 > 0;
			bool b11 = C2 + DX23 * y1 - DY23 * x1 > 0;
			int b = (b00 << 0) | (b10 << 1) | (b01 << 2) | (b11 << 3);

			bool c00 = C3 + DX31 * y0 - DY31 * x0 > 0;
			bool c10 = C3 + DX31 * y0 - DY31 * x1 > 0;
			bool c01 = C3 + DX31 * y1 - DY31 * x0 > 0;
			bool c11 = C3 + DX31 * y1 - DY31 * x1 > 0;
			int c = (c00 << 0) | (c10 << 1) | (c01 << 2) | (c11 << 3);

			// Skip block when outside an edge
			if (a == 0x0 || b == 0x0 || c == 0x0)
				continue;

			// Accept whole block when totally covered
			if (a == 0xF && b == 0xF && c == 0xF)
			{
				for (int iy = y; iy < y + q; iy++)
				{
					for (int ix = x; ix < x + q; ix++)
					{
						SetPixel(ix, iy, colour);
					}


				}
			}
			else				// Partially covered block
			{
				int CY1 = C1 + DX12 * y0 - DY12 * x0;
				int CY2 = C2 + DX23 * y0 - DY23 * x0;
				int CY3 = C3 + DX31 * y0 - DY31 * x0;

				for (int iy = y; iy < y + q; iy++)
				{
					int CX1 = CY1;
					int CX2 = CY2;
					int CX3 = CY3;

					for (int ix = x; ix < x + q; ix++)
					{
						if (CX1 > 0 && CX2 > 0 && CX3 > 0)
						{
							SetPixel(ix, iy, colour);
						}


						CX1 -= FDY12;
						CX2 -= FDY23;
						CX3 -= FDY31;
					}

					CY1 += FDX12;
					CY2 += FDX23;
					CY3 += FDX31;

				}
			}
		}

	}
}




void DrawTriangle(Triangle2D T, Uint8 r, Uint8 g, Uint8 b, int vert_size = 0)
{
	if (T.x1 == T.x2)
		T.x2++;
	if (T.x3 == T.x2)
		T.x3++;

	// Deltas
	const int DX12 = T.x1 - T.x2;
	const int DX23 = T.x2 - T.x3;
	const int DX31 = T.x3 - T.x1;

	const int DY12 = T.y1 - T.y2;
	const int DY23 = T.y2 - T.y3;
	const int DY31 = T.y3 - T.y1;

	// Fixed-point deltas
	const int FDX12 = DX12 << 4;
	const int FDX23 = DX23 << 4;
	const int FDX31 = DX31 << 4;

	const int FDY12 = DY12 << 4;
	const int FDY23 = DY23 << 4;
	const int FDY31 = DY31 << 4;

	// Bounding rectangle
	int minx = (min(T.x1, T.x2, T.x3) + 0xF) >> 4;
	int maxx = (max(T.x1, T.x2, T.x3) + 0xF) >> 4;
	int miny = (min(T.y1, T.y2, T.y3) + 0xF) >> 4;
	int maxy = (max(T.y1, T.y2, T.y3) + 0xF) >> 4;

	// Block size, standard 8x8 (must be power of two)
	const int q = 8;

	// Start in corner of 8x8 block
	minx &= ~(q - 1);
	miny &= ~(q - 1);

	// Half-edge constants
	int C1 = DY12 * T.x1 - DX12 * T.y1;
	int C2 = DY23 * T.x2 - DX23 * T.y2;
	int C3 = DY31 * T.x3 - DX31 * T.y3;

	// Correct for fill convention
	if (DY12 < 0 || (DY12 == 0 && DX12 > 0))
		C1++;
	if (DY23 < 0 || (DY23 == 0 && DX23 > 0))
		C2++;
	if (DY31 < 0 || (DY31 == 0 && DX31 > 0))
		C3++;

	Uint colour = FromRGB(r, g, b);

	// Corners of block
	int x0;
	int x1;
	int y0;
	int y1;


	// Loop through blocks
	for (int y = miny; y < maxy; y += q)
	{
		for (int x = minx; x < maxx; x += q)
		{
			// Corners of block
			x0 = x << 4;
			x1 = (x + q - 1) << 4;
			y0 = y << 4;
			y1 = (y + q - 1) << 4;

			// Evaluate half-space functions
			bool a00 = C1 + DX12 * y0 - DY12 * x0 > 0;
			bool a10 = C1 + DX12 * y0 - DY12 * x1 > 0;
			bool a01 = C1 + DX12 * y1 - DY12 * x0 > 0;
			bool a11 = C1 + DX12 * y1 - DY12 * x1 > 0;
			int a = (a00 << 0) | (a10 << 1) | (a01 << 2) | (a11 << 3);

			bool b00 = C2 + DX23 * y0 - DY23 * x0 > 0;
			bool b10 = C2 + DX23 * y0 - DY23 * x1 > 0;
			bool b01 = C2 + DX23 * y1 - DY23 * x0 > 0;
			bool b11 = C2 + DX23 * y1 - DY23 * x1 > 0;
			int b = (b00 << 0) | (b10 << 1) | (b01 << 2) | (b11 << 3);

			bool c00 = C3 + DX31 * y0 - DY31 * x0 > 0;
			bool c10 = C3 + DX31 * y0 - DY31 * x1 > 0;
			bool c01 = C3 + DX31 * y1 - DY31 * x0 > 0;
			bool c11 = C3 + DX31 * y1 - DY31 * x1 > 0;
			int c = (c00 << 0) | (c10 << 1) | (c01 << 2) | (c11 << 3);

			// Skip block when outside an edge
			if (a == 0x0 || b == 0x0 || c == 0x0)
				continue;

			// Accept whole block when totally covered
			if (a == 0xF && b == 0xF && c == 0xF)
			{
				for (int iy = y; iy < y + q; iy++)
				{
					for (int ix = x; ix < x + q; ix++)
					{
						SetPixel(ix, iy, colour);
					}


				}
			}
			else				// Partially covered block
			{
				int CY1 = C1 + DX12 * y0 - DY12 * x0;
				int CY2 = C2 + DX23 * y0 - DY23 * x0;
				int CY3 = C3 + DX31 * y0 - DY31 * x0;

				for (int iy = y; iy < y + q; iy++)
				{
					int CX1 = CY1;
					int CX2 = CY2;
					int CX3 = CY3;

					for (int ix = x; ix < x + q; ix++)
					{
						if (CX1 > 0 && CX2 > 0 && CX3 > 0)
						{
							SetPixel(ix, iy, colour);
						}


						CX1 -= FDY12;
						CX2 -= FDY23;
						CX3 -= FDY31;
					}

					CY1 += FDX12;
					CY2 += FDX23;
					CY3 += FDX31;

				}
			}
		}

	}
}

