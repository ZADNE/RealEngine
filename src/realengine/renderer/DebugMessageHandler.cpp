/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <vulkan/vulkan.h>

module realengine:renderer.DebugMessageHandler_impl;
import std;
import realengine.utility;
import :renderer.DebugMessageHandler;

using enum vk::DebugUtilsMessageSeverityFlagBitsEXT;
using enum vk::DebugUtilsMessageTypeFlagBitsEXT;

namespace re {

namespace {

const char* skipMessageHeader(const char* msg) {
    int skips = 0;
    while (*msg != '\0') {
        bool pipe = (*msg == '|');
        msg++;
        if (pipe) {
            if (++skips == 2)
                break;
        }
    }
    return msg;
}

const char* skipFunctionName(const char* msg) {
    while (*msg != '\0') {
        bool openingBracket = (*msg == '[');
        msg++;
        if (openingBracket) {
            break;
        }
    }
    while (*msg != '\0') {
        bool closingBracket = (*msg == ']');
        msg++;
        if (closingBracket) {
            break;
        }
    }
    if (*msg != '\0') {
        msg++;
    }
    return msg;
}

void handleValidationMessage(
    vk::DebugUtilsMessageSeverityFlagBitsEXT sev,
    vk::DebugUtilsMessageTypeFlagsEXT type,
    const vk::DebugUtilsMessengerCallbackDataEXT* callbackData, void* userData
) {
    std::string str{"##"};
    // Show nested debug labels - queue first
    for (int i = 0; i < callbackData->queueLabelCount; i++) {
        str += callbackData->pQueueLabels[i].pLabelName;
        if (i < callbackData->queueLabelCount - 1 ||
            callbackData->cmdBufLabelCount > 0) {
            str += "<-";
        }
    }
    // Then command buffer labels
    for (int i = 0; i < callbackData->cmdBufLabelCount; i++) {
        str += callbackData->pCmdBufLabels[i].pLabelName;
        if (i < callbackData->cmdBufLabelCount - 1) {
            str += "<-";
        }
    }
    str += "\n  ";
    const char* msg = callbackData->pMessage;

    // Report the message
    switch (sev) {
    case eVerbose:
    case eInfo:
    case eWarning: log(str + msg); break;
    case eError:
    default:       error(str + msg); break;
    }
}

} // namespace

VKAPI_ATTR VkBool32 VKAPI_CALL debugMessengerCallbackHandler(
    vk::DebugUtilsMessageSeverityFlagBitsEXT sev,
    vk::DebugUtilsMessageTypeFlagsEXT type,
    const vk::DebugUtilsMessengerCallbackDataEXT* callbackData, void* userData
) {
    switch (callbackData->messageIdNumber) {
    case 0x0:        // Ignore loader messages
        break;
    case 0x4fe1fef9: // NOLINT(*-magic-numbers): Log debug printf
        log(skipMessageHeader(callbackData->pMessage), false);
        break;
    default: // Log validation message
        handleValidationMessage(sev, type, callbackData, userData);
        break;
    }
    return false;
}
} // namespace re
