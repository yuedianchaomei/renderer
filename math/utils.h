//------------
// 工具函数
//------------

#pragma once

#include "vector.h"
#include "matrix.h"
#include <cstdint>

template<typename T>
inline T abs(T x)
{
    return x < 0 ? -x : x;
}

template<typename T>
inline T max(T x, T y)
{
    return x > y ? x : y;
}

template<typename T>
inline T min(T x, T y)
{
    return x < y ? x : y;
}

template<typename T>
inline bool nearEqual(T x, T y, T dif)
{
    return abs(x - y) < dif;
}

template<typename T>
inline T between(T minx, T maxx, T x)
{
    return max(min(maxx, x), minx);
}

template<typename T>
inline T saturate(T x)
{
    return between<T>(0, 1, x);
}

// 类型别名
typedef Vector<2, float>  Vec2f;
typedef Vector<2, double> Vec2d;
typedef Vector<2, int>    Vec2i;
typedef Vector<3, float>  Vec3f;
typedef Vector<3, double> Vec3d;
typedef Vector<3, int>    Vec3i;
typedef Vector<4, float>  Vec4f;
typedef Vector<4, double> Vec4d;
typedef Vector<4, int>    Vec4i;

typedef Matrix<4, 4, float> Mat4x4f;
typedef Matrix<3, 3, float> Mat3x3f;
typedef Matrix<4, 3, float> Mat4x3f;
typedef Matrix<3, 4, float> Mat3x4f;

//------------
// 3D数学运算
//------------

// 四维向量转整数颜色
inline static uint32_t vectorToColor(const Vec4f& color)
{
    uint32_t r = (uint32_t)between(0, 255, (int)(color.r * 255.0f));
    uint32_t g = (uint32_t)between(0, 255, (int)(color.g * 255.0f));
    uint32_t b = (uint32_t)between(0, 255, (int)(color.b * 255.0f));
    uint32_t a = (uint32_t)between(0, 255, (int)(color.a * 255.0f));
    return (a << 24) | (r << 16) | (g << 8) | b;
}

// 三维向量转整数颜色
inline static uint32_t vectorToColor(const Vec3f& color)
{
    return vectorToColor(color.xyz1());
}

// 整数颜色转向量
inline static Vec4f colorToVector(uint32_t rgba)
{
    Vec4f v4f;
    v4f.a = ((rgba >> 24) & 0xff) / 255.0f;
    v4f.r = ((rgba >> 16) & 0xff) / 255.0f;
    v4f.g = ((rgba >>  8) & 0xff) / 255.0f;
    v4f.b = ((rgba >>  0) & 0xff) / 255.0f;
    return v4f;
}

// 平移
inline static Mat4x4f matrixSetTranslate(float x, float y, float z)
{
    Mat4x4f m = Matrix<4, 4, float>::getIdentity();
    m.m[3][0] = x;
    m.m[3][1] = y;
    m.m[3][2] = z;
    return m;
}

// 缩放
inline static Mat4x4f matrixSetScale(float x, float y, float z)
{
    Mat4x4f m = Matrix<4, 4, float>::getIdentity();
    m.m[0][0] = x;
    m.m[1][1] = y;
    m.m[2][2] = z;
    return m;
}

// 旋转, 围绕 (x, y, z) 矢量旋转 theta 角度
inline static Mat4x4f matrixSetRotate(float x, float y, float z, float theta)
{
    float qsin = (float)sin(theta * 0.5f);
    float qcos = (float)cos(theta * 0.5f);
    float w = qcos;
    Vec3f v3f = vectorNormalize(Vec3f(x, y, z));
    x = v3f.x * qsin;
    y = v3f.y * qsin;
    z = v3f.z * qsin;
    Mat4x4f m;
    m.m[0][0] = 1 - 2 * y * y - 2 * z * z;
	m.m[1][0] = 2 * x * y - 2 * w * z;
	m.m[2][0] = 2 * x * z + 2 * w * y;
	m.m[0][1] = 2 * x * y + 2 * w * z;
	m.m[1][1] = 1 - 2 * x * x - 2 * z * z;
	m.m[2][1] = 2 * y * z - 2 * w * x;
	m.m[0][2] = 2 * x * z - 2 * w * y;
	m.m[1][2] = 2 * y * z + 2 * w * x;
	m.m[2][2] = 1 - 2 * x * x - 2 * y * y;
	m.m[0][3] = m.m[1][3] = m.m[2][3] = 0.0f;
	m.m[3][0] = m.m[3][1] = m.m[3][2] = 0.0f;	
	m.m[3][3] = 1.0f;
	return m;
}

// 摄影机变换矩阵：eye/视点位置，at/看向哪里，up/指向上方的矢量
inline static Mat4x4f matrixSetLookat(const Vec3f& eye, const Vec3f& at, const Vec3f& up)
{
    Vec3f zaxis = vectorNormalize(at - eye);    // 通过看向方向 - 相机位置 获取相机朝向单位向量
    Vec3f xaxis = vectorNormalize(vectorCross(up, zaxis));  // 上方 X 朝向 获取右侧单位向量
    Vec3f yaxis = vectorCross(zaxis, xaxis);    // 朝向 X 右侧 获得上方单位向量，保证三轴垂直
    Mat4x4f m;
    m.setCol(0, Vec4f(xaxis.x, xaxis.y, xaxis.z, -vectorDot(eye, xaxis)));
    m.setCol(1, Vec4f(yaxis.x, yaxis.y, yaxis.z, -vectorDot(eye, yaxis)));
    m.setCol(2, Vec4f(zaxis.x, zaxis.y, zaxis.z, -vectorDot(eye, zaxis)));
    m.setCol(3, Vec4f(0.0f, 0.0f, 0.0f, 1.0f));
    return m;
}

// 3D渲染透视投影矩阵，模拟近大远小效果
inline static Mat4x4f matrixSetPerspective( float fovy      // 视野角度
                                          , float aspect    // 屏幕宽高比
                                          , float zn        // 近裁剪面：相机能看到的最近距离
                                          , float zf)       // 远裁剪面：相机能看到的最远距离
{
    float fax = 1.0f / (float)tan(fovy * 0.5f); // 计算视野缩放系数，控制近大远小的强度
    Mat4x4f m = Matrix<4, 4, float>::getZero();
    // 构建投影矩阵：Direct3D 左手坐标系透视投影标准公式
    m.m[0][0] = (float)(fax / aspect);  // X轴缩放（受屏幕比例影响）
	m.m[1][1] = (float)(fax);           // Y轴缩放（视野高度）
	m.m[2][2] = zf / (zf - zn);         // Z轴深度压缩
	m.m[3][2] = - zn * zf / (zf - zn);  // 深度偏移
	m.m[2][3] = 1;                      // 透视除法
	return m;
}