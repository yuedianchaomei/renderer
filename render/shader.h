//------------
// 着色器定义
//------------

#pragma once

#include "../math/utils.h"

#include <map>
#include <functional>

// 着色器上下文，由 VS 设置，再由渲染器按像素逐点插值后，供 PS 读取
struct ShaderContext
{
    std::map<int, float> varyingFloat;
    std::map<int, Vec2f> varyingVec2f;
    std::map<int, Vec3f> varyingVec3f;
    std::map<int, Vec4f> varyingVec4f;
};

// 顶点着色器：因为是 C++ 编写，无需传递 attribute，传个 0-2 的顶点序号
// 着色器函数直接在外层根据序号读取相应数据即可，最后需要返回一个坐标 pos
// 各项 varying 设置到 output 里，由渲染器插值后传递给 PS 
typedef std::function<Vec4f(int index, ShaderContext& output)> VertexShader;

// 像素着色器：输入 ShaderContext，需要返回 Vec4f 类型的颜色
// 三角形内每个点的 input 具体值会根据前面三个顶点的 output 插值得到
typedef std::function<Vec4f(ShaderContext& input)> PixelShader;