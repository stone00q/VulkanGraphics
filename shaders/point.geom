// geom.geom
#version 450
layout(points) in;
layout(triangle_strip, max_vertices = 4) out;

layout(location = 0) in vec3 outColor[];
// 输出到片段着色器的变量，需要指定 location
layout(location = 0) out vec3 geomColor;
layout(location = 1) out vec2 geomTexCoord;

void main() {
    vec4 center = gl_in[0].gl_Position;
    float pointSize=0.05; // 这里可以根据需要调整公告板的大小

    // 创建一个小四边形（公告板）
    vec4 positions[4];
    positions[0] = center + vec4(-pointSize, -pointSize, 0.0, 0.0);
    positions[1] = center + vec4(pointSize, -pointSize, 0.0, 0.0);
    positions[2] = center + vec4(-pointSize, pointSize, 0.0, 0.0);
    positions[3] = center + vec4(pointSize, pointSize, 0.0, 0.0);

    vec2 texCoords[4] = vec2[](
        vec2(0.0, 0.0),
        vec2(1.0, 0.0),
        vec2(0.0, 1.0),
        vec2(1.0, 1.0)
    );

    for (int i = 0; i < 4; i++) {
        gl_Position = positions[i];
        geomColor = outColor[0];
        geomTexCoord = texCoords[i];
        EmitVertex();
    }

    EndPrimitive();
}