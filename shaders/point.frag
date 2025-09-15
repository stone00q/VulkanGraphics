#version 450

// 输入：从顶点着色器接收经过插值的颜色
// location = 0 必须与顶点着色器的 outColor 的 location 匹配
layout(location = 0) in vec3 inColor;

// 输出：当前片元（像素）的最终颜色
layout(location = 0) out vec4 outFragColor;

void main() {
    // 将接收到的颜色作为最终输出
    // 第四个分量 '1.0' 代表完全不透明
    outFragColor = vec4(inColor, 1.0);
}