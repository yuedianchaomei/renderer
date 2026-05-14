//------------
// 渲染器
//------------

#pragma once

#include "bitmap.h"
#include "shader.h"

class Render
{
protected:
    struct Vertex
    {
        ShaderContext context;  // 上下文
        float rhw;              // w的倒数
        Vec4f pos;              // 坐标
        Vec2f spf;              // 浮点数屏幕坐标
        Vec2i spi;              // 整数屏幕坐标
    };

    Bitmap* mFrameBuffer;   // 像素缓存
    float** mDepthBuffer;   // 深度缓存
    
    int mFBWidth;           // frame buffer 宽度
    int mFBHeight;          // frame buffer 高度
    
    uint32_t mFGColor;      // 前景色：画线时使用
    uint32_t mBGColor;      // 背景色；clear 时使用
    
    Vertex mVertex[3];      // 三角形的三个顶点

    // 三角形包围盒
    int mMinX;
    int mMinY;
    int mMaxX;
    int mMaxY;

    bool mRenderFrame;      // 是否绘制线框
    bool mRenderPixel;      // 是否填充像素

    VertexShader mVertexShader;
    PixelShader mPixelShader;

public:
    inline Render() : mFrameBuffer(nullptr), mDepthBuffer(nullptr), mRenderFrame(false), mRenderPixel(true) {}
    inline Render(int width, int height) : mFrameBuffer(nullptr), mDepthBuffer(nullptr), mRenderFrame(false), mRenderPixel(true)
    {
        init(width, height);
    }
    inline virtual ~Render()
    {
        reset();
    }

    inline void reset()
    {
        mVertexShader = nullptr;
        mPixelShader = nullptr;
        if (mFrameBuffer)
        {
            delete mFrameBuffer;
        }
        mFrameBuffer = nullptr;
        if (mDepthBuffer)
        {
            for(int i = 0; i < mFBHeight; ++i)
            {
                if (mDepthBuffer[i])
                {
                    delete[] mDepthBuffer[i];
                    mDepthBuffer[i] = nullptr;
                }
            }
            delete[] mDepthBuffer;
            mDepthBuffer = nullptr;
        }
        mFGColor = 0xffffffff;
        mBGColor = 0xff191970;
    }

    inline void clear()
    {
        if (mFrameBuffer)
        {
            mFrameBuffer->fill(mBGColor);
        }
        if (mDepthBuffer)
        {
            for(int i = 0; i < mFBHeight; ++i)
            {
                for(int j = 0; j < mFBWidth; ++j)
                {
                    mDepthBuffer[i][j] = 0.0f;
                }
            }
        }
    }

    inline void init(int width, int height)
    {
        reset();
        mFrameBuffer = new Bitmap(width, height);
        mFBWidth = width;
        mFBHeight = height;
        mDepthBuffer = new float*[height];
        for(int i = 0; i < height; ++i)
        {
            mDepthBuffer[i] = new float[width];
        }
        clear();
    }

    inline void setVertexShader(VertexShader vs)
    {
        mVertexShader = vs;
    }

    inline void setPixelShader(PixelShader ps)
    {
        mPixelShader = ps;
    }

    inline void saveFile(const char* filename)
    {
        if (mFrameBuffer)
        {
            mFrameBuffer->saveFile(filename);
        }
    }

    inline void setFGColor(uint32_t color)
    {
        mFGColor = color;
    }

    inline void setBGColor(uint32_t color)
    {
        mBGColor = color;
    }

    inline void setPixel(int x, int y, uint32_t color)
    {
        if (mFrameBuffer)
        {
            mFrameBuffer->setPixel(x, y, color);
        }
    }

    inline void setPixel(int x, int y, const Vec4f& color)
    {
        setPixel(x, y, vectorToColor(color));
    }

    inline void setPixel(int x, int y, const Vec3f& color)
    {
        setPixel(x, y, vectorToColor(color));
    }

    inline void drawLine(int x1, int y1, int x2, int y2, uint32_t color)
    {
        if (mFrameBuffer)
        {
            mFrameBuffer->drawLine(x1, y1, x2, y2, color);
        }
    }

    inline void drawLine(int x1, int y1, int x2, int y2)
    {
        drawLine(x1, y1, x2, y2, mFGColor);    
    }

    inline void setRenderState(bool frame, bool pixel)
    {
        mRenderFrame = frame;
        mRenderPixel = pixel;
    }

    inline bool isTopLeft(const Vec2i& a, const Vec2i& b)
    {
        return ((a.y == b.y) && (a.x < b.x)) || (a.y > b.y);
    }

    // 绘制一个三角形，必须先设定好着色器函数
    inline bool drawPrimitive()
    {
        if (mVertexShader == nullptr || mPixelShader == nullptr)
        {
            return false;
        }

        // 顶点初始化
        for(int k = 0; k < 3; ++k)
        {
            Vertex& vertex = mVertex[k];

            vertex.context.varyingFloat.clear();
            vertex.context.varyingVec2f.clear();
            vertex.context.varyingVec3f.clear();
            vertex.context.varyingVec4f.clear();

            // 运行顶点着色程序，返回顶点坐标
            vertex.pos = mVertexShader(k, vertex.context);

            // 简单剪裁，当一个点越界，立马放弃整个三角形
            // 更精细的做法是：如果越界了就在齐次空间内进行裁剪，拆分为 0-2 个三角形然后继续
            bool cond0 = nearEqual(vertex.pos.w, 0.0f, 0.000001f);
            bool cond1 = vertex.pos.z < 0.0f || vertex.pos.z > vertex.pos.w;
            bool cond2 = vertex.pos.x < -vertex.pos.w || vertex.pos.x > vertex.pos.w;
            bool cond3 = vertex.pos.y < -vertex.pos.w || vertex.pos.y > vertex.pos.w;
            if (cond0 || cond1 || cond2 || cond3)
            {
                return false;
            }
            
            // 计算 w 的倒数：Reciprocal of the Homogeneous W
            vertex.rhw = 1.0f / vertex.pos.w;

            // 齐次坐标空间 /w 归一化到单位体积 cvv
			vertex.pos *= vertex.rhw;

            // 计算屏幕坐标
            vertex.spf.x = (vertex.pos.x + 1.0f) * mFBWidth * 0.5f;
            vertex.spf.y = (1.0f - vertex.pos.y) * mFBHeight * 0.5f;

			// 整数屏幕坐标：加 0.5 的偏移取屏幕像素方格中心对齐
            vertex.spi.x = (int)(vertex.spf.x + 0.5f);
            vertex.spi.y = (int)(vertex.spf.y + 0.5f);

            // 更新包围盒
            if (k == 0)
            {
                mMinX = mMaxX = between(0, mFBWidth - 1, vertex.spi.x);
                mMinY = mMaxY = between(0, mFBHeight - 1, vertex.spi.y);
            }
            else
            {
                mMinX = between(0, mFBWidth - 1, min(mMinX, vertex.spi.x));
                mMaxX = between(0, mFBWidth - 1, max(mMaxX, vertex.spi.x));
                mMinY = between(0, mFBHeight - 1, min(mMinY, vertex.spi.y));
                mMaxY = between(0, mFBHeight - 1, max(mMaxY, vertex.spi.y));
            }
        }

        // 绘制线框
        if (mRenderFrame)
        {
            drawLine(mVertex[0].spi.x, mVertex[0].spi.y, mVertex[1].spi.x, mVertex[1].spi.y);
			drawLine(mVertex[0].spi.x, mVertex[0].spi.y, mVertex[2].spi.x, mVertex[2].spi.y);
			drawLine(mVertex[2].spi.x, mVertex[2].spi.y, mVertex[1].spi.x, mVertex[1].spi.y);
        }
        if (!mRenderPixel)
        {
            return false;
        }

        // 判断三角形朝向
        Vec4f v01 = mVertex[1].pos - mVertex[0].pos;
        Vec4f v02 = mVertex[2].pos - mVertex[0].pos;
        Vec4f normal = vectorCross(v01, v02);

        // 使用 vtx 访问三个顶点，而不直接用 mVertex 访问，因为可能会调整顺序
        Vertex* vtx[3] = {&mVertex[0], &mVertex[1], &mVertex[2]};

        // 如果背向视点，则交换顶点，保证 edge equation 判断的符号为正
        if (normal.z > 0.0f)
        {
            vtx[1] = &mVertex[2];
            vtx[2] = &mVertex[1];
        }
        else if (nearEqual(normal.z, 0.0f, 0.000001f))
        {
            return false;
        }

        Vec2i p0 = vtx[0]->spi;
        Vec2i p1 = vtx[1]->spi;
        Vec2i p2 = vtx[2]->spi;

        float s = abs(vectorCross(p1 - p0, p2 - p0));
        if (s <= 0)
        {
            return false;
        }

        // 三角形填充时，左面和上面的边上的点需要包括，右方和下方边上的点不包括
		// 先判断是否是 TopLeft，判断出来后会和下方 Edge Equation 一起决策
        bool topLeft01 = isTopLeft(p0, p1);
        bool topLeft12 = isTopLeft(p1, p2);
        bool topLeft20 = isTopLeft(p2, p0);

        // 迭代三角形包围盒上的所有点
        for(int cy = mMinY; cy <= mMaxY; ++cy)
        {
            for(int cx = mMinX; cx <= mMaxX; ++cx)
            {
                Vec2f px{(float)cx + 0.5f, (float)cy + 0.5f};

                // Edge Equation
                // 使用整数避免浮点误差，同时因为是左手系，所以符号取反
				int E01 = -(cx - p0.x) * (p1.y - p0.y) + (cy - p0.y) * (p1.x - p0.x);
				int E12 = -(cx - p1.x) * (p2.y - p1.y) + (cy - p1.y) * (p2.x - p1.x);
				int E20 = -(cx - p2.x) * (p0.y - p2.y) + (cy - p2.y) * (p0.x - p2.x);

                // 如果是左上边，用 E >= 0 判断合法，如果右下边就用 E > 0 判断合法
				// 这里通过引入一个误差 1 ，来将 < 0 和 <= 0 用一个式子表达
                if (E01 < (topLeft01 ? 0 : 1) || E12 < (topLeft12 ? 0 : 1) || E20 < (topLeft20 ? 0 : 1))
                {
                    continue;
                }

                // 三个端点到当前点的向量
                Vec2f s0 = vtx[0]->spf - px;
                Vec2f s1 = vtx[1]->spf - px;
                Vec2f s2 = vtx[2]->spf - px;

                // 重心坐标系：计算内部子三角形面积 a / b / c
                float a = abs(vectorCross(s1, s2));     // 子三角形 Px-P1-P2 面积
				float b = abs(vectorCross(s2, s0));     // 子三角形 Px-P2-P0 面积
				float c = abs(vectorCross(s0, s1));     // 子三角形 Px-P0-P1 面积
				float s = a + b + c;                    // 大三角形 P0-P1-P2 面积

                if (nearEqual(s, 0.0f, 0.000001f))
                {
                    continue;
                }

				// 除以总面积，以保证：a + b + c = 1，方便用作插值系数
                a = a * (1.0f / s);
                b = b * (1.0f / s);
                c = c * (1.0f / s);

				// 计算当前点的 1/w，因 1/w 和屏幕空间呈线性关系，故直接重心插值
                float rhw = vtx[0]->rhw * a + vtx[1]->rhw * b + vtx[2]->rhw * c;

                // 进行深度测试
                if (rhw < mDepthBuffer[cy][cx])
                {
                    continue;
                }
                mDepthBuffer[cy][cx] = rhw;

				// 还原当前像素的 w
                float w = 1.0f / (rhw != 0.0f ? rhw : 1.0f);

                // 计算三个顶点插值 varying 的系数
				// 先除以各自顶点的 w 然后进行屏幕空间插值然后再乘以当前 w
                float c0 = vtx[0]->rhw * a * w;
				float c1 = vtx[1]->rhw * b * w;
				float c2 = vtx[2]->rhw * c * w;

                // 准备为当前像素的各项 varying 进行插值
                ShaderContext input;
                ShaderContext& i0 = vtx[0]->context;
                ShaderContext& i1 = vtx[1]->context;
                ShaderContext& i2 = vtx[2]->context;

                // 插值各项 varying
                for(auto const& [key, _] : i0.varyingFloat)
                {
                    float f0 = i0.varyingFloat[key];
                    float f1 = i1.varyingFloat[key];
                    float f2 = i2.varyingFloat[key];
                    input.varyingFloat[key] = c0 * f0 + c1 * f1 + c2 * f2;
                }
                for(auto const& [key, _] : i0.varyingVec2f) {
					const Vec2f& f0 = i0.varyingVec2f[key];
					const Vec2f& f1 = i1.varyingVec2f[key];
					const Vec2f& f2 = i2.varyingVec2f[key];
					input.varyingVec2f[key] = c0 * f0 + c1 * f1 + c2 * f2;
				}
				for(auto const& [key, _] : i0.varyingVec3f) {
					const Vec3f& f0 = i0.varyingVec3f[key];
					const Vec3f& f1 = i1.varyingVec3f[key];
					const Vec3f& f2 = i2.varyingVec3f[key];
					input.varyingVec3f[key] = c0 * f0 + c1 * f1 + c2 * f2;
				}
				for(auto const& [key, _] : i0.varyingVec4f) {
					const Vec4f& f0 = i0.varyingVec4f[key];
					const Vec4f& f1 = i1.varyingVec4f[key];
					const Vec4f& f2 = i2.varyingVec4f[key];
					input.varyingVec4f[key] = c0 * f0 + c1 * f1 + c2 * f2;
				}

                // 执行像素着色器
                Vec4f color = { 0.0f, 0.0f, 0.0f, 0.0f };
                if (mPixelShader != nullptr)
                {
					color = mPixelShader(input);
				}

                // 绘制到 framebuffer 上，这里可以加判断，如果 PS 返回的颜色 alpha 分量
				// 小于等于零则放弃绘制，不过这样的话要把前面的更新深度缓存的代码挪下来，
				// 只有需要渲染的时候才更新深度。
				mFrameBuffer->setPixel(cx, cy, color);
            }
        }

        // 绘制线框，再画一次避免覆盖
		if (mRenderFrame) {
			drawLine(mVertex[0].spi.x, mVertex[0].spi.y, mVertex[1].spi.x, mVertex[1].spi.y);
			drawLine(mVertex[0].spi.x, mVertex[0].spi.y, mVertex[2].spi.x, mVertex[2].spi.y);
			drawLine(mVertex[2].spi.x, mVertex[2].spi.y, mVertex[1].spi.x, mVertex[1].spi.y);
		}

        return true;
    }
};