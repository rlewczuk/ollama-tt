#ifndef __APPLE__

#include "gpu_info_metalium.h"

#define GB (1024 * 1024 * 1024)

tt_result_t _tt_metal_init() {
    // TODO implement this mockup
    // TODO load library
    return TT_RESULT_SUCCESS;
}

tt_result_t _tt_metal_close() {
    // TODO implement this mockup
    // TODO unload library
    return TT_RESULT_SUCCESS;
}

uint32_t _tt_metal_get_num_devices() {
    return 1;
}

tt_result_t _tt_metal_get_device_properties(uint32_t device_id, tt_device_properties_t *props) {
    // TODO implement this mockup
    props->device_id = device_id;
    props->device_model = TT_BLACKHOLE;
    props->total_memory = 32ULL * GB;
    props->available_memory = 32ULL * GB - 1048576;
    return TT_RESULT_SUCCESS;
}

tt_result_t _tt_metal_get_device_memory_info(uint32_t device_id, uint64_t *total, uint64_t *free) {
    *total = 32ULL * GB;
    *free = 32ULL * GB - 1048576;
    return TT_RESULT_SUCCESS;
}

void metalium_init(char *metalium_lib_path, char *tt_metalium_home_path, metalium_init_resp_t *resp) {
    // TODO this is a mockup currently, full implementation needed
    resp->num_devices = 1;
    //resp->verbose = 1;
    resp->mh.tt_metal_init = &_tt_metal_init;
    resp->mh.tt_metal_close = &_tt_metal_close;
    resp->mh.tt_metal_get_num_devices = &_tt_metal_get_num_devices;
    resp->mh.tt_metal_get_device_memory_info = &_tt_metal_get_device_memory_info;
}


#endif
