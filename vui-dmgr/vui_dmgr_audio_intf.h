/*
 * Interface between PAL and VoiceUI download manager.
 *
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */
#ifndef _VUI_DMGR_AUDIO_INTF_H
#define _VUI_DMGR_AUDIO_INTF_H

#include <stdint.h>

#define VUI_DMGR_MAX_USECASES 64

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    VUI_DMGR_PARAM_ID_RESTART_USECASES = 0
} vui_dmgr_param_id_type_t;

typedef struct {
    uint32_t timeLow;
    uint16_t timeMid;
    uint16_t timeHiAndVersion;
    uint16_t clockSeq;
    uint8_t node[6];
} vui_dmgr_uuid_t;

typedef struct {
    int32_t stream_type; /* PAL sound trigger stream type */
    vui_dmgr_uuid_t vendor_uuid; /* Vendor UUID associated with stream_type */
} usecase_info_t;

/* Payload for VUI_DMGR_PARAM_ID_RESTART_USECASES */
typedef struct {
    usecase_info_t usecases[VUI_DMGR_MAX_USECASES];
    int32_t num_usecases;
} vui_dmgr_param_restart_usecases_t;

typedef int32_t (*vui_dmgr_to_audio_callback_t)(int32_t param_id, void *param_payload, size_t payload_size);
typedef int32_t (*vui_dmgr_init_t)(vui_dmgr_to_audio_callback_t cb);
typedef int32_t (*vui_dmgr_deinit_t)();

/* Initialize dmgr manager */
int32_t vui_dmgr_init(vui_dmgr_to_audio_callback_t cb);

/* Release dmgr manager */
int32_t vui_dmgr_deinit();

#ifdef __cplusplus
}
#endif

#endif // _VUI_PAL_INTF_H
