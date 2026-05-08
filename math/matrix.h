//===========
// 矩阵
//===========

#pragma once

#include "vector.h"

#include <cstddef>
#include <initializer_list>

template<size_t ROW, size_t COL, typename T>
struct Matrix
{
    T m[ROW][COL];

    inline Matrix() {}

    inline Matrix(const Matrix<ROW, COL, T>& ma)
    {
        for(size_t i = 0; i < ROW; ++i)
        {
            for(size_t j = 0; j < COL; ++j)
            {
                m[i][j] = ma.m[i][j];
            }
        }
    }

    inline Matrix(const std::initializer_list<Vector<COL, T>>& il)
    {
        auto it = il.begin();
        for(size_t i = 0; i < ROW; ++i)
        {
            setRow(i, *it++);
        }
    }

    inline const T* operator[](size_t row) const
    {
        assert(row < ROW);
        return m[row];
    }

    inline T* operator[](size_t row)
    {
        assert(row < ROW);
        return m[row];
    }

    inline Vector<COL, T> getRow(size_t row) const
    {
        assert(row < ROW);
        Vector<COL, T> a;
        for(size_t i = 0; i < COL; ++i)
        {
            a[i] = m[row][i];
        }
        return a;
    }

    inline Vector<ROW, T> getCol(size_t col) const
    {
        assert(col < COL);
        Vector<ROW, T> a;
        for(size_t i = 0; i < ROW; ++i)
        {
            a[i] = m[i][col];
        }
        return a;
    }

    inline void setRow(size_t row, const Vector<COL, T>& a)
    {
        assert(row < ROW);
        for(size_t i = 0; i < COL; ++i)
        {
            m[row][i] = a[i];
        }
    }

    inline void setCol(size_t col, const Vector<ROW, T>& a)
    {
        assert(col < COL);
        for(size_t i = 0; i < ROW; ++i)
        {
            m[i][col] = a[i];
        }
    }

    // 取得删除某行和某列的子矩阵：子式
    inline Matrix<ROW - 1, COL - 1, T> getMinor(size_t row, size_t col) const
    {
        Matrix<ROW - 1, COL - 1, T> ma;
        for(size_t i = 0; i < ROW - 1; ++i)
        {
            for(size_t j = 0; j < COL - 1; ++j)
            {
                ma.m[i][j] = m[i < row ? i : i + 1][j < col ? j : j + 1];
            }
        }
        return ma;
    }

    // 取得转置矩阵
    inline Matrix<COL, ROW, T> transpose() const
    {
        Matrix<COL, ROW, T> ma;
        for(size_t i = 0; i < ROW; ++i)
        {
            for(size_t j = 0; j < COL; ++j)
            {
                ma.m[j][i] = m[i][j];
            }
        }
        return ma;
    }

    // 取得零矩阵
    inline static Matrix<ROW, COL, T> getZero()
    {
        Matrix<ROW, COL, T> ma;
        for(size_t i = 0; i < ROW; ++i)
        {
            for(size_t j = 0; j < COL; ++j)
            {
                ma.m[i][j] = 0;
            }
        }
        return ma;
    }

    // 取得单位矩阵
    inline static Matrix<ROW, COL, T> getIdentity()
    {
        Matrix<ROW, COL, T> ma;
        for(size_t i = 0; i < ROW; ++i)
        {
            for(size_t j = 0; j < COL; ++j)
            {
                ma.m[i][j] = i == j ? 1 : 0;
            }
        }
        return ma;
    }
    
};

//===========
// 矩阵运算
//===========

template<size_t ROW, size_t COL, typename T>
inline bool operator==(const Matrix<ROW, COL, T>& a, const Matrix<ROW, COL, T>& b)
{
    for(size_t i = 0; i < ROW; ++i)
    {
        for(size_t j = 0; j < COL; ++j)
        {
            if (a.m[i][j] != b.m[i][j])
            {
                return false;
            }
        }
    }
    return true;
}

template<size_t ROW, size_t COL, typename T>
inline bool operator!=(const Matrix<ROW, COL, T>& a, const Matrix<ROW, COL, T>& b)
{
    return !(a == b);
}

template<size_t ROW, size_t COL, typename T>
inline Matrix<ROW, COL, T> operator+(const Matrix<ROW, COL, T>& a)
{
    return a;
}

template<size_t ROW, size_t COL, typename T>
inline Matrix<ROW, COL, T> operator-(const Matrix<ROW, COL, T>& a)
{
    Matrix<ROW, COL, T> b;
    for(size_t i = 0; i < ROW; ++i)
    {
        for(size_t j = 0; j < COL; ++j)
        {
            b.m[i][j] = -a.m[i][j];
        }
    }
    return b;
}

template<size_t ROW, size_t COL, typename T>
inline Matrix<ROW, COL, T> operator+(const Matrix<ROW, COL, T>& a, const Matrix<ROW, COL, T>&b)
{
    Matrix<ROW, COL, T> c;
    for(size_t i = 0; i < ROW; ++i)
    {
        for(size_t j = 0; j < COL; ++j)
        {
            c.m[i][j] = a.m[i][j] + b.m[i][j];
        }
    }
    return c;
}

template<size_t ROW, size_t COL, typename T>
inline Matrix<ROW, COL, T> operator-(const Matrix<ROW, COL, T>& a, const Matrix<ROW, COL, T>&b)
{
    Matrix<ROW, COL, T> c;
    for(size_t i = 0; i < ROW; ++i)
    {
        for(size_t j = 0; j < COL; ++j)
        {
            c.m[i][j] = a.m[i][j] - b.m[i][j];
        }
    }
    return c;
}

template<size_t ROW, size_t COL, size_t NEWCOL, typename T>
inline Matrix<ROW, COL, T> operator*(const Matrix<ROW, COL, T>& a, const Matrix<COL, NEWCOL, T>&b)
{
    Matrix<ROW, NEWCOL, T> c;
    for(size_t i = 0; i < ROW; ++i)
    {
        for(size_t j = 0; j < NEWCOL; ++j)
        {
            c.m[i][j] = vectorDot(a.getRow(i), b.getCol(j));
        }
    }
    return c;
}

template<size_t ROW, size_t COL, typename T>
inline Matrix<ROW, COL, T> operator*(const Matrix<ROW, COL, T>& a, T x)
{
    Matrix<ROW, COL, T> b;
    for(size_t i = 0; i < ROW; ++i)
    {
        for(size_t j = 0; j < COL; ++j)
        {
            b.m[i][j] = a.m[i][j] * x;
        }
    }
    return b;
}

template<size_t ROW, size_t COL, typename T>
inline Matrix<ROW, COL, T> operator/(const Matrix<ROW, COL, T>& a, T x)
{
    Matrix<ROW, COL, T> b;
    for(size_t i = 0; i < ROW; ++i)
    {
        for(size_t j = 0; j < COL; ++j)
        {
            b.m[i][j] = a.m[i][j] / x;
        }
    }
    return b;
}

template<size_t ROW, size_t COL, typename T>
inline Matrix<ROW, COL, T> operator*(T x, const Matrix<ROW, COL, T>& a)
{
    return a * x;
}

template<size_t ROW, size_t COL, typename T>
inline Matrix<ROW, COL, T> operator/(T x, const Matrix<ROW, COL, T>& a)
{
    Matrix<ROW, COL, T> b;
    for(size_t i = 0; i < ROW; ++i)
    {
        for(size_t j = 0; j < COL; ++j)
        {
            b.m[i][j] = x / a.m[i][j];
        }
    }
    return b;
}

template<size_t ROW, size_t COL, typename T>
inline Vector<COL, T> operator*(const Vector<ROW, T>& a, const Matrix<ROW, COL, T>& m)
{
    Vector<COL, T> b;
    for(size_t i = 0; i < COL; ++i)
    {
        b[i] = vectorDot(a, m.getCol(i));
    }
    return b;
}

template<size_t ROW, size_t COL, typename T>
inline Vector<ROW, T> operator*(const Matrix<ROW, COL, T>& m, const Vector<COL, T>& a)
{
    Vector<ROW, T> b;
    for(size_t i = 0; i < ROW; ++i)
    {
        b[i] = vectorDot(a, m.getRow(i));
    }
    return b;
}

//-------------------------------
// 行列式和逆矩阵等，光照计算有用
//-------------------------------

// 一阶行列式求值
template<typename T>
inline T matrixDet(const Matrix<1, 1, T>& m)
{
	return m[0][0];
}

// 二阶行列式求值
template<typename T>
inline T matrixDet(const Matrix<2, 2, T>& m)
{
	return m[0][0] * m[1][1] - m[0][1] * m[1][0];
}

// 多阶行列式求值
template<size_t N, typename T>
inline T matrixDet(const Matrix<N, N, T>& m)
{
    T sum = 0;
    for(size_t i = 0; i < N; ++i)
    {
        sum += m[0][i] * matrixCofactor(m, 0, i);
    }
    return sum;
}

// 一阶余子式
template<typename T>
inline T matrixCofactor(const Matrix<1, 1, T>& m, size_t row, size_t col)
{
    return 0;
}

// 多阶余子式
template<size_t N, typename T>
inline T matrixCofactor(const Matrix<N, N, T>& m, size_t row, size_t col)
{
    return matrixDet(m.getMinor(row, col)) * (((row + col) % 2) == 0 ? 1 : -1);
}

// 伴随矩阵：余子式矩阵的转置
template<size_t N, typename T>
inline Matrix<N, N, T> matrixAdjoint(const Matrix<N, N, T>& m)
{
    Matrix<N, N, T> adj;
    for(size_t i = 0; i < N; ++i)
    {
        for(size_t j = 0; j < N; ++j)
        {
            adj[i][j] = matrixCofactor(m, j, i);
        }
    }
    return adj;
}

// 逆矩阵：伴随矩阵除以行列式的值
template<size_t N, typename T>
inline Matrix<N, N, T> matrixInvert(const Matrix<N, N, T>& m)
{
    Matrix<N, N, T> adj = matrixAdjoint(m);
    T det = matrixDet(m);
    return adj / det;
}

// 输出到文本流
template<size_t ROW, size_t COL, typename T>
inline std::ostream& operator<<(std::ostream& os, const Matrix<ROW, COL, T>& m)
{
    for(size_t i = 0; i < ROW; ++i)
    {
        Vector<COL, T> row = m.getRow(i);
        os << row << std::endl;
    }
    return os;
}