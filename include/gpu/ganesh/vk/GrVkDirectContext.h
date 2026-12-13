/*
 * Copyright 2023 Google LLC
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#ifndef GrVkDirectContext_DEFINED
#define GrVkDirectContext_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/private/SkAPI.h"
#include "include/private/gpu/vk/SkiaVulkan.h"

#include <memory>

class GrDirectContext;
class SkContext;
struct GrContextOptions;
struct SkContextOptions;
namespace skgpu {
struct VulkanBackendContext;
}

namespace GrDirectContexts {
/**
 * The Vulkan context (VkQueue, VkDevice, VkInstance) must be kept alive until the returned
 * GrDirectContext is destroyed. This also means that any objects created with this
 * GrDirectContext (e.g. SkSurfaces, SkImages, etc.) must also be released as they may hold
 * refs on the GrDirectContext. Once all these objects and the GrDirectContext are released,
 * then it is safe to delete the vulkan objects.
 */
SK_API sk_sp<GrDirectContext> MakeVulkan(const skgpu::VulkanBackendContext&,
                                         const GrContextOptions&);
SK_API sk_sp<GrDirectContext> MakeVulkan(const skgpu::VulkanBackendContext&);

/**
 * Returns Skia's currently active primary VkCommandBuffer (flushing any queued barriers) so
 * callers can record self-contained Vulkan render passes inline without extra vkQueueSubmit calls.
 * Must be paired with EndVulkanExternalRecording() when non-null.
 */
SK_API VkCommandBuffer BeginVulkanExternalRecording(GrDirectContext*);
SK_API void EndVulkanExternalRecording(GrDirectContext*,
                                       void (*finishedProc)(void*) = nullptr,
                                       void* finishedContext = nullptr);
}

namespace SkContexts {

// Creates a context wrapping a Ganesh GPU backend with Vulkan
std::unique_ptr<SkContext> MakeGanesh(const skgpu::VulkanBackendContext& vkContext,
                            const SkContextOptions& options);

}  // namespace SkContexts


#endif
