#pragma once
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

// --- 保留的核心头文件 ---
#include <vector>
#include <string>
#include <array>
#include <chrono>
#include "VulkanSwapChain.h"
#include "VulkanDevice.h" // vks::VulkanDevice 是一个非常有用的封装，建议保留
#include "camera.hpp"     // 渲染3D场景，相机是必需的
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <unordered_map>
#include <numeric>
#include <ctime>
#include <iostream>
#include <random>
#include <algorithm>
constexpr uint32_t maxConcurrentFrames{ 2 };

class MyVulkanBase
{
private:
	// --- 保留：这些是基类内部管理窗口和渲染循环的核心逻辑 ---
	//std::string getWindowTitle() const;//是生成显示在窗口顶部标题栏的文字。一个窗口总得有个标题，所以这个函数本身的功能是必需的。
	//uint32_t destWidth{};
	//uint32_t destHeight{};
	bool resizing = false;
	void handleMouseMove(int32_t x, int32_t y);
	void nextFrame();
	void createPipelineCache();
	void createCommandPool();
	void createSynchronizationPrimitives();
	void createSurface(); // 依赖于平台窗口
	void createSwapChain();
	void createCommandBuffers();
	void destroyCommandBuffers();
	VkResult createInstance();


	bool isDeviceSuitable(VkPhysicalDevice device) {
		return true;
	}
	//只执行一次
	void initWindow();
	bool initVulkan();//??用bool？
	void cleanup();
	// --- 简化：着色器路径
	std::string shaderDir = R"(E:\graduate\05Rendering\Vulkan\1.learnVulkan\shaders\)"; 

protected:
	// Frame counter to display fps
	uint32_t frameCounter = 0;
	uint32_t lastFPS = 0;
	std::chrono::time_point<std::chrono::high_resolution_clock> lastTimestamp, tPrevEnd;
	// Vulkan instance, stores all per-application states
	VkInstance instance{ VK_NULL_HANDLE };
	std::vector<std::string> supportedInstanceExtensions;
	// Physical device (GPU) that Vulkan will use
	VkPhysicalDevice physicalDevice{ VK_NULL_HANDLE };
	// Stores physical device properties (for e.g. checking device limits)
	VkPhysicalDeviceProperties deviceProperties{};
	// Stores the features available on the selected physical device (for e.g. checking if a feature is available)
	VkPhysicalDeviceFeatures deviceFeatures{};
	// Stores all available memory (type) properties for the physical device
	VkPhysicalDeviceMemoryProperties deviceMemoryProperties{};
	/** @brief Set of physical device features to be enabled for this example (must be set in the derived constructor) */
	VkPhysicalDeviceFeatures enabledFeatures{};
	/** @brief Set of device extensions to be enabled for this example (must be set in the derived constructor) */
	std::vector<const char*> enabledDeviceExtensions;
	/** @brief Set of instance extensions to be enabled for this example (must be set in the derived constructor) */
	std::vector<const char*> enabledInstanceExtensions;
	/** @brief Set of layer settings to be enabled for this example (must be set in the derived constructor) */
	std::vector<VkLayerSettingEXT> enabledLayerSettings;
	/** @brief Optional pNext structure for passing extension structures to device creation */
	void* deviceCreatepNextChain = nullptr;
	/** @brief Logical device, application's view of the physical device (GPU) */
	VkDevice device{ VK_NULL_HANDLE };
	// Handle to the device graphics queue that command buffers are submitted to
	VkQueue queue{ VK_NULL_HANDLE };
	// Depth buffer format (selected during Vulkan initialization)
	VkFormat depthFormat{ VK_FORMAT_UNDEFINED };
	// Command buffer pool
	VkCommandPool cmdPool{ VK_NULL_HANDLE };
	// Command buffers used for rendering
	std::array<VkCommandBuffer, maxConcurrentFrames> drawCmdBuffers;
	// Global render pass for frame buffer writes
	VkRenderPass renderPass{ VK_NULL_HANDLE };
	// List of available frame buffers (same as number of swap chain images)
	std::vector<VkFramebuffer>frameBuffers;
	// Descriptor set pool
	VkDescriptorPool descriptorPool{ VK_NULL_HANDLE };
	// List of shader modules created (stored for cleanup)
	std::vector<VkShaderModule> shaderModules;
	// Pipeline cache object
	VkPipelineCache pipelineCache{ VK_NULL_HANDLE };
	// Wraps the swap chain to present images (framebuffers) to the windowing system
	VulkanSwapChain swapChain;

	// Synchronization related objects and variables
	// These are used to have multiple frame buffers "in flight" to get some CPU/GPU parallelism
	uint32_t currentImageIndex{ 0 };
	uint32_t currentBuffer{ 0 };
	std::array<VkSemaphore, maxConcurrentFrames> presentCompleteSemaphores{};
	std::vector<VkSemaphore> renderCompleteSemaphores{};
	std::array<VkFence, maxConcurrentFrames> waitFences;

	bool requiresStencil{ false };


	//重新开始
	GLFWwindow* window;

public:
	// --- 保留：应用状态与窗口尺寸 ---
	bool prepared = false;
	bool resized = false;
	uint32_t width = 1280;
	uint32_t height = 720;

	float frameTimer = 1.0f; // 用于计算 deltaTime, 很重要

	/** @brief Encapsulated physical and logical vulkan device */
	vks::VulkanDevice* vulkanDevice{};

	/** @brief Example settings that can be changed e.g. by command line arguments */
	struct Settings {
		/** @brief Activates validation layers (and message output) when set to true */
		bool validation = false;
		/** @brief Set to true if fullscreen mode has been requested via command line */
		bool fullscreen = false;
		/** @brief Set to true if v-sync will be forced for the swapchain */
		bool vsync = false;
		/** @brief Enable UI overlay */
		bool overlay = true;
	} settings;

	// --- 保留：输入处理 ---
	struct {
		struct {
			bool left = false;
			bool right = false;
			bool middle = false;
		} buttons;
		glm::vec2 position;
	} mouseState;

	VkClearColorValue defaultClearColor = { { 0.025f, 0.025f, 0.025f, 1.0f } };

	// Defines a frame rate independent timer value clamped from -1.0...1.0
	// For use in animations, rotations, etc.
	float timer = 0.0f;
	// Multiplier for speeding up (or slowing down) the global timer
	float timerSpeed = 0.25f;
	bool paused = false;

	// --- 保留：相机与视图 ---
	Camera camera;

	// --- 保留：应用信息 ---
	std::string title = "My Vulkan App";
	std::string name = "MyVulkanApp";
	uint32_t apiVersion = VK_API_VERSION_1_0;
	VkClearColorValue defaultClearColor = { { 0.025f, 0.025f, 0.025f, 1.0f } };

	/** @brief Default depth stencil attachment used by the default render pass */
	struct {
		VkImage image;
		VkDeviceMemory memory;
		VkImageView view;
	} depthStencil{};

	MyVulkanBase();
	virtual ~MyVulkanBase();

	// --- 核心公共接口，必须保留 ---
	void renderLoop();
	void windowResize(); // 用于处理窗口大小变化

	// --- 平台相关接口：只保留 Windows ---
	void setupConsole(std::string title);
	void setupDPIAwareness();
	void handleMessages(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	virtual void OnHandleMessage(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);


	// --- 核心虚函数 (由你的子类来实现)，必须保留 ---
	virtual void render() ; // 这是你的主渲染函数
	virtual void getEnabledFeatures();
	virtual void getEnabledExtensions();
	virtual void prepare();/** @brief Prepares all Vulkan resources and functions required to run the sample */

	// --- 可选的虚函数，根据需要保留 ---
	virtual void keyPressed(uint32_t);
	virtual void mouseMoved(double x, double y, bool& handled);
	virtual void windowResized();
	// virtual void OnUpdateUIOverlay(vks::UIOverlay *overlay); // 如果移除 UI, 这个也删掉

	// --- 核心辅助函数，必须保留 ---
	VkPipelineShaderStageCreateInfo loadShader(std::string fileName, VkShaderStageFlagBits stage);
	void windowResize();
	/** @brief Entry point for the main render loop */
	void renderLoop();
	void prepareFrame(bool waitForFence = true);
	void submitFrame(bool skipQueueSubmit = false);

	// --- 默认实现，可以被子类重写，建议保留 ---
	virtual void setupDepthStencil();
	virtual void setupFrameBuffer();
	virtual void setupRenderPass();
	
	void run();
};