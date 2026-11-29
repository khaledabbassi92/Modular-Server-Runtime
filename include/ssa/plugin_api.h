#pragma once
#include <stdint.h>

#if defined(_WIN32)
  #if defined(SSA_PLUGIN_EXPORTS)
    #define SSA_PLUGIN_EXPORT __declspec(dllexport)
  #else
    #define SSA_PLUGIN_EXPORT __declspec(dllimport)
  #endif
  #define SSA_PLUGIN_CALL __cdecl
#else
  #define SSA_PLUGIN_EXPORT __attribute__((visibility("default")))
  #define SSA_PLUGIN_CALL
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define SSA_PLUGIN_ABI_VERSION 1u
#define SSA_PLUGIN_NAME_CAPACITY 64u

typedef void (SSA_PLUGIN_CALL *ssa_log_fn)(void* host_context, const char* message);
typedef int  (SSA_PLUGIN_CALL *ssa_command_fn)(
    void* plugin_context, const char* arguments, char* output, uint32_t output_capacity);
typedef int  (SSA_PLUGIN_CALL *ssa_register_command_fn)(
    void* host_context, const char* command_name, ssa_command_fn handler, void* plugin_context);

typedef struct ssa_host_api {
    uint32_t abi_version;
    uint32_t struct_size;
    void* host_context;
    ssa_log_fn log;
    ssa_register_command_fn register_command;
} ssa_host_api;

typedef struct ssa_plugin_descriptor {
    uint32_t abi_version;
    uint32_t struct_size;
    char name[SSA_PLUGIN_NAME_CAPACITY];
} ssa_plugin_descriptor;

/* Plugins export: int ssa_plugin_init(const ssa_host_api*, ssa_plugin_descriptor*). */
typedef int (SSA_PLUGIN_CALL *ssa_plugin_init_fn)(
    const ssa_host_api* host, ssa_plugin_descriptor* descriptor);

#ifdef __cplusplus
}
#endif
