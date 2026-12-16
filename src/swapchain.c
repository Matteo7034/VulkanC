#include "swapchain.h"
#include "engine.h"
#include "device.h"
#include<vulkan/vulkan.h>
#include <GLFW/glfw3.h>
const char* deviceExtensions[]= {VK_KHR_SWAPCHAIN_EXTENSION_NAME}; 
const uint32_t deviceExtensionCount = sizeof(deviceExtensions) / sizeof(deviceExtensions[0]);



SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR surface){
    SwapChainSupportDetails details ={0};
    //Capabilites
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &details.capabilities);
    //formats
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &details.formatCount, NULL);

    if(details.formatCount != 0 ) {
        details.formats = malloc(details.formatCount * sizeof(VkSurfaceFormatKHR));
        if (details.formats != NULL) {
            vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &details.formatCount, details.formats);
        }
    }

    //Present Modes
    //
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &details.presentModeCount, NULL);
    if (details.presentModeCount != 0) {
        details.presentModes = malloc(details.presentModeCount * sizeof(VkPresentModeKHR));
        if (details.presentModes != NULL) {
            vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &details.presentModeCount, details.presentModes);
        }
    }

    return details;
}
void freeSwapChainSupportDetails(SwapChainSupportDetails* details){
    if (details->formats != NULL) {
        free(details->formats);
        details->formats = NULL;
    }
    if (details->presentModes != NULL) {
        free(details->presentModes);
        details->presentModes = NULL;
    }
    details->formatCount = 0;
    details->presentModeCount = 0;
}


VkSurfaceFormatKHR chooseSwapSurfaceFormat(const VkSurfaceFormatKHR* availableFormats,uint32_t formatCount){
   for(uint32_t i = 0; i<formatCount; i++){
       if(availableFormats[i].format == VK_FORMAT_B8G8R8A8_SRGB &&
               availableFormats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            return availableFormats[i];
        }
   }
   return availableFormats[0];
}

VkPresentModeKHR chooseSwapPresentMode(const VkPresentModeKHR* availablePresentModes,uint32_t presentCount){
    for(uint32_t i = 0 ; i<presentCount; i++){
        if(availablePresentModes[i] == VK_PRESENT_MODE_MAILBOX_KHR){
            return availablePresentModes[i];
        }
    }
    return VK_PRESENT_MODE_FIFO_KHR;
}


VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR* capabilities,GLFWwindow* window){
    if(capabilities->currentExtent.width != UINT32_MAX){
        return capabilities->currentExtent;
    }
    else{
        int width,height;
        glfwGetFramebufferSize(window,&width,&height);

        VkExtent2D actualExtent = {
            .width = (uint32_t)width,
            .height = (uint32_t)height
        };

        // Clamp width
        if (actualExtent.width < capabilities->minImageExtent.width) {
            actualExtent.width = capabilities->minImageExtent.width;
        } else if (actualExtent.width > capabilities->maxImageExtent.width) {
            actualExtent.width = capabilities->maxImageExtent.width;
        }

        // Clamp height
        if (actualExtent.height < capabilities->minImageExtent.height) {
            actualExtent.height = capabilities->minImageExtent.height;
        } else if (actualExtent.height > capabilities->maxImageExtent.height) {
            actualExtent.height = capabilities->maxImageExtent.height;
        }

        return actualExtent;
    }
}


bool createSwapChain(App* app) {
    SwapChainSupportDetails swapChainSupport = querySwapChainSupport(app->physicalDevice, app->surface);

    VkSurfaceFormatKHR surfaceFormat = chooseSwapSurfaceFormat(swapChainSupport.formats, swapChainSupport.formatCount);
    VkPresentModeKHR presentMode = chooseSwapPresentMode(swapChainSupport.presentModes, swapChainSupport.presentModeCount);
    VkExtent2D extent = chooseSwapExtent(&swapChainSupport.capabilities, app->window);

    // Impostiamo il numero di immagini nella swapchain (almeno minImageCount + 1 per il triple-buffering)
    uint32_t imageCount = swapChainSupport.capabilities.minImageCount + 1;
    if (swapChainSupport.capabilities.maxImageCount > 0 && imageCount > swapChainSupport.capabilities.maxImageCount) {
        imageCount = swapChainSupport.capabilities.maxImageCount;
    }

    VkSwapchainCreateInfoKHR createInfo = {0};
    createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface = app->surface;
    createInfo.minImageCount = imageCount;
    createInfo.imageFormat = surfaceFormat.format;
    createInfo.imageColorSpace = surfaceFormat.colorSpace;
    createInfo.imageExtent = extent;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

    QueueFamilyIndices indices = findQueueFamilies(app->physicalDevice, app->surface);
    uint32_t queueFamilyIndices[] = {indices.graphicsFamily.value, indices.presentFamily.value};

    if (indices.graphicsFamily.value != indices.presentFamily.value) {
        createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        createInfo.queueFamilyIndexCount = 2;
        createInfo.pQueueFamilyIndices = queueFamilyIndices;
    } else {
        createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }

    createInfo.preTransform = swapChainSupport.capabilities.currentTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode = presentMode;
    createInfo.clipped = VK_TRUE;
    createInfo.oldSwapchain = VK_NULL_HANDLE;

    if (vkCreateSwapchainKHR(app->device, &createInfo, NULL, &app->swapChain) != VK_SUCCESS) {
        fprintf(stderr, "[ERROR] Impossibile creare la SwapChain!\n");
        freeSwapChainSupportDetails(&swapChainSupport);
        return false;
    }

    // Recupero delle immagini create dalla SwapChain
    vkGetSwapchainImagesKHR(app->device, app->swapChain, &app->swapChainImageCount, NULL);
    app->swapChainImages = malloc(app->swapChainImageCount * sizeof(VkImage));
    if (app->swapChainImages == NULL) {
        fprintf(stderr, "[ERROR] Impossibile allocare memoria per le SwapChain Images!\n");
        freeSwapChainSupportDetails(&swapChainSupport);
        return false;
    }
    vkGetSwapchainImagesKHR(app->device, app->swapChain, &app->swapChainImageCount, app->swapChainImages);

    app->swapChainImageFormat = surfaceFormat.format;
    app->swapChainExtent = extent;

    freeSwapChainSupportDetails(&swapChainSupport);
    return true;
}

void cleanupSwapChain(App* app) {
    if (app->swapChainImages != NULL) {
        free(app->swapChainImages);
        app->swapChainImages = NULL;
    }
    if (app->swapChain != VK_NULL_HANDLE) {
        vkDestroySwapchainKHR(app->device, app->swapChain, NULL);
        app->swapChain = VK_NULL_HANDLE;
    }
}




bool createImageViews(App* app){
    app->swapChainImageViews = malloc(app->swapChainImageCount*sizeof(VkImageView));
    if(app->swapChainImageViews ==NULL){
        fprintf(stderr,"[ERROR] Unable to allocate memory for SwapChain Image Views!\n");
        return false;
    }
    for(size_t i =0; i<app->swapChainImageCount;i++){
        VkImageViewCreateInfo createInfo = {0};
        createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        createInfo.image = app->swapChainImages[i];
        createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        createInfo.format = app->swapChainImageFormat;
        createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;

        createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        createInfo.subresourceRange.baseMipLevel = 0;
        createInfo.subresourceRange.levelCount = 1;
        createInfo.subresourceRange.baseArrayLayer = 0;
        createInfo.subresourceRange.layerCount = 1;

        if (vkCreateImageView(app->device, &createInfo, NULL, &app->swapChainImageViews[i]) != VK_SUCCESS) {
            fprintf(stderr, "[ERROR] Impossibile creare la VkImageView per l'immagine %zu!\n", i);
            return false;
        }
    }
    return true;

}

void cleanupImageViews(App* app) {
    if (app->swapChainImageViews != NULL) {
        for (size_t i = 0; i < app->swapChainImageCount; i++) {
            if (app->swapChainImageViews[i] != VK_NULL_HANDLE) {
                vkDestroyImageView(app->device, app->swapChainImageViews[i], NULL);
            }
        }
        free(app->swapChainImageViews);
        app->swapChainImageViews = NULL;
    }
}
bool createFramebuffers(App* app)
{
	app->swapChainFramebuffers = calloc(app->swapChainImageCount,sizeof(VkFramebuffer));
	if(app->swapChainFramebuffers == NULL)
	{
		fprintf(stderr,"[ERROR] failed to allocate swapchain framebuffers!\n");
		return false;
	}
	for(size_t i = 0 ; i < app->swapChainImageCount;i++)
	{
		VkImageView attachments[] = {app->swapChainImageViews[i]};

		VkFramebufferCreateInfo framebufferInfo={0};
		framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
		framebufferInfo.renderPass = app->renderPass;
		framebufferInfo.attachmentCount = 1;
		framebufferInfo.pAttachments = attachments;
		framebufferInfo.width = app->swapChainExtent.width;
		framebufferInfo.height = app->swapChainExtent.height;
		framebufferInfo.layers = 1;
		if(vkCreateFramebuffer(app->device,&framebufferInfo,NULL,&app->swapChainFramebuffers[i]) != VK_SUCCESS)
		{
			fprintf(stderr,"[ERROR] failed to create framebuffer!");
			return false;
		}
	}
	free(app->swapChainFramebuffers);
	app->swapChainFramebuffers = NULL;
	return true;
}
