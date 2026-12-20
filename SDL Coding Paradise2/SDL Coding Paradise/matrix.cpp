#include "matrix.h"
#include <cstring>
#include <math.h>
using namespace math;
using namespace std;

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
	x=0;
	y=0;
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
inline float vec2::dot (const vec2& v) const
{
	return ::dot (*this, v);
}
inline float vec2::cross (const vec2& v) const
{
	return ::cross (*this, v);
}
void vec2::normalize ()
{
	float lenDivisor = 1.f/length();
	x*=lenDivisor;
	y*=lenDivisor;
}

vec3::vec3 ()
{
	x=0;
	y=0;
	z=0;
}
vec3::vec3 (const float x_, const float y_, const float z_)
{
	x=x_;
	y=y_;
	z=z_;
}
inline float vec3::lengthSquared() const
{
	return x*x+y*y+z*z;
}
inline float vec3::length () const
{
	return sqrt(x*x+y*y+z*z);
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
inline float vec3::dot (const vec3& v) const
{
	return ::dot (*this, v);
}
inline vec3 vec3::cross (const vec3& v) const
{
	return ::cross (*this, v);
}
void vec3::normalize ()
{
	float lenDivisor = 1.f/length();
	x*=lenDivisor;
	y*=lenDivisor;
	z*=lenDivisor;
}


vec4::vec4 ()
{
	x=0;
	y=0;
	z=0;
	w=0;
}
vec4::vec4 (const float x_, const float y_, const float z_, const float w_)
{
	x=x_;
	y=y_;
	z=z_;
	w=w_;
}
inline float vec4::lengthSquared() const
{
	return x*x+y*y+z*z+w*w;
}
inline float vec4::length () const
{
	return sqrt(x*x+y*y+z*z+w*w);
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
inline float vec4::dot (const vec4& v) const
{
	return ::dot (*this, v);
}
void vec4::normalize ()
{
	float lenDivisor = 1.f/length();
	x*=lenDivisor;
	y*=lenDivisor;
	z*=lenDivisor;
	w*=lenDivisor;
}


mat4::mat4 ()
{
	m[0][0]=1; m[0][1]=0; m[0][2]=0; m[0][3]=0; 
	m[1][0]=0; m[1][1]=1; m[1][2]=0; m[1][3]=0; 
	m[2][0]=0; m[2][1]=0; m[2][2]=1; m[2][3]=0; 
	m[3][0]=0; m[3][1]=0; m[3][2]=0; m[3][3]=1;
}
mat4::mat4 (const float n)
{
	m[0][0]=n; m[0][1]=0; m[0][2]=0; m[0][3]=0; 
	m[1][0]=0; m[1][1]=n; m[1][2]=0; m[1][3]=0; 
	m[2][0]=0; m[2][1]=0; m[2][2]=n; m[2][3]=0; 
	m[3][0]=0; m[3][1]=0; m[3][2]=0; m[3][3]=n;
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

mat3::mat3 ()
{
	m[0][0]=1; m[0][1]=0; m[0][2]=0; 
	m[1][0]=0; m[1][1]=1; m[1][2]=0;
	m[2][0]=0; m[2][1]=0; m[2][2]=1; 
}
mat3::mat3 (const float n)
{
	m[0][0]=n; m[0][1]=0; m[0][2]=0; 
	m[1][0]=0; m[1][1]=n; m[1][2]=0;
	m[2][0]=0; m[2][1]=0; m[2][2]=n; 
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
	m[0][0]=1; m[0][1]=0; 
	m[1][0]=0; m[1][1]=1;
}
mat2::mat2 (const float n)
{
	m[0][0]=n; m[0][1]=0; 
	m[1][0]=0; m[1][1]=n;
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