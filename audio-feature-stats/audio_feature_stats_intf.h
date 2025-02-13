/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 */

#ifndef AUDIO_FEATURE_STATS_H
#define AUDIO_FEATURE_STATS_H

#if defined(__cplusplus)
extern "C" {
#endif

typedef int (*afs_to_audio_callback_t)(void **afs_payload, size_t *afs_payload_size);
typedef int (*afs_init_t)(afs_to_audio_callback_t cb);
typedef int (*afs_deinit_t)();

/* Initialize Audio Feature Stats */
int AudioFeatureStatsInit(afs_to_audio_callback_t cb);

/* Release Audio Feature Stats */
int AudioFeatureStatsDeInit();

#if defined(__cplusplus)
}  /* extern "C" */
#endif

#endif // #ifndef AUDIO_FEATURE_STATS_H
