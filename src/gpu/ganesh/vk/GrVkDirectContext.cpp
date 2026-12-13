/*
 * Copyright 2023 Google LLC
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "include/core/SkContext.h"
#include "include/gpu/ganesh/vk/GrVkDirectContext.h"

#include "include/gpu/ganesh/GrContextOptions.h"
#include "include/gpu/ganesh/GrContextThreadSafeProxy.h"
#include "include/gpu/ganesh/GrDirectContext.h"
#include "include/gpu/ganesh/GrTypes.h"
#include "src/gpu/RefCntedCallback.h"
#include "src/gpu/ganesh/GrDirectContextPriv.h"
#include "src/gpu/ganesh/vk/GrVkCommandBuffer.h"
#include "src/gpu/ganesh/vk/GrVkContextThreadSafeProxy.h"
#include "src/gpu/ganesh/vk/GrVkGpu.h"

namespace GrDirectContexts {
sk_sp<GrDirectContext> MakeVulkan(const skgpu::VulkanBackendContext& backendContext) {
    GrContextOptions defaultOptions;
    return MakeVulkan(backendContext, defaultOptions);
}

sk_sp<GrDirectContext> MakeVulkan(const skgpu::VulkanBackendContext& backendContext,
                                  const GrContextOptions& options) {
    auto direct = GrDirectContextPriv::Make(
            GrBackendApi::kVulkan, options, sk_make_sp<GrVkContextThreadSafeProxy>(options));

    GrDirectContextPriv::SetGpu(direct,
                                GrVkGpu::Make(backendContext, options, direct.get()));
    if (!GrDirectContextPriv::Init(direct)) {
        return nullptr;
    }

    return direct;
}

VkCommandBuffer BeginVulkanExternalRecording(GrDirectContext* ctx) {
    if (!ctx || ctx->abandoned() || ctx->backend() != GrBackendApi::kVulkan) {
        return VK_NULL_HANDLE;
    }
    auto* gpu = static_cast<GrVkGpu*>(ctx->priv().getGpu());
    GrVkPrimaryCommandBuffer* cb = gpu ? gpu->currentCommandBuffer() : nullptr;
    return cb ? cb->beginExternalRecording(gpu) : VK_NULL_HANDLE;
}

void EndVulkanExternalRecording(GrDirectContext* ctx,
                                void (*finishedProc)(void*),
                                void* finishedContext) {
    if (!ctx || ctx->abandoned() || ctx->backend() != GrBackendApi::kVulkan) {
        if (finishedProc) {
            finishedProc(finishedContext);
        }
        return;
    }
    auto* gpu = static_cast<GrVkGpu*>(ctx->priv().getGpu());
    GrVkPrimaryCommandBuffer* cb = gpu ? gpu->currentCommandBuffer() : nullptr;
    if (!cb) {
        if (finishedProc) {
            finishedProc(finishedContext);
        }
        return;
    }
    cb->endExternalRecording();
    if (finishedProc) {
        cb->addFinishedProc(skgpu::RefCntedCallback::Make(finishedProc, finishedContext));
    }
}
}  // namespace GrDirectContexts

namespace SkContexts {

std::unique_ptr<SkContext> MakeGanesh(const skgpu::VulkanBackendContext& vkContext,
                            const SkContextOptions& options) {
    return nullptr;
}

}  // namespace SkContexts
