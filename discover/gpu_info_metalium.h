#ifndef __GPU_INFO_METALIUM_H__
#define __GPU_INFO_METALIUM_H__
#include "gpu_info.h"


// Just enough typedef's to dlopen/dlsym for memory information
typedef enum tt_result {
    TT_RESULT_SUCCESS = 0,
    TT_RESULT_ERROR = 1,
    // Other values omitted for now...
} tt_result_t;

typedef enum tt_device_model {
    TT_UNKNOWN = 0,
    TT_WORMHOLE = 1,
    TT_BLACKHOLE = 2,
} tt_device_model_t;

typedef struct tt_device_properties_t {
    uint32_t device_id;
    tt_device_model_t device_model;
    uint64_t total_memory;
    uint64_t available_memory;
} tt_device_properties_t;

typedef struct metalium_handle {
    void *handle;
    uint16_t verbose;

    // Function pointers for Metalium/TT-Metal API
    tt_result_t (*tt_metal_init)(void);
    tt_result_t (*tt_metal_close)(void);
    uint32_t (*tt_metal_get_num_devices)(void);
    tt_result_t (*tt_metal_get_device_properties)(uint32_t device_id, tt_device_properties_t *props);
    tt_result_t (*tt_metal_get_device_memory_info)(uint32_t device_id, uint64_t *total, uint64_t *free);

    // Device management
    uint32_t num_devices;
} metalium_handle_t;

typedef struct metalium_init_resp {
    char *err; // If err is non-null handle is invalid
    metalium_handle_t mh;
    int num_devices;
} metalium_init_resp_t;

void metalium_init(char *metalium_lib_path, char *tt_metalium_home_path, metalium_init_resp_t *resp);
void metalium_check_vram(metalium_handle_t h, int device_id, mem_info_t *resp);
void metalium_release(metalium_handle_t h);
int metalium_get_device_count(metalium_handle_t h);

#endif
