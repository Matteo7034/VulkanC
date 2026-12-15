#ifndef PIPELINE_H
#define PIPELINE_H

#include <vulkan/vulkan.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "engine.h"
char* readFile(const char* filename,size_t* outSize);

VkShaderModule createShaderModule(VkDevice device,const char* code,size_t codeSize);

bool createGraphicsPipeline(App* app);
bool createRenderPass(App* app);

#endif
