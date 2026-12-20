module vertex;


struct Vertex3D
{
public:
	float x=0, y=0, z=0;
	float normx=0, normy=0, normz=0;
	float u=0, v=0;

	static Vertex3D opCall (float x_, float y_, float z_, float nx, float ny, float nz, float u_, float v_)
	{
		Vertex3D out_;
		out_.x=x_;
		out_.y=y_;
		out_.z=z_;
		out_.normx=nx;
		out_.normy=ny;
		out_.normz=nz;
		out_.u=u_;
		out_.v=v_;
		return out_;
	}
};

struct Vertex2D
{
public:
	float x=0, y=0;
	float u=0, v=0;

	static Vertex2D opCall (float x_, float y_, float u_, float v_)
	{
		Vertex2D out_;
		out_.x=x_;
		out_.y=y_;
		out_.u=u_;
		out_.v=v_;
		return out_;
	}
};