#version 450
layout(location = 0) in vec3 geomColor;
layout(location = 1) in vec2 geomTexCoord;

// 输出：当前片元（像素）的最终颜色
layout(location = 0) out vec4 outFragColor;

void main() {
    // 简单的圆形点（避免方形边缘）
    vec2 coord = geomTexCoord * 2.0 - 1.0;//把纹理坐标[0,1]范围重新映射到[-1,1]范围
    float radius = length(coord);//计算当前片元到中心的距离
    if (radius > 1.0) discard;

    // 添加简单光照效果增强空间感
    float intensity = 1.0 - smoothstep(0.7, 1.0, radius);
    vec3 color = geomColor * intensity;

    // 添加边缘暗化效果
    float edgeDarken = 0.8 + 0.2 * (1.0 - radius);
    color *= edgeDarken;

    // 将接收到的颜色作为最终输出
    // 第四个分量 '1.0' 代表完全不透明
    outFragColor = vec4(color, 1.0);
}