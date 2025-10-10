#version 450
layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec3 fragNormal;
layout(location = 2) in vec3 fragPosWorld;

// 输出：当前片元（像素）的最终颜色
layout(location = 0) out vec4 outColor;

void main() {
    // 一个简单的定向光照
    vec3 lightDir = normalize(vec3(1.0, 1.0, 1.0));
    float lightIntensity = max(dot(normalize(fragNormal), lightDir), 0.1); // ，前面的点积是漫反射、添加一个环境光项0.1-->lambertian

    vec3 finalColor = fragColor * lightIntensity;
    outColor = vec4(finalColor, 1.0);
}