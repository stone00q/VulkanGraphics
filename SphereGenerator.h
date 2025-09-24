#pragma once
#include "glm/glm.hpp"
#include "vulkan/vulkan.h"
#include "VulkanBuffer.h"
#include <vector>
#include <glm/ext/scalar_constants.hpp>
// 球体顶点结构体
struct SphereVertex {
    glm::vec3 pos;
    glm::vec3 normal;
};

// 球体生成器类
class SphereGenerator {
public:
    // 生成球体网格
    std::vector<SphereVertex> vertices;
    std::vector<uint32_t> indices;
    vks::Buffer vertexBuffer;
    vks::Buffer indexBuffer;
    void generateSphere(float radius,
        uint32_t segments,
        uint32_t rings);
    ~SphereGenerator() {
		vertexBuffer.destroy();
		indexBuffer.destroy();
    }
    // 生成低多边形球体（性能优化）
    void generateLowPolySphere(float radius);

    // 生成立方体球体（另一种风格）
    void generateCubeSphere(float radius,
        uint32_t subdivisions);
};
