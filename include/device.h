#ifndef DEVICE_H
#define DEVICE_H

#include<vulkan/vulkan.h>
#include "engine.h"
#include <stdbool.h>
#include <stdint.h>

typedef struct OptionalUint32 {
    uint32_t value;
    bool has_value;
} OptionalUint32;

typedef struct QueueFamilyIndices {
    OptionalUint32 graphicsFamily;
    OptionalUint32 presentFamily;
} QueueFamilyIndices;

bool isQueueFamilyIndicesComplete(QueueFamilyIndices indices);

QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device,VkSurfaceKHR surface);

VkPhysicalDevice pickPhysicalDevice(App* app);

bool isDeviceSuitable(VkPhysicalDevice device);

int rateDeviceSuitability(VkPhysicalDevice device,VkSurfaceKHR surface);

VkDevice createLogicalDevice(
        VkPhysicalDevice physicaldevice,
        VkPhysicalDeviceFeatures deviceFeatures,
        VkQueue* outGraphicsQueue,
        VkQueue* outPresentQueue,
        VkSurfaceKHR surface);
bool checkDeviceExtensionSupport(VkPhysicalDevice device);
#endif
