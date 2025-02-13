/*
 **************************************************************************************************
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 **************************************************************************************************
*/
#ifndef _QC2AUDIO_OS_H_
#define _QC2AUDIO_OS_H_

#include <string>

namespace qc2audio {

/**
 * Group of OS utlities
 * (mostly non-posix OS support goes in here)
 */
struct OS {

    static void SetThreadName(const std::string& name);

    static uint64_t CurrentTimeUs();

    struct SystemProperty {

        static std::string Get(const char *key, const char* defaultValue);

        static uint32_t GetUInt32(const char *key, uint32_t defaultValue, int base = 10);

    };

    static uint64_t GetUniqueIdForFileDescriptor(int fd);
};

};  // namespace qc2audio

#endif  //  _QC2AUDIO_OS_H_
