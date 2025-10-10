#version 450

// Per-Vertex Data (from sphere model)
layout(location = 0) in vec3 inSpherePos;
layout(location = 1) in vec3 inSphereNormal;

// Per-Instance Data (from VTP points)
layout(location = 2) in vec3 inInstancePos;
layout(location = 3) in vec3 inInstanceColor;

// UBO：从C++接收统一缓冲对象
// binding = 0 对应描述符集中的0号绑定
// 内部结构必须与C++中的UniformBufferObject结构体完全一致
layout(binding = 0) uniform UniformData {
    mat4 view;
    mat4 projection;
} ubo;

// 输出：传递给片元着色器的数据
layout(location = 0) out vec3 fragColor;
layout(location = 1) out vec3 fragNormal;
layout(location = 2) out vec3 fragPosWorld;

void main() {
    vec3 worldPos = inInstancePos + inSpherePos; 
    gl_Position = ubo.projection * ubo.view * vec4(worldPos, 1.0);

    // 传递数据给片元着色器
    fragColor = inInstanceColor;
    fragPosWorld = worldPos;
    // 简单传递法线，更精确的计算需要考虑非等比缩放
    fragNormal = inSphereNormal; 
}
