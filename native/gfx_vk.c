#define _POSIX_C_SOURCE 200809L
#include "gfx.h"
#include "io_glfw_bridge.h"
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>
#include <errno.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#ifndef io_res
typedef uintptr_t Term;
typedef void *Env;
typedef struct IoWork { int code; const char *text; } IoWork;
extern char *io_cstr(Env, Term, uint64_t *);
#endif

#define VK_GFX_CAPACITY 16u

typedef struct VkGfxEntry {
    GLFWwindow *window;
    VkInstance instance;
    VkPhysicalDevice physical_device;
    VkDevice device;
    VkQueue graphics_queue;
    uint32_t graphics_family;
    uint32_t generation;
    struct timespec frame_start;
    int frame_active;
    int active;
} VkGfxEntry;

static VkGfxEntry vk_gfx_entries[VK_GFX_CAPACITY];

static uint32_t vk_gfx_handle(uint32_t generation, uint32_t index)
{
    return (generation << 8) | (index + 1u);
}

static int vk_gfx_decode(uint32_t handle, uint32_t *index, uint32_t *generation)
{
    uint32_t slot = handle & 255u;
    *generation = handle >> 8;
    if (handle == 0 || slot == 0 || slot > VK_GFX_CAPACITY || *generation == 0)
        return EINVAL;
    *index = slot - 1u;
    return 0;
}

static VkGfxEntry *vk_gfx_lookup(uint32_t handle)
{
    uint32_t index = 0;
    uint32_t generation = 0;
    if (vk_gfx_decode(handle, &index, &generation) != 0)
        return NULL;
    VkGfxEntry *entry = &vk_gfx_entries[index];
    if (!entry->active || entry->generation != generation)
        return NULL;
    return entry;
}

static int vk_gfx_create_device(VkGfxEntry *entry)
{
    VkApplicationInfo app = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pApplicationName = "bend-mem",
        .applicationVersion = VK_MAKE_VERSION(1, 2, 1),
        .pEngineName = "bend-mem",
        .engineVersion = VK_MAKE_VERSION(1, 2, 1),
        .apiVersion = VK_API_VERSION_1_0
    };
    VkInstanceCreateInfo instance_info = {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &app
    };
    VkResult result = vkCreateInstance(&instance_info, NULL, &entry->instance);
    if (result != VK_SUCCESS)
        return result == VK_ERROR_INCOMPATIBLE_DRIVER ? ENODEV : EIO;

    uint32_t physical_count = 0;
    result = vkEnumeratePhysicalDevices(entry->instance, &physical_count, NULL);
    if (result != VK_SUCCESS || physical_count == 0)
        return ENODEV;

    VkPhysicalDevice devices[32];
    if (physical_count > 32)
        physical_count = 32;
    result = vkEnumeratePhysicalDevices(entry->instance, &physical_count, devices);
    if (result != VK_SUCCESS || physical_count == 0)
        return ENODEV;

    for (uint32_t d = 0; d < physical_count; ++d) {
        uint32_t family_count = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(devices[d], &family_count, NULL);
        VkQueueFamilyProperties families[64];
        if (family_count > 64)
            family_count = 64;
        if (family_count == 0)
            continue;
        vkGetPhysicalDeviceQueueFamilyProperties(devices[d], &family_count, families);
        for (uint32_t q = 0; q < family_count; ++q) {
            if ((families[q].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0 &&
                families[q].queueCount != 0) {
                entry->physical_device = devices[d];
                entry->graphics_family = q;
                break;
            }
        }
        if (entry->physical_device != VK_NULL_HANDLE)
            break;
    }
    if (entry->physical_device == VK_NULL_HANDLE)
        return ENODEV;

    float priority = 1.0f;
    VkDeviceQueueCreateInfo queue_info = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .queueFamilyIndex = entry->graphics_family,
        .queueCount = 1,
        .pQueuePriorities = &priority
    };
    VkDeviceCreateInfo device_info = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queue_info
    };
    result = vkCreateDevice(entry->physical_device, &device_info, NULL, &entry->device);
    if (result != VK_SUCCESS)
        return EIO;
    vkGetDeviceQueue(entry->device, entry->graphics_family, 0, &entry->graphics_queue);
    return entry->graphics_queue == VK_NULL_HANDLE ? ENODEV : 0;
}

int gfx_init(uint32_t window, uint32_t *out)
{
    if (out == NULL)
        return EINVAL;
    *out = 0;
    GLFWwindow *native_window = NULL;
    if (io_glfw_get_window(window, &native_window) != 0 || native_window == NULL)
        return EINVAL;

    for (uint32_t i = 0; i < VK_GFX_CAPACITY; ++i) {
        VkGfxEntry *entry = &vk_gfx_entries[i];
        if (entry->active)
            continue;
        uint32_t generation = entry->generation == 0 ? 1u : entry->generation;
        memset(entry, 0, sizeof(*entry));
        entry->generation = generation;
        entry->window = native_window;
        int error = vk_gfx_create_device(entry);
        if (error != 0) {
            if (entry->device != VK_NULL_HANDLE)
                vkDestroyDevice(entry->device, NULL);
            if (entry->instance != VK_NULL_HANDLE)
                vkDestroyInstance(entry->instance, NULL);
            entry->device = VK_NULL_HANDLE;
            entry->instance = VK_NULL_HANDLE;
            entry->window = NULL;
            return error;
        }
        entry->active = 1;
        *out = vk_gfx_handle(entry->generation, i);
        return 0;
    }
    return ENOSPC;
}

int gfx_begin_frame(uint32_t handle, float r, float g, float b, float a)
{
    (void)r;
    (void)g;
    (void)b;
    (void)a;
    VkGfxEntry *entry = vk_gfx_lookup(handle);
    if (entry == NULL)
        return EINVAL;
    if (entry->frame_active)
        return EBUSY;
    if (clock_gettime(CLOCK_MONOTONIC, &entry->frame_start) != 0)
        return errno != 0 ? errno : EIO;
    entry->frame_active = 1;
    return 0;
}

int gfx_create_shader(uint32_t handle, const char *vs, const char *fs, uint32_t *out)
{
    if (vk_gfx_lookup(handle) == NULL || vs == NULL || fs == NULL || out == NULL)
        return EINVAL;
    *out = 0;
    return ENOTSUP;
}

int gfx_bind_instance_buffer(uint32_t handle, uint32_t buffer, uint32_t stride, uint32_t *out)
{
    if (vk_gfx_lookup(handle) == NULL || buffer == 0 || stride == 0 || out == NULL)
        return EINVAL;
    *out = 0;
    return ENOTSUP;
}

int gfx_draw_instanced(uint32_t handle, uint32_t shader, uint32_t buffer, uint32_t count)
{
    if (vk_gfx_lookup(handle) == NULL || shader == 0 || buffer == 0)
        return EINVAL;
    (void)count;
    return ENOTSUP;
}

int gfx_end_frame(uint32_t handle)
{
    VkGfxEntry *entry = vk_gfx_lookup(handle);
    if (entry == NULL)
        return EINVAL;
    if (!entry->frame_active)
        return EINVAL;
    struct timespec frame_end;
    if (clock_gettime(CLOCK_MONOTONIC, &frame_end) != 0) {
        entry->frame_active = 0;
        return errno != 0 ? errno : EIO;
    }
    double elapsed_ms = (double)(frame_end.tv_sec - entry->frame_start.tv_sec) * 1000.0 +
                        (double)(frame_end.tv_nsec - entry->frame_start.tv_nsec) / 1000000.0;
    entry->frame_active = 0;
    static uint64_t frame_count;
    static double accumulated_ms;
    ++frame_count;
    accumulated_ms += elapsed_ms;
    if (frame_count == 120u) {
        double average_ms = accumulated_ms / 120.0;
        double fps = average_ms > 0.0 ? 1000.0 / average_ms : 0.0;
        fprintf(stderr, "gfx_vk frame: %.3f ms, %.1f FPS (120-frame average)\n",
                average_ms, fps);
        frame_count = 0;
        accumulated_ms = 0.0;
    }
    return 0;
}

int gfx_shutdown(uint32_t handle)
{
    VkGfxEntry *entry = vk_gfx_lookup(handle);
    if (entry == NULL)
        return EINVAL;
    if (entry->device != VK_NULL_HANDLE) {
        vkDeviceWaitIdle(entry->device);
        vkDestroyDevice(entry->device, NULL);
    }
    if (entry->instance != VK_NULL_HANDLE)
        vkDestroyInstance(entry->instance, NULL);
    entry->device = VK_NULL_HANDLE;
    entry->instance = VK_NULL_HANDLE;
    entry->physical_device = VK_NULL_HANDLE;
    entry->graphics_queue = VK_NULL_HANDLE;
    entry->window = NULL;
    entry->frame_active = 0;
    entry->active = 0;
    if (entry->generation < UINT32_MAX)
        ++entry->generation;
    return 0;
}

#ifndef io_res
extern Term io_res(Env, IoWork *, Term);
extern void io_eff(uint32_t, Term (*)(Env, Term *, IoWork *));
#endif
#ifndef CID
#define C_ID(x) 0
#define CID C_ID
#endif

static Term vk_result(Env env, IoWork *work, Term value, int code)
{
    work->code = code;
    work->text = NULL;
    return io_res(env, work, value);
}

Term gfx_init_run(Env env, Term *args, IoWork *work)
{
    uint32_t handle = 0;
    int code = gfx_init((uint32_t)args[0], &handle);
    return vk_result(env, work, handle, code);
}
static void __attribute__((constructor)) gfx_init_use(void)
{
    io_eff(CID(init), gfx_init_run);
}

Term gfx_begin_frame_run(Env env, Term *args, IoWork *work)
{
    float values[4];
    for (int i = 0; i < 4; ++i) {
        uint32_t bits = (uint32_t)args[i + 1];
        memcpy(&values[i], &bits, sizeof(values[i]));
    }
    int code = gfx_begin_frame((uint32_t)args[0], values[0], values[1], values[2], values[3]);
    return vk_result(env, work, 0, code);
}
static void __attribute__((constructor)) gfx_begin_frame_use(void)
{
    io_eff(CID(begin_frame), gfx_begin_frame_run);
}

Term gfx_create_shader_run(Env env, Term *args, IoWork *work)
{
    uint64_t vs_length = 0;
    uint64_t fs_length = 0;
    char *vs = io_cstr(env, args[1], &vs_length);
    char *fs = io_cstr(env, args[2], &fs_length);
    if (vs == NULL || fs == NULL) {
        free(vs);
        free(fs);
        return vk_result(env, work, 0, ENOMEM);
    }
    uint32_t shader = 0;
    int code = gfx_create_shader((uint32_t)args[0], vs, fs, &shader);
    free(vs);
    free(fs);
    return vk_result(env, work, shader, code);
}
static void __attribute__((constructor)) gfx_create_shader_use(void)
{
    io_eff(CID(create_shader), gfx_create_shader_run);
}

Term gfx_bind_instance_buffer_run(Env env, Term *args, IoWork *work)
{
    uint32_t binding = 0;
    int code = gfx_bind_instance_buffer((uint32_t)args[0], (uint32_t)args[1],
                                        (uint32_t)args[2], &binding);
    return vk_result(env, work, binding, code);
}
static void __attribute__((constructor)) gfx_bind_instance_buffer_use(void)
{
    io_eff(CID(bind_instance_buffer), gfx_bind_instance_buffer_run);
}

Term gfx_draw_instanced_run(Env env, Term *args, IoWork *work)
{
    int code = gfx_draw_instanced((uint32_t)args[0], (uint32_t)args[1],
                                  (uint32_t)args[2], (uint32_t)args[3]);
    return vk_result(env, work, 0, code);
}
static void __attribute__((constructor)) gfx_draw_instanced_use(void)
{
    io_eff(CID(draw_instanced), gfx_draw_instanced_run);
}

Term gfx_end_frame_run(Env env, Term *args, IoWork *work)
{
    int code = gfx_end_frame((uint32_t)args[0]);
    return vk_result(env, work, 0, code);
}
static void __attribute__((constructor)) gfx_end_frame_use(void)
{
    io_eff(CID(end_frame), gfx_end_frame_run);
}

Term gfx_shutdown_run(Env env, Term *args, IoWork *work)
{
    int code = gfx_shutdown((uint32_t)args[0]);
    return vk_result(env, work, 0, code);
}
static void __attribute__((constructor)) gfx_shutdown_use(void)
{
    io_eff(CID(shutdown), gfx_shutdown_run);
}
