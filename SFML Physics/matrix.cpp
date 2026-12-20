#include "stdafx.h"

#include <math.h>
#include "matrix.h"
#include <string>
using namespace std;

namespace math
{

float dot (const vec2& v1, const vec2& v2)
{
	return v1.x*v2.x+v1.y*v2.y;
}
float dot (const vec3& v1, const vec3& v2)
{
	return v1.x*v2.x+v1.y*v2.y+v1.z*v2.z;
}
float dot (const vec4& v1, const vec4& v2)
{
	return v1.x*v2.x+v1.y*v2.y+v1.z*v2.z+v1.w*v2.w;
}

float cross (const vec2& v1, const vec2& v2)
{
	return v1.x*v2.y-v1.y*v2.x;
}
vec3 cross (const vec3& v1, const vec3& v2)
{
	vec3 out;
	out.x = v1.y*v2.z-v1.z*v2.y;
	out.y = v1.z*v2.x-v1.x*v2.z;
	out.z = v1.x*v2.y-v1.y*v2.x;
	return out;
}

vec2::vec2 ()
{
	reset();
}
vec2::vec2 (const float x_, const float y_)
{
	x=x_;
	y=y_;
}
vec2::vec2 (const float direction)
{
	x = cos(direction);
	y = sin(direction);
}
inline float vec2::angle () const
{
	return atan2(y,x);
}
inline float vec2::lengthSquared() const
{
	return x*x+y*y;
}
inline float vec2::length () const
{
	return sqrt(x*x+y*y);
}
float vec2::distance(const vec2& v) const
{
	return sqrtf((x - v.x)*(x - v.x) + (y - v.y)*(y - v.y));
}
float vec2::distanceSquared(const vec2& v) const
{
	return (x - v.x)*(x - v.x) + (y - v.y)*(y - v.y);
}

vec2 vec2::operator * (const float n) const
{
	vec2 out;
	out.x=x*n;
	out.y=y*n;
	return out;
}
vec2 vec2::operator / (const float n) const
{
	vec2 out;
	out.x=x/n;
	out.y=y/n;
	return out;
}
vec2 vec2::operator + (const float n) const
{
	vec2 out;
	out.x=x+n;
	out.y=y+n;
	return out;
}
vec2 vec2::operator - (const float n) const
{
	vec2 out;
	out.x=x-n;
	out.y=y-n;
	return out;
}
void  vec2::operator *= (const float n)
{
	x*=n;
	y*=n;
}
void vec2::operator /= (const float n)
{
	x/=n;
	y/=n;
}
void vec2::operator += (const float n)
{
	x+=n;
	y+=n;
}
void vec2::operator -= (const float n)
{
	x-=n;
	y-=n;
}
bool vec2::operator == (const vec2& vec)
{
	return x == vec.x && y == vec.y;
}
inline float vec2::dot (const vec2& v) const
{
	return math::dot (*this, v);
}
inline float vec2::cross (const vec2& v) const
{
	return math::cross (*this, v);
}
vec2& vec2::normalize ()
{
	float lenDivisor = 1.f/length();
	x*=lenDivisor;
	y*=lenDivisor;
	return *this;
}

vec2 vec2::operator + (const vec2& vec) const
{
	return vec2(x + vec.x, y + vec.y);
}
vec2 vec2::operator - (const vec2& vec) const
{
	return vec2(x - vec.x, y - vec.y);
}
void vec2::operator += (const vec2& vec)
{
	x += vec.x;
	y += vec.y;
}
void vec2::operator -= (const vec2& vec)
{
	x -= vec.x;
	y -= vec.y;
}

vec2 vec2::xy() { return vec2(x, y); } vec2 vec2::yx() { return vec2(y, x); }

void vec2::reset()
{
	x = 0;
	y = 0;
}


vec3::vec3 ()
{
	reset();
}
vec3::vec3 (const float x_, const float y_, const float z_)
{
	x=x_;
	y=y_;
	z=z_;
}

vec3::vec3(vec2& v, float f)
{
	x = v.x;
	y = v.y;
	z = f;
}
vec3::vec3(float f, vec2& v)
{
	x = f;
	y = v.x;
	z = v.y;
}

inline float vec3::lengthSquared() const
{
	return x*x+y*y+z*z;
}
inline float vec3::length () const
{
	return sqrt(x*x+y*y+z*z);
}
float vec3::distance(const vec3& v) const
{
	return sqrtf((x - v.x)*(x - v.x) + (y - v.y)*(y - v.y) + (z - v.z)*(z - v.z));
}
float vec3::distanceSquared(const vec3& v) const
{
	return (x - v.x)*(x - v.x) + (y - v.y)*(y - v.y) + (z - v.z)*(z - v.z);
}

vec3 vec3::operator * (const float n) const
{
	vec3 out;
	out.x=x*n;
	out.y=y*n;
	out.z=z*n;
	return out;
}
vec3 vec3::operator / (const float n) const
{
	vec3 out;
	out.x=x/n;
	out.y=y/n;
	out.z=z/n;
	return out;
}
vec3 vec3::operator + (const float n) const
{
	vec3 out;
	out.x=x+n;
	out.y=y+n;
	out.z=z+n;
	return out;
}
vec3 vec3::operator - (const float n) const
{
	vec3 out;
	out.x=x-n;
	out.y=y-n;
	out.z=z-n;
	return out;
}
void  vec3::operator *= (const float n)
{
	x*=n;
	y*=n;
	z*=n;
}
void vec3::operator /= (const float n)
{
	x/=n;
	y/=n;
	z/=n;
}
void vec3::operator += (const float n)
{
	x+=n;
	y+=n;
	z+=n;
}
void vec3::operator -= (const float n)
{
	x-=n;
	y-=n;
	z-=n;
}
bool vec3::operator == (const vec3& vec)
{
	return x == vec.x && y == vec.y && z == vec.z;
}
inline float vec3::dot (const vec3& v) const
{
	return math::dot (*this, v);
}
inline vec3 vec3::cross (const vec3& v) const
{
	return math::cross (*this, v);
}
vec3& vec3::normalize ()
{
	float lenDivisor = 1.f/length();
	x*=lenDivisor;
	y*=lenDivisor;
	z*=lenDivisor;
	return *this;
}


vec3 vec3::operator + (const vec3& vec) const
{
	return vec3(x + vec.x, y + vec.y, z + vec.z);
}
vec3 vec3::operator - (const vec3& vec) const
{
	return vec3(x - vec.x, y - vec.y, z - vec.z);
}
void vec3::operator += (const vec3& vec)
{
	x += vec.x;
	y += vec.y;
	z += vec.z;
}
void vec3::operator -= (const vec3& vec)
{
	x -= vec.x;
	y -= vec.y;
	z -= vec.z;
}

vec3& vec3::rotate(const float angle, const vec3& axis)
{
	float sinHalfAngle = sinf(angle / 2.f);
	float cosHalfAngle = cosf(angle / 2.f);

	math::mat4 rotationmat;
	rotationmat.initRotation(angle, axis);

	*this = (rotationmat*math::vec4(*this,1)).xyz();
	return *this;
}

void vec3::reset()
{
	x = 0;
	y = 0;
	z = 0;
}

vec3 vec3::xyz() { return vec3(x, y, z); } vec3 vec3::xzy() { return vec3(x, z, y); }
vec3 vec3::yxz() { return vec3(y, x, z); } vec3 vec3::yzx() { return vec3(y, z, x); }
vec3 vec3::zxy() { return vec3(z, x, y); } vec3 vec3::zyx() { return vec3(z, y, x); }

vec2 vec3::xy() { return vec2(x, y); } vec2 vec3::yx() { return vec2(y, x); }
vec2 vec3::xz() { return vec2(x, z); } vec2 vec3::zx() { return vec2(z, x); }
vec2 vec3::yz() { return vec2(y, z); } vec2 vec3::zy() { return vec2(z, y); }


vec4::vec4 ()
{
	reset();
}
vec4::vec4 (const float x_, const float y_, const float z_, const float w_)
{
	x=x_;
	y=y_;
	z=z_;
	w=w_;
}
vec4::vec4(const vec2& v1, const vec2& v2)
{
	x = v2.x;
	y = v2.y;
	z = v2.x;
	w = v2.y;
}
vec4::vec4(const float f1, const float f2, const vec2& v)
{
	x = f1;
	y = f2;
	z = v.x;
	w = v.y;
}
vec4::vec4(const vec2& v, const float f1, const float f2)
{
	x = v.x;
	y = v.y;
	z = f1;
	w = f2;
}
vec4::vec4(const float f1, const vec2& v, const float f2)
{
	x = f1;
	y = v.x;
	z = v.y;
	w = f2;
}
vec4::vec4(const vec3& v, const float f)
{
	x = v.x;
	y = v.y;
	z = v.z;
	w = f;
}
vec4::vec4(const float f, const vec3& v)
{
	x = f;
	y = v.x;
	z = v.y;
	w = v.z;
}

inline float vec4::lengthSquared() const
{
	return x*x+y*y+z*z+w*w;
}
inline float vec4::length () const
{
	return sqrt(x*x+y*y+z*z+w*w);
}
float vec4::distance(const vec4& v) const
{
	return sqrtf((x - v.x)*(x - v.x) + (y - v.y)*(y - v.y) + (z - v.z)*(z - v.z) + (w-v.w)*(w-v.w));
}
float vec4::distanceSquared(const vec4& v) const
{
	return (x - v.x)*(x - v.x) + (y - v.y)*(y - v.y) + (z - v.z)*(z - v.z) + (w - v.w)*(w - v.w);
}

vec4 vec4::operator * (const float n) const
{
	vec4 out;
	out.x=x*n;
	out.y=y*n;
	out.z=z*n;
	out.w=w*n;
	return out;
}
vec4 vec4::operator / (const float n) const
{
	vec4 out;
	out.x=x/n;
	out.y=y/n;
	out.z=z/n;
	out.w=w/n;
	return out;
}
vec4 vec4::operator + (const float n) const
{
	vec4 out;
	out.x=x+n;
	out.y=y+n;
	out.z=z+n;
	out.w=w+n;
	return out;
}
vec4 vec4::operator - (const float n) const
{
	vec4 out;
	out.x=x-n;
	out.y=y-n;
	out.z=z-n;
	out.w=w-n;
	return out;
}
void vec4::operator *= (const float n)
{
	x*=n;
	y*=n;
	z*=n;
	w*=n;
}
void  vec4::operator /= (const float n)
{
	x/=n;
	y/=n;
	z/=n;
	w/=n;
}
void  vec4::operator += (const float n)
{
	x+=n;
	y+=n;
	z+=n;
	w+=n;
}
void  vec4::operator -= (const float n)
{
	x-=n;
	y-=n;
	z-=n;
	w-=n;
}
bool vec4::operator == (const vec4& vec)
{
	return x == vec.x && y == vec.y && z == vec.z && w==vec.w;
}
inline float vec4::dot (const vec4& v) const
{
	return math::dot (*this, v);
}
vec4& vec4::normalize ()
{
	float lenDivisor = 1.f/length();
	x*=lenDivisor;
	y*=lenDivisor;
	z*=lenDivisor;
	w*=lenDivisor;
	return *this;
}

vec4 vec4::operator + (const vec4& vec) const
{
	return vec4(x + vec.x, y + vec.y, z + vec.z, w + vec.w);
}
vec4 vec4::operator - (const vec4& vec) const
{
	return vec4(x - vec.x, y - vec.y, z - vec.z, w - vec.w);
}
void vec4::operator += (const vec4& vec)
{
	x += vec.x;
	y += vec.y;
	z += vec.z;
	w += vec.w;
}
void vec4::operator -= (const vec4& vec)
{
	x -= vec.x;
	y -= vec.y;
	z -= vec.z;
	w -= vec.w;
}

void vec4::reset()
{
	x = 0;
	y = 0;
	z = 0;
	w = 0;
}

vec4 vec4::xyzw() {return vec4(x,y,z,w);} vec4 vec4::xywz() {return vec4(x,y,w,z);}
vec4 vec4::xzwy() {return vec4(x,z,w,y);} vec4 vec4::xzyw() {return vec4(x,z,y,w);}
vec4 vec4::xwzy() {return vec4(x,w,z,y);} vec4 vec4::xwyz() {return vec4(x,w,y,z);}
vec4 vec4::yxzw() {return vec4(y,x,z,w);} vec4 vec4::yxwz() {return vec4(y,x,w,z);}
vec4 vec4::yzwx() {return vec4(y,z,w,x);} vec4 vec4::yzxw() {return vec4(y,z,x,w);}
vec4 vec4::ywzx() {return vec4(y,w,z,x);} vec4 vec4::ywxz() {return vec4(y,w,x,z);}
vec4 vec4::zyxw() {return vec4(z,y,x,w);} vec4 vec4::zywx() {return vec4(z,y,w,x);}
vec4 vec4::zxwy() {return vec4(z,x,w,y);} vec4 vec4::zxyw() {return vec4(z,x,y,w);}
vec4 vec4::zwxy() {return vec4(z,w,x,y);} vec4 vec4::zwyx() {return vec4(z,w,y,x);}
vec4 vec4::wyzx() {return vec4(w,y,z,x);} vec4 vec4::wyxz() {return vec4(w,y,x,z);}
vec4 vec4::wzxy() {return vec4(w,z,x,y);} vec4 vec4::wzyx() {return vec4(w,z,y,x);}
vec4 vec4::wxzy() {return vec4(w,x,z,y);} vec4 vec4::wxyz() {return vec4(w,x,y,z);}

vec3 vec4::xyz() {return vec3(x,y,z);} vec3 vec4::xzy() {return vec3(x,z,y);}
vec3 vec4::yxz() {return vec3(y,x,z);} vec3 vec4::yzx() {return vec3(y,z,x);}
vec3 vec4::zxy() {return vec3(z,x,y);} vec3 vec4::zyx() {return vec3(z,y,x);}
vec3 vec4::wyz() {return vec3(w,y,z);} vec3 vec4::wzy() {return vec3(w,z,y);}
vec3 vec4::ywz() {return vec3(y,w,z);} vec3 vec4::yzw() {return vec3(y,z,w);}
vec3 vec4::zwy() {return vec3(z,w,y);} vec3 vec4::zyw() {return vec3(z,y,w);}
vec3 vec4::xyw() {return vec3(x,y,w);} vec3 vec4::xwy() {return vec3(x,w,y);}
vec3 vec4::yxw() {return vec3(y,x,w);} vec3 vec4::ywx() {return vec3(y,w,x);}
vec3 vec4::wxy() {return vec3(w,x,y);} vec3 vec4::wyx() {return vec3(w,y,x);}
vec3 vec4::xwz() {return vec3(x,w,z);} vec3 vec4::xzw() {return vec3(x,z,w);}
vec3 vec4::wxz() {return vec3(w,x,z);} vec3 vec4::wzx() {return vec3(w,z,x);}
vec3 vec4::zxw() {return vec3(z,x,w);} vec3 vec4::zwx() {return vec3(z,w,x);}

vec2 vec4::xy() {return vec2(x,y);} vec2 vec4::yx() {return vec2(y,x);}
vec2 vec4::xz() {return vec2(x,z);} vec2 vec4::zx() {return vec2(z,x);}
vec2 vec4::xw() {return vec2(x,w);} vec2 vec4::wx() {return vec2(w,x);}
vec2 vec4::yz() {return vec2(y,z);} vec2 vec4::zy() {return vec2(z,y);}
vec2 vec4::wz() {return vec2(w,z);} vec2 vec4::zw() {return vec2(z,w);}


Quaternion::Quaternion()
{
	reset();
}
Quaternion::Quaternion(const float x_, const float y_, const float z_, const float w_)
{
	x = x_;
	y = y_;
	z = z_;
	w = w_;
}
Quaternion::Quaternion(const vec4& v)
{
	x = v.x;
	y = v.y;
	z = v.z;
	w = v.w;
}
Quaternion::Quaternion(const vec2& v1, const vec2& v2)
{
	x = v2.x;
	y = v2.y;
	z = v2.x;
	w = v2.y;
}
Quaternion::Quaternion(const float f1, const float f2, const vec2& v)
{
	x = f1;
	y = f2;
	z = v.x;
	w = v.y;
}
Quaternion::Quaternion(const vec2& v, const float f1, const float f2)
{
	x = v.x;
	y = v.y;
	z = f1;
	w = f2;
}
Quaternion::Quaternion(const float f1, const vec2& v, const float f2)
{
	x = f1;
	y = v.x;
	z = v.y;
	w = f2;
}
Quaternion::Quaternion(const vec3& v, const float f)
{
	x = v.x;
	y = v.y;
	z = v.z;
	w = f;
}
Quaternion::Quaternion(const float f, const vec3& v)
{
	x = f;
	y = v.x;
	z = v.y;
	w = v.z;
}

void Quaternion::reset()
{
	x = 0;
	y = 0;
	z = 0;
	w = 0;
}
float Quaternion::length() const
{
	return sqrtf(x*x + y*y + z*z + w*w);
}
float Quaternion::lengthSquared() const
{
	return x*x + y*y + z*z + w*w;
}
Quaternion& Quaternion::normalize()
{
	float len = length();
	x /= len;
	y /= len;
	z /= len;
	w /= len;
	return *this;
}
Quaternion Quaternion::conjugate() const
{
	return Quaternion(-x, -y, -z, w);
}
Quaternion& Quaternion::turnConjugate()
{
	x = -x;
	y = -y;
	z = -z;
	return *this;
}
Quaternion Quaternion::operator * (const Quaternion& quat) const
{
	Quaternion out
		(
		x*quat.w + w*quat.x + y*quat.z - z*quat.y,
		y*quat.w + w*quat.y + z*quat.x - x*quat.z,
		z*quat.w + w*quat.z + x*quat.y - y*quat.x,
		w*quat.w - x*quat.x - y*quat.y - z*quat.z
		);
	return out;
}
void Quaternion::operator *= (const Quaternion& quat)
{
	Quaternion out
		(
		x*quat.w + w*quat.x + y*quat.z - z*quat.y,
		y*quat.w + w*quat.y + z*quat.x - x*quat.z,
		z*quat.w + w*quat.z + x*quat.y - y*quat.x,
		w*quat.w - x*quat.x - y*quat.y - z*quat.z
		);
	x = out.x;
	y = out.y;
	z = out.z;
	w = out.w;
}
Quaternion Quaternion::operator * (const vec3& vec) const
{
	Quaternion out
		(
		w*vec.x + y*vec.z - z*vec.y,
		w*vec.y + z*vec.x - x*vec.z,
		w*vec.z + x*vec.y - y*vec.x,
		-x*vec.x - y*vec.y - z*vec.z
		);
	return out;
}
void Quaternion::operator *= (const vec3& vec)
{
	Quaternion out
		(
		w*vec.x + y*vec.z - z*vec.y,
		w*vec.y + z*vec.x - x*vec.z,
		w*vec.z + x*vec.y - y*vec.x,
		-x*vec.x - y*vec.y - z*vec.z
		);
	x = out.x;
	y = out.y;
	z = out.z;
	w = out.w;
}



mat4::mat4 ()
{
	reset();
}
mat4::mat4 (const float n)
{
	reset();
	m[0][0]=n; m[1][1]=n;
	m[2][2]=n; m[3][3]=n;
}
void mat4::reset()
{
	m[0][0] = 1; m[0][1] = 0; m[0][2] = 0; m[0][3] = 0;
	m[1][0] = 0; m[1][1] = 1; m[1][2] = 0; m[1][3] = 0;
	m[2][0] = 0; m[2][1] = 0; m[2][2] = 1; m[2][3] = 0;
	m[3][0] = 0; m[3][1] = 0; m[3][2] = 0; m[3][3] = 1;
}
mat4 mat4::operator * (const mat4& p) const
{
	mat4 out;
	out.m[0][0]=m[0][0]*p.m[0][0]+m[1][0]*p.m[0][1]+m[2][0]*p.m[0][2]+m[3][0]*p.m[0][3];
	out.m[1][0]=m[0][0]*p.m[1][0]+m[1][0]*p.m[1][1]+m[2][0]*p.m[1][2]+m[3][0]*p.m[1][3];
	out.m[2][0]=m[0][0]*p.m[2][0]+m[1][0]*p.m[2][1]+m[2][0]*p.m[2][2]+m[3][0]*p.m[2][3];
	out.m[3][0]=m[0][0]*p.m[3][0]+m[1][0]*p.m[3][1]+m[2][0]*p.m[3][2]+m[3][0]*p.m[3][3];
	out.m[0][1]=m[0][1]*p.m[0][0]+m[1][1]*p.m[0][1]+m[2][1]*p.m[0][2]+m[3][1]*p.m[0][3];
	out.m[1][1]=m[0][1]*p.m[1][0]+m[1][1]*p.m[1][1]+m[2][1]*p.m[1][2]+m[3][1]*p.m[1][3];
	out.m[2][1]=m[0][1]*p.m[2][0]+m[1][1]*p.m[2][1]+m[2][1]*p.m[2][2]+m[3][1]*p.m[2][3];
	out.m[3][1]=m[0][1]*p.m[3][0]+m[1][1]*p.m[3][1]+m[2][1]*p.m[3][2]+m[3][1]*p.m[3][3];
	out.m[0][2]=m[0][2]*p.m[0][0]+m[1][2]*p.m[0][1]+m[2][2]*p.m[0][2]+m[3][2]*p.m[0][3];
	out.m[1][2]=m[0][2]*p.m[1][0]+m[1][2]*p.m[1][1]+m[2][2]*p.m[1][2]+m[3][2]*p.m[1][3];
	out.m[2][2]=m[0][2]*p.m[2][0]+m[1][2]*p.m[2][1]+m[2][2]*p.m[2][2]+m[3][2]*p.m[2][3];
	out.m[3][2]=m[0][2]*p.m[3][0]+m[1][2]*p.m[3][1]+m[2][2]*p.m[3][2]+m[3][2]*p.m[3][3];
	out.m[0][3]=m[0][3]*p.m[0][0]+m[1][3]*p.m[0][1]+m[2][3]*p.m[0][2]+m[3][3]*p.m[0][3];
	out.m[1][3]=m[0][3]*p.m[1][0]+m[1][3]*p.m[1][1]+m[2][3]*p.m[1][2]+m[3][3]*p.m[1][3];
	out.m[2][3]=m[0][3]*p.m[2][0]+m[1][3]*p.m[2][1]+m[2][3]*p.m[2][2]+m[3][3]*p.m[2][3];
	out.m[3][3]=m[0][3]*p.m[3][0]+m[1][3]*p.m[3][1]+m[2][3]*p.m[3][2]+m[3][3]*p.m[3][3];
	return out;
}
vec4 mat4::operator* (const vec4& vec)
{
	return vec4 (
		m[0][0]*vec.x+m[1][0]*vec.y+m[2][0]*vec.z+m[3][0]*vec.w,
		m[0][1]*vec.x+m[1][1]*vec.y+m[2][1]*vec.z+m[3][1]*vec.w,
		m[0][2]*vec.x+m[1][2]*vec.y+m[2][2]*vec.z+m[3][2]*vec.w,
		m[0][3]*vec.x+m[1][3]*vec.y+m[2][3]*vec.z+m[3][3]*vec.w);
}
mat4 mat4::operator* (const float n) const
{
	mat4 out;
	memcpy (out.m, m, 16*sizeof(float));
	out.m[0][0]*=n; out.m[0][1]*=n; out.m[0][2]*=n; out.m[0][3]*=n; 
	out.m[1][0]*=n; out.m[1][1]*=n; out.m[1][2]*=n; out.m[1][3]*=n; 
	out.m[2][0]*=n; out.m[2][1]*=n; out.m[2][2]*=n; out.m[2][3]*=n; 
	out.m[3][0]*=n; out.m[3][1]*=n; out.m[3][2]*=n; out.m[3][3]*=n;
	return out;
}
mat4 mat4::operator+ (const mat4& p) const
{
	mat4 out;
	out.m[0][0]=m[0][0]+p.m[0][0]; out.m[0][1]=m[0][1]+p.m[0][1];
	out.m[0][2]=m[0][2]+p.m[0][2]; out.m[0][3]=m[0][3]+p.m[0][3];
	out.m[1][0]=m[1][0]+p.m[1][0]; out.m[1][1]=m[1][1]+p.m[1][1];
	out.m[1][2]=m[1][2]+p.m[1][2]; out.m[1][3]=m[1][3]+p.m[1][3];
	out.m[2][0]=m[2][0]+p.m[2][0]; out.m[2][1]=m[2][1]+p.m[2][1];
	out.m[2][2]=m[2][2]+p.m[2][2]; out.m[2][3]=m[2][3]+p.m[2][3];
	out.m[3][0]=m[3][0]+p.m[3][0]; out.m[3][1]=m[3][1]+p.m[3][1];
	out.m[3][2]=m[3][2]+p.m[3][2]; out.m[3][3]=m[3][3]+p.m[3][3];
	return out;
}
mat4 mat4::operator- (const mat4& p) const
{
	mat4 out;
	out.m[0][0]=m[0][0]-p.m[0][0]; out.m[0][1]=m[0][1]-p.m[0][1];
	out.m[0][2]=m[0][2]-p.m[0][2]; out.m[0][3]=m[0][3]-p.m[0][3];
	out.m[1][0]=m[1][0]-p.m[1][0]; out.m[1][1]=m[1][1]-p.m[1][1];
	out.m[1][2]=m[1][2]-p.m[1][2]; out.m[1][3]=m[1][3]-p.m[1][3];
	out.m[2][0]=m[2][0]-p.m[2][0]; out.m[2][1]=m[2][1]-p.m[2][1];
	out.m[2][2]=m[2][2]-p.m[2][2]; out.m[2][3]=m[2][3]-p.m[2][3];
	out.m[3][0]=m[3][0]-p.m[3][0]; out.m[3][1]=m[3][1]-p.m[3][1];
	out.m[3][2]=m[3][2]-p.m[3][2]; out.m[3][3]=m[3][3]-p.m[3][3];
	return out;
}

mat4 mat4::operator / (const float n) const
{
	mat4 out;
	memcpy (out.m, m, 16*sizeof(float));
	out.m[0][0]/=n; out.m[0][1]/=n; out.m[0][2]/=n; out.m[0][3]/=n;
	out.m[1][0]/=n; out.m[1][1]/=n; out.m[1][2]/=n; out.m[1][3]/=n; 
	out.m[2][0]/=n; out.m[2][1]/=n; out.m[2][2]/=n; out.m[2][3]/=n; 
	out.m[3][0]/=n; out.m[3][1]/=n; out.m[3][2]/=n; out.m[3][3]/=n;
	return out;
}
mat4 mat4::operator+ (const float n) const
{
	mat4 out;
	memcpy (out.m, m, 16*sizeof(float));
	out.m[0][0]+=n; out.m[0][1]+=n; out.m[0][2]+=n; out.m[0][3]+=n;
	out.m[1][0]+=n; out.m[1][1]+=n; out.m[1][2]+=n; out.m[1][3]+=n; 
	out.m[2][0]+=n; out.m[2][1]+=n; out.m[2][2]+=n; out.m[2][3]+=n; 
	out.m[3][0]+=n; out.m[3][1]+=n; out.m[3][2]+=n; out.m[3][3]+=n;
	return out;
}
mat4 mat4::operator- (const float n) const
{
	mat4 out;
	memcpy (out.m, m, 16*sizeof(float));
	out.m[0][0]-=n; out.m[0][1]-=n; out.m[0][2]-=n; out.m[0][3]-=n; 
	out.m[1][0]-=n; out.m[1][1]-=n; out.m[1][2]-=n; out.m[1][3]-=n; 
	out.m[2][0]-=n; out.m[2][1]-=n; out.m[2][2]-=n; out.m[2][3]-=n; 
	out.m[3][0]-=n; out.m[3][1]-=n; out.m[3][2]-=n; out.m[3][3]-=n;
	return out;
}
void mat4::operator *= (const mat4& p)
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
void mat4::operator *= (const float n)
{
	m[0][0]*=n; m[0][1]*=n; m[0][2]*=n; m[0][3]*=n; 
	m[1][0]*=n; m[1][1]*=n; m[1][2]*=n; m[1][3]*=n; 
	m[2][0]*=n; m[2][1]*=n; m[2][2]*=n; m[2][3]*=n; 
	m[3][0]*=n; m[3][1]*=n; m[3][2]*=n; m[3][3]*=n;
}
void mat4::operator /= (const float n)
{
	m[0][0]/=n; m[0][1]/=n; m[0][2]/=n; m[0][3]/=n; 
	m[1][0]/=n; m[1][1]/=n; m[1][2]/=n; m[1][3]/=n; 
	m[2][0]/=n; m[2][1]/=n; m[2][2]/=n; m[2][3]/=n; 
	m[3][0]/=n; m[3][1]/=n; m[3][2]/=n; m[3][3]/=n;
}
void mat4::operator += (const mat4& p)
{
	m[0][0]+=p.m[0][0]; m[0][1]+=p.m[0][1];
	m[0][2]+=p.m[0][2]; m[0][3]+=p.m[0][3];
	m[1][0]+=p.m[1][0]; m[1][1]+=p.m[1][1];
	m[1][2]+=p.m[1][2]; m[1][3]+=p.m[1][3];
	m[2][0]+=p.m[2][0]; m[2][1]+=p.m[2][1];
	m[2][2]+=p.m[2][2]; m[2][3]+=p.m[2][3];
	m[3][0]+=p.m[3][0]; m[3][1]+=p.m[3][1];
	m[3][2]+=p.m[3][2]; m[3][3]+=p.m[3][3];
}
void mat4::operator += (const float n)
{
	m[0][0]+=n; m[0][1]+=n; m[0][2]+=n; m[0][3]+=n; 
	m[1][0]+=n; m[1][1]+=n; m[1][2]+=n; m[1][3]+=n; 
	m[2][0]+=n; m[2][1]+=n; m[2][2]+=n; m[2][3]+=n; 
	m[3][0]+=n; m[3][1]+=n; m[3][2]+=n; m[3][3]+=n;
}
void mat4::operator  -= (const mat4& p)
{
	m[0][0]-=p.m[0][0]; m[0][1]-=p.m[0][1];
	m[0][2]-=p.m[0][2]; m[0][3]-=p.m[0][3];
	m[1][0]-=p.m[1][0]; m[1][1]-=p.m[1][1];
	m[1][2]-=p.m[1][2]; m[1][3]-=p.m[1][3];
	m[2][0]-=p.m[2][0]; m[2][1]-=p.m[2][1];
	m[2][2]-=p.m[2][2]; m[2][3]-=p.m[2][3];
	m[3][0]-=p.m[3][0]; m[3][1]-=p.m[3][1];
	m[3][2]-=p.m[3][2]; m[3][3]-=p.m[3][3];
}
void mat4::operator  -= (const float n)
{
	m[0][0]-=n; m[0][1]-=n; m[0][2]-=n; m[0][3]-=n; 
	m[1][0]-=n; m[1][1]-=n; m[1][2]-=n; m[1][3]-=n; 
	m[2][0]-=n; m[2][1]-=n; m[2][2]-=n; m[2][3]-=n; 
	m[3][0]-=n; m[3][1]-=n; m[3][2]-=n; m[3][3]-=n;
}

mat4& mat4::initRotation(float angle, float x, float y, float z)
{
	float c = cosf(angle);
	float s = sinf(angle);
	float iC = 1.f - c;
	float iS = 1.f - s;

	m[0][0] = x*x + (1 - x*x)*c;
	m[0][1] = iC*x*y + z*s;
	m[0][2] = iC*x*z - y*s;
	m[0][3] = 0.f;
	m[1][0] = iC*x*y - z*s;
	m[1][1] = y*y + (1 - y*y)*c;
	m[1][2] = iC*y*z + x*s;
	m[1][3] = 0.f;
	m[2][0] = iC*x*z + y*s;
	m[2][1] = iC*y*z - x*s;
	m[2][2] = z*z + (1 - z*z)*c;
	m[2][3] = 0.f;
	m[3][0] = 0.f;
	m[3][1] = 0.f;
	m[3][2] = 0.f;
	m[3][3] = 1.f;

	return *this;
}
mat4& mat4::initTranslation(const float x, const float y, const float z)
{
	reset();
	m[3][0] = x;
	m[3][1] = y;
	m[3][2] = z;
	return *this;
}
mat4& mat4::initScale(const float x, const float y, const float z)
{
	reset();
	m[0][0] = x;
	m[1][1] = y;
	m[2][2] = z;
	return *this;
}

inline mat4& mat4::initRotation(float angle, const vec3& axis)
{
	return initRotation(angle, axis.x, axis.y, axis.z);
}
inline mat4& mat4::initTranslation(vec3& trans)
{
	return initTranslation(trans.x, trans.y, trans.z);
}
inline mat4& mat4::initScale(vec3& scale)
{
	return initScale(scale.x, scale.y, scale.z);
}

mat4& mat4::initProjection(const float fov, const float width, const float height, const float znear, const float zfar)
{
	reset();

	float tanHalfFOV = tanf(fov / 2.f);
	m[1][1] = 1.f / tanHalfFOV;
	m[0][0] = -m[1][1] / (width / height); //negative?
	m[2][2] = zfar*(1.f / (zfar - znear));
	m[3][2] = (-zfar*znear)*(1.f / (zfar - znear));
	m[2][3] = 1.f;
	m[3][3] = 0;
	return *this;
}
mat4& mat4::initOrthoProjection(const float left_, const float right_, const float bottom_, const float top_, const float near_, const float far_)
{
	reset();
	m[0][0] = 2.f / (right_ - left_);
	m[1][1] = 2.f / (top_ - bottom_);
	m[2][2] = -2.f / (far_ - near_);
	m[3][0] = -((right_ + left_) / (right_ - left_));
	m[3][1] = -((top_ + bottom_) / (top_ - bottom_));
	m[3][2] = (far_ + near_) / (far_ - near_);
	return *this;
}



mat3::mat3 ()
{
	reset();
}
mat3::mat3 (const float n)
{
	reset();
	m[0][0]=n;
	m[1][1]=n;
	m[2][2]=n; 
}
void mat3::reset()
{
	m[0][0] = 1; m[0][1] = 0; m[0][2] = 0;
	m[1][0] = 0; m[1][1] = 1; m[1][2] = 0;
	m[2][0] = 0; m[2][1] = 0; m[2][2] = 1;
}
mat3 mat3::operator * (const mat3& p) const
{
	mat3 out;
	out.m[0][0]=m[0][0]*p.m[0][0]+m[1][0]*p.m[0][1]+m[2][0]*p.m[0][2];
	out.m[1][0]=m[0][0]*p.m[1][0]+m[1][0]*p.m[1][1]+m[2][0]*p.m[1][2];
	out.m[2][0]=m[0][0]*p.m[2][0]+m[1][0]*p.m[2][1]+m[2][0]*p.m[2][2];

	out.m[0][1]=m[0][1]*p.m[0][0]+m[1][1]*p.m[0][1]+m[2][1]*p.m[0][2];
	out.m[1][1]=m[0][1]*p.m[1][0]+m[1][1]*p.m[1][1]+m[2][1]*p.m[1][2];
	out.m[2][1]=m[0][1]*p.m[2][0]+m[1][1]*p.m[2][1]+m[2][1]*p.m[2][2];

	out.m[0][2]=m[0][2]*p.m[0][0]+m[1][2]*p.m[0][1]+m[2][2]*p.m[0][2];
	out.m[1][2]=m[0][2]*p.m[1][0]+m[1][2]*p.m[1][1]+m[2][2]*p.m[1][2];
	out.m[2][2]=m[0][2]*p.m[2][0]+m[1][2]*p.m[2][1]+m[2][2]*p.m[2][2];
	return out;
}
vec3 mat3::operator* (const vec3& vec)
{
	return vec3 (
		m[0][0]*vec.x+m[1][0]*vec.y+m[2][0]*vec.z,
		m[0][1]*vec.x+m[1][1]*vec.y+m[2][1]*vec.z,
		m[0][2]*vec.x+m[1][2]*vec.y+m[2][2]*vec.z);
}
mat3 mat3::operator* (const float n) const
{
	mat3 out;
	memcpy (out.m, m, 9*sizeof(float));
	out.m[0][0]*=n; out.m[0][1]*=n; out.m[0][2]*=n; 
	out.m[1][0]*=n; out.m[1][1]*=n; out.m[1][2]*=n; 
	out.m[2][0]*=n; out.m[2][1]*=n; out.m[2][2]*=n;
	return out;
}
mat3 mat3::operator+ (const mat3& p) const
{
	mat3 out;
	out.m[0][0]=m[0][0]+p.m[0][0];
	out.m[0][1]=m[0][1]+p.m[0][1];
	out.m[0][2]=m[0][2]+p.m[0][2];
	out.m[1][1]=m[1][1]+p.m[1][1];
	out.m[1][0]=m[1][0]+p.m[1][0];
	out.m[1][2]=m[1][2]+p.m[1][2];
	out.m[2][0]=m[2][0]+p.m[2][0];
	out.m[2][1]=m[2][1]+p.m[2][1];
	out.m[2][2]=m[2][2]+p.m[2][2];
	return out;
}
mat3 mat3::operator- (const mat3& p) const
{
	mat3 out;
	out.m[0][0]=m[0][0]-p.m[0][0];
	out.m[0][1]=m[0][1]-p.m[0][1];
	out.m[0][2]=m[0][2]-p.m[0][2];
	out.m[1][1]=m[1][1]-p.m[1][1];
	out.m[1][0]=m[1][0]-p.m[1][0];
	out.m[1][2]=m[1][2]-p.m[1][2];
	out.m[2][0]=m[2][0]-p.m[2][0];
	out.m[2][1]=m[2][1]-p.m[2][1];
	out.m[2][2]=m[2][2]-p.m[2][2];
	return out;
}
mat3 mat3::operator / (const float n) const
{
	mat3 out;
	memcpy (out.m, m, 9*sizeof(float));
	out.m[0][0]/=n; out.m[0][1]/=n; out.m[0][2]/=n;
	out.m[1][0]/=n; out.m[1][1]/=n; out.m[1][2]/=n;
	out.m[2][0]/=n; out.m[2][1]/=n; out.m[2][2]/=n;
	return out;
}
mat3 mat3::operator+ (const float n) const
{
	mat3 out;
	memcpy (out.m, m, 9*sizeof(float));
	out.m[0][0]+=n; out.m[0][1]+=n; out.m[0][2]+=n;
	out.m[1][0]+=n; out.m[1][1]+=n; out.m[1][2]+=n; 
	out.m[2][0]+=n; out.m[2][1]+=n; out.m[2][2]+=n;
	return out;
}
mat3 mat3::operator- (const float n) const
{
	mat3 out;
	memcpy (out.m, m, 9*sizeof(float));
	out.m[0][0]-=n; out.m[0][1]-=n; out.m[0][2]-=n; 
	out.m[1][0]-=n; out.m[1][1]-=n; out.m[1][2]-=n; 
	out.m[2][0]-=n; out.m[2][1]-=n; out.m[2][2]-=n;
	return out;
}
void mat3::operator *= (const mat3& p)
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
void mat3::operator *= (const float n)
{
	m[0][0]*=n; m[0][1]*=n; m[0][2]*=n; 
	m[1][0]*=n; m[1][1]*=n; m[1][2]*=n; 
	m[2][0]*=n; m[2][1]*=n; m[2][2]*=n;
}
void mat3::operator /= (const float n)
{
	m[0][0]/=n; m[0][1]/=n; m[0][2]/=n; 
	m[1][0]/=n; m[1][1]/=n; m[1][2]/=n; 
	m[2][0]/=n; m[2][1]/=n; m[2][2]/=n;
}
void mat3::operator += (const mat3& p)
{
	m[0][0]+=p.m[0][0]; m[0][1]+=p.m[0][1]; m[0][2]+=p.m[0][2];
	m[1][0]+=p.m[1][0]; m[1][1]+=p.m[1][1]; m[1][2]+=p.m[1][2];
	m[2][0]+=p.m[2][0]; m[2][1]+=p.m[2][1]; m[2][2]+=p.m[2][2];
}
void mat3::operator += (const float n)
{
	m[0][0]+=n; m[0][1]+=n; m[0][2]+=n; 
	m[1][0]+=n; m[1][1]+=n; m[1][2]+=n; 
	m[2][0]+=n; m[2][1]+=n; m[2][2]+=n;
}
void mat3::operator  -= (const mat3& p)
{
	m[0][0]-=p.m[0][0]; m[0][1]-=p.m[0][1]; m[0][2]-=p.m[0][2];
	m[1][0]-=p.m[1][0]; m[1][1]-=p.m[1][1]; m[1][2]-=p.m[1][2];
	m[2][0]-=p.m[2][0]; m[2][1]-=p.m[2][1]; m[2][2]-=p.m[2][2];
}
void mat3::operator  -= (const float n)
{
	m[0][0]-=n; m[0][1]-=n; m[0][2]-=n; 
	m[1][0]-=n; m[1][1]-=n; m[1][2]-=n; 
	m[2][0]-=n; m[2][1]-=n; m[2][2]-=n;
}



mat2::mat2 ()
{
	reset();
}
mat2::mat2 (const float n)
{
	reset();
	m[0][0]=n; m[1][1]=n;
}
void mat2::reset()
{
	m[0][0] = 1; m[0][1] = 0;
	m[1][0] = 0; m[1][1] = 1;
}
mat2 mat2::operator * (const mat2& p) const
{
	mat2 out;
	out.m[0][0]=m[0][0]*p.m[0][0]+m[1][0]*p.m[0][1];
	out.m[1][0]=m[0][0]*p.m[1][0]+m[1][0]*p.m[1][1];
	out.m[0][1]=m[0][1]*p.m[0][0]+m[1][1]*p.m[0][1];
	out.m[1][1]=m[0][1]*p.m[1][0]+m[1][1]*p.m[1][1];

	return out;
}
vec2 mat2::operator* (const vec2& vec)
{
	return vec2 (
		m[0][0]*vec.x+m[1][0]*vec.y,
		m[0][1]*vec.x+m[1][1]*vec.y);
}
mat2 mat2::operator* (const float n) const
{
	mat2 out;
	memcpy (out.m, m, 4*sizeof(float));
	out.m[0][0]*=n;  out.m[0][1]*=n; 
	out.m[1][0]*=n; out.m[1][1]*=n;
	return out;
}
mat2 mat2::operator+ (const mat2& p) const
{
	mat2 out;
	out.m[0][0]=m[0][0]+p.m[0][0]; out.m[0][1]=m[0][1]+p.m[0][1];
	out.m[1][0]=m[1][0]+p.m[1][0]; out.m[1][1]=m[1][1]+p.m[1][1];
	return out;
}
mat2 mat2::operator- (const mat2& p) const
{
	mat2 out;
	out.m[0][0]=m[0][0]-p.m[0][0]; out.m[0][1]=m[0][1]-p.m[0][1];
	out.m[1][0]=m[1][0]-p.m[1][0]; out.m[1][1]=m[1][1]-p.m[1][1];
	return out;
}
mat2 mat2::operator / (const float n) const
{
	mat2 out;
	memcpy (out.m, m, 4*sizeof(float));
	out.m[0][0]/=n; out.m[0][1]/=n;
	out.m[1][0]/=n; out.m[1][1]/=n;
	return out;
}
mat2 mat2::operator+ (const float n) const
{
	mat2 out;
	memcpy (out.m, m, 4*sizeof(float));
	out.m[0][0]+=n;  out.m[0][1]+=n; 
	out.m[1][0]+=n; out.m[1][1]+=n;
	return out;
}
mat2 mat2::operator- (const float n) const
{
	mat2 out;
	memcpy (out.m, m, 4*sizeof(float));
	out.m[0][0]-=n;  out.m[0][1]-=n; 
	out.m[1][0]-=n; out.m[1][1]-=n;
	return out;
}
void mat2::operator *= (const mat2& p)
{
	float t1,t2;
	t1=m[0][0]*p.m[0][0]+m[1][0]*p.m[0][1];
	t2=m[0][0]*p.m[1][0]+m[1][0]*p.m[1][1];
	m[0][0]=t1; m[1][0]=t2;
	t1=m[0][1]*p.m[0][0]+m[1][1]*p.m[0][1];
	t2=m[0][1]*p.m[1][0]+m[1][1]*p.m[1][1];
	m[0][1]=t1; m[1][1]=t2;
}
void mat2::operator *= (const float n)
{
	m[0][0]*=n; m[0][1]*=n;
	m[1][0]*=n; m[1][1]*=n;
}
void mat2::operator /= (const float n)
{
	m[0][0]/=n; m[0][1]/=n;
	m[1][0]/=n; m[1][1]/=n;
}
void mat2::operator += (const mat2& p)
{
	m[0][0]+=p.m[0][0]; m[0][1]+=p.m[0][1];
	m[1][0]+=p.m[1][0]; m[1][1]+=p.m[1][1];
}
void mat2::operator += (const float n)
{
	m[0][0]+=n; m[0][1]+=n;
	m[1][0]+=n; m[1][1]+=n;
}
void mat2::operator  -= (const mat2& p)
{
	m[0][0]-=p.m[0][0]; m[0][1]-=p.m[0][1];
	m[1][0]-=p.m[1][0]; m[1][1]-=p.m[1][1];
}
void mat2::operator  -= (const float n)
{
	m[0][0]-=n; m[0][1]-=n; 
	m[1][0]-=n; m[1][1]-=n;
}

}