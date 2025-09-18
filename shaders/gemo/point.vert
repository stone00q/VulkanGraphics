#version 450

// 输入：从顶点缓冲接收的属性
layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;

// UBO：从C++接收统一缓冲对象
// binding = 0 对应描述符集中的0号绑定
// 内部结构必须与C++中的UniformBufferObject结构体完全一致
layout(binding = 0) uniform UniformData {
    mat4 view;
    mat4 projection;
    //float pointSize;
} ubo;

// 输出：传递给片元着色器的数据
layout(location = 0) out vec3 outColor;

void main() {
    gl_Position = ubo.projection * ubo.view * vec4(inPosition, 1.0);
    outColor=inColor;
    //outPointSize=ubo.pointSize;
}
