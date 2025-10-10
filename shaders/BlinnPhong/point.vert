#version 450

// Per-Vertex Data (from sphere model)
layout(location = 0) in vec3 inSpherePos;
layout(location = 1) in vec3 inSphereNormal;

// Per-Instance Data (from VTP points)
layout(location = 2) in vec3 inInstancePos;
layout(location = 3) in vec3 inInstanceColor;

// Uniformbuffer，这里的blinnphong中的环境光强度、高光指数和环境光强度都给了指定数字
layout(binding = 0) uniform UniformData {
    mat4 view;
    mat4 projection;
    vec3 lightPos;
	vec3 lightColor;
	vec3 viewPos;//相机位置
} ubo;

// 输出到片段着色器
layout(location = 0) out vec3 fragColor;
layout(location = 1) out vec3 fragNormal;
layout(location = 2) out vec3 fragPosWorld;
layout(location = 3) out vec3 fragLightPos;
layout(location = 4) out vec3 fragViewPos;
layout(location = 5) out vec3 fragLightColor;
void main() {
    vec3 worldPos = inInstancePos + inSpherePos; 
    gl_Position = ubo.projection * ubo.view * vec4(worldPos, 1.0);

    // �������ݸ�ƬԪ��ɫ��
    fragColor = inInstanceColor;
    fragNormal = inSphereNormal; 
    fragPosWorld = worldPos;
    fragLightPos = ubo.lightPos;
    fragViewPos = ubo.viewPos;
    fragLightColor = ubo.lightColor;
}
