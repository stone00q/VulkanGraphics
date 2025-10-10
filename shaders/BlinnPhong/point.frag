#version 450
layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec3 fragNormal;
layout(location = 2) in vec3 fragPosWorld;
layout(location = 3) in vec3 fragLightPos;
layout(location = 4) in vec3 fragViewPos;
layout(location = 5) in vec3 fragLightColor;

layout(location = 0) out vec4 outColor;

void main() {
    // 归一化法线
    vec3 normal=normalize(fragNormal);
    //漫反射
    vec3 lightDir = normalize(fragLightPos-fragPosWorld);
    float diff=max(dot(normal,lightDir),0);
    vec3 diffuse=diff*fragLightColor*fragColor;
    //镜面反射blinn-phong
    vec3 viewDir=normalize(fragViewPos-fragPosWorld);
    vec3 halfwayDir=normalize(viewDir+lightDir);
    float spec=pow(max(dot(normal,halfwayDir),0.0),32);//其中32是specularPower，指数越大，高光越集中
    vec3 specular=0.5*spec*fragLightColor;//0.5是高光强度specularStrength 

    //合并所有光照分量：环境光+漫反射光+镜面反射光
    vec3 result = fragColor*0.2 +diffuse+specular;
    outColor = vec4(result, 1.0);
}