# render

一个从零实现的、基于 CPU 的 3D 软件光栅化渲染器，不依赖任何图形 API（OpenGL / DirectX）。通过 C++ 模板和 `std::function` 提供可编程着色器管线，适合学习计算机图形学渲染管线的内部原理。

## 特性

- 单个头文件的渲染器实现，没有任何依赖
- 模型标准，计算精确，类 Direct3D 接口
- 包含一套精简何理的矢量/矩阵库
- 包含一套位图 Bitmap 库，方便画点/画线，加载纹理，保存渲染结果
- 支持二次线性插值纹理采样器
- 支持深度缓存
- 支持多种数据类型的 varying
- 支持顶点着色器 (Vertex Shader) 和像素着色器 (Pixel Shader)
- 支持加载 24 位和 32 位的 bmp 图片纹理

## 项目结构

```
render/
├── core.h              # 总入口头文件，统一包含各模块
├── math/
│   ├── vector.h        # 通用 N 维矢量模板 (Vector<N,T>)
│   │                   # 特化: Vec2f, Vec3f, Vec4f, Vec2i 等
│   ├── matrix.h        # 通用 M×N 矩阵模板 (Matrix<ROW,COL,T>)
│   │                   # 特化: Mat4x4f, Mat3x3f 等
│   └── utils.h         # 工具函数
│                       #   - 颜色转换 (vectorToColor / colorToVector)
│                       #   - 平移 / 缩放 / 旋转矩阵
│                       #   - LookAt 视图矩阵
│                       #   - 透视投影矩阵
│                       #   - 矢量点积、叉积、归一化等
└── render/
    ├── bitmap.h        # Bitmap 类：像素缓存、BMP 文件读写、画线
    ├── shader.h        # 着色器定义
    │                   #   - ShaderContext: Varying 数据的容器
    │                   #   - VertexShader:  顶点着色器类型
    │                   #   - PixelShader:   像素着色器类型
    └── render.h        # Render 类：核心渲染器实现
```

## 用法

```cpp
#include "core.h"

int main()
{
    const int W = 800, H = 600;
    Render render(W, H);

    // 设置顶点着色器
    render.setVertexShader([](int index, ShaderContext& output) -> Vec4f {
        // 定义三角形三个顶点（NDC 坐标）
        static const Vec4f vertices[3] = {
            { 0.0f, 0.8f, 0.0f, 1.0f },
            {-0.8f,-0.8f, 0.0f, 1.0f },
            { 0.8f,-0.8f, 0.0f, 1.0f },
        };
        // 可在此处传入 MVP 矩阵进行变换
        return vertices[index];
    });

    // 设置像素着色器
    render.setPixelShader([](ShaderContext& input) -> Vec4f {
        return { 1.0f, 0.0f, 0.0f, 1.0f }; // 纯红色
    });

    // 绘制三角形
    render.drawPrimitive();
    // 保存为 BMP
    render.saveFile("output.bmp");

    return 0;
}
```

## 渲染管线流程

```
  顶点数据 (3个顶点)
       ↓
  顶点着色器 (VertexShader)
       ↓  返回齐次坐标 (x,y,z,w)
  裁剪测试 (Clipping)
       ↓
  /w 归一化 (Perspective Divide)
       ↓
  视口变换 (Viewport Transform)
       ↓
  背面剔除 (Back-face Culling)
       ↓
  光栅化 (Rasterization)
   ├── Edge Equation 判断像素归属
   ├── Top-Left 规则处理边界
   └── 重心坐标插值 (Barycentric)
       ↓
  深度测试 (Depth Test / Z-Test)
       ↓
  透视校正插值 Varying
       ↓
  像素着色器 (PixelShader)
       ↓
  写入帧缓冲 (Framebuffer)
```

## 数学库

### 矢量 (`math/vector.h`)

通用 `Vector<N, T>` 模板，支持任意维度和数据类型。已预定义常用别名：

| 别名 | 定义 |
|------|------|
| `Vec2f` | `Vector<2, float>` |
| `Vec3f` | `Vector<3, float>` |
| `Vec4f` | `Vector<4, float>` |
| `Vec2i` | `Vector<2, int>` |
| `Vec3d` | `Vector<3, double>` |

支持运算：`+`, `-`, `*` (标量/分量), `/`, `==`, `!=`, 点积 (`vectorDot`), 叉积 (`vectorCross`), 归一化 (`vectorNormalize`), 长度 (`vectorLength`) 等。

### 矩阵 (`math/matrix.h`)

通用 `Matrix<ROW, COL, T>` 模板，支持：

| 别名 | 定义 |
|------|------|
| `Mat4x4f` | `Matrix<4, 4, float>` |
| `Mat3x3f` | `Matrix<3, 3, float>` |
| `Mat4x3f` | `Matrix<4, 3, float>` |

支持运算：矩阵乘法、转置、子式提取、逆矩阵等。

### 3D 数学工具 (`math/utils.h`)

- **变换矩阵**：平移 (`matrixSetTranslate`)、缩放 (`matrixSetScale`)、旋转 (`matrixSetRotate`)
- **视图矩阵**：`matrixSetLookat` — 模拟摄像机视角
- **投影矩阵**：`matrixSetPerspective` — 透视投影（近大远小）
- **颜色转换**：`vectorToColor` / `colorToVector` — 在 `Vec4f` 和 `uint32_t`(RGBA) 之间转换

## 着色器编程

着色器以 C++ lambda / `std::function` 形式编写，在 CPU 上执行。

### 顶点着色器 (VertexShader)

```cpp
typedef std::function<Vec4f(int index, ShaderContext& output)> VertexShader;
```

- `index`: 顶点序号 (0, 1, 2)
- `output`: 将需要插值的 varying 变量写入此上下文
- 返回值: 齐次坐标 `Vec4f(x, y, z, w)`，在 CVV 正方体 [-w, w] 范围内

### 像素着色器 (PixelShader)

```cpp
typedef std::function<Vec4f(ShaderContext& input)> PixelShader;
```

- `input`: 经过透视校正插值后的 varying 数据
- 返回值: `Vec4f(r, g, b, a)`，各分量在 [0, 1] 范围内

### Varying 传递示例

```cpp
render.setVertexShader([](int index, ShaderContext& output) -> Vec4f {
    static const Vec4f vertices[3] = { ... };
    static const Vec3f colors[3] = {
        {1,0,0}, {0,1,0}, {0,0,1}
    };
    // 传递颜色到像素着色器
    output.varyingVec3f[0] = colors[index];
    return vertices[index];
});

render.setPixelShader([](ShaderContext& input) -> Vec4f {
    Vec3f color = input.varyingVec3f[0];
    return { color.x, color.y, color.z, 1.0f };
});
```

## 进阶用法

### 使用 MVP 变换

```cpp
Mat4x4f model  = matrixSetRotate(0, 1, 0, angle);          // 模型矩阵
Mat4x4f view   = matrixSetLookat(eye, at, up);              // 视图矩阵
Mat4x4f proj   = matrixSetPerspective(fov, aspect, zn, zf); // 投影矩阵
Mat4x4f mvp    = model * view * proj;                       // 组合 MVP

render.setVertexShader([&](int index, ShaderContext& output) -> Vec4f {
    return mvp * vertices[index];
});
```

### 纹理采样

结合 Bitmap 类的双线性插值，可在像素着色器中实现纹理采样。

### 线框模式

```cpp
render.setRenderState(true, true); // 同时绘制线框和填充
render.setFGColor(0xffffffff);     // 线框颜色（白色）
```

## 依赖

- C++17 或更高版本
- 标准库 (无第三方依赖)

## 参考

- [RenderHelp](https://github.com/skywind3000/RenderHelp) — 可编程渲染管线实现，全中文注释，帮助初学者学习渲染原理。
