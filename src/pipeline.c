#include "pipeline.h"
#include "engine.h"
#include <stdlib.h>

char* readFile(const char* filename,size_t* outSize){
    FILE* file = fopen(filename, "rb");

    if(!file){
        fprintf(stderr,"[ERROR] cannot open shader file: %s\n",filename);
        return NULL;
    }
    // Determina la dimensione del file
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    if (fileSize <= 0) {
        fprintf(stderr, "[ERROR] shader file: %s is empty\n", filename);
        fclose(file);
        return NULL;
    }
    rewind(file); // Riporta il cursore all'inizio

    // Alloca la memoria per il buffer
    char* buffer = (char*)malloc(fileSize);
    if (!buffer) {
        fprintf(stderr, "[ERROR] cannot allocate memory to shader file  %s!\n", filename);
        fclose(file);
        return NULL;
    }

    // Legge il contenuto
    size_t bytesRead = fread(buffer, 1, fileSize, file);
    fclose(file);

    if (bytesRead != (size_t)fileSize) {
        fprintf(stderr, "[ERROR] cannot read proprely the shader file %s!\n", filename);
        free(buffer);
        return NULL;
    }

    *outSize = (size_t)fileSize;
    return buffer;
}

bool createGraphicsPipeline(App* app){
    size_t vertSize = 0;
    size_t fragSize = 0;

    char* vertShaderCode = readFile("shaders/vert.spv", &vertSize);
    char* fragShaderCode = readFile("shaders/frag.spv", &fragSize);

    if (!vertShaderCode || !fragShaderCode) {
        free(vertShaderCode);
        free(fragShaderCode);
        return false;
    }
    VkShaderModule vertShaderModule = createShaderModule(app->device,vertShaderCode,vertSize);
    VkShaderModule fragShaderModule = createShaderModule(app->device,fragShaderCode,fragSize);
    
    free(vertShaderCode);
    free(fragShaderCode);
    
    if (vertShaderModule == VK_NULL_HANDLE || fragShaderModule == VK_NULL_HANDLE) {
        // Cleanup in caso di errore
        if (vertShaderModule != VK_NULL_HANDLE) vkDestroyShaderModule(app->device, vertShaderModule, NULL);
        if (fragShaderModule != VK_NULL_HANDLE) vkDestroyShaderModule(app->device, fragShaderModule, NULL);
        return false;
    }

    
    // 3. Configurazione dello stage del Vertex Shader
    VkPipelineShaderStageCreateInfo vertShaderStageInfo = {0};
    vertShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    vertShaderStageInfo.stage = VK_SHADER_STAGE_VERTEX_BIT;
    vertShaderStageInfo.module = vertShaderModule;
    vertShaderStageInfo.pName = "main";
    // pSpecializationInfo è NULL di default grazie all'inizializzazione {0}

    // 4. Configurazione dello stage del Fragment Shader
    VkPipelineShaderStageCreateInfo fragShaderStageInfo = {0};
    fragShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    fragShaderStageInfo.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    fragShaderStageInfo.module = fragShaderModule;
    fragShaderStageInfo.pName = "main";

    // 5. Array contenente le due stage da passare alla pipeline grafica
    VkPipelineShaderStageCreateInfo shaderStages[] = {
        vertShaderStageInfo, 
        fragShaderStageInfo
    };

    (void)shaderStages; //

    vkDestroyShaderModule(app->device, fragShaderModule, NULL);
    vkDestroyShaderModule(app->device, vertShaderModule, NULL);
    return true;
}

VkShaderModule createShaderModule(VkDevice device, const char* code,size_t codeSize){
    VkShaderModuleCreateInfo createInfo = {0};
    createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = codeSize;
    // In C il cast da char* a const uint32_t* è diretto
    createInfo.pCode = (const uint32_t*)code;

    VkShaderModule shaderModule = VK_NULL_HANDLE;
    if (vkCreateShaderModule(device, &createInfo, NULL, &shaderModule) != VK_SUCCESS) {
        fprintf(stderr, "[ERROR] Impossibile creare il VkShaderModule!\n");
        return VK_NULL_HANDLE;
    }

    return shaderModule;
}
