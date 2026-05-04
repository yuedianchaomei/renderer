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
    inline Matrix<ROW, COL, T> zero() const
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
    inline Matrix<ROW, COL, T> identity() const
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
// 矩阵
//===========

