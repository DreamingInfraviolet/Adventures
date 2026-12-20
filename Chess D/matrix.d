module matrix;

import std.math;

float dot (const ref vec2 v1, const ref vec2 v2)
{
	return v1.x*v2.x+v1.y*v2.y;
}

struct vec2
{
public:
	float x=0, y=0;


	static vec2 opCall ()
	{
		vec2 out_;
		return out_;
	}
	static vec2 opCall (const float x_, const float y_)
	{
		vec2 out_;
		out_.x=x_;
		out_.y=y_;
		return out_;
	}
	static vec2 opCall (const float direction)
	{
		vec2 out_;
		out_.x = cos(direction);
		out_.y = sin(direction);
		return out_;
	}


	void reset ()
	{
		x=0;
		y=0;
	}
	float angle () const
	{
		return atan2(y,x);
	}
	float lengthSquared() const
	{
		return x*x+y*y;
	}
	float length () const
	{
		return sqrt(x*x+y*y);
	}
	float distance(const ref vec2 v) const
	{
		return sqrt((x - v.x)*(x - v.x) + (y - v.y)*(y - v.y));
	}
	float distanceSquared(const ref vec2 v) const
	{
		return (x - v.x)*(x - v.x) + (y - v.y)*(y - v.y);
	}

	ref vec2 normalize ()
	{
		float lenDivisor = 1.0f/length();
		x*=lenDivisor;
		y*=lenDivisor;
		return this;
	}

	vec2 opBinary (string op) (const float n)
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			vec2 out_;
			mixin("out_.x=x" ~ op ~ "n;");
			mixin("out_.y=y" ~ op ~ "n;");
			return out_;
		}
	}
	void opBinary (string op) (const ref vec2 vec) const
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			vec2 out_;
			mixin ("out_.x=x" ~ op ~ "vec.x;");
			mixin ("out_.y=y" ~ op ~ "vec.y;");
			retrun out_;
		}
	}
	void opOpAssign (string op) (float n)
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			mixin ("x" ~ op ~ "=n;");
			mixin ("y" ~ op ~ "=n;");
		}
	}
	void opOpAssign (string op) (ref vec2 vec)
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			mixin ("x" ~ op ~ "=vec.x;");
			mixin ("y" ~ op ~ "=vec.y;");
		}
	}


	vec2 xy(){return vec2(x,y);} vec2 yx(){return vec2(y,x);}
};



struct vec3
{
public:
	float x=0, y=0, z=0;

	static vec3 opCall ()
	{
		vec3 out_;
		return out_;
	}
	static vec3 opCall (const float x_, const float y_, const float z_)
	{
		vec3 out_;
		out_.x=x_;
		out_.y=y_;
		out_.z=z_;
		return out_;
	}
	static vec3 opCall (const ref vec2 v, const float f)
	{
		vec3 out_;
		out_.x = v.x;
		out_.y = v.y;
		out_.z = f;
		return out_;
	}
	static vec3 opCall (float f, const ref vec2 v)
	{
		vec3 out_;
		out_.x = f;
		out_.y = v.x;
		out_.z = v.y;
		return out_;
	}

	void reset ()
	{
		x=0;
		y=0;
		z=0;
	}
	float lengthSquared()
	{
		return x*x+y*y+z*z;
	}
	float length ()
	{
		return sqrt(x*x+y*y+z*z);
	}
	float distance(const ref vec3 v) const
	{
		return sqrt((x - v.x)*(x - v.x) + (y - v.y)*(y - v.y) + (z - v.z)*(z - v.z));
	}
	float distanceSquared(const ref vec3 v) const
	{
		return (x - v.x)*(x - v.x) + (y - v.y)*(y - v.y) + (z - v.z)*(z - v.z);
	}
	ref vec3 normalize ()
	{
		float lenDivisor = 1.0f/length();
		x*=lenDivisor;
		y*=lenDivisor;
		z*=lenDivisor;
		return this;
	}

	ref vec3 rotate(const float angle, const ref vec3 axis)
	{
		float sinHalfAngle = sin(angle / 2.0f);
		float cosHalfAngle = cos(angle / 2.0f);

		mat4 rotationmat;
		rotationmat.initRotation(angle, axis);

		vec4 v = vec4(this,1);
		v = (rotationmat*v);
		x=v.x;
		y=v.y;
		z=v.z;

		return this;
	}


	vec3 opBinary (string op) (const float n)
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			vec2 out_;
			mixin("out_.x=x" ~ op ~ "n;");
			mixin("out_.y=y" ~ op ~ "n;");
			mixin("out_.z=z" ~ op ~ "n;");
			return out_;
		}
	}
	void opBinary (string op) (const ref vec3 vec) const
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			vec3 out_;
			mixin ("out_.x=x" ~ op ~ "vec.x;");
			mixin ("out_.y=y" ~ op ~ "vec.y;");
			mixin ("out_.z=z" ~ op ~ "vec.z;");
			retrun out_;
		}
	}
	void opOpAssign (string op) (float n)
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			mixin ("x" ~ op ~ "=n;");
			mixin ("y" ~ op ~ "=n;");
			mixin ("z" ~ op ~ "=n;");
		}
	}
	void opOpAssign (string op) (ref vec3 vec)
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			mixin ("x" ~ op ~ "=vec.x;");
			mixin ("y" ~ op ~ "=vec.y;");
			mixin ("z" ~ op ~ "=vec.z;");
		}
	}


	vec3 xyz() { return vec3(x, y, z); } vec3 xzy() { return vec3(x, z, y); }
	vec3 yxz() { return vec3(y, x, z); } vec3 yzx() { return vec3(y, z, x); }
	vec3 zxy() { return vec3(z, x, y); } vec3 zyx() { return vec3(z, y, x); }

	vec2 xy() { return vec2(x, y); } vec2 yx() { return vec2(y, x); }
	vec2 xz() { return vec2(x, z); } vec2 zx() { return vec2(z, x); }
	vec2 yz() { return vec2(y, z); } vec2 zy() { return vec2(z, y); }
};




struct vec4
{
public:
	float x=0, y=0, z=0, w=0;

	static vec4 opCall (const float x_, const float y_, const float z_, const float w_)
	{
		vec4 out_;
		out_.x=x_;
		out_.y=y_;
		out_.z=z_;
		out_.w=w_;
		return out_;
	}
	static vec4 opCall (const ref vec2 v1, const ref vec2 v2)
	{
		vec4 out_;
		out_.x = v2.x;
		out_.y = v2.y;
		out_.z = v2.x;
		out_.w = v2.y;
		return out_;
	}
	static vec4 opCall (const float f1, const float f2, const ref vec2 v)
	{
		vec4 out_;
		out_.x = f1;
		out_.y = f2;
		out_.z = v.x;
		out_.w = v.y;
		return out_;
	}
	static vec4 opCall (const ref vec2 v, const float f1, const float f2)
	{
		vec4 out_;
		out_.x = v.x;
		out_.y = v.y;
		out_.z = f1;
		out_.w = f2;
		return out_;
	}
	static vec4 opCall (const float f1, const ref vec2 v, const float f2)
	{
		vec4 out_;
		out_.x = f1;
		out_.y = v.x;
		out_.z = v.y;
		out_.w = f2;
		return out_;
	}
	static vec4 opCall (const ref vec3 v, const float f)
	{
		vec4 out_;
		out_.x = v.x;
		out_.y = v.y;
		out_.z = v.z;
		out_.w = f;
		return out_;
	}
	static vec4 opCall (const float f, const ref vec3 v)
	{
		vec4 out_;
		out_.x = f;
		out_.y = v.x;
		out_.z = v.y;
		out_.w = v.z;
		return out_;
	}

	void reset ()
	{
		x=0;
		y=0;
		z=0;
		w=0;
	}
	float lengthSquared()
	{
		return x*x+y*y+z*z+w*w;
	}
	float length ()
	{
		return sqrt(x*x+y*y+z*z+w*w);
	}
	float distance(const ref vec4 v) const
	{
		return sqrt((x - v.x)*(x - v.x) + (y - v.y)*(y - v.y) + (z - v.z)*(z - v.z) + (w-v.w)*(w-v.w));
	}
	float distanceSquared(const ref vec4 v) const
	{
		return (x - v.x)*(x - v.x) + (y - v.y)*(y - v.y) + (z - v.z)*(z - v.z) + (w - v.w)*(w - v.w);
	}
	ref vec4 normalize ()
	{
		float lenDivisor = 1.0f/length();
		x*=lenDivisor;
		y*=lenDivisor;
		z*=lenDivisor;
		w*=lenDivisor;
		return this;
	}


	vec4 opBinary (string op) (const float n)
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			vec2 out_;
			mixin("out_.x=x" ~ op ~ "n;");
			mixin("out_.y=y" ~ op ~ "n;");
			mixin("out_.z=z" ~ op ~ "n;");
			mixin("out_.w=z" ~ op ~ "n;");
			return out_;
		}
	}
	void opBinary (string op) (const ref vec4 vec) const
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			vec3 out_;
			mixin ("out_.x=x" ~ op ~ "vec.x;");
			mixin ("out_.y=y" ~ op ~ "vec.y;");
			mixin ("out_.z=z" ~ op ~ "vec.z;");
			mixin ("out_.w=w" ~ op ~ "vec.w;");
			retrun out_;
		}
	}
	void opOpAssign (string op) (float n)
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			mixin ("x" ~ op ~ "=n;");
			mixin ("y" ~ op ~ "=n;");
			mixin ("z" ~ op ~ "=n;");
			mixin ("w" ~ op ~ "=n;");
		}
	}
	void opOpAssign (string op) (ref vec3 vec)
	{
		if (op=="+" || op=="-" || op=="/" || op=="*")
		{
			mixin ("x" ~ op ~ "=vec.x;");
			mixin ("y" ~ op ~ "=vec.y;");
			mixin ("z" ~ op ~ "=vec.z;");
			mixin ("w" ~ op ~ "=vec.w;");
		}
	}


	vec4 xyzw() {return vec4(x,y,z,w);} vec4 xywz() {return vec4(x,y,w,z);}
	vec4 xzwy() {return vec4(x,z,w,y);} vec4 xzyw() {return vec4(x,z,y,w);}
	vec4 xwzy() {return vec4(x,w,z,y);} vec4 xwyz() {return vec4(x,w,y,z);}
	vec4 yxzw() {return vec4(y,x,z,w);} vec4 yxwz() {return vec4(y,x,w,z);}
	vec4 yzwx() {return vec4(y,z,w,x);} vec4 yzxw() {return vec4(y,z,x,w);}
	vec4 ywzx() {return vec4(y,w,z,x);} vec4 ywxz() {return vec4(y,w,x,z);}
	vec4 zyxw() {return vec4(z,y,x,w);} vec4 zywx() {return vec4(z,y,w,x);}
	vec4 zxwy() {return vec4(z,x,w,y);} vec4 zxyw() {return vec4(z,x,y,w);}
	vec4 zwxy() {return vec4(z,w,x,y);} vec4 zwyx() {return vec4(z,w,y,x);}
	vec4 wyzx() {return vec4(w,y,z,x);} vec4 wyxz() {return vec4(w,y,x,z);}
	vec4 wzxy() {return vec4(w,z,x,y);} vec4 wzyx() {return vec4(w,z,y,x);}
	vec4 wxzy() {return vec4(w,x,z,y);} vec4 wxyz() {return vec4(w,x,y,z);}

	vec3 xyz() {return vec3(x,y,z);} vec3 xzy() {return vec3(x,z,y);}
	vec3 yxz() {return vec3(y,x,z);} vec3 yzx() {return vec3(y,z,x);}
	vec3 zxy() {return vec3(z,x,y);} vec3 zyx() {return vec3(z,y,x);}
	vec3 wyz() {return vec3(w,y,z);} vec3 wzy() {return vec3(w,z,y);}
	vec3 ywz() {return vec3(y,w,z);} vec3 yzw() {return vec3(y,z,w);}
	vec3 zwy() {return vec3(z,w,y);} vec3 zyw() {return vec3(z,y,w);}
	vec3 xyw() {return vec3(x,y,w);} vec3 xwy() {return vec3(x,w,y);}
	vec3 yxw() {return vec3(y,x,w);} vec3 ywx() {return vec3(y,w,x);}
	vec3 wxy() {return vec3(w,x,y);} vec3 wyx() {return vec3(w,y,x);}
	vec3 xwz() {return vec3(x,w,z);} vec3 xzw() {return vec3(x,z,w);}
	vec3 wxz() {return vec3(w,x,z);} vec3 wzx() {return vec3(w,z,x);}
	vec3 zxw() {return vec3(z,x,w);} vec3 zwx() {return vec3(z,w,x);}

	vec2 xy() {return vec2(x,y);} vec2 yx() {return vec2(y,x);}
	vec2 xz() {return vec2(x,z);} vec2 zx() {return vec2(z,x);}
	vec2 xw() {return vec2(x,w);} vec2 wx() {return vec2(w,x);}
	vec2 yz() {return vec2(y,z);} vec2 zy() {return vec2(z,y);}
	vec2 wz() {return vec2(w,z);} vec2 zw() {return vec2(z,w);}
};






struct mat2
{
public:
float m [2][2] = [[1,0], [0,1]]; //first column, second column...

static mat2 opCall (const float n)
{
	mat2 out_;
	out_.m[0][0]=n; out_.m[1][1]=n;
	return out_;
}
void reset()
{
	m[0][0] = 1; m[0][1] = 0;
	m[1][0] = 0; m[1][1] = 1;
}
mat2 opBinary (string op) (const ref mat2 p) const
{
	if (op=="+" || op == "-")
	{
		mat2 out_;
		mixin("out_.m[0][0]=m[0][0]" ~ op ~ "p.m[0][0]; out_.m[0][1]=m[0][1]" ~ op ~ "p.m[0][1];");
		mixin("out_.m[1][0]=m[1][0]" ~ op ~ "p.m[1][0]; out_.m[1][1]=m[1][1]" ~ op ~ "p.m[1][1];");
		return out_;
	}

	if (op=="*")
	{
		mat2 out_;
		out_.m[0][0]=m[0][0]*p.m[0][0]+m[1][0]*p.m[0][1];
		out_.m[1][0]=m[0][0]*p.m[1][0]+m[1][0]*p.m[1][1];
		out_.m[0][1]=m[0][1]*p.m[0][0]+m[1][1]*p.m[0][1];
		out_.m[1][1]=m[0][1]*p.m[1][0]+m[1][1]*p.m[1][1];

		return out_;
	}
}
vec2 opBinary (string op) (const ref vec2 vec) const
{
	if (op=="*")
	{
		return vec2 (m[0][0]*vec.x+m[1][0]*vec.y,
					 m[0][1]*vec.x+m[1][1]*vec.y);
	}
}
mat2 opBinary (string op) (const float n) const
{
	if (op=="+" || op=="-" || op=="/" || op == "*")
	{
		mat2 out_ = m;
		mixin("out_.m[0][0]" ~ op ~ "=n; out_.m[0][1]" ~ op ~ "=n;"); 
		mixin("out_.m[1][0]" ~ op ~ "=n; out_.m[1][1]" ~ op ~ "=n;"); 
		return out_;
	}
}
void opOpAssign (string op) (const ref mat2 p)
{
	if (op=="+" || op=="-")
	{
		mixin ("m[0][0]" ~ op ~ "=p.m[0][0]; m[0][1]" ~ op ~ "=p.m[0][1];");
		mixin ("m[1][0]" ~ op ~ "=p.m[1][0]; m[1][1]" ~ op ~ "=p.m[1][1];");
	}
	if (op=="*")
	{
		float t1,t2;
		t1=m[0][0]*p.m[0][0]+m[1][0]*p.m[0][1];
		t2=m[0][0]*p.m[1][0]+m[1][0]*p.m[1][1];
		m[0][0]=t1; m[1][0]=t2;
		t1=m[0][1]*p.m[0][0]+m[1][1]*p.m[0][1];
		t2=m[0][1]*p.m[1][0]+m[1][1]*p.m[1][1];
		m[0][1]=t1; m[1][1]=t2;
	}
}
void opOpAssign (string op) (const float n)
{
	if (op=="+" || op=="-" || op=="*" || op=="*")
	{
		mixin("m[0][0]" ~ op ~ "=n; m[0][1]" ~ op ~ "=n;");
		mixin("m[1][0]" ~ op ~ "=n; m[1][1]" ~ op ~ "=n;");
	}
}
};



struct mat3
{
public:
	float m [3][3] = [[1,0,0], [0,1,0], [0,0,1]]; //first column, second column...

	static mat3 opCall (const float n)
	{
		mat3 out_;
		out_.m[0][0]=n;
		out_.m[1][1]=n;
		out_.m[2][2]=n;
		return out_;
	}
	void reset()
	{
		m[0][0] = 1; m[0][1] = 0; m[0][2] = 0;
		m[1][0] = 0; m[1][1] = 1; m[1][2] = 0;
		m[2][0] = 0; m[2][1] = 0; m[2][2] = 1;
	}
	mat3 opBinary (string op) (const ref mat3 p) const
	{
		if (op=="+" || op == "-")
		{
			mat3 out_;

			mixin("out_.m[0][0]=m[0][0]"~op~"p.m[0][0]; out_.m[0][1]=m[0][1]"~op~"p.m[0][1]; out_.m[0][2]=m[0][2]"~op~"p.m[0][2];");
			mixin("out_.m[1][1]=m[1][1]"~op~"p.m[1][1]; out_.m[1][0]=m[1][0]"~op~"p.m[1][0]; out_.m[1][2]=m[1][2]"~op~"p.m[1][2];");
			mixin("out_.m[2][0]=m[2][0]"~op~"p.m[2][0]; out_.m[2][1]=m[2][1]"~op~"p.m[2][1]; out_.m[2][2]=m[2][2]"~op~"p.m[2][2];");

			return out_;
		}

		if (op=="*")
		{
			mat4 out_;
			out_.m[0][0]=m[0][0]*p.m[0][0]+m[1][0]*p.m[0][1]+m[2][0]*p.m[0][2];
			out_.m[1][0]=m[0][0]*p.m[1][0]+m[1][0]*p.m[1][1]+m[2][0]*p.m[1][2];
			out_.m[2][0]=m[0][0]*p.m[2][0]+m[1][0]*p.m[2][1]+m[2][0]*p.m[2][2];

			out_.m[0][1]=m[0][1]*p.m[0][0]+m[1][1]*p.m[0][1]+m[2][1]*p.m[0][2];
			out_.m[1][1]=m[0][1]*p.m[1][0]+m[1][1]*p.m[1][1]+m[2][1]*p.m[1][2];
			out_.m[2][1]=m[0][1]*p.m[2][0]+m[1][1]*p.m[2][1]+m[2][1]*p.m[2][2];

			out_.m[0][2]=m[0][2]*p.m[0][0]+m[1][2]*p.m[0][1]+m[2][2]*p.m[0][2];
			out_.m[1][2]=m[0][2]*p.m[1][0]+m[1][2]*p.m[1][1]+m[2][2]*p.m[1][2];
			out_.m[2][2]=m[0][2]*p.m[2][0]+m[1][2]*p.m[2][1]+m[2][2]*p.m[2][2];
			return out_;
		}
	}
	vec3 opBinary (string op) (const ref vec3 vec) const
	{
		if (op=="*")
		{
			return vec3 (m[0][0]*vec.x+m[1][0]*vec.y+m[2][0]*vec.z,
						 m[0][1]*vec.x+m[1][1]*vec.y+m[2][1]*vec.z,
						 m[0][2]*vec.x+m[1][2]*vec.y+m[2][2]*vec.z);
		}
	}
	mat3 opBinary (string op) (const float n) const
	{
		if (op=="+" || op=="-" || op=="/" || op == "*")
		{
			mat3 out_ = m;
			mixin("out.m[0][0]"~op~"=n; out.m[0][1]"~op~"=n; out.m[0][2]"~op~"=n;");
			mixin("out.m[1][0]"~op~"=n; out.m[1][1]"~op~"=n; out.m[1][2]"~op~"=n;");
			mixin("out.m[2][0]"~op~"=n; out.m[2][1]"~op~"=n; out.m[2][2]"~op~"=n;");
			return out_;
		}
	}
	void opOpAssign (string op) (const ref mat3 p)
	{
		if (op=="+" || op=="-")
		{
			mixin("m[0][0]"~op~"=p.m[0][0]; m[0][1]"~op~"=p.m[0][1]; m[0][2]"~op~"=p.m[0][2];");
			mixin("m[1][0]"~op~"=p.m[1][0]; m[1][1]"~op~"=p.m[1][1]; m[1][2]"~op~"=p.m[1][2];");
			mixin("m[2][0]"~op~"=p.m[2][0]; m[2][1]"~op~"=p.m[2][1]; m[2][2]"~op~"=p.m[2][2];");
		}
		if (op=="*")
		{
			float t1,t2,t3;
			t1=m[0][0]*p.m[0][0]+m[1][0]*p.m[0][1]+m[2][0]*p.m[0][2];
			t2=m[0][0]*p.m[1][0]+m[1][0]*p.m[1][1]+m[2][0]*p.m[1][2];
			t3=m[0][0]*p.m[2][0]+m[1][0]*p.m[2][1]+m[2][0]*p.m[2][2];
			m[0][0]=t1; m[1][0]=t2; m[2][0]=t3;
			t1=m[0][1]*p.m[0][0]+m[1][1]*p.m[0][1]+m[2][1]*p.m[0][2];
			t2=m[0][1]*p.m[1][0]+m[1][1]*p.m[1][1]+m[2][1]*p.m[1][2];
			t3=m[0][1]*p.m[2][0]+m[1][1]*p.m[2][1]+m[2][1]*p.m[2][2];
			m[0][1]=t1; m[1][1]=t2; m[2][1]=t3;
			t1=m[0][2]*p.m[0][0]+m[1][2]*p.m[0][1]+m[2][2]*p.m[0][2];
			t2=m[0][2]*p.m[1][0]+m[1][2]*p.m[1][1]+m[2][2]*p.m[1][2];
			t3=m[0][2]*p.m[2][0]+m[1][2]*p.m[2][1]+m[2][2]*p.m[2][2];
			m[0][2]=t1; m[1][2]=t2; m[2][2]=t3;
		}
	}
	void opOpAssign (string op) (const float n)
	{
		if (op=="+" || op=="-" || op=="*" || op=="*")
		{
			mixin("m[0][0]"~op~"=n; m[0][1]"~op~"=n; m[0][2]"~op~"=n;"); 
			mixin("m[1][0]"~op~"=n; m[1][1]"~op~"=n; m[1][2]"~op~"=n;"); 
			mixin("m[2][0]"~op~"=n; m[2][1]"~op~"=n; m[2][2]"~op~"=n;");
		}
	}
};



struct mat4
{
public:
	float m [4][4] = [[1,0,0,0], [0,1,0,0], [0,0,1,0], [0,0,0,1]]; //first column, second column...

	static mat4 opCall (const float n)
	{
		mat4 out_;
		out_.m[0][0]=n; out_.m[1][1]=n;
		out_.m[2][2]=n; out_.m[3][3]=n;
		return out_;
	}
	void reset()
	{
		m[0][0] = 1; m[0][1] = 0; m[0][2] = 0; m[0][3] = 0;
		m[1][0] = 0; m[1][1] = 1; m[1][2] = 0; m[1][3] = 0;
		m[2][0] = 0; m[2][1] = 0; m[2][2] = 1; m[2][3] = 0;
		m[3][0] = 0; m[3][1] = 0; m[3][2] = 0; m[3][3] = 1;
	}
	mat4 opBinary (string op) (const ref mat4 p) const
	{
		if (op=="+" || op == "-")
		{
			mat4 out_;
			mixin("out_.m[0][0]=m[0][0]"~op~"p.m[0][0]; out_.m[0][1]=m[0][1]"~op~"p.m[0][1];");
			mixin("out_.m[0][2]=m[0][2]"~op~"p.m[0][2]; out_.m[0][3]=m[0][3]"~op~"p.m[0][3];");
			mixin("out_.m[1][0]=m[1][0]"~op~"p.m[1][0]; out_.m[1][1]=m[1][1]"~op~"p.m[1][1];");
			mixin("out_.m[1][2]=m[1][2]"~op~"p.m[1][2]; out_.m[1][3]=m[1][3]"~op~"p.m[1][3];");
			mixin("out_.m[2][0]=m[2][0]"~op~"p.m[2][0]; out_.m[2][1]=m[2][1]"~op~"p.m[2][1];");
			mixin("out_.m[2][2]=m[2][2]"~op~"p.m[2][2]; out_.m[2][3]=m[2][3]"~op~"p.m[2][3];");
			mixin("out_.m[3][0]=m[3][0]"~op~"p.m[3][0]; out_.m[3][1]=m[3][1]"~op~"p.m[3][1];");
			mixin("out_.m[3][2]=m[3][2]"~op~"p.m[3][2]; out_.m[3][3]=m[3][3]"~op~"p.m[3][3];");
			return out_;
		}

		if (op=="*")
		{
			mat4 out_;
			out_.m[0][0]=m[0][0]*p.m[0][0]+m[1][0]*p.m[0][1]+m[2][0]*p.m[0][2]+m[3][0]*p.m[0][3];
			out_.m[1][0]=m[0][0]*p.m[1][0]+m[1][0]*p.m[1][1]+m[2][0]*p.m[1][2]+m[3][0]*p.m[1][3];
			out_.m[2][0]=m[0][0]*p.m[2][0]+m[1][0]*p.m[2][1]+m[2][0]*p.m[2][2]+m[3][0]*p.m[2][3];
			out_.m[3][0]=m[0][0]*p.m[3][0]+m[1][0]*p.m[3][1]+m[2][0]*p.m[3][2]+m[3][0]*p.m[3][3];
			out_.m[0][1]=m[0][1]*p.m[0][0]+m[1][1]*p.m[0][1]+m[2][1]*p.m[0][2]+m[3][1]*p.m[0][3];
			out_.m[1][1]=m[0][1]*p.m[1][0]+m[1][1]*p.m[1][1]+m[2][1]*p.m[1][2]+m[3][1]*p.m[1][3];
			out_.m[2][1]=m[0][1]*p.m[2][0]+m[1][1]*p.m[2][1]+m[2][1]*p.m[2][2]+m[3][1]*p.m[2][3];
			out_.m[3][1]=m[0][1]*p.m[3][0]+m[1][1]*p.m[3][1]+m[2][1]*p.m[3][2]+m[3][1]*p.m[3][3];
			out_.m[0][2]=m[0][2]*p.m[0][0]+m[1][2]*p.m[0][1]+m[2][2]*p.m[0][2]+m[3][2]*p.m[0][3];
			out_.m[1][2]=m[0][2]*p.m[1][0]+m[1][2]*p.m[1][1]+m[2][2]*p.m[1][2]+m[3][2]*p.m[1][3];
			out_.m[2][2]=m[0][2]*p.m[2][0]+m[1][2]*p.m[2][1]+m[2][2]*p.m[2][2]+m[3][2]*p.m[2][3];
			out_.m[3][2]=m[0][2]*p.m[3][0]+m[1][2]*p.m[3][1]+m[2][2]*p.m[3][2]+m[3][2]*p.m[3][3];
			out_.m[0][3]=m[0][3]*p.m[0][0]+m[1][3]*p.m[0][1]+m[2][3]*p.m[0][2]+m[3][3]*p.m[0][3];
			out_.m[1][3]=m[0][3]*p.m[1][0]+m[1][3]*p.m[1][1]+m[2][3]*p.m[1][2]+m[3][3]*p.m[1][3];
			out_.m[2][3]=m[0][3]*p.m[2][0]+m[1][3]*p.m[2][1]+m[2][3]*p.m[2][2]+m[3][3]*p.m[2][3];
			out_.m[3][3]=m[0][3]*p.m[3][0]+m[1][3]*p.m[3][1]+m[2][3]*p.m[3][2]+m[3][3]*p.m[3][3];
			return out_;
		}
	}
	vec4 opBinary (string op) (const ref vec4 vec) const
	{
		if (op=="*")
		{
			return vec4 (m[0][0]*vec.x+m[1][0]*vec.y+m[2][0]*vec.z+m[3][0]*vec.w,
						 m[0][1]*vec.x+m[1][1]*vec.y+m[2][1]*vec.z+m[3][1]*vec.w,
						 m[0][2]*vec.x+m[1][2]*vec.y+m[2][2]*vec.z+m[3][2]*vec.w,
						 m[0][3]*vec.x+m[1][3]*vec.y+m[2][3]*vec.z+m[3][3]*vec.w);
		}
	}
	mat4 opBinary (string op) (const float n) const
	{
		if (op=="+" || op=="-" || op=="/" || op == "*")
		{
			mat4 out_ = m;
			mixin("out_.m[0][0]"~op~"=n; out_.m[0][1]"~op~"=n; out_.m[0][2]"~op~"=n; out_.m[0][3]"~op~"=n;");
			mixin("out_.m[1][0]"~op~"=n; out_.m[1][1]"~op~"=n; out_.m[1][2]"~op~"=n; out_.m[1][3]"~op~"=n;");
			mixin("out_.m[2][0]"~op~"=n; out_.m[2][1]"~op~"=n; out_.m[2][2]"~op~"=n; out_.m[2][3]"~op~"=n;"); 
			mixin("out_.m[3][0]"~op~"=n; out_.m[3][1]"~op~"=n; out_.m[3][2]"~op~"=n; out_.m[3][3]"~op~"=n;");
			return out_;
		}
	}
	void opOpAssign (string op) (const ref mat4 p)
	{
		if (op=="+" || op=="-")
		{
			mixin("m[0][0]"~op~"=p.m[0][0]; m[0][1]"~op~"=p.m[0][1]; m[0][2]"~op~"=p.m[0][2]; m[0][3]"~op~"=p.m[0][3];");
			mixin("m[1][0]"~op~"=p.m[1][0]; m[1][1]"~op~"=p.m[1][1]; m[1][2]"~op~"=p.m[1][2]; m[1][3]"~op~"=p.m[1][3];");
			mixin("m[2][0]"~op~"=p.m[2][0]; m[2][1]"~op~"=p.m[2][1]; m[2][2]"~op~"=p.m[2][2]; m[2][3]"~op~"=p.m[2][3];");
			mixin("m[3][0]"~op~"=p.m[3][0]; m[3][1]"~op~"=p.m[3][1]; m[3][2]"~op~"=p.m[3][2]; m[3][3]"~op~"=p.m[3][3];");
		}
		if (op=="*")
		{
			float t1,t2,t3, t4;
			t1=m[0][0]*p.m[0][0]+m[1][0]*p.m[0][1]+m[2][0]*p.m[0][2]+m[3][0]*p.m[0][3];
			t2=m[0][0]*p.m[1][0]+m[1][0]*p.m[1][1]+m[2][0]*p.m[1][2]+m[3][0]*p.m[1][3];
			t3=m[0][0]*p.m[2][0]+m[1][0]*p.m[2][1]+m[2][0]*p.m[2][2]+m[3][0]*p.m[2][3];
			t4=m[0][0]*p.m[3][0]+m[1][0]*p.m[3][1]+m[2][0]*p.m[3][2]+m[3][0]*p.m[3][3];
			m[0][0]=t1; m[1][0]=t2; m[2][0]=t3; m[3][0]=t4;
			t1=m[0][1]*p.m[0][0]+m[1][1]*p.m[0][1]+m[2][1]*p.m[0][2]+m[3][1]*p.m[0][3];
			t2=m[0][1]*p.m[1][0]+m[1][1]*p.m[1][1]+m[2][1]*p.m[1][2]+m[3][1]*p.m[1][3];
			t3=m[0][1]*p.m[2][0]+m[1][1]*p.m[2][1]+m[2][1]*p.m[2][2]+m[3][1]*p.m[2][3];
			t4=m[0][1]*p.m[3][0]+m[1][1]*p.m[3][1]+m[2][1]*p.m[3][2]+m[3][1]*p.m[3][3];
			m[0][1]=t1; m[1][1]=t2; m[2][1]=t3; m[3][1]=t4;
			t1=m[0][2]*p.m[0][0]+m[1][2]*p.m[0][1]+m[2][2]*p.m[0][2]+m[3][2]*p.m[0][3];
			t2=m[0][2]*p.m[1][0]+m[1][2]*p.m[1][1]+m[2][2]*p.m[1][2]+m[3][2]*p.m[1][3];
			t3=m[0][2]*p.m[2][0]+m[1][2]*p.m[2][1]+m[2][2]*p.m[2][2]+m[3][2]*p.m[2][3];
			t4=m[0][2]*p.m[3][0]+m[1][2]*p.m[3][1]+m[2][2]*p.m[3][2]+m[3][2]*p.m[3][3];
			m[0][2]=t1; m[1][2]=t2; m[2][2]=t3; m[3][2]=t4;
			t1=m[0][3]*p.m[0][0]+m[1][3]*p.m[0][1]+m[2][3]*p.m[0][2]+m[3][3]*p.m[0][3];
			t2=m[0][3]*p.m[1][0]+m[1][3]*p.m[1][1]+m[2][3]*p.m[1][2]+m[3][3]*p.m[1][3];
			t3=m[0][3]*p.m[2][0]+m[1][3]*p.m[2][1]+m[2][3]*p.m[2][2]+m[3][3]*p.m[2][3];
			t4=m[0][3]*p.m[3][0]+m[1][3]*p.m[3][1]+m[2][3]*p.m[3][2]+m[3][3]*p.m[3][3];
			m[0][3]=t1; m[1][3]=t2; m[2][3]=t3; m[3][3]=t4;
		}
	}
	void opOpAssign (string op) (const float n)
	{
		if (op=="+" || op=="-" || op=="*" || op=="*")
		{
			mixin("m[0][0]"~op~"=n; m[0][1]+=n; m[0][2]"~op~"=n; m[0][3]"~op~"=n;");
			mixin("m[1][0]"~op~"=n; m[1][1]+=n; m[1][2]"~op~"=n; m[1][3]"~op~"=n;");
			mixin("m[2][0]"~op~"=n; m[2][1]+=n; m[2][2]"~op~"=n; m[2][3]"~op~"=n;");
			mixin("m[3][0]"~op~"=n; m[3][1]+=n; m[3][2]"~op~"=n; m[3][3]"~op~"=n;");
		}
	}



	ref mat4 initRotation(float angle, float x, float y, float z)
	{
		float c = cos(angle);
		float s = sin(angle);
		float iC = 1.0f - c;
		float iS = 1.0f - s;

		m[0][0] = x*x + (1 - x*x)*c;
		m[0][1] = iC*x*y + z*s;
		m[0][2] = iC*x*z - y*s;
		m[0][3] = 0.0f;
		m[1][0] = iC*x*y - z*s;
		m[1][1] = y*y + (1 - y*y)*c;
		m[1][2] = iC*y*z + x*s;
		m[1][3] = 0.0f;
		m[2][0] = iC*x*z + y*s;
		m[2][1] = iC*y*z - x*s;
		m[2][2] = z*z + (1 - z*z)*c;
		m[2][3] = 0.0f;
		m[3][0] = 0.0f;
		m[3][1] = 0.0f;
		m[3][2] = 0.0f;
		m[3][3] = 1.0f;

		return this;
	}
	ref mat4 initTranslation(const float x, const float y, const float z)
	{
		reset();
		m[3][0] = x;
		m[3][1] = y;
		m[3][2] = z;
		return this;
	}
	ref mat4 initScale(const float x, const float y, const float z)
	{
		reset();
		m[0][0] = x;
		m[1][1] = y;
		m[2][2] = z;
		return this;
	}

	ref mat4 initRotation(float angle, const ref vec3 axis)
	{
		return initRotation(angle, axis.x, axis.y, axis.z);
	}
	ref mat4 initTranslation(ref vec3 trans)
	{
		return initTranslation(trans.x, trans.y, trans.z);
	}
	ref mat4 initScale(ref vec3 scale)
	{
		return initScale(scale.x, scale.y, scale.z);
	}

	ref mat4 initProjection(const float fov, const float width, const float height, const float znear, const float zfar)
	{
		reset();

		float tanHalfFOV = tan(fov / 2.0f);
		m[1][1] = 1.0f / tanHalfFOV;
		m[0][0] = -m[1][1] / (width / height); //negative?
		m[2][2] = zfar*(1.0f / (zfar - znear));
		m[3][2] = (-zfar*znear)*(1.0f / (zfar - znear));
		m[2][3] = 1.0f;
		m[3][3] = 0;
		return this;
	}
	ref mat4 initOrthoProjection(const float left_, const float right_, const float bottom_, const float top_, const float near_, const float far_)
	{
		reset();
		m[0][0] = 2.0f / (right_ - left_);
		m[1][1] = 2.0f / (top_ - bottom_);
		m[2][2] = -2.0f / (far_ - near_);
		m[3][0] = -((right_ + left_) / (right_ - left_));
		m[3][1] = -((top_ + bottom_) / (top_ - bottom_));
		m[3][2] = (far_ + near_) / (far_ - near_);
		return this;
	}
};




struct Quaternion
{
public:
	float x=0, y=0, z=0, w=0;

	static Quaternion opCall (const float x_, const float y_, const float z_, const float w_)
	{
		Quaternion out_;
		out_.x = x_;
		out_.y = y_;
		out_.z = z_;
		out_.w = w_;
		return out_;
	}
	static Quaternion opCall (const ref vec4 v)
	{
		Quaternion out_;
		out_.x = v.x;
		out_.y = v.y;
		out_.z = v.z;
		out_.w = v.w;
		return out_;
	}
	static Quaternion opCall (const ref vec2 v1, const ref vec2 v2)
	{
		Quaternion out_;
		out_.x = v2.x;
		out_.y = v2.y;
		out_.z = v2.x;
		out_.w = v2.y;
		return out_;
	}
	static Quaternion opCall (const float f1, const float f2, const ref vec2 v)
	{
		Quaternion out_;
		out_.x = f1;
		out_.y = f2;
		out_.z = v.x;
		out_.w = v.y;
		return out_;
	}
	static Quaternion opCall (const ref vec2 v, const float f1, const float f2)
	{
		Quaternion out_;
		out_.x = v.x;
		out_.y = v.y;
		out_.z = f1;
		out_.w = f2;
		return out_;
	}
	static Quaternion opCall (const float f1, const ref vec2 v, const float f2)
	{
		Quaternion out_;
		out_.x = f1;
		out_.y = v.x;
		out_.z = v.y;
		out_.w = f2;
		return out_;
	}
	static Quaternion opCall (const ref vec3 v, const float f)
	{
		Quaternion out_;
		out_.x = v.x;
		out_.y = v.y;
		out_.z = v.z;
		out_.w = f;
		return out_;
	}
	static Quaternion opCall (const float f, const ref vec3 v)
	{
		Quaternion out_;
		out_.x = f;
		out_.y = v.x;
		out_.z = v.y;
		out_.w = v.z;
		return out_;
	}

	void reset()
	{
		x = 0;
		y = 0;
		z = 0;
		w = 0;
	}
	float length() const
	{
		return sqrt(x*x + y*y + z*z + w*w);
	}
	float lengthSquared() const
	{
		return x*x + y*y + z*z + w*w;
	}
	ref Quaternion normalize()
	{
		float len = length();
		x /= len;
		y /= len;
		z /= len;
		w /= len;
		return this;
	}
	Quaternion conjugate() const
	{
		return Quaternion(-x, -y, -z, w);
	}
	ref Quaternion turnConjugate()
	{
		x = -x;
		y = -y;
		z = -z;
		return this;
	}
	
	Quaternion opBinary (string op) (const ref Quaternion quat) const
	{
		if (op=="*")
		{
			return Quaternion
				(
				 x*quat.w + w*quat.x + y*quat.z - z*quat.y,
				 y*quat.w + w*quat.y + z*quat.x - x*quat.z,
				 z*quat.w + w*quat.z + x*quat.y - y*quat.x,
				 w*quat.w - x*quat.x - y*quat.y - z*quat.z
				 );
		}
	}
	Quaternion opBinary (string op) (const ref vec3 vec) const
	{
		return Quaternion
			(
			 w*vec.x + y*vec.z - z*vec.y,
			 w*vec.y + z*vec.x - x*vec.z,
			 w*vec.z + x*vec.y - y*vec.x,
			 -x*vec.x - y*vec.y - z*vec.z
			 );
	}
	void opOpAssign (string op) (const ref Quaternion quat)
	{
		if (op=="*")
		{
			x = x*quat.w + w*quat.x + y*quat.z - z*quat.y;
			y = y*quat.w + w*quat.y + z*quat.x - x*quat.z;
			z = z*quat.w + w*quat.z + x*quat.y - y*quat.x;
			w = w*quat.w - x*quat.x - y*quat.y - z*quat.z;
		}
	}
	void opOpAssign (string op) (const ref vec3 vec)
	{
		if (op=="*")
		{
			x = w*vec.x + y*vec.z - z*vec.y;
			y = w*vec.y + z*vec.x - x*vec.z;
			z = w*vec.z + x*vec.y - y*vec.x;
			w = -x*vec.x - y*vec.y - z*vec.z;
		}
	}
};