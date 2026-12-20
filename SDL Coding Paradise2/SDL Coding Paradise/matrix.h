#pragma once
namespace math
{
	class vec2;
	class vec3;
	class vec4;

	float dot (const vec2& v1, const  vec2& v2);
	float dot (const vec3& v1, const vec3& v2);
	float dot (const vec4& v1, const vec4& v2);

	float cross (const vec2 v1, const vec2 v2);
	vec3 cross (const vec3 v1, const vec3 v2);

	class vec2
	{
	public:
		float x, y;

		vec2 ();
		vec2 (const float x_, const float y_);
		vec2 (const float direction);
		inline float angle () const;
		inline float lengthSquared() const;
		inline float length () const;
		vec2 operator * (const float n) const;
		vec2 operator / (const float n) const;
		vec2 operator + (const float n) const;
		vec2 operator - (const float n) const;
		void operator *= (const float n);
		void operator /= (const float n);
		void operator += (const float n);
		void operator -= (const float n);
		inline float dot (const vec2& v) const;
		inline float cross (const vec2& v) const;
		void normalize ();
	};

	class vec3
	{
	public:
		float x, y, z;

		vec3 ();
		vec3 (const float x_, const float y_, const float z_);
		inline float lengthSquared() const;
		inline float length () const;
		vec3 operator * (const float n) const;
		vec3 operator / (const float n) const;
		vec3 operator + (const float n) const;
		vec3 operator - (const float n) const;
		void operator *= (const float n);
		void operator /= (const float n);
		void operator += (const float n);
		void operator -= (const float n);
		inline float dot (const vec3& v) const;
		inline vec3 cross (const vec3& v) const;
		void normalize ();
	};


	class vec4
	{
	public:
		float x, y, z, w;

		vec4 ();
		vec4 (const float x_, const float y_, const float z_, const float w_);
		inline float lengthSquared() const;
		inline float length () const;
		vec4 operator * (const float n) const;
		vec4 operator / (const float n) const;
		vec4 operator + (const float n) const;
		vec4 operator - (const float n) const;
		void operator *= (const float n);
		void operator /= (const float n);
		void operator += (const float n);
		void operator -= (const float n);
		inline float dot (const vec4& v) const;
		void normalize ();
	};


	typedef vec2 Vector2f;
	typedef vec3 Vector3f;
	typedef vec4 Vector4f;

	class mat4
	{
	public:
		float m [4][4];

		//ADD	/ OPERATOR!

		mat4 ();
		mat4 (const float n);
		mat4 operator * (const mat4& p) const;
		vec4 operator* (const vec4& vec);
		mat4 operator+ (const mat4& p) const;
		mat4 operator- (const mat4& p) const;
		mat4 operator* (const float n) const;
		mat4 operator / (const float n) const;
		mat4 operator+ (const float n) const;
		mat4 operator- (const float n) const;
		void operator *= (const mat4& p);
		void operator *= (const float n);
		void operator /= (const float n);
		void operator += (const mat4& p);
		void operator += (const float n);
		void operator  -= (const mat4& p);
		void operator  -= (const float n);
	};




	class mat3
	{
	public:
		float m [3][3];

		mat3 ();
		mat3 (const float n);
		mat3 operator * (const mat3& p) const;
		vec3 operator* (const vec3& vec);
		mat3 operator* (const float n) const;
		mat3 operator+ (const mat3& p) const;
		mat3 operator- (const mat3& p) const;
		mat3 operator / (const float n) const;
		mat3 operator+ (const float n) const;
		mat3 operator- (const float n) const;
		void operator *= (const mat3& p);
		void operator *= (const float n);
		void operator /= (const float n);
		void operator += (const mat3& p);
		void operator += (const float n);
		void operator  -= (const mat3& p);
		void operator  -= (const float n);
	};




	class mat2
	{
	public:
		float m [2][2];

		mat2 ();
		mat2 (const float n);
		mat2 operator * (const mat2& p) const;
		vec2 operator* (const vec2& vec);
		mat2 operator* (const float n) const;
		mat2 operator+ (const mat2& p) const;
		mat2 operator- (const mat2& p) const;
		mat2 operator / (const float n) const;
		mat2 operator+ (const float n) const;
		mat2 operator- (const float n) const;
		void operator *= (const mat2& p);
		void operator *= (const float n);
		void operator /= (const float n);
		void operator += (const mat2& p);
		void operator += (const float n);
		void operator  -= (const mat2& p);
		void operator  -= (const float n);
	};

	typedef vec2 Vector2f;
	typedef vec3 Vector3f;
	typedef vec4 Vector4f;
}