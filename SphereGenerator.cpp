// Sphere.cpp
#include "SphereGenerator.h"

void SphereGenerator::generateSphere(float radius,
    uint32_t segments,
    uint32_t rings) {
    this->vertices.clear();
    this->indices.clear();

    // 生成顶点
    for (uint32_t r = 0; r <= rings; ++r) {
        float phi = glm::pi<float>() * static_cast<float>(r) / static_cast<float>(rings);

        for (uint32_t s = 0; s <= segments; ++s) {
            float theta = 2.0f * glm::pi<float>() * static_cast<float>(s) / static_cast<float>(segments);

            SphereVertex vertex;
            vertex.pos.x = radius * sin(phi) * cos(theta);
            vertex.pos.y = radius * cos(phi);
            vertex.pos.z = radius * sin(phi) * sin(theta);
            vertex.normal = glm::normalize(vertex.pos);

            this->vertices.push_back(vertex);
        }
    }

    // 生成索引
    for (uint32_t r = 0; r < rings; ++r) {
        for (uint32_t s = 0; s < segments; ++s) {
            uint32_t i0 = r * (segments + 1) + s;
            uint32_t i1 = i0 + 1;
            uint32_t i2 = i0 + (segments + 1);
            uint32_t i3 = i2 + 1;

            if (r > 0) {
                this->indices.push_back(i0);
                this->indices.push_back(i2);
                this->indices.push_back(i1);
            }

            if (r < rings - 1) {
                this->indices.push_back(i1);
                this->indices.push_back(i2);
                this->indices.push_back(i3);
            }
        }
    }
}
