#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

#include <Jolt/Jolt.h>
#include <Jolt/Core/Factory.h>

#include "Core/Time.h"
#include "ECS/World.hpp"
#include "Physics/PhysicsManager.hpp"
#include "Scripting/LuauManager.hpp"

struct Transform { float x, y, z; };

VkInstance instance = VK_NULL_HANDLE;
VkSurfaceKHR surface = VK_NULL_HANDLE;
VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;

void initVulkan(GLFWwindow* window) {
	VkApplicationInfo appInfo{};
	appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	appInfo.pApplicationName = "ModusEngine";
	appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	appInfo.pEngineName = "Modus";
	appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	appInfo.apiVersion = VK_API_VERSION_1_3;

	VkInstanceCreateInfo createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	createInfo.pApplicationInfo = &appInfo;

	uint32_t glfwExtensionCount = 0;
	const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
	createInfo.enabledExtensionCount = glfwExtensionCount;
	createInfo.ppEnabledExtensionNames = glfwExtensions;

	if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS) {
		std::cerr << "Failed to create Vulkan instance!" << std::endl;
		exit(EXIT_FAILURE);
	}

	if (glfwCreateWindowSurface(instance, window, nullptr, &surface) != VK_SUCCESS) {
		std::cerr << "Failed to create window surface!" << std::endl;
		exit(EXIT_FAILURE);
	}

	uint32_t deviceCount = 0;
	vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
	std::vector<VkPhysicalDevice> devices(deviceCount);
	vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());
	physicalDevice = devices[0];

	VkPhysicalDeviceProperties props;
	vkGetPhysicalDeviceProperties(physicalDevice, &props);
	std::cout << "Vulkan OK. GPU: " << props.deviceName << std::endl;
}

int main() {
	glfwInit();
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	GLFWwindow* window = glfwCreateWindow(800, 600, "ModusEngine", nullptr, nullptr);

	initVulkan(window);

	{
		PhysicsManager physics;
		physics.Initialize();

		World world;
		world.GetECS().component<Transform>();

		JPH::BodyID boxID = physics.CreateBox(JPH::RVec3(0, 10, 0), JPH::Vec3(1.0f, 1.0f, 1.0f));

		auto entity = world.GetECS().entity("BoxEntity")
			.set<Transform>({ 0.0f, 10.0f, 0.0f });

		LuauManager scripting;
		scripting.RunScript("print('ModusEngine Core Systems Online.')", "boot");

		Time gameTime(1.0f / 60.0f);
		std::cout << "Entering Main Loop..." << std::endl;

		while (!glfwWindowShouldClose(window)) {
			glfwPollEvents();
			gameTime.Update();
			int maxUpdates = 5;
			while (gameTime.ShouldUpdatePhysics() && maxUpdates > 0) {
				physics.Update(gameTime.GetFixedDeltaTime());
				gameTime.ConsumePhysicsTime();
				maxUpdates--;
			}
			JPH::RVec3 pos = physics.GetPosition(boxID);
			auto t = entity.get_mut<Transform>();
			t.x = (float)pos.GetX();
			t.y = (float)pos.GetY();
			t.z = (float)pos.GetZ();
			world.Update();
		}
	}

	if (JPH::Factory::sInstance) {
		delete JPH::Factory::sInstance;
		JPH::Factory::sInstance = nullptr;
	}

	vkDestroySurfaceKHR(instance, surface, nullptr);
	vkDestroyInstance(instance, nullptr);
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}