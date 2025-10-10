#version 450
// 输入
layout(location = 0) in vec3 fragWorldPos;
layout(location = 1) in vec3 fragWorldNormal;
layout(location = 2) in vec3 fragAlbedo;

// Uniform Buffer
layout(binding = 0) uniform UniformData {
    mat4 view;
    mat4 projection;
    vec3 lightPos;
    vec3 lightColor;
    vec3 viewPos;
    float metallic;
    float roughness;
    float ao;
    float exposure;
    float gamma;
} ubo;

// 输出
layout(location = 0) out vec4 outColor;

const float PI = 3.14159265359;

// Cook-Torrance BRDF函数
// D: 法线分布函数 (GGX/Trowbridge-Reitz)
float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;

    float nom = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;

    return nom / max(denom, 0.0000001);
}
// G: 几何函数 (Smith's Schlick-GGX)
float GeometrySchlickGGX(float NdotV, float roughness) {
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;

    float nom = NdotV;
    float denom = NdotV * (1.0 - k) + k;

    return nom / max(denom, 0.0000001);
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);

    return ggx1 * ggx2;
}
// F: 菲涅尔方程 (Schlick Approximation)
vec3 fresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);//
}

void main() {
    // 材质参数
    vec3 albedo = fragAlbedo;

    // 输入数据 - 确保归一化
    vec3 N = normalize(fragWorldNormal);
    vec3 V = normalize(ubo.viewPos - fragWorldPos);
    vec3 L = normalize(ubo.lightPos - fragWorldPos);
    vec3 H = normalize(V + L);

    // 计算反射率
    vec3 F0 = vec3(0.04);
    F0 = mix(F0, albedo, ubo.metallic);

    // 计算每光源的辐射度
    float distance = length(ubo.lightPos  - fragWorldPos);
    float attenuation = 1.0 / (distance * distance);
    vec3 radiance = ubo.lightColor * attenuation;

    // Cook-Torrance BRDF
    float NDF = DistributionGGX(N, H, ubo.roughness);
    float G = GeometrySmith(N, V, L, ubo.roughness);
    vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 numerator = NDF * G * F;
    float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0);
    denominator = max(denominator, 0.0000001); // 防止除以零
    vec3 specular = numerator / denominator;

    // 能量守恒
    vec3 kS = F;
    vec3 kD = vec3(1.0) - kS;
    kD *= 1.0 - ubo.metallic;

    // 添加光照贡献
    float NdotL = max(dot(N, L), 0.0);
    vec3 Lo = (kD * albedo / PI + specular) * radiance * NdotL;

    // 环境光照
    vec3 ambient = vec3(0.03) * albedo * ubo.ao;
    vec3 color = ambient + Lo;

    // 色调映射
    color = color / (color + vec3(1.0));//存在好像没什么大颜色影响
    // Gamma校正
    //color = pow(color, vec3(1.0/ubo.gamma));//这个有问题，加上就显示纯黑色，注释掉就能显示出原来的黑色

    // 调试输出 - 取消注释以查看特定值
    // outColor = vec4(N * 0.5 + 0.5, 1.0); // 查看法线
    // outColor = vec4(Lo, 1.0); // 查看直接光照
    outColor = vec4(color, 1.0);// 最终输出
    //outColor = vec4(vec3(NdotL), 1.0);//查看法线和入射光线 
}