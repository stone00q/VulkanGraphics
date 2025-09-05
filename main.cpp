/*
 * Vulkan Windowed Program
 *
 * Copyright (C) 2016, 2018 Valve Corporation
 * Copyright (C) 2016, 2018 LunarG, Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/*
Vulkan C++ Windowed Project Template
Create and destroy a Vulkan surface on an SDL window.
*/

//// Enable the WSI extensions
//#if defined(__ANDROID__)
//#define VK_USE_PLATFORM_ANDROID_KHR
//#elif defined(__linux__)
//#define VK_USE_PLATFORM_XLIB_KHR
//#elif defined(_WIN32)
//#define VK_USE_PLATFORM_WIN32_KHR
//#endif
//
//// Tell SDL not to mess with main()
//#define SDL_MAIN_HANDLED
//
//#include <glm/glm.hpp>
//#include <SDL2/SDL.h>
//#include <SDL2/SDL_syswm.h>
//#include <SDL2/SDL_vulkan.h>
//#include <vulkan/vulkan.hpp>
//
//#include <iostream>
//#include <vector>

//int main()
//{
//    // Create an SDL window that supports Vulkan rendering.
//    if(SDL_Init(SDL_INIT_VIDEO) != 0) {
//        std::cout << "Could not initialize SDL." << std::endl;
//        return 1;
//    }
//    SDL_Window* window = SDL_CreateWindow("Vulkan Window", SDL_WINDOWPOS_CENTERED,
//        SDL_WINDOWPOS_CENTERED, 1280, 720, SDL_WINDOW_VULKAN);
//    if(window == NULL) {
//        std::cout << "Could not create SDL window." << std::endl;
//        return 1;
//    }
//
//    // Get WSI extensions from SDL (we can add more if we like - we just can't remove these)
//    unsigned extension_count;
//    if(!SDL_Vulkan_GetInstanceExtensions(window, &extension_count, NULL)) {
//        std::cout << "Could not get the number of required instance extensions from SDL." << std::endl;
//        return 1;
//    }
//    std::vector<const char*> extensions(extension_count);
//    if(!SDL_Vulkan_GetInstanceExtensions(window, &extension_count, extensions.data())) {
//        std::cout << "Could not get the names of required instance extensions from SDL." << std::endl;
//        return 1;
//    }
//
//    // Use validation layers if this is a debug build
//    std::vector<const char*> layers;
//#if defined(_DEBUG)
//    layers.push_back("VK_LAYER_KHRONOS_validation");
//#endif
//
//    // vk::ApplicationInfo allows the programmer to specifiy some basic information about the
//    // program, which can be useful for layers and tools to provide more debug information.
//    vk::ApplicationInfo appInfo = vk::ApplicationInfo()
//        .setPApplicationName("Vulkan C++ Windowed Program Template")
//        .setApplicationVersion(1)
//        .setPEngineName("LunarG SDK")
//        .setEngineVersion(1)
//        .setApiVersion(VK_API_VERSION_1_0);
//
//    // vk::InstanceCreateInfo is where the programmer specifies the layers and/or extensions that
//    // are needed.
//    vk::InstanceCreateInfo instInfo = vk::InstanceCreateInfo()
//        .setFlags(vk::InstanceCreateFlags())
//        .setPApplicationInfo(&appInfo)
//        .setEnabledExtensionCount(static_cast<uint32_t>(extensions.size()))
//        .setPpEnabledExtensionNames(extensions.data())
//        .setEnabledLayerCount(static_cast<uint32_t>(layers.size()))
//        .setPpEnabledLayerNames(layers.data());
//
//    // Create the Vulkan instance.
//    vk::Instance instance;
//    try {
//        instance = vk::createInstance(instInfo);
//    } catch(const std::exception& e) {
//        std::cout << "Could not create a Vulkan instance: " << e.what() << std::endl;
//        return 1;
//    }
//
//    // Create a Vulkan surface for rendering
//    VkSurfaceKHR c_surface;
//    if(!SDL_Vulkan_CreateSurface(window, static_cast<VkInstance>(instance), &c_surface)) {
//        std::cout << "Could not create a Vulkan surface." << std::endl;
//        return 1;
//    }
//    vk::SurfaceKHR surface(c_surface);
//
//    // This is where most initializtion for a program should be performed
//
//    // Poll for user input.
//    bool stillRunning = true;
//    while(stillRunning) {
//
//        SDL_Event event;
//        while(SDL_PollEvent(&event)) {
//
//            switch(event.type) {
//
//            case SDL_QUIT:
//                stillRunning = false;
//                break;
//
//            default:
//                // Do nothing.
//                break;
//            }
//        }
//
//        SDL_Delay(10);
//    }
//
//    // Clean up.
//    instance.destroySurfaceKHR(surface);
//    SDL_DestroyWindow(window);
//    SDL_Quit();
//    instance.destroy();
//
//    return 0;
//}



///*********************
//***************有注释版本，但是不知道哪里有问题*************
//**************/
//#define GLFW_INCLUDE_VULKAN
//#include <GLFW/glfw3.h>
//
//#include <iostream>
//#include <stdexcept>
//#include <vector>
//#include <cstring>
//#include <cstdlib>
//#include <optional>
//
//const int WIDTH = 800;
//const int HEIGHT = 600;
//
//const std::vector<const char*> validationLayers = {
//    "VK_LAYER_KHRONOS_validation"
//};//要开启的验证层名称
//
//#ifdef NDEBUG//release会自动生成宏
//    const bool enableValidationLayers = false;
//# else
//    const bool enableValidationLayers = true;//是否弃用验证层
//#endif
//    
//
////注册验证层返回信息的消息传递————回调函数
//VkResult CreateDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugUtilsMessengerEXT* pDebugMessenger) {
//	auto func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");//查询实例级扩展函数的地址。
//	if (func != nullptr) {
//		return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
//	}
//	else {//vkCreateDebugUtilsMessengerEXT 是 Vulkan 的扩展函数（而非核心函数），无法直接调用，必须通过 vkGetInstanceProcAddr 动态获取其函数地址后才能使用。
//		return VK_ERROR_EXTENSION_NOT_PRESENT;
//	}
//}
//void DestroyDebugUtilsMessengerEXT(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, const VkAllocationCallbacks* pAllocator) {
//    auto func= (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT");
//    if (func != nullptr) {
//        func(instance, debugMessenger, pAllocator);
//    }
//}
//struct QueueFamilyIndices//保存想要的队列族的索引
//{
//	//int graphicsFamily = -1;//索引-1表示没有发现合适的队列族————通过队列族索引来指定具体用哪个队列族
//    //这里找到支持图形渲染的队列族
//    //bool isComplete() { return graphicsFamily >= 0; }
//    
//    std::optional<uint32_t> graphicsFamily;//C++17新特性，表示可能包含也可能不包含一个值
//    bool isComplete() {
//        return graphicsFamily.has_value();
//    }
//};
//class HelloTriangleApplication {
//public:
//    void run() {
//        initWindow();
//        initVulkan();
//        mainLoop();
//        cleanup();
//    }
//private:
//    GLFWwindow* window;
//    VkInstance instance;
//	VkDebugUtilsMessengerEXT debugMessenger;
//    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
//	VkDevice device;//逻辑设备句柄
//    VkQueue graphicsQueue;
//
//    void initWindow() {
//        if (!glfwInit()) {
//            throw std::runtime_error("Failed to initialize GLFW!");
//        }
//        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);//配置
//        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
//        window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan", nullptr, nullptr);
//        if (!window) {
//            glfwTerminate();
//            throw std::runtime_error("Failed to create GLFW window!");
//        }
//    }
//    void initVulkan() {
//        createInstance();//第一步，创建实例
//		setupDebugMessenger();//启动调试信息回调
//        pickPhysicalDevice();//第二步，选择物理设备
//        createLogicalDevice();//第三步，创建逻辑设备
//
//    }
//    void mainLoop() {
//        while (!glfwWindowShouldClose(window)) {
//            glfwPollEvents();
//        }
//    }
//    void cleanup() {
//		vkDestroyDevice(device, nullptr);
//
//		if (enableValidationLayers) {
//			DestroyDebugUtilsMessengerEXT(instance, debugMessenger, nullptr);
//		}
//
//        vkDestroyInstance(instance, nullptr);
//        glfwDestroyWindow(window);
//        glfwTerminate();
//    }
//    
//    void createInstance() {
//        //检查是否支持目标验证层
//		if (enableValidationLayers && !checkValidationLayerSupport()) {
//			throw std::runtime_error("validation layers requested, but not available!");
//		}
//
//        //两部分内容，一部分是applicationInfo，一部分是instanceCreateInfo
//        VkApplicationInfo appInfo = {};
//        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
//        appInfo.pApplicationName = "Hello Triangle";
//        appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
//        appInfo.pEngineName = "No Engine";
//        appInfo.engineVersion = VK_MAKE_VERSION(1,0,0);
//        appInfo.apiVersion = VK_API_VERSION_1_0;
//
//        VkInstanceCreateInfo createInfo = {};
//        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
//        createInfo.pApplicationInfo = &appInfo;
//
//		//获取相关扩展(glfw需要的扩展、检验层需要的扩展)
//        auto extensions = getRequiredExtensions();
//        createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
//        createInfo.ppEnabledExtensionNames = extensions.data();
//
//		//调试信息回调
//		VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo;
//        //设置检验层
//        if (enableValidationLayers) {
//			createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size()); 
//			createInfo.ppEnabledLayerNames = validationLayers.data();
//
//            populateDebugMessengerCreateInfo(debugCreateInfo);//配置调试信使的参数
//            createInfo.pNext= (VkDebugUtilsMessengerCreateInfoEXT*)&debugCreateInfo;
//        }else {
//            createInfo.enabledLayerCount = 0;
//            createInfo.pNext = nullptr;
//        }
//
//        if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS) {
//            throw std::runtime_error("failed to create instace!");
//        }
//    }
//    void pickPhysicalDevice() {
//        uint32_t deviceCount = 0;
//        vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
//        if (deviceCount == 0) {
//            throw std::runtime_error("failed to find GPUs with Vulkan support!");
//        }
//        //否则分配数据保存有所设备句柄
//        std::vector<VkPhysicalDevice> devices(deviceCount);
//        vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());
//        //遍历所有设备，选择一个合适的
//        for (const auto& device : devices) {
//            if (isDeviceSuitable(device)) {//检查设备是否合法的时候，查看是否支持需要的queuefamily
//                physicalDevice = device;
//                break;
//            }
//        }
//        if (physicalDevice == VK_NULL_HANDLE) {
//            throw std::runtime_error("failed to find a suitable GPU!");
//        }
//    }
//    void createLogicalDevice() {
//        //先队列信息
//		QueueFamilyIndices indices = findQueueFamilies(physicalDevice);
//
//        VkDeviceQueueCreateInfo queueCreateInfo = {};
//		queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
//		queueCreateInfo.queueFamilyIndex = indices.graphicsFamily.value();
//		queueCreateInfo.queueCount = 1;
//        
//        float queuePriorty = 1.0f;//运行0-1浮点数设置队列优先级
//		queueCreateInfo.pQueuePriorities = &queuePriorty;
//        //然后设备特性
//		VkPhysicalDeviceFeatures deviceFeatures = {};
//        
//        //装进device的配置信息
//        VkDeviceCreateInfo createInfo = {};
//		createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
//		createInfo.pQueueCreateInfos = &queueCreateInfo;
//		createInfo.queueCreateInfoCount = 1;
//		createInfo.pEnabledFeatures = &deviceFeatures;
//		//设备扩展
//		createInfo.enabledExtensionCount = 0;
//		//验证层
//        if (enableValidationLayers) {
//            createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
//            createInfo.ppEnabledLayerNames = validationLayers.data();
//        }
//        else {
//            createInfo.enabledLayerCount = 0;
//        }
//
//        //创建实例逻辑设备
//        if (vkCreateDevice(physicalDevice, &createInfo, nullptr, &device) != VK_SUCCESS) {
//            throw std::runtime_error("failed to create logical device!");
//        }
//
//        vkGetDeviceQueue(device, indices.graphicsFamily.value(), 0, &graphicsQueue);
//        
//    }
//    bool isDeviceSuitable(VkPhysicalDevice device) {
//        /*VkPhysicalDeviceProperties deviceProperties;
//        vkGetPhysicalDeviceProperties(device, &deviceProperties);
//
//        VkPhysicalDeviceFeatures deviceFeatures;
//        vkGetPhysicalDeviceFeatures(device, &deviceFeatures);
//        return deviceProperties.deviceType== VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU&&
//            deviceFeatures.geometryShader;*/
//        QueueFamilyIndices indices = findQueueFamilies(device);
//        return indices.isComplete();
//    }
//    bool checkValidationLayerSupport() {
//        uint32_t layerCount;
//        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);
//
//        std::vector<VkLayerProperties> availableLayer(layerCount);
//        vkEnumerateInstanceLayerProperties(&layerCount, availableLayer.data());
//
//        for (const char* layerName : validationLayers) {
//            bool layerFound = false;
//            for (const auto& layerProperties : availableLayer) {
//                if (strcmp(layerName, layerProperties.layerName) == 0) {
//                    layerFound = true;
//                    break;
//                }
//                if (!layerFound) {
//                    return false;
//                }
//            }
//        }
//        return true;
//    }
//    std::vector<const char*> getRequiredExtensions() {
//        std::vector<const char*> extensions;
//
//        unsigned int glfwExtensionCount = 0;
//        const char** glfwExtensions;
//        glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
//
//        for (unsigned int i = 0; i < glfwExtensionCount; i++) {
//            extensions.push_back(glfwExtensions[i]);
//        }
//
//        if (enableValidationLayers) {
//            extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
//        }
//
//        return extensions;
//    }
//    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device) {
//        QueueFamilyIndices indices;
//        uint32_t queueFamilyCount = 0;
//        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);
//
//        std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
//        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());
//        int i = 0;
//        for (const auto& queueFamily : queueFamilies) {
//            if (queueFamily.queueCount > 0 && queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
//                indices.graphicsFamily = i;
//            }
//            if (indices.isComplete()) {
//                break;//找到了就跳出去
//            }
//            i++;
//        }
//        return indices;
//    }
//    void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo) {
//        createInfo = {};
//        createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;//结构体类型表示
//        //配置需要捕获的信息级别（详细信息、警告、错误
//        createInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
//        //配置需要捕获的信息类型（通用信息、验证错误、性能提示）
//        createInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
//        //绑定调试信息的处理函数
//        createInfo.pfnUserCallback = debugCallback;
//    }
//    void setupDebugMessenger() {//创建调试信使对象
//        if (!enableValidationLayers) return;// 若关闭验证层，直接返回（无需调试信使）
//
//        VkDebugUtilsMessengerCreateInfoEXT createInfo;
//        populateDebugMessengerCreateInfo(createInfo);
//
//        if (CreateDebugUtilsMessengerEXT(instance, &createInfo, nullptr, &debugMessenger) != VK_SUCCESS) {
//            throw std::runtime_error("failed to set up debug messenger!");
//        }
//    }
//    static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, VkDebugUtilsMessageTypeFlagsEXT messageType, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void* pUserData) {
//		std::cerr << "validation layer: " << std::endl;
//        
//		return VK_FALSE;
//    }
//   
//};
//int main() {
//    HelloTriangleApplication app;
//    try {
//        app.run();
//    }catch (const std::exception& e) {
//        std::cerr << "Error: " << e.what() << std::endl;
//        //system("pause");
//
//		return EXIT_FAILURE;
//    }
//    return EXIT_SUCCESS;
//}
// logical_device.cpp




///*******************以下是教程中的能运行代码******************************/
//#define GLFW_INCLUDE_VULKAN
//#include <GLFW/glfw3.h>
//
//#include <iostream>
//#include <stdexcept>
//#include <vector>
//#include <cstring>
//#include <cstdlib>
//#include <optional>
//
//const int WIDTH = 800;
//const int HEIGHT = 600;
//const std::vector<const char*> validationLayers = {
//    "VK_LAYER_KHRONOS_validation"
//};
//
//#ifdef NDEBUG
//const bool enableValidationLayers = false;
//#else
//const bool enableValidationLayers = true;
//#endif
//
//VkResult CreateDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugUtilsMessengerEXT* pDebugMessenger) {
//    auto func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");
//    if (func != nullptr) {
//        return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
//    }
//    else {
//        return VK_ERROR_EXTENSION_NOT_PRESENT;
//    }
//}
//
//void DestroyDebugUtilsMessengerEXT(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, const VkAllocationCallbacks* pAllocator) {
//    auto func = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT");
//    if (func != nullptr) {
//        func(instance, debugMessenger, pAllocator);
//    }
//}
//
//struct QueueFamilyIndices {
//    std::optional<uint32_t> graphicsFamily;
//
//    bool isComplete() {
//        return graphicsFamily.has_value();
//    }
//};
//
//class HelloTriangleApplication {
//public:
//    void run() {
//        initWindow();
//        initVulkan();
//        mainLoop();
//        cleanup();
//    }
//
//private:
//    GLFWwindow* window;
//
//    VkInstance instance;
//    VkDebugUtilsMessengerEXT debugMessenger;
//
//    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
//    VkDevice device;
//
//    VkQueue graphicsQueue;
//
//    void initWindow() {
//        glfwInit();
//
//        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
//        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
//
//        window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan", nullptr, nullptr);
//    }
//
//    void initVulkan() {
//        createInstance();
//        setupDebugMessenger();
//        pickPhysicalDevice();
//        createLogicalDevice();
//    }
//
//    void mainLoop() {
//        while (!glfwWindowShouldClose(window)) {
//            glfwPollEvents();
//        }
//    }
//
//    void cleanup() {
//        vkDestroyDevice(device, nullptr);
//
//        if (enableValidationLayers) {
//            DestroyDebugUtilsMessengerEXT(instance, debugMessenger, nullptr);
//        }
//
//        vkDestroyInstance(instance, nullptr);
//
//        glfwDestroyWindow(window);
//
//        glfwTerminate();
//    }
//
//    void createInstance() {
//        if (enableValidationLayers && !checkValidationLayerSupport()) {
//            throw std::runtime_error("validation layers requested, but not available!");
//        }
//
//        VkApplicationInfo appInfo = {};
//        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
//        appInfo.pApplicationName = "Hello Triangle";
//        appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
//        appInfo.pEngineName = "No Engine";
//        appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
//        appInfo.apiVersion = VK_API_VERSION_1_0;
//
//        VkInstanceCreateInfo createInfo = {};
//        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
//        createInfo.pApplicationInfo = &appInfo;
//
//        auto extensions = getRequiredExtensions();
//        createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
//        createInfo.ppEnabledExtensionNames = extensions.data();
//
//        VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo;
//        if (enableValidationLayers) {
//            createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
//            createInfo.ppEnabledLayerNames = validationLayers.data();
//
//            populateDebugMessengerCreateInfo(debugCreateInfo);
//            createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT*)&debugCreateInfo;
//        }
//        else {
//            createInfo.enabledLayerCount = 0;
//
//            createInfo.pNext = nullptr;
//        }
//
//        if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS) {
//            throw std::runtime_error("failed to create instance!");
//        }
//    }
//
//    void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo) {
//        createInfo = {};
//        createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
//        createInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
//        createInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
//        createInfo.pfnUserCallback = debugCallback;
//    }
//
//    void setupDebugMessenger() {
//        if (!enableValidationLayers) return;
//
//        VkDebugUtilsMessengerCreateInfoEXT createInfo;
//        populateDebugMessengerCreateInfo(createInfo);
//
//        if (CreateDebugUtilsMessengerEXT(instance, &createInfo, nullptr, &debugMessenger) != VK_SUCCESS) {
//            throw std::runtime_error("failed to set up debug messenger!");
//        }
//    }
//
//    void pickPhysicalDevice() {
//        uint32_t deviceCount = 0;
//        vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
//
//        if (deviceCount == 0) {
//            throw std::runtime_error("failed to find GPUs with Vulkan support!");
//        }
//
//        std::vector<VkPhysicalDevice> devices(deviceCount);
//        vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());
//
//        for (const auto& device : devices) {
//            if (isDeviceSuitable(device)) {
//                physicalDevice = device;
//                break;
//            }
//        }
//
//        if (physicalDevice == VK_NULL_HANDLE) {
//            throw std::runtime_error("failed to find a suitable GPU!");
//        }
//    }
//
//    void createLogicalDevice() {
//        QueueFamilyIndices indices = findQueueFamilies(physicalDevice);
//
//        VkDeviceQueueCreateInfo queueCreateInfo = {};
//        queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
//        queueCreateInfo.queueFamilyIndex = indices.graphicsFamily.value();
//        queueCreateInfo.queueCount = 1;
//
//        float queuePriority = 1.0f;
//        queueCreateInfo.pQueuePriorities = &queuePriority;
//
//        VkPhysicalDeviceFeatures deviceFeatures = {};
//
//        VkDeviceCreateInfo createInfo = {};
//        createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
//
//        createInfo.pQueueCreateInfos = &queueCreateInfo;
//        createInfo.queueCreateInfoCount = 1;
//
//        createInfo.pEnabledFeatures = &deviceFeatures;
//
//        createInfo.enabledExtensionCount = 0;
//
//        if (enableValidationLayers) {
//            createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
//            createInfo.ppEnabledLayerNames = validationLayers.data();
//        }
//        else {
//            createInfo.enabledLayerCount = 0;
//        }
//
//        if (vkCreateDevice(physicalDevice, &createInfo, nullptr, &device) != VK_SUCCESS) {
//            throw std::runtime_error("failed to create logical device!");
//        }
//
//        vkGetDeviceQueue(device, indices.graphicsFamily.value(), 0, &graphicsQueue);
//    }
//
//    bool isDeviceSuitable(VkPhysicalDevice device) {
//        QueueFamilyIndices indices = findQueueFamilies(device);
//
//        return indices.isComplete();
//    }
//
//    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device) {
//        QueueFamilyIndices indices;
//
//        uint32_t queueFamilyCount = 0;
//        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);
//
//        std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
//        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());
//
//        int i = 0;
//        for (const auto& queueFamily : queueFamilies) {
//            if (queueFamily.queueCount > 0 && queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
//                indices.graphicsFamily = i;
//            }
//
//            if (indices.isComplete()) {
//                break;
//            }
//
//            i++;
//        }
//
//        return indices;
//    }
//
//    std::vector<const char*> getRequiredExtensions() {
//        uint32_t glfwExtensionCount = 0;
//        const char** glfwExtensions;
//        glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
//
//        std::vector<const char*> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);
//
//        if (enableValidationLayers) {
//            extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
//        }
//
//        return extensions;
//    }
//
//    bool checkValidationLayerSupport() {
//        uint32_t layerCount;
//        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);
//
//        std::vector<VkLayerProperties> availableLayers(layerCount);
//        vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());
//
//        for (const char* layerName : validationLayers) {
//            bool layerFound = false;
//
//            for (const auto& layerProperties : availableLayers) {
//                if (strcmp(layerName, layerProperties.layerName) == 0) {
//                    layerFound = true;
//                    break;
//                }
//            }
//
//            if (!layerFound) {
//                return false;
//            }
//        }
//
//        return true;
//    }
//
//    static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, VkDebugUtilsMessageTypeFlagsEXT messageType, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void* pUserData) {
//        std::cerr << "validation layer: " << pCallbackData->pMessage << std::endl;
//
//        return VK_FALSE;
//    }
//};
//
//int main() {
//    HelloTriangleApplication app;
//
//    try {
//        app.run();
//    }
//    catch (const std::exception& e) {
//        std::cerr << e.what() << std::endl;
//        return EXIT_FAILURE;
//    }
//
//    return EXIT_SUCCESS;
//}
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

class HelloTriangleApplication {
public:
    void run() {
        try {
            std::cout << "Initializing window...\n";
            initWindow();
            std::cout << "Initializing Vulkan...\n";
            initVulkan();
            std::cout << "Entering main loop...\n";
            mainLoop();
        }
        catch (const std::exception& e) {
            std::cerr << "Error in run(): " << e.what() << '\n';
            throw;
        }
        cleanup();
    }

private:
    GLFWwindow* window;
    VkInstance instance;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device;
    VkQueue graphicsQueue;
    VkQueue presentQueue;
    VkSurfaceKHR surface;
    VkSwapchainKHR swapChain;
    std::vector<VkImage> swapChainImages;
    VkFormat swapChainImageFormat;
    VkExtent2D swapChainExtent;
    std::vector<VkImageView> swapChainImageViews;//交换链图像视图
    VkRenderPass renderPass;
    VkPipelineLayout pipelineLayout;
    VkPipeline graphicsPipeline;
    std::vector<VkFramebuffer> swapChainFramebuffers;
    VkCommandPool commandPool;
    VkCommandBuffer commandBuffer;
    VkSemaphore imageAvailableSemaphore;
    VkSemaphore renderFinishedSemaphore;
    VkFence inFlightFence;
    VkBuffer vertexBuffer;//创建顶点缓冲区
    VkDeviceMemory vertexBufferMemory;


    // 顶点数据
    struct Vertex {
        float pos[3];// 可扩展添加颜色、纹理坐标等属性
    };

    const std::vector<Vertex> vertices = {
        {{0.0f, -0.5f, 0.0f}},
        {{0.5f, 0.5f, 0.0f}},
        {{-0.5f, 0.5f, 0.0f}}
    };

    // 设备扩展列表
    const std::vector<const char*> deviceExtensions = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME
    };

    void initWindow() {
        if (!glfwInit()) {
            throw std::runtime_error("Failed to initialize GLFW");
        }
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
        window = glfwCreateWindow(800, 600, "Vulkan Triangle", nullptr, nullptr);
        if (!window) {
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window");
        }

        std::cout << "Window created successfully\n";
    }

    void initVulkan() {
        createInstance();
        createSurface();
        pickPhysicalDevice();
        createLogicalDevice();
        createSwapChain();
		createImageViews();//为每一个swap里的图像创建图像视图
        createRenderPass();
        createGraphicsPipeline();
        createFramebuffers();
        createCommandPool();
		createVertexBuffer();//创建顶点缓冲区
        createCommandBuffer();
        createSyncObjects();
    }

    void mainLoop() {
        while (!glfwWindowShouldClose(window)) {
            //每次循环代表一帧（frame），默认情况下，循环会尽可能快地运行（受 CPU、GPU 性能限制）。例如，若硬件支持 60 FPS，循环每秒会执行约 60 次 drawFrame()。
            glfwPollEvents();
            drawFrame();
        }

        vkDeviceWaitIdle(device);
    }

    void cleanup() {
        vkDestroySemaphore(device, renderFinishedSemaphore, nullptr);
        vkDestroySemaphore(device, imageAvailableSemaphore, nullptr);
        vkDestroyFence(device, inFlightFence, nullptr);
		vkDestroyBuffer(device, vertexBuffer, nullptr);//这两个顶点相关插入位置对吗
		vkFreeMemory(device, vertexBufferMemory, nullptr);
        vkDestroyCommandPool(device, commandPool, nullptr);
        for (auto framebuffer : swapChainFramebuffers) {
            vkDestroyFramebuffer(device, framebuffer, nullptr);
        }
        vkDestroyPipeline(device, graphicsPipeline, nullptr);
        vkDestroyPipelineLayout(device, pipelineLayout, nullptr);
        vkDestroyRenderPass(device, renderPass, nullptr);
        for (auto imageView : swapChainImageViews) {
            vkDestroyImageView(device, imageView, nullptr);
        }
        vkDestroySwapchainKHR(device, swapChain, nullptr);
        vkDestroyDevice(device, nullptr);
        vkDestroySurfaceKHR(instance, surface, nullptr);
        vkDestroyInstance(instance, nullptr);
        glfwDestroyWindow(window);
        glfwTerminate();
    }

    // Vulkan 初始化辅助函数
    void createInstance() {
        VkApplicationInfo appInfo={};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = "Hello Triangle";
        appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.pEngineName = "No Engine";
        appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.apiVersion = VK_API_VERSION_1_0;

        uint32_t glfwExtensionCount = 0;
        const char** glfwExtensions;
        glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
        std::cout << "Required extensions:\n";
        for (uint32_t i = 0; i < glfwExtensionCount; ++i) {
            std::cout << "\t" << glfwExtensions[i] << "\n";
        }

        VkInstanceCreateInfo createInfo={};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;
        createInfo.enabledExtensionCount = glfwExtensionCount;
        createInfo.ppEnabledExtensionNames = glfwExtensions;
        createInfo.enabledLayerCount = 0;

        if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS) {
            throw std::runtime_error("failed to create instance!");
        }
        std::cout << "Vulkan instance created successfully\n";
    }

    void createSurface() {
        if (glfwCreateWindowSurface(instance, window, nullptr, &surface) != VK_SUCCESS) {
            throw std::runtime_error("failed to create window surface!");
        }
    }

    void pickPhysicalDevice() {
        uint32_t deviceCount = 0;
        vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);

        if (deviceCount == 0) {
            throw std::runtime_error("failed to find GPUs with Vulkan support!");
        }

        std::vector<VkPhysicalDevice> devices(deviceCount);
        vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

        for (const auto& device : devices) {
            if (isDeviceSuitable(device)) {
                physicalDevice = device;
                break;
            }
        }

        if (physicalDevice == VK_NULL_HANDLE) {
            throw std::runtime_error("failed to find a suitable GPU!");
        }
    }

    bool isDeviceSuitable(VkPhysicalDevice device) {
        QueueFamilyIndices indices = findQueueFamilies(device);

        bool extensionsSupported = checkDeviceExtensionSupport(device);

        bool swapChainAdequate = false;
        if (extensionsSupported) {
            SwapChainSupportDetails swapChainSupport = querySwapChainSupport(device);
            swapChainAdequate = !swapChainSupport.formats.empty() && !swapChainSupport.presentModes.empty();
        }

        return indices.isComplete() && extensionsSupported && swapChainAdequate;
    }

    struct QueueFamilyIndices {
        uint32_t graphicsFamily = -1;
        uint32_t presentFamily = -1;

        bool isComplete() {
            return graphicsFamily != -1 && presentFamily != -1;
        }
    };

    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device) {
        QueueFamilyIndices indices;

        uint32_t queueFamilyCount = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

        std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());

        int i = 0;
        for (const auto& queueFamily : queueFamilies) {
            if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
                indices.graphicsFamily = i;
            }

            VkBool32 presentSupport = false;
            vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);

            if (presentSupport) {
                indices.presentFamily = i;
            }

            if (indices.isComplete()) {
                break;
            }

            i++;
        }

        return indices;
    }

    bool checkDeviceExtensionSupport(VkPhysicalDevice device) {
        uint32_t extensionCount;
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);

        std::vector<VkExtensionProperties> availableExtensions(extensionCount);
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, availableExtensions.data());

        std::set<std::string> requiredExtensions(deviceExtensions.begin(), deviceExtensions.end());

        for (const auto& extension : availableExtensions) {
            requiredExtensions.erase(extension.extensionName);
        }

        return requiredExtensions.empty();
    }

    struct SwapChainSupportDetails {
        VkSurfaceCapabilitiesKHR capabilities;
        std::vector<VkSurfaceFormatKHR> formats;
        std::vector<VkPresentModeKHR> presentModes;
    };

    SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device) {
        SwapChainSupportDetails details;

        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &details.capabilities);

        uint32_t formatCount;
        vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, nullptr);

        if (formatCount != 0) {
            details.formats.resize(formatCount);
            vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, details.formats.data());
        }

        uint32_t presentModeCount;
        vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, nullptr);

        if (presentModeCount != 0) {
            details.presentModes.resize(presentModeCount);
            vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, details.presentModes.data());
        }

        return details;
    }

    void createLogicalDevice() {
        QueueFamilyIndices indices = findQueueFamilies(physicalDevice);

        std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
        std::set<uint32_t> uniqueQueueFamilies = { indices.graphicsFamily, indices.presentFamily };

        float queuePriority = 1.0f;
        for (uint32_t queueFamily : uniqueQueueFamilies) {
            VkDeviceQueueCreateInfo queueCreateInfo={};
            queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queueCreateInfo.queueFamilyIndex = queueFamily;
            queueCreateInfo.queueCount = 1;
            queueCreateInfo.pQueuePriorities = &queuePriority;
            queueCreateInfos.push_back(queueCreateInfo);
        }

        VkPhysicalDeviceFeatures deviceFeatures{};

        VkDeviceCreateInfo createInfo={};
        createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        createInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());
        createInfo.pQueueCreateInfos = queueCreateInfos.data();
        createInfo.pEnabledFeatures = &deviceFeatures;
        createInfo.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size());
        createInfo.ppEnabledExtensionNames = deviceExtensions.data();
        createInfo.enabledLayerCount = 0;

        if (vkCreateDevice(physicalDevice, &createInfo, nullptr, &device) != VK_SUCCESS) {
            throw std::runtime_error("failed to create logical device!");
        }

        vkGetDeviceQueue(device, indices.graphicsFamily, 0, &graphicsQueue);//获取队列句柄
        vkGetDeviceQueue(device, indices.presentFamily, 0, &presentQueue);
    }

    void createSwapChain() {
        //先查询物理设备是否支持交换链
        SwapChainSupportDetails swapChainSupport = querySwapChainSupport(physicalDevice);

        //查询支持的交换链细节
        VkSurfaceFormatKHR surfaceFormat = chooseSwapSurfaceFormat(swapChainSupport.formats);
        VkPresentModeKHR presentMode = chooseSwapPresentMode(swapChainSupport.presentModes);
        VkExtent2D extent = chooseSwapExtent(swapChainSupport.capabilities);

        //设置交换链中图像个数
        uint32_t imageCount = swapChainSupport.capabilities.minImageCount + 1;
        if (swapChainSupport.capabilities.maxImageCount > 0 && imageCount > swapChainSupport.capabilities.maxImageCount) {
            imageCount = swapChainSupport.capabilities.maxImageCount;
        }

        VkSwapchainCreateInfoKHR createInfo={};
        createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        createInfo.surface = surface;
        createInfo.minImageCount = imageCount;
        createInfo.imageFormat = surfaceFormat.format;
        createInfo.imageColorSpace = surfaceFormat.colorSpace;
        createInfo.imageExtent = extent;
        createInfo.imageArrayLayers = 1;
        createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

        QueueFamilyIndices indices = findQueueFamilies(physicalDevice);
        uint32_t queueFamilyIndices[] = { indices.graphicsFamily, indices.presentFamily };

        //如果图像绘制队列和提交队列族不一样，得设置两者之间数据格式
        if (indices.graphicsFamily != indices.presentFamily) {
            createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
            createInfo.queueFamilyIndexCount = 2;
            createInfo.pQueueFamilyIndices = queueFamilyIndices;
        }
        else {
            createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
            createInfo.queueFamilyIndexCount = 0;
            createInfo.pQueueFamilyIndices = nullptr;
        }

        createInfo.preTransform = swapChainSupport.capabilities.currentTransform;
        createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        createInfo.presentMode = presentMode;
        createInfo.clipped = VK_TRUE;
        createInfo.oldSwapchain = VK_NULL_HANDLE;

        if (vkCreateSwapchainKHR(device, &createInfo, nullptr, &swapChain) != VK_SUCCESS) {
            throw std::runtime_error("failed to create swap chain!");
        }

        vkGetSwapchainImagesKHR(device, swapChain, &imageCount, nullptr);
        swapChainImages.resize(imageCount);//获取image句柄
        vkGetSwapchainImagesKHR(device, swapChain, &imageCount, swapChainImages.data());

        swapChainImageFormat = surfaceFormat.format;
        swapChainExtent = extent;
    }

    VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats) {
        for (const auto& availableFormat : availableFormats) {
            if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB && availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
                return availableFormat;
            }
        }

        return availableFormats[0];
    }

    VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes) {
        for (const auto& availablePresentMode : availablePresentModes) {
            if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR) {
                return availablePresentMode;
            }
        }

        return VK_PRESENT_MODE_FIFO_KHR;
    }

    VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities) {
        if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max()) {
            return capabilities.currentExtent;
        }
        else {
            int width, height;
            glfwGetFramebufferSize(window, &width, &height);

            VkExtent2D actualExtent = {
                static_cast<uint32_t>(width),
                static_cast<uint32_t>(height)
            };

            actualExtent.width = std::clamp(actualExtent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
            actualExtent.height = std::clamp(actualExtent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

            return actualExtent;
        }
    }

    void createImageViews() {
        swapChainImageViews.resize(swapChainImages.size());

        for (size_t i = 0; i < swapChainImages.size(); i++) {
            VkImageViewCreateInfo createInfo={};
            createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            createInfo.image = swapChainImages[i];
            createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
            createInfo.format = swapChainImageFormat;
            createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            createInfo.subresourceRange.baseMipLevel = 0;
            createInfo.subresourceRange.levelCount = 1;
            createInfo.subresourceRange.baseArrayLayer = 0;
            createInfo.subresourceRange.layerCount = 1;

            if (vkCreateImageView(device, &createInfo, nullptr, &swapChainImageViews[i]) != VK_SUCCESS) {
                throw std::runtime_error("failed to create image views!");
            }
        }
    }

    void createRenderPass() {
        //定义附件，如果渲染目标是“屏幕”时，一般是来自交换链的。
        VkAttachmentDescription colorAttachment{};
        colorAttachment.format = swapChainImageFormat;
        colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;// 不使用多重采样（1x MSAA）
        colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR; // 渲染前清除为指定颜色
        colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;// 渲染后保留结果（用于显示）
        colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;// 不关心模板缓冲初始值
        colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;// 不关心模板缓冲最终值
        colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;// 初始布局未定义（快速转换）
        colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;// 最终布局：可呈现给屏幕

        VkAttachmentReference colorAttachmentRef{};
        colorAttachmentRef.attachment = 0;//此引用指向渲染通道中定义的第 0 个附件（这里只有一个颜色附件）。
        colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;//指定附件在子流程中使用的布局

        //定义子流程
        VkSubpassDescription subpass{};//子流程是渲染通道中的 “渲染阶段”，一个渲染通道可以有多个子流程
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &colorAttachmentRef;

        //子流程依赖
        VkSubpassDependency dependency{};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.srcAccessMask = 0;
        dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

        VkRenderPassCreateInfo renderPassInfo={};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        renderPassInfo.attachmentCount = 1;
        renderPassInfo.pAttachments = &colorAttachment;
        renderPassInfo.subpassCount = 1;
        renderPassInfo.pSubpasses = &subpass;
        renderPassInfo.dependencyCount = 1;
        renderPassInfo.pDependencies = &dependency;

        if (vkCreateRenderPass(device, &renderPassInfo, nullptr, &renderPass) != VK_SUCCESS) {
            throw std::runtime_error("failed to create render pass!");
        }
    }

    void createGraphicsPipeline() {
        auto vertShaderCode = readFile("E:/graduate/05Rendering/Vulkan/1.learnVulkan/vert.spv");
        auto fragShaderCode = readFile("E:/graduate/05Rendering/Vulkan/1.learnVulkan/frag.spv");

        // 创建着色器模块（将二进制代码加载到 GPU 可识别的模块）
        VkShaderModule vertShaderModule = createShaderModule(vertShaderCode);
        VkShaderModule fragShaderModule = createShaderModule(fragShaderCode);

        // 顶点着色器阶段配置
        VkPipelineShaderStageCreateInfo vertShaderStageInfo={};
        vertShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        vertShaderStageInfo.stage = VK_SHADER_STAGE_VERTEX_BIT;
        vertShaderStageInfo.module = vertShaderModule;
        vertShaderStageInfo.pName = "main";

        // 片段着色器阶段配置（结构类似）
        VkPipelineShaderStageCreateInfo fragShaderStageInfo={};
        fragShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        fragShaderStageInfo.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        fragShaderStageInfo.module = fragShaderModule;
        fragShaderStageInfo.pName = "main";

        // 整合所有着色器阶段（此处仅顶点和片段着色器）
        VkPipelineShaderStageCreateInfo shaderStages[] = { vertShaderStageInfo, fragShaderStageInfo };

        VkPipelineVertexInputStateCreateInfo vertexInputInfo={};
        vertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

        // 顶点绑定描述：如何从内存中读取顶点数据
        VkVertexInputBindingDescription bindingDescription{};
        bindingDescription.binding = 0;// 绑定索引（与顶点缓冲绑定命令对应）
        bindingDescription.stride = sizeof(Vertex);// 每个顶点的字节大小
        bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;// 按顶点读取（而非按实例）

        // 顶点属性描述：如何解析顶点数据的字段
        VkVertexInputAttributeDescription attributeDescription{};
        attributeDescription.binding = 0;// 关联的绑定索引
        attributeDescription.location = 0;// 着色器中的输入位置（与顶点着色器的 layout(location=0) 对应）
        attributeDescription.format = VK_FORMAT_R32G32B32_SFLOAT;// 格式：3个32位浮点数（X,Y,Z）
        attributeDescription.offset = offsetof(Vertex, pos);// 该属性在 Vertex 结构体中的偏移量

        // 关联绑定和属性描述到顶点输入状态
        vertexInputInfo.vertexBindingDescriptionCount = 1;
        vertexInputInfo.pVertexBindingDescriptions = &bindingDescription;
        vertexInputInfo.vertexAttributeDescriptionCount = 1;
        vertexInputInfo.pVertexAttributeDescriptions = &attributeDescription;

        VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
        inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST; // 图元类型：三角形列表
        inputAssembly.primitiveRestartEnable = VK_FALSE; // 禁用图元重启（用于带索引的绘制）

        //配置视口与裁剪区域
        VkPipelineViewportStateCreateInfo viewportState{};
        viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewportState.viewportCount = 1;//视口（Viewport）定义渲染结果如何映射到帧缓冲（如缩放、偏移）。
        viewportState.scissorCount = 1;//裁剪区域（Scissor）定义帧缓冲中哪些区域允许绘制（超出区域的像素会被丢弃）。

        //配置光栅化阶段
        VkPipelineRasterizationStateCreateInfo rasterizer{};
        rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        rasterizer.depthClampEnable = VK_FALSE;
        rasterizer.rasterizerDiscardEnable = VK_FALSE;
        rasterizer.polygonMode = VK_POLYGON_MODE_FILL;// 绘制模式：填充多边形内部
        rasterizer.lineWidth = 1.0f;
        rasterizer.cullMode = VK_CULL_MODE_BACK_BIT;// 背面剔除（不绘制背向摄像机的三角形）
        rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;//frontFace（正面判定规则）顺时针缠绕的三角形为正面
        rasterizer.depthBiasEnable = VK_FALSE;

		//配置多重采样（抗锯齿）。若启用，需与渲染通道中附件的样本数量一致。
        VkPipelineMultisampleStateCreateInfo multisampling{};
        multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        multisampling.sampleShadingEnable = VK_FALSE;
        multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

        // 单个颜色附件的混合配置配置颜色混合阶段：颜色混合决定新生成的像素颜色如何与帧缓冲中已有的颜色结合（如半透明效果）。
        VkPipelineColorBlendAttachmentState colorBlendAttachment{};
        colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        colorBlendAttachment.blendEnable = VK_FALSE;//禁用混合（blendEnable = VK_FALSE），直接用新像素覆盖旧像素。

        // 全局颜色混合配置
        VkPipelineColorBlendStateCreateInfo colorBlending{};
        colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        colorBlending.logicOpEnable = VK_FALSE;
        colorBlending.logicOp = VK_LOGIC_OP_COPY;
        colorBlending.attachmentCount = 1;
        colorBlending.pAttachments = &colorBlendAttachment;
        colorBlending.blendConstants[0] = 0.0f;
        colorBlending.blendConstants[1] = 0.0f;
        colorBlending.blendConstants[2] = 0.0f;
        colorBlending.blendConstants[3] = 0.0f;

		//配置动态状态（视口和裁剪区域在运行时动态设置）：动态状态允许在绘制时（而非管线创建时）修改某些参数（如视口大小），避免频繁创建新管线。
        std::vector<VkDynamicState> dynamicStates = {
            VK_DYNAMIC_STATE_VIEWPORT,
            VK_DYNAMIC_STATE_SCISSOR
        };

        VkPipelineDynamicStateCreateInfo dynamicState{};
        dynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        dynamicState.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size());
        dynamicState.pDynamicStates = dynamicStates.data();

		//创建管线布局（此处不使用任何uniform或push constant）
        VkPipelineLayoutCreateInfo pipelineLayoutInfo={};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.setLayoutCount = 0;
        pipelineLayoutInfo.pushConstantRangeCount = 0;

        if (vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
            throw std::runtime_error("failed to create pipeline layout!");
        }

        //创建图形管线
        VkGraphicsPipelineCreateInfo pipelineInfo={};
        pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        pipelineInfo.stageCount = 2;// 着色器阶段数量（顶点+片段）
        pipelineInfo.pStages = shaderStages;// 关联着色器阶段
        pipelineInfo.pVertexInputState = &vertexInputInfo;// 顶点输入配置
        pipelineInfo.pInputAssemblyState = &inputAssembly;// 图元组装配置
        pipelineInfo.pViewportState = &viewportState;// 视口配置
        pipelineInfo.pRasterizationState = &rasterizer; // 光栅化配置
        pipelineInfo.pMultisampleState = &multisampling;
        pipelineInfo.pColorBlendState = &colorBlending;
        pipelineInfo.pDynamicState = &dynamicState;
        pipelineInfo.layout = pipelineLayout;// 关联管线布局
        pipelineInfo.renderPass = renderPass;// 关联渲染通道（确保格式匹配）
        pipelineInfo.subpass = 0;
        pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;

        if (vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &graphicsPipeline) != VK_SUCCESS) {
            throw std::runtime_error("failed to create graphics pipeline!");
        }

        //清理着色器模块
        vkDestroyShaderModule(device, fragShaderModule, nullptr);
        vkDestroyShaderModule(device, vertShaderModule, nullptr);
    }

    void createFramebuffers() {
        //渲染通道（RenderPass）与实际图像资源（如交换链图像）之间的 “绑定桥梁”。
        // 帧缓冲的核心作用是将渲染通道中定义的 “逻辑附件” 与具体的 “图像视图” 关联起来，让渲染命令有实际的图像资源可操作。
        swapChainFramebuffers.resize(swapChainImageViews.size());//为每个交换链图像创建一个对应的帧缓冲。

        for (size_t i = 0; i < swapChainImageViews.size(); i++) {
            //定义帧缓冲的附件
            VkImageView attachments[] = {
                swapChainImageViews[i]
            };//列出了该帧缓冲关联的图像视图，对应渲染通道中定义的 “逻辑附件”。

            //配置帧缓冲创建信息
            VkFramebufferCreateInfo framebufferInfo={};
            framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
            framebufferInfo.renderPass = renderPass;// 关联的渲染通道
            framebufferInfo.attachmentCount = 1;// 附件数量（与渲染通道的附件数量一致）
            framebufferInfo.pAttachments = attachments;// 关联的图像视图列表
            framebufferInfo.width = swapChainExtent.width;// 帧缓冲宽度（与交换链图像一致）
            framebufferInfo.height = swapChainExtent.height;// 帧缓冲高度（与交换链图像一致）
            framebufferInfo.layers = 1;// 图层数量（1 表示普通 2D 图像，立体渲染可能用多层）

            //调用 vkCreateFramebuffer 创建帧缓冲，结果存储在 swapChainFramebuffers[i] 中。
            if (vkCreateFramebuffer(device, &framebufferInfo, nullptr, &swapChainFramebuffers[i]) != VK_SUCCESS) {
                throw std::runtime_error("failed to create framebuffer!");
            }
        }
    }

    void createCommandPool() {//命令池是命令缓冲区的 “管理者”，负责分配和回收命令缓冲区，同时关联特定的队列族（决定命令缓冲区可提交到哪个队列执行）。
        QueueFamilyIndices queueFamilyIndices = findQueueFamilies(physicalDevice);

        VkCommandPoolCreateInfo poolInfo={};
        poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;// 允许重置命令缓冲区
        poolInfo.queueFamilyIndex = queueFamilyIndices.graphicsFamily;// 关联图形队列族
        //意味着从该命令池分配的命令缓冲区只能提交到图形队列执行（与渲染相关的命令需用图形队列）。

        if (vkCreateCommandPool(device, &poolInfo, nullptr, &commandPool) != VK_SUCCESS) {
            throw std::runtime_error("failed to create command pool!");
        }
    }

    void createVertexBuffer() {
        VkDeviceSize bufferSize = sizeof(vertices[0]) * vertices.size();

        // 创建缓冲区
        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = bufferSize;
        bufferInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;// 指定为顶点缓冲区
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

        if (vkCreateBuffer(device, &bufferInfo, nullptr, &vertexBuffer) != VK_SUCCESS) {
            throw std::runtime_error("failed to create vertex buffer!");
        }

        // 获取内存需求
        VkMemoryRequirements memRequirements;
        vkGetBufferMemoryRequirements(device, vertexBuffer, &memRequirements);

        // 分配内存
        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memRequirements.size;
        allocInfo.memoryTypeIndex = findMemoryType(memRequirements.memoryTypeBits,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

        if (vkAllocateMemory(device, &allocInfo, nullptr, &vertexBufferMemory) != VK_SUCCESS) {
            throw std::runtime_error("failed to allocate vertex buffer memory!");
        }

        vkBindBufferMemory(device, vertexBuffer, vertexBufferMemory, 0);

        // 拷贝数据
        void* data;
        vkMapMemory(device, vertexBufferMemory, 0, bufferSize, 0, &data);
        memcpy(data, vertices.data(), (size_t)bufferSize);
        std::cerr << "Copied vertex data: "
            << ((float*)data)[0] << ", "
            << ((float*)data)[1] << ", "
            << ((float*)data)[2] << std::endl;
        vkUnmapMemory(device, vertexBufferMemory);
    }
    uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties) {
        VkPhysicalDeviceMemoryProperties memProperties;
        vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);

        for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
            if ((typeFilter & (1 << i)) &&
                (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
                return i;
            }
        }
        throw std::runtime_error("failed to find suitable memory type!");
    }
    void createCommandBuffer() {// GPU 指令的 “载体”，后续所有渲染命令（如绘制、绑定管线）都需录制到其中。
        VkCommandBufferAllocateInfo allocInfo={};
        allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocInfo.commandPool = commandPool;// 从哪个命令池分配
        allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;// 主级命令缓冲区（可直接提交执行），次级命令缓冲区（SECONDARY）只能被主级调用（用于复用命令序列）。
        allocInfo.commandBufferCount = 1;// 分配1个命令缓冲区

        if (vkAllocateCommandBuffers(device, &allocInfo, &commandBuffer) != VK_SUCCESS) {
            throw std::runtime_error("failed to allocate command buffers!");
        }
    }

    void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex) {//命令缓冲区创建后需 “录制” 具体命令（如启动渲染通道、绘制三角形），才能提交给 GPU 执行。
        // 1. 开始录制命令缓冲区
        //std::cout << "Recording command buffer for image " << imageIndex << std::endl;
        //std::cout << "Binding vertex buffer with " << vertices.size() << " vertices..." << std::endl;
        //system("pause");
        VkCommandBufferBeginInfo beginInfo={};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = 0; // 无特殊标志（如不允许重录）
        beginInfo.pInheritanceInfo = nullptr; // 主级命令缓冲区无需继承信息

        if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
            throw std::runtime_error("failed to begin recording command buffer!");
        }

        // 2. 配置渲染通道启动信息
        VkRenderPassBeginInfo renderPassInfo={};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        renderPassInfo.renderPass = renderPass;// 关联渲染通道（定义渲染规则）
        renderPassInfo.framebuffer = swapChainFramebuffers[imageIndex];// 绑定当前帧的帧缓冲（交换链图像）
        renderPassInfo.renderArea.offset = { 0, 0 };// 渲染区域起点（左上角）
        renderPassInfo.renderArea.extent = swapChainExtent;// 渲染区域尺寸（与交换链图像一致）

        VkClearValue clearColor = { {{1.0f, 1.0f, 1.0f, 1.0f}} };//背景白色
        renderPassInfo.clearValueCount = 1;
        renderPassInfo.pClearValues = &clearColor; // 设置清除颜色（白色背景）

        vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);//启动渲染通道（进入渲染环境）

        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, graphicsPipeline);//绑定图形管线（使用之前创建的管线配置）
        
        //绑定数据
        VkBuffer vertexBuffers[] = { vertexBuffer };// 要绑定的缓冲区
        VkDeviceSize offsets[] = { 0 };
        vkCmdBindVertexBuffers(commandBuffer, 0, 1, vertexBuffers, offsets);

        //设置动态视口（与交换链图像尺寸匹配）
        VkViewport viewport{};
        viewport.x = 0.0f;
        viewport.y = 0.0f;
        viewport.width = static_cast<float>(swapChainExtent.width);
        viewport.height = static_cast<float>(swapChainExtent.height);
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;
        vkCmdSetViewport(commandBuffer, 0, 1, &viewport);

        //设置动态裁剪区域（与图像尺寸一致）
        VkRect2D scissor{};
        scissor.offset = { 0, 0 };
        scissor.extent = swapChainExtent;
        vkCmdSetScissor(commandBuffer, 0, 1, &scissor);
        //std::cout << "Viewport size: " << viewport.width << "x" << viewport.height << "\n";
        //std::cout << "Scissor size: " << scissor.extent.width << "x" << scissor.extent.height << "\n";


        //执行绘制命令（绘制3个顶点，组成一个三角形）
        vkCmdDraw(commandBuffer, static_cast<uint32_t>(vertices.size()), 1, 0, 0);
        std::cout << "Draw command issued for " << vertices.size() << " vertices" << std::endl;
        //结束渲染通道
        vkCmdEndRenderPass(commandBuffer);

        //结束命令缓冲区录制
        if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS) {
            throw std::runtime_error("failed to record command buffer!");
        }
    }

    void createSyncObjects() {
        VkSemaphoreCreateInfo semaphoreInfo={};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkFenceCreateInfo fenceInfo={};
        fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        if (vkCreateSemaphore(device, &semaphoreInfo, nullptr, &imageAvailableSemaphore) != VK_SUCCESS ||
            vkCreateSemaphore(device, &semaphoreInfo, nullptr, &renderFinishedSemaphore) != VK_SUCCESS ||
            vkCreateFence(device, &fenceInfo, nullptr, &inFlightFence) != VK_SUCCESS) {
            throw std::runtime_error("failed to create synchronization objects for a frame!");
        }
    }

    void drawFrame() {
        //std::cout << "Waiting for fence...\n";
        vkWaitForFences(device, 1, &inFlightFence, VK_TRUE, UINT64_MAX);
        vkResetFences(device, 1, &inFlightFence);

        //std::cout << "Acquiring next image...\n";
        uint32_t imageIndex;
        vkAcquireNextImageKHR(device, swapChain, UINT64_MAX, imageAvailableSemaphore, VK_NULL_HANDLE, &imageIndex);

        vkResetCommandBuffer(commandBuffer, 0);
        recordCommandBuffer(commandBuffer, imageIndex);

        VkSubmitInfo submitInfo={};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

        VkSemaphore waitSemaphores[] = { imageAvailableSemaphore };
        VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = waitSemaphores;
        submitInfo.pWaitDstStageMask = waitStages;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;

        VkSemaphore signalSemaphores[] = { renderFinishedSemaphore };
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = signalSemaphores;

        if (vkQueueSubmit(graphicsQueue, 1, &submitInfo, inFlightFence) != VK_SUCCESS) {
            throw std::runtime_error("failed to submit draw command buffer!");
        }

        VkPresentInfoKHR presentInfo={};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        presentInfo.waitSemaphoreCount = 1;
        presentInfo.pWaitSemaphores = signalSemaphores;

        VkSwapchainKHR swapChains[] = { swapChain };
        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = swapChains;
        presentInfo.pImageIndices = &imageIndex;

        vkQueuePresentKHR(presentQueue, &presentInfo);
    }

    static std::vector<char> readFile(const std::string& filename) {
        std::ifstream file(filename, std::ios::ate | std::ios::binary);

        if (!file.is_open()) {
            throw std::runtime_error("failed to open file!");
        }

        size_t fileSize = (size_t)file.tellg();
        std::vector<char> buffer(fileSize);

        file.seekg(0);
        file.read(buffer.data(), fileSize);
        file.close();

        return buffer;
    }

    VkShaderModule createShaderModule(const std::vector<char>& code) {
        VkShaderModuleCreateInfo createInfo={};
        createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        createInfo.codeSize = code.size();
        createInfo.pCode = reinterpret_cast<const uint32_t*>(code.data());

        VkShaderModule shaderModule;
        if (vkCreateShaderModule(device, &createInfo, nullptr, &shaderModule) != VK_SUCCESS) {
            throw std::runtime_error("failed to create shader module!");
        }

        return shaderModule;
    }
};
#ifdef _WIN32
#include <windows.h>
#pragma comment(linker, "/subsystem:console")//确保控制台可见
#endif
int main() {
    HelloTriangleApplication app;

    try {
        app.run();
        //system("pause");
    }
    catch (const std::exception& e) {
        // 确保错误信息能显示在控制台
        MessageBoxA(nullptr, e.what(), "Vulkan Error", MB_ICONERROR);
        std::cerr << "Fatal error: " << e.what() << std::endl;
        //std::cerr << e.what() << std::endl;
        //system("pause");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}