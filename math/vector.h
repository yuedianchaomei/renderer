//===========
// 矢量定义
//===========

#pragma once

#include <cstddef>
#include <cassert>
#include <initializer_list>
#include <cmath>
#include <ostream>
#include <sstream>

// 通用矢量：N 是矢量维度，T 为数据类型
template<size_t N, typename T>
struct Vector
{
    T m[N];

    inline Vector()
    {
        for(size_t i = 0; i < N; ++i)
        {
            m[i] = T();
        }
    }
    inline Vector(const T* ptr)
    {
        for(size_t i = 0; i < N; ++i)
        {
            m[i] = ptr[i];
        }
    }
    inline Vector(const Vector<N, T>& v)
    {
        for(size_t i = 0; i < N; ++i)
        {
            m[i] = v.m[i];
        }
    }
    inline Vector(const std::initializer_list<T>& il)
    {
        auto it = il.begin();
        for(size_t i = 0; i < N; ++i)
        {
            m[i] = *it++;
        }
    }

    inline const T& operator[](size_t i) const
    {
        assert(i < N);
        return m[i];
    }
    inline T& operator[](size_t i)
    {
        assert(i < N);
        return m[i];
    }

    inline void load(const T* ptr)
    {
        for(size_t i = 0; i < N; ++i)
        {
            m[i] = ptr[i];
        }
    }
    inline void save(T* ptr)
    {
        for(size_t i = 0; i < N; ++i)
        {
            ptr[i] = m[i];
        }
    }
};

// 特化二维矢量
template<typename T>
struct Vector<2, T>
{
    union
    {
        struct { T x, y; };  // 元素别名
        struct { T u, v; };  // 元素别名
        T m[2];             // 元素数组
    };

    inline Vector() : x(T()), y(T()) {}
    inline Vector(T X, T Y) : x(X), y(Y) {}
    inline Vector(const Vector<2, T>& v) : x(v.x), y(v.y) {}
    inline Vector(const T* ptr) : x(ptr[0]), y(ptr[1]) {}

    inline const T& operator[](size_t i) const
    {
        assert(i < 2);
        return m[i];
    }
    inline T& operator[](size_t i)
    {
        assert(i < 2);
        return m[i];
    }

    inline void load(const T* ptr)
    {
        for(size_t i = 0; i < 2; ++i)
        {
            m[i] = ptr[i];
        }
    }
    inline void save(T* ptr)
    {
        for(size_t i = 0; i < 2; ++i)
        {
            ptr[i] = m[i];
        }
    }

    inline Vector<2, T> xy() const
    {
        return *this;
    }
    inline Vector<3, T> xy1() const
    {
        return Vector<3, T>(x, y, 1);
    }
    inline Vector<4, T> xy11() const
    {
        return Vector<4, T>(x, y, 1, 1);
    }
};

// 特化三维矢量
template<typename T>
struct Vector<3, T>
{
    union
    {
        struct { T x, y, z; };
        struct { T r, g, b; };
        T m[3];
    };
    

    inline Vector() : x(T()), y(T()), z(T()) {}
    inline Vector(T X, T Y, T Z) : x(X), y(Y), z(Z) {}
    inline Vector(const Vector<3, T>& v) : x(v.x), y(v.y), z(v.z) {}
    inline Vector(const T* ptr) : x(ptr[0]), y(ptr[1]), z(ptr[2]) {}

    inline const T& operator[](size_t i) const
    {
        assert(i < 3);
        return m[i];
    }
    inline T& operator[](size_t i)
    {
        assert(i < 3);
        return m[i];
    }

    inline void load(const T* ptr)
    {
        for(size_t i = 0; i < 3; ++i)
        {
            m[i] = ptr[i];
        }
    }
    inline void save(T* ptr)
    {
        for(size_t i = 0; i < 3; ++i)
        {
            ptr[i] = m[i];
        }
    }

    inline Vector<2, T> xy() const
    {
        return Vector<2, T>(x, y);
    }
    inline Vector<3, T> xyz() const
    {
        return *this;
    }
    inline Vector<4, T> xyz1() const
    {
        return Vector<4, T>(x, y, z, 1);
    }
};

// 特化四维矢量
template<typename T>
struct Vector<4, T>
{
    union
    {
        struct { T x, y, z, w; };
        struct { T r, g, b, a; };
        T m[4];
    };

    inline Vector() : x(T()), y(T()), z(T()), w(T()) {}
    inline Vector(T X, T Y, T Z, T W) : x(X), y(Y), z(Z), w(W) {}
    inline Vector(const Vector<4, T>& v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    inline Vector(const T* ptr) : x(ptr[0]), y(ptr[1]), z(ptr[2]), w(ptr[3]) {}

    inline const T& operator[](size_t i) const
    {
        assert(i < 4);
        return m[i];
    }
    inline T& operator[](size_t i)
    {
        assert(i < 4);
        return m[i];
    }

    inline void load(const T* ptr)
    {
        for(size_t i = 0; i < 4; ++i)
        {
            m[i] = ptr[i];
        }
    }
    inline void save(T* ptr)
    {
        for(size_t i = 0; i < 4; ++i)
        {
            ptr[i] = m[i];
        }
    }

    inline Vector<2, T> xy() const
    {
        return Vector<2, T>(x, y);
    }
    inline Vector<3, T> xyz() const
    {
        return Vector<3, T>(x, y, z);
    }
    inline Vector<4, T> xyzw() const
    {
        return *this;
    }
};

//===========
// 矢量运算
//===========

// +a
template<size_t N, typename T>
inline Vector<N, T> operator+(const Vector<N, T>& a)
{
    return a;
}

// -a
template<size_t N, typename T>
inline Vector<N, T> operator-(const Vector<N, T>& a)
{
    Vector<N, T> b;
    for(size_t i = 0; i < N; ++i)
    {
        b[i] = -a[i];
    }
    return b;
}

// a == b ? true : false
template<size_t N, typename T>
inline bool operator==(const Vector<N, T>& a, const Vector<N, T>& b)
{
    for(size_t i = 0; i < N; ++i)
    {
        if (a[i] != b[i])
        {
            return false;
        }
    }
    return true;
}

// a != b ? true : false
template<size_t N, typename T>
inline bool operator!=(const Vector<N, T>& a, const Vector<N, T>& b)
{
    return !(a == b);
}

// a + b
template<size_t N, typename T>
inline Vector<N, T> operator+(const Vector<N, T>& a, const Vector<N, T>& b)
{
    Vector<N, T> c;
    for(size_t i = 0; i < N; ++i)
    {
        c[i] = a[i] + b[i];
    }
    return c;
}

// a - b
template<size_t N, typename T>
inline Vector<N, T> operator-(const Vector<N, T>& a, const Vector<N, T>& b)
{
    Vector<N, T> c;
    for(size_t i = 0; i < N; ++i)
    {
        c[i] = a[i] - b[i];
    }
    return c;
}

// a * b
template<size_t N, typename T>
inline Vector<N, T> operator*(const Vector<N, T>& a, const Vector<N, T>& b)
{
    Vector<N, T> c;
    for(size_t i = 0; i < N; ++i)
    {
        c[i] = a[i] * b[i];
    }
    return c;
}

// a / b
template<size_t N, typename T>
inline Vector<N, T> operator/(const Vector<N, T>& a, const Vector<N, T>& b)
{
    Vector<N, T> c;
    for(size_t i = 0; i < N; ++i)
    {
        c[i] = a[i] / b[i];
    }
    return c;
}

// a * x
template<size_t N, typename T, typename U>
inline Vector<N, T> operator*(const Vector<N, T>& a, U x)
{
    Vector<N, T> b;
    for(size_t i = 0; i < N; ++i)
    {
        b[i] = a[i] * static_cast<T>(x);
    }
    return b;
}

// x * a
template<size_t N, typename T, typename U>
inline Vector<N, T> operator*(U x, const Vector<N, T>& a)
{
    Vector<N, T> b;
    for(size_t i = 0; i < N; ++i)
    {
        b[i] = static_cast<T>(x) * a[i];
    }
    return b;
}

// a / x
template<size_t N, typename T, typename U>
inline Vector<N, T> operator/(const Vector<N, T>& a, U x)
{
    Vector<N, T> b;
    for(size_t i = 0; i < N; ++i)
    {
        b[i] = a[i] / static_cast<T>(x);
    }
    return b;
}

// x / a
template<size_t N, typename T, typename U>
inline Vector<N, T> operator/(U x, const Vector<N, T>& a)
{
    Vector<N, T> b;
    for(size_t i = 0; i < N; ++i)
    {
        b[i] = static_cast<T>(x) / a[i];
    }
    return b;
}

// a += b
template <size_t N, typename T>
inline Vector<N, T>& operator+=(Vector<N, T>& a, const Vector<N, T>& b) {
	for (size_t i = 0; i < N; i++) 
    {
        a[i] += b[i];
    }
	return a;
}

// a -= b
template <size_t N, typename T>
inline Vector<N, T>& operator-=(Vector<N, T>& a, const Vector<N, T>& b) {
	for (size_t i = 0; i < N; i++)
    {
        a[i] -= b[i];
    }
	return a;
}

// a *= b
template <size_t N, typename T>
inline Vector<N, T>& operator *= (Vector<N, T>& a, const Vector<N, T>& b) {
	for (size_t i = 0; i < N; i++)
    {
        a[i] *= b[i];
    }
	return a;
}

// a /= b
template <size_t N, typename T>
inline Vector<N, T>& operator/=(Vector<N, T>& a, const Vector<N, T>& b) {
	for (size_t i = 0; i < N; i++)
    {
        a[i] /= b[i];
    }
	return a;
}

// a *= x
template <size_t N, typename T, typename U>
inline Vector<N, T>& operator*=(Vector<N, T>& a, U x) {
	for (size_t i = 0; i < N; i++)
    {
        a[i] *= static_cast<T>(x);
    }
	return a;
}

// a /= x
template <size_t N, typename T, typename U>
inline Vector<N, T>& operator/=(Vector<N, T>& a, U x) {
	for (size_t i = 0; i < N; i++)
    {
        a[i] /= static_cast<T>(x);
    }
	return a;
}

//===========
// 矢量函数
//===========

// 维度转换
template<size_t DST, size_t ORI, typename T>
inline Vector<DST, T> vectorConvert(const Vector<ORI, T>& a, T fill = 1)
{
    Vector<DST, T> b;
    for(size_t i = 0; i < DST; ++i)
    {
        b[i] = i < ORI ? a[i] : fill;
    }
    return b;
}

// |a| ^ 2
template<size_t N, typename T>
inline T vectorLengthSquare(const Vector<N, T>& a)
{
    T sum = 0;
    for(size_t i = 0; i < N; ++i)
    {
        sum += a[i] * a[i];
    }
    return sum;
}

// |a|
template<size_t N, typename T>
inline T vectorLength(const Vector<N, T>& a)
{
    return sqrt(vectorLengthSquare(a));
}

// |a| : float
template<size_t N>
inline float vectorLength(const Vector<N, float>& a)
{
    return sqrtf(vectorLengthSquare(a));
}

// a / |a|
template<size_t N, typename T>
inline Vector<N, T> vectorNormalize(const Vector<N, T>& a)
{
    return a / vectorLength(a);
}

// 向量点乘
template<size_t N, typename T>
inline T vectorDot(const Vector<N, T>& a, const Vector<N, T>& b)
{
    T sum = 0;
    for(size_t i = 0; i < N; ++i)
    {
        sum += a[i] * b[i];
    }
    return sum;
}

// 二维向量叉乘，得到标量
template<typename T>
inline T vectorCross(const Vector<2, T>& a, const Vector<2, T>& b)
{
    return a.x * b.y - a.y * b.x;
}

// 三维向量叉乘，得到新向量
template<typename T>
inline Vector<3, T> vectorCross(const Vector<3, T>& a, const Vector<3, T>& b)
{
    return Vector<3, T>(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

// 四维向量叉乘，前三维叉乘，最后一维保留
template<typename T>
inline Vector<4, T> vectorCross(const Vector<4, T>& a, const Vector<4, T>& b)
{
    return Vector<4, T>(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x, a.w);
}

// 向量线性插值，a + (b - a) * t
template<size_t N, typename T>
inline Vector<N, T> vectorLerp(const Vector<N, T>& a, const Vector<N, T>& b, float t)
{
    return a + (b - a) * t;
}

// 各个元素的最大值
template<size_t N, typename T>
inline Vector<N, T> vectorMax(const Vector<N, T>& a, const Vector<N, T>& b)
{
    Vector<N, T> c;
    for(size_t i = 0; i < N; ++i)
    {
        c[i] = a[i] > b[i] ? a[i] : b[i];
    }
    return c;
}

// 各个元素的最小值
template<size_t N, typename T>
inline Vector<N, T> vectorMin(const Vector<N, T>& a, const Vector<N, T>& b)
{
    Vector<N, T> c;
    for(size_t i = 0; i < N; ++i)
    {
        c[i] = a[i] < b[i] ? a[i] : b[i];
    }
    return c;
}

// 将向量x的值控制在 minx ~ maxx 之间
template<size_t N, typename T>
inline Vector<N, T> vectorBetween(const Vector<N, T>& minx, const Vector<N, T>& maxx, const Vector<N, T>& x)
{
    return vectorMax(vectorMin(x, maxx), minx);
}

// 判断向量是否接近
template<size_t N, typename T>
inline bool vectorNear(const Vector<N, T>& a, const Vector<N, T>& b, T dist)
{
    return vectorLengthSquare(a - b) <= dist;
}

// 判断单精度向量是否近似
template<size_t N>
inline bool vectorNearEqual(const Vector<N, float>& a, const Vector<N, float>& b, float e = 0.0001)
{
    return vectorNear(a, b, e);
}

// 判断双精度向量是否相似
template<size_t N>
inline bool vectorNearEqual(const Vector<N, double>& a, const Vector<N, double>& b, double e = 0.0000001)
{
    return vectorNear(a, b, e);
}

// 向量值元素范围裁剪
template<size_t N, typename T>
inline Vector<N, T> vectorClamp(const Vector<N, T>& a, T minx = 0, T maxx = 1)
{
	Vector<N, T> b;
	for (size_t i = 0; i < N; i++)
    {
		T x = a[i] < minx ? minx : a[i];
		b[i] = x > maxx ? maxx : x;	
	}
	return b;
}

// 输出到文本流
template<size_t N, typename T>
inline std::ostream& operator<<(std::ostream& os, const Vector<N, T>& a)
{
    os << "[";
    for(size_t i = 0; i < N; ++i)
    {
        os << a[i];
        if (i < N - 1)
        {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

// 输出成字符串
template<size_t N, typename T>
inline std::string vectorRepr(const Vector<N, T>& a)
{
    std::stringstream ss;
    ss << a;
    return ss.str();
}