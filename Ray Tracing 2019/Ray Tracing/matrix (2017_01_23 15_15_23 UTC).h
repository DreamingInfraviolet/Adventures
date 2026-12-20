#pragma once
namespace math
{

	class vec2;
	class vec3;
	class vec4;

	float dot (const vec2& v1, const  vec2& v2);
	float dot (const vec3& v1, const vec3& v2);
	float dot (const vec4& v1, const vec4& v2);

	float cross (const vec2& v1, const vec2& v2);
	vec3 cross (const vec3& v1, const vec3& v2);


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
		float distance(const vec2& v) const;
		float distanceSquared(const vec2& v) const;
		vec2 operator * (const float n) const;
		vec2 operator / (const float n) const;
		vec2 operator + (const float n) const;
		vec2 operator - (const float n) const;
		vec2 operator + (const vec2& vec) const;
		vec2 operator - (const vec2& vec) const;
		void operator *= (const float n);
		void operator /= (const float n);
		void operator += (const float n);
		void operator -= (const float n);
		void operator += (const vec2& vec);
		void operator -= (const vec2& vec);
		bool operator == (const vec2& vec);
		inline float dot (const vec2& v) const;
		inline float cross (const vec2& v) const;
		vec2& normalize ();
		void reset();

		vec2 xy(); vec2 yx();
	};

	class vec3
	{
	public:
		float x, y, z;

		vec3 ();
		vec3 (const float x_, const float y_, const float z_);
		vec3(vec2& v, float f);
		vec3(float f, vec2& v);
		inline float lengthSquared() const;
		inline float length () const;
		float distance(const vec3& v) const;
		float distanceSquared(const vec3& v) const;
		vec3 operator * (const float n) const;
		vec3 operator / (const float n) const;
		vec3 operator + (const float n) const;
		vec3 operator - (const float n) const;
		vec3 operator + (const vec3& vec) const;
		vec3 operator - (const vec3& vec) const;
		void operator *= (const float n);
		void operator /= (const float n);
		void operator += (const float n);
		void operator -= (const float n);
		void operator += (const vec3& vec);
		void operator -= (const vec3& vec);
		bool operator == (const vec3& vec);
		inline float dot (const vec3& v) const;
		inline vec3 cross (const vec3& v) const;
		vec3& normalize ();
		vec3& rotate(const float angle, const vec3& axis);

		void reset();

		vec3 xyz(); vec3 xzy(); vec3 yxz();
		vec3 yzx(); vec3 zxy(); vec3 zyx();
		vec2 xy(); vec2 yx(); vec2 xz();
		vec2 zx(); vec2 yz(); vec2 zy();
	};


	class vec4
	{
	public:
		float x, y, z, w;

		vec4 ();
		vec4 (const float x_, const float y_, const float z_, const float w_);
		vec4(const vec2& v1, const vec2& v2);
		vec4(const float f1, const float f2, const vec2& v);
		vec4(const vec2& v, const float f1, const float f2);
		vec4(const float f1, const vec2& v, const float f2);
		vec4(const vec3& v, const float f);
		vec4(const float f, const vec3& v);
		inline float lengthSquared() const;
		inline float length () const;
		float distance(const vec4& v) const;
		float distanceSquared(const vec4& v) const;
		vec4 operator * (const float n) const;
		vec4 operator / (const float n) const;
		vec4 operator + (const float n) const;
		vec4 operator - (const float n) const;
		vec4 operator + (const vec4& vec) const;
		vec4 operator - (const vec4& vec) const;
		void operator *= (const float n);
		void operator /= (const float n);
		void operator += (const float n);
		void operator -= (const float n);
		void operator += (const vec4& vec);
		void operator -= (const vec4& vec);
		bool operator == (const vec4& vec);
		inline float dot (const vec4& v) const;
		vec4& normalize();

		void reset();

		vec4 xyzw(); vec4 xywz(); vec4 xzwy();
		vec4 xzyw(); vec4 xwzy(); vec4 xwyz();
		vec4 yxzw(); vec4 yxwz(); vec4 yzwx();
		vec4 yzxw(); vec4 ywzx(); vec4 ywxz();
		vec4 zyxw(); vec4 zywx(); vec4 zxwy();
		vec4 zxyw(); vec4 zwxy(); vec4 zwyx();
		vec4 wyzx(); vec4 wyxz(); vec4 wzxy();
		vec4 wzyx(); vec4 wxzy(); vec4 wxyz();
		vec3 xyz(); vec3 xzy(); vec3 yxz();
		vec3 yzx(); vec3 zxy(); vec3 zyx();
		vec3 wyz(); vec3 wzy(); vec3 ywz();
		vec3 yzw(); vec3 zwy(); vec3 zyw();
		vec3 xyw(); vec3 xwy(); vec3 yxw();
		vec3 ywx(); vec3 wxy(); vec3 wyx();
		vec3 xwz(); vec3 xzw(); vec3 wxz();
		vec3 wzx(); vec3 zxw(); vec3 zwx();
		vec2 xy(); vec2 yx(); vec2 xz(); vec2 zx(); vec2 xw();
		vec2 wx(); vec2 yz(); vec2 zy(); vec2 wz(); vec2 zw();
	};


	typedef vec2 Vector2f;
	typedef vec3 Vector3f;
	typedef vec4 Vector4f;




	class Quaternion
	{
	public:
		float x, y, z, w;

		Quaternion();
		Quaternion(const float x_, const float y_, const float z_, const float w_);
		Quaternion(const vec4& v);
		Quaternion(const vec2& v1, const vec2& v2);
		Quaternion(const float f1, const float f2, const vec2& v);
		Quaternion(const vec2& v, const float f1, const float f2);
		Quaternion(const float f1, const vec2& v, const float f2);
		Quaternion(const vec3& v, const float f);
		Quaternion(const float f, const vec3& v);
		void reset();
		float length() const;
		float lengthSquared() const;
		Quaternion& normalize();
		Quaternion conjugate() const;
		Quaternion& turnConjugate();
		Quaternion operator * (const Quaternion& quat) const;
		void operator *= (const Quaternion& quat);
		Quaternion operator * (const vec3& vec) const;
		void operator *= (const vec3& vec);
	};



	class mat4
	{
	public:
		float m [4][4];

		//ADD	/ OPERATOR!

		mat4 ();
		mat4 (const float n);
		void reset();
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

 inline mat4& initRotation(float angle, const vec3& axis);
 inline mat4& initTranslation(vec3& trans);
 inline	mat4& initScale(vec3& scale);

		mat4& initRotation(float angle, float x, float y, float z);
		mat4& initRotationFromQuaternion(float x, float y, float z, float w)
		{
			float yy2 = y*y * 2; float zz2 = z*z * 2;
			float xz2 = x*z * 2; float wz2 = w*z * 2;
			float wy2 = w*y * 2; float xy2 = x*y * 2;
			
			m[0][0] = 1-yy2-zz2;
			m[0][1] = xy2 - wz2;
			m[0][2] = xz2 + wy2;
			m[0][3] = 0;

			float yz2 = y*z * 2;
			float xx2 = x*x * 2;
			float wx2 = w*x * 2;

			m[1][0] = xy2 + wz2;
			m[1][1] = 1 - xx2 - zz2;
			m[1][2] = yz2 - wx2;
			m[1][3] = 0;

			m[2][0] = xz2 - wy2;
			m[2][1] = yz2 + wx2;
			m[2][2] = 1 - xx2 - yy2;
			m[2][3] = 0;

			m[3][0] = 0; m[3][1] = 0;
			m[3][2] = 0; m[3][3] = 1;

			return *this;
		}

		mat4& initRotationFromQuaternion(Quaternion& quat)
		{
			return initRotationFromQuaternion(quat.x, quat.y, quat.z, quat.w);
		}

		mat4& initTranslation(const float x, const float y, const float z);
		mat4& initScale(const float x, const float y, const float z);

		mat4& initProjection(const float fov, const float width, const float height, const float znear, const float zfar);
		mat4& initOrthoProjection(const float left_, const float right_, const float bottom_, const float top_, const float near_, const float far_);
	};



	class mat3
	{
	public:
		float m [3][3];

		mat3 ();
		mat3 (const float n);
		void reset();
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
		void reset();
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