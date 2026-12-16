#ifndef SWAP_H
#define SWAP_H
#include<vulkan/vulkan.h>
#include<stdlib.h>
#include<stdio.h>
#include<stdbool.h>
#include"engine.h"

typedef struct SwapChainSupportDetails {
    VkSurfaceCapabilitiesKHR capabilities;
    VkSurfaceFormatKHR* formats;
    uint32_t formatCount;
    VkPresentModeKHR* presentModes;
    uint32_t presentModeCount;
}SwapChainSupportDetails;


SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR surface);
void freeSwapChainSupportDetails(SwapChainSupportDetails* details);

VkSurfaceFormatKHR chooseSwapSurfaceFormat(const VkSurfaceFormatKHR* avaibileFormats,uint32_t formatCount);

VkPresentModeKHR chooseSwapPresentMode(const VkPresentModeKHR* availablePresentModes,uint32_t presentCount);

VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR* capabilites, GLFWwindow* window);

bool createSwapChain(App* app);
void cleanupSwapChain(App* app);

bool createImageViews(App* app);
void cleanupImageViews(App* app);
bool createFramebuffers(App* app);

#endif
