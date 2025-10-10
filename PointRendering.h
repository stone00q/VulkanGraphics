#pragma once

#ifdef _WIN32
#include <windows.h>
#pragma comment(linker, "/subsystem:console")//确保控制台可见
#endif
#ifdef NDEBUG
const bool enableValidationLayers = false;
#else
const bool enableValidationLayers = true;//是否开启验证层
#endif


#define GLFW_INCLUDE_VULKAN
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <array>
#include <set>
#include <limits>
#include <algorithm>
#include <iostream>
#include <chrono>

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.hpp"

#include <vtkSmartPointer.h>
#include <vtkXMLPolyDataReader.h>
#include <vtkPolyData.h>
#include <vtkPoints.h>
#include "VulkanBuffer.h"
#include "SphereGenerator.h"
//常量、
const std::vector<const char*> validationLayers = {
    "VK_LAYER_KHRONOS_validation"
};

const std::vector<const char*> deviceExtensions = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME
};
// 相关readFile文件路径常量
static const std::string VTP_FILE_PATH = "E:\\graduate\\05Rendering\\Vulkan\\1.learnVulkan\\data\\particles_step_0327.vtp";
static const std::string SHADER_DIR = "shaders/";
static const uint32_t maxConcurrentFrames{ 2 };


struct Vertex {
    glm::vec3 pos;
    glm::vec3 color;//实例化渲染的时候，就理解为实例化数据
};
struct UniformData {
    //glm::mat4 model;
    glm::mat4 view;
    glm::mat4 projection;
	glm::vec3 lightPos;
	glm::vec3 lightColor;
	glm::vec3 viewPos;//相机位置
    
    // PBR参数
    float metallic;        // 金属度
    float roughness;       // 粗糙度
    float ao;              // 环境光遮蔽
    float exposure;        // 曝光度
    float gamma;           // Gamma校正
    //float pointSize;
};
struct QueueFamilyIndices {
    uint32_t graphicsFamily = -1;
    uint32_t presentFamily = -1;

    bool isComplete() {
        return graphicsFamily != -1 && presentFamily != -1;
    }
};
struct SwapChainSupportDetails {
    VkSurfaceCapabilitiesKHR capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;
};


class VtpPointRenderer {
public:
    uint32_t width = 1280;
    uint32_t height = 720;
    float frameTimer = 1.0f;//定时器
    void run() {
        initWindow();
        initVulkan();
        renderLoop();
    }
    VtpPointRenderer();
    ~VtpPointRenderer();

private:

    uint32_t currentImageIndex{ 0 };
    uint32_t currentBuffer{ 0 };

    GLFWwindow* window;
    VkInstance instance;
    VkDebugUtilsMessengerEXT debugMessenger;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkPhysicalDeviceMemoryProperties memoryProperties{};
    VkDevice device{ VK_NULL_HANDLE };
    VkQueue graphicsQueue;
    VkQueue presentQueue;
    VkSurfaceKHR surface;
    VkSwapchainKHR swapChain{ VK_NULL_HANDLE };
    VkFormat swapChainImageFormat;
    VkExtent2D swapChainExtent;
    VkCommandPool commandPool;
    VkDescriptorPool descriptorPool;

    std::vector<VkImage> swapChainImages;
    std::vector<VkImageView> swapChainImageViews;
    std::vector<VkFramebuffer> swapChainFramebuffers;
    std::array<VkCommandBuffer, maxConcurrentFrames> commandBuffers;
    std::array<VkSemaphore, maxConcurrentFrames> presentCompleteSemaphores{};//present完了的，可以重新绘制的image
	std::vector<VkSemaphore> renderCompleteSemaphores{};//render完了，可以present的image,这个和交换链中的image数量匹配
    std::array<VkFence,maxConcurrentFrames> waitFences;
    std::array<vks::Buffer, maxConcurrentFrames> uniformBuffers{};
    std::array<VkDescriptorSet, maxConcurrentFrames> descriptorSets{};


    VkRenderPass renderPass;
    VkPipelineLayout pipelineLayout;
    VkPipeline graphicsPipeline;
    std::vector<VkShaderModule> shaderModules;
    VkDescriptorSetLayout descriptorSetLayout;
    //VkDescriptorSet descriptorSet;


    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    VkBuffer uniformBuffer;
    VkDeviceMemory uniformBufferMemory;
    void* uniformBufferMapped;

    //深度缓冲
    struct {
        VkImage image;
        VkDeviceMemory memory;
        VkImageView view;
    } depthStencil{};
    VkFormat depthFormat{ VK_FORMAT_UNDEFINED };
    bool requiresStencil{ false };

    glm::vec3 minBounds = glm::vec3(std::numeric_limits<float>::max());
    glm::vec3 maxBounds = glm::vec3(std::numeric_limits<float>::lowest());

    std::vector<Vertex> vertices;
	UniformData uniformData;

    //bool prepared = false;//这个应该是和windowresize相关，目前没用到
    Camera camera;
	//bool prepared = true;

    //添加球体model
    SphereGenerator instanceModel;
    

    //初始化
    void initWindow();
    void initVulkan();

    // 文件加载函数
    void loadVTP(const std::string& filename);
    static std::vector<char> readFile(const std::string& filename);


	//渲染主循环
    void renderLoop();
    void render();//每次循环主体

    // Vulkan 初始化辅助函数
    void createInstance();
    void createSurface();
    void pickPhysicalDevice();
    bool isDeviceSuitable(VkPhysicalDevice device);
    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);
    bool checkDeviceExtensionSupport(VkPhysicalDevice device);
    SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device);
    void createLogicalDevice();
    void createSwapChain();
    VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
    VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
    VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities);
    //void createDescriptorPool();
    void createCommandPool();
    void createImageViews();
    void createSyncObjects();
    void createCommandBuffers();
    void destroyCommandBuffers();

    

    //void createDescriptorSetLayout();
    //void createDescriptorSet();
    VkVertexInputBindingDescription getBindingDescription();
    std::array<VkVertexInputAttributeDescription, 2>  getAttributeDescriptions();
    std::vector<VkVertexInputBindingDescription> getBindingDescriptions_Instancing();
    std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions_Instancing();

    VkShaderModule createShaderModule(const std::vector<char>& code);
    void createGraphicsPipeline();
	void createGraphicsPipeline_GeometryShader();//带几何着色器的管线
	void createGraphicsPipeline_InstanceRendering();//实例化渲染的管线
    void createRenderPass();
    void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);



    void createFramebuffers();
    void createBuffer(VkDeviceSize size, VkBufferUsageFlags usageFlags, VkMemoryPropertyFlags memoryPropertyFlags, VkBuffer& buffer, VkDeviceMemory& bufferMemory);
    VkResult createBuffer(VkBufferUsageFlags usageFlags, VkMemoryPropertyFlags memoryPropertyFlags, vks::Buffer* buffer, VkDeviceSize size, void* data = nullptr);
    void createUniformBuffers();

    void createVertexBuffer();
    void copyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);
 

    void updateUniformBuffers();
	void buildCommandBuffer();//对于当前处理的fram，构建命令缓冲
    void buildCommandBufferInstance();
    // Most boilerplate functions (createInstance, createSurface, pickPhysicalDevice, etc.)
    // are omitted for brevity. You should have them from your original code.
    // Ensure you have implementations for readFile, createShaderModule, findMemoryType, etc.
    // I will add the drawFrame back in fully as it's critical.
    //void drawFrame();
    void setupDepthStencil();
    void setupDescriptors();
    // Assume all other necessary helper functions from a standard Vulkan setup are present
    uint32_t getMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);
    void findDepthFormat();

    // 创建球体缓冲区和实例数据
    void prepareInstanceModelData();

    void prepareFrame(bool waitForFence = true);//获取下一帧准备渲染
    void submitFrame(bool skipQueueSubmit = false);//将当前帧提交到swapchain

   
    //包含intance数据

    struct {
        struct {
            bool left = false;
            bool right = false;
            bool middle = false;
        } buttons;
        glm::vec2 position = glm::vec2(0.0f);
    } mouseState;
    struct {
        bool left = false;
        bool right = false;
        bool up = false;
        bool down = false;
    } keys;
    //glfw输入处理，回调函数机制
    // 在初始化函数中设置 GLFW 回调
    void setupGLFWCallbacks(GLFWwindow* window) {
        glfwSetWindowUserPointer(window, this);

        // 键盘回调和窗口大小回调，暂不考虑

        // 鼠标按钮回调
        glfwSetMouseButtonCallback(window, [](GLFWwindow* window, int button, int action, int mods) {
            auto* app = static_cast<VtpPointRenderer*>(glfwGetWindowUserPointer(window));
            app->handleMouseButtonEvent(button, action);
            });

        // 鼠标滚轮回调
        glfwSetScrollCallback(window, [](GLFWwindow* window, double xoffset, double yoffset) {
            auto* app = static_cast<VtpPointRenderer*>(glfwGetWindowUserPointer(window));
            app->handleMouseScrollEvent(static_cast<float>(yoffset));
            });

        // 鼠标移动回调
        glfwSetCursorPosCallback(window, [](GLFWwindow* window, double xpos, double ypos) {
            auto* app = static_cast<VtpPointRenderer*>(glfwGetWindowUserPointer(window));
            app->handleMouseMoveEvent(static_cast<float>(xpos), static_cast<float>(ypos));
            });
    }
    // 鼠标按钮事件处理
    void handleMouseButtonEvent(int button, int action) {
        bool pressed = (action == GLFW_PRESS);

        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        mouseState.position = glm::vec2(static_cast<float>(xpos), static_cast<float>(ypos));

        switch (button) {
        case GLFW_MOUSE_BUTTON_LEFT:
            mouseState.buttons.left = pressed;
            break;
        case GLFW_MOUSE_BUTTON_RIGHT:
            mouseState.buttons.right = pressed;
            break;
        case GLFW_MOUSE_BUTTON_MIDDLE:
            mouseState.buttons.middle = pressed;
            break;
        }
    }

    // 鼠标滚轮事件处理
    void handleMouseScrollEvent(float yoffset) {
        //std::cout << "Scroll event received: yoffset = " << yoffset << std::endl;
        camera.translate(glm::vec3(0.0f, 0.0f, yoffset * 0.1f));
    }

    // 鼠标移动事件处理
    void handleMouseMoveEvent(float xpos, float ypos) {
        // 更新鼠标位置
        glm::vec2 newPos(xpos, ypos);
        glm::vec2 delta = newPos - mouseState.position;
        mouseState.position = newPos;

        // 如果左键按下，处理相机旋转
        if (mouseState.buttons.left) {
            // 根据鼠标移动量计算旋转角度
            glm::vec3 rotationDelta(
                -delta.y * camera.rotationSpeed,
                -delta.x * camera.rotationSpeed,
                0.0f
            );
            camera.rotate(rotationDelta);
        }
    }
};


