#pragma once

#include "../math/utils.h"

#include <cstdint>
#include <cstring>
#include <string>
#include <stdexcept>

class Bitmap
{
protected:
    int32_t mW;     // 宽
    int32_t mH;     // 高
    int32_t mPitch; // 一行长度
    uint8_t* mBits; // 起始位置

public:
    struct BITMAPINFOHEADER
    {
        uint32_t	biSize;             // 这个结构体有多大（固定 40）
        uint32_t	biWidth;            // *图片宽度（像素）
        int32_t		biHeight;           // *图片高度（像素）
        uint16_t	biPlanes;           // 固定为 1，历史遗留
        uint16_t	biBitCount;         // *每个像素占多少位（24=真彩色，32=带透明）
        uint32_t	biCompression;      // 是否压缩（0=不压缩，BMP常用）
        uint32_t	biSizeImage;        // *像素数据总字节数
        uint32_t	biXPelsPerMeter;    // 水平分辨率（没用）
        uint32_t	biYPelsPerMeter;    // 垂直分辨率（没用）
        uint32_t	biClrUsed;          // 用了多少颜色（0=全部）
        uint32_t	biClrImportant;     // 重要颜色数（基本没用）
    };

protected:
    // 双线性插值计算，给定四个点的颜色，以及坐标偏移，计算结果
    inline static uint32_t bilinearInterp(uint32_t tl, uint32_t tr, uint32_t bl, uint32_t br, int32_t distx, int32_t disty)
    {
        uint32_t f, r;
        int32_t distxy = distx * disty;
        int32_t distxiy = (distx << 8) - distxy;
        int32_t distixy = (disty << 8) - distxy;
        int32_t distixiy = 256 * 256 - (disty << 8) - (distx << 8) + distxy;
        r = (tl & 0x000000ff) * distixiy + (tr & 0x000000ff) * distxiy + (bl & 0x000000ff) * distixy + (br & 0x000000ff) * distxy;
        f = (tl & 0x0000ff00) * distixiy + (tr & 0x0000ff00) * distxiy + (bl & 0x0000ff00) * distixy + (br & 0x0000ff00) * distxy;
        r |= (f & 0xff000000);
        tl >>= 16;
        tr >>= 16;
        bl >>= 16;
        br >>= 16;
        r >>= 16;
        f = (tl & 0x000000ff) * distixiy + (tr & 0x000000ff) * distxiy + (bl & 0x000000ff) * distixy  + (br & 0x000000ff) * distxy;
		r |= f & 0x00ff0000;
		f = (tl & 0x0000ff00) * distixiy + (tr & 0x0000ff00) * distxiy + (bl & 0x0000ff00) * distixy  + (br & 0x0000ff00) * distxy;
		r |= f & 0xff000000;
		return r;
    }

public:
    inline Bitmap(int width, int height) : mW(width), mH(height)
    {
        mPitch = width * 4;
        mBits = new uint8_t[mPitch * mH];
        fill(0);
    }

    inline Bitmap(const Bitmap& src) : mW(src.mW), mH(src.mH), mPitch(src.mPitch)
    {
        mBits = new uint8_t[mPitch * mH];
        memcpy(mBits, src.mBits, mPitch * mH);
    }

    inline Bitmap(const char* filename)
    {
        Bitmap *tmp = loadFile(filename);
        if (tmp == nullptr)
        {
            std::string msg = "加载文件失败：";
            msg.append(filename);
            throw std::runtime_error(msg);
        }
        mW = tmp->mW;
        mH = tmp->mH;
        mPitch = tmp->mPitch;
        mBits = tmp->mBits;
        tmp->mBits = nullptr;
        delete tmp;
    }

    inline virtual ~Bitmap() 
    { 
        if (mBits)
        {
            delete[] mBits; 
            mBits = NULL; 
        }
    }

    inline int getW() const
    {
        return mW;
    }

    inline int getH() const
    {
        return mH;
    }

    inline int getPitch() const
    {
        return mPitch;
    }

    inline uint8_t* getBits()
    {
        return mBits;
    }

    inline const uint8_t* getBits() const
    {
        return mBits;
    }

    inline uint8_t* getLine(int line)
    {
        return mBits + mPitch * line;
    }

    inline const uint8_t* getLine(int line) const
    {
        return mBits + mPitch * line;
    }

    inline void fill(uint32_t color)
    {
        for(int i = 0; i < mH; ++i)
        {
            uint32_t* row = (uint32_t*)(mBits + i * mPitch);
            for(int j = 0; j < mW; ++j, ++row)
            {
                memcpy(row, &color, sizeof(uint32_t));
            }
        }
    }

	inline void setPixel(int x, int y, uint32_t color)
    {
		if (x >= 0 && x < mW && y >= 0 && y < mH) {
			memcpy(mBits + y * mPitch + x * 4, &color, sizeof(uint32_t));
		}
	}

    // 按照Vec4f画点
    inline void setPixel(int x, int y, const Vec4f& color)
    {
        setPixel(x, y, vectorToColor(color));
    }

    inline uint32_t getPixel(int x, int y) const
    {
        uint32_t color = 0;
        if (x >= 0 && x < mW && y >= 0 && y < mH)
        {
            memcpy(&color, mBits + y * mPitch + 4 * x, sizeof(uint32_t));
        }
        return color;
    }

    inline void drawLine(int x1, int y1, int x2, int y2, uint32_t color)
    {
        if (x1 == x2 && y1 == y2)
        {
            setPixel(x1, y1, color);
        }
        else if (x1 == x2)
        {
            int inc = y1 < y2 ? 1 : -1;
            for(int y = y1; y != y2; y += inc)
            {
                setPixel(x1, y, color);
            }
            setPixel(x2, y2, color);
        }
        else if (y1 == y2)
        {
            int inc = x1 < x2 ? 1 : -1;
            for(int x = x1; x != x2; x += inc)
            {
                setPixel(x, y1, color);
            }
            setPixel(x2, y2, color);
        }
        else
        {
            int dx = (x1 < x2) ? x2 - x1 : x1 - x2;
            int dy = (y1 < y2) ? y2 - y1 : y1 - y2;
            int rem = 0;
            if (dx >= dy)
            {
                if (x2 < x1)
                {
                    std::swap(x1, x2);
                    std::swap(y1, y2);
                }
                for(int x = x1, y = y1; x <= x2; ++x)
                {
                    setPixel(x, y, color);
                    rem += dy;
                    if (rem >= dx)
                    {
                        rem -= dx;
                        y += y1 < y2 ? 1 : -1;
                        setPixel(x, y, color);
                    }
                }
                setPixel(x2, y2, color);
            }
            else
            {
                if (y2 < y1)
                {
                    std::swap(x1, x2);
                    std::swap(y1, y2);
                }
                for(int x = x1, y = y1; y <= y2; ++y)
                {
                    setPixel(x, y, color);
                    rem += dx;
                    if (rem >= dy)
                    {
                        rem -= dy;
                        x += x1 < x2 ? 1 : -1;
                        setPixel(x, y, color);
                    }
                }
                setPixel(x2, y2, color);
            }
        }
    }

    // 读取bmp图片
    inline static Bitmap* loadFile(const char* filename)
    {
        FILE* fp = fopen(filename, "rb");
        if (fp == nullptr)
        {
            return nullptr;
        }
        BITMAPINFOHEADER info;
        uint8_t header[14];
        int hr = (int)fread(header, 1, 14, fp);
        if (hr != 14)
        {
            fclose(fp);
            return nullptr;
        }
        if (header[0] != 0x42 || header[1] != 0x4D)
        {
            fclose(fp);
            return nullptr;
        }
        hr = (int)fread(&info, 1, sizeof(info), fp);
        if (hr != 40)
        {
            fclose(fp);
            return nullptr;
        }
        if (info.biBitCount != 24 && info.biBitCount != 32)
        {
            fclose(fp);
            return nullptr;
        }
        uint32_t offset;
        memcpy(&offset, header + 10, sizeof(uint32_t));
        fseek(fp, offset, SEEK_SET);
        Bitmap* bmp = new Bitmap(info.biWidth, info.biHeight);
        uint32_t pixelSize = (info.biBitCount + 7) / 8;
        uint32_t pitch = (pixelSize * info.biWidth + 3) & (~3);
        for(int i = 0; i < (int)info.biHeight; ++i)
        {
            uint8_t* line = bmp->getLine(info.biHeight - 1 - i);
            for(int j = 0; j < (int)info.biWidth; ++j, line += 4)
            {
                line[3] = 255;
                fread(line, pixelSize, 1, fp);
            }
            fseek(fp, pitch - info.biWidth * pixelSize, SEEK_CUR);
        }
        fclose(fp);
        return bmp;
    }

    // 保存bmp图片
    inline bool saveFile(const char* filename, bool withAlpha = false) const
    {
        FILE* fp = fopen(filename, "wb");
        if (fp == nullptr)
        {
            return false;
        }
        BITMAPINFOHEADER info;
        uint32_t pixelSize = withAlpha ? 4 : 3;
        uint32_t pitch = (mW * pixelSize + 3) & (~3);
        info.biSizeImage = pitch * mH;
        uint32_t bfSize = 54 + info.biSizeImage;
        uint32_t zero = 0;
        uint32_t offset = 54;
        fputc(0x42, fp);
        fputc(0x4d, fp);
        fwrite(&bfSize, 4, 1, fp);
        fwrite(&zero, 4, 1, fp);
        fwrite(&offset, 4, 1, fp);
        info.biSize = 40;
        info.biWidth = mW;
        info.biHeight = mH;
        info.biPlanes = 1;
        info.biBitCount = withAlpha ? 32 : 24;
        info.biCompression = 0;
        info.biXPelsPerMeter = 0xb12;
        info.biYPelsPerMeter = 0xb12;
        info.biClrUsed = 0;
        info.biClrImportant = 0;
        fwrite(&info, sizeof(info), 1, fp);
        for(int i = 0; i < mH; ++i)
        {
            const uint8_t* line = getLine(info.biHeight - 1 - i);
            uint32_t padding = pitch - mW * pixelSize;
            for(int j = 0; j < mW; ++j, line += 4)
            {
                fwrite(line, pixelSize, 1, fp);
            }
            for(int j = 0; j < (int)padding; ++j)
            {
                fputc(0, fp);
            }
        }
        fclose(fp);
        return true;
    }

    // 双线性插值
    inline uint32_t sampleBilinear(float x, float y) const
    {
        if (mW <= 0 || mH <= 0)
        {
            return 0;
        }
        int32_t fx = (int32_t)(x * 0x10000);
        int32_t fy = (int32_t)(y * 0x10000);
        int32_t x1 = between(0, mW - 1, fx >> 16);
        int32_t y1 = between(0, mH - 1, fy >> 16);
        int32_t x2 = between(0, mW - 1, x1 + 1);
        int32_t y2 = between(0, mH - 1, y1 + 1);
        int32_t dx = (fx >> 8) & 0xff;
        int32_t dy = (fy >> 8) & 0xff;
        uint32_t c00 = getPixel(x1, y1);
        uint32_t c01 = getPixel(x2, y1);
        uint32_t c10 = getPixel(x1, y2);
        uint32_t c11 = getPixel(x2, y2);
        return bilinearInterp(c00, c01, c10, c11, dx, dy); 
    }

    // 纹理采样
    inline Vec4f sample2D(float u, float v) const
    {
        uint32_t rgba = sampleBilinear(u * mW + 0.5f, v * mH + 0.5f);
        return colorToVector(rgba);
    }

    // 纹理采样，直接传入Vec2f
    inline Vec4f sample2D(const Vec2f& uv) const
    {
        return sample2D(uv.x, uv.y);
    }

    // 上下反转
    inline void flipVertical()
    {
        uint8_t* buffer = new uint8_t[mPitch];
        for(int i = 0, j = mH - 1; i < j; ++i, --j)
        {
            memcpy(buffer, getLine(i), mPitch);
            memcpy(getLine(i), getLine(j), mPitch);
            memcpy(getLine(j), buffer, mPitch);
        }
        delete[] buffer;
    }

    // 水平反转
    inline void flipHorizontal()
    {
        for(int y = 0; y < mH; ++y)
        {
            for(int i = 0, j = mW - 1; i < j; ++i, --j)
            {
                uint32_t c1 = getPixel(i, y);
                uint32_t c2 = getPixel(j, y);
                setPixel(i, y, c2);
                setPixel(j, y, c1);
            }
        }
    }
};