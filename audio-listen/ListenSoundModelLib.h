/*============================================================================
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.        *
 * SPDX-License-Identifier: BSD-3-Clause-Clear                               *
* ===========================================================================*/
/*======================================================================
DESCRIPTION : ListenSoundModelLibrary Version 10
====================================================================*/

#define ENABLE_AUDIO_SYSTEMS_DEBUG 0
#define ENABLE_AUDIO_SYSTEMS_DEBUG_BIE 0

#ifndef __LISTEN_SOUND_MODEL_LIB_V10_H__
#define __LISTEN_SOUND_MODEL_LIB_V10_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#define LOGTAG ("[Audio-Systems] [SML-V10]")
#if defined(ANDROID)
#include <android/log.h>
#define LOGV(...)   __android_log_print(ANDROID_LOG_VERBOSE, LOGTAG, __VA_ARGS__)
#if ENABLE_AUDIO_SYSTEMS_DEBUG
#define LOGD(...)   __android_log_print(ANDROID_LOG_DEBUG, LOGTAG, __VA_ARGS__)
#else
#define LOGD(...)
#endif
#define LOGI(...)   __android_log_print(ANDROID_LOG_INFO, LOGTAG, __VA_ARGS__)
#define LOGW(...)   __android_log_print(ANDROID_LOG_WARN, LOGTAG, __VA_ARGS__)
#define LOGE(...)   __android_log_print(ANDROID_LOG_ERROR, LOGTAG, __VA_ARGS__)
#else
#include <stdio.h>
#define LOGE printf
#define LOGI printf
#if ENABLE_AUDIO_SYSTEMS_DEBUG
#define LOGD(...) printf(__VA_ARGS__)
#else
#define LOGD(...) do {} while (0)
#endif
#endif

#if defined(_SML_NO_DLL)
#define DllFunc
#define CDECLARE
#elif defined(_MSC_VER) && defined(_EXPORT)
#define DllFunc   __declspec( dllexport )
#define CDECLARE    __cdecl
#elif defined(_MSC_VER)
#define DllFunc   __declspec( dllimport )
#define CDECLARE    __cdecl
#else   // For other compiler like gcc
#define DllFunc
#define CDECLARE
#endif

#define LSMLIB_VERSION 10 // %%% some unique number that changes when API changes
                          // %%% could be == SoundModel version supported for SVA 2.0

#define MAX_STRING_LEN (100 * 2)  // maximum byte size of string representing Unicode character string
// %%% NOTE: "MAX_STRING_LEN" replaces old constant "MAX_KEYWORD"

/* Version format:
external_major.external_minor.major.minor.revision.custom_alphabet.custom_number.reserved)
(8.8.8.8.8.8.8.8 bits) */
#define SML_VERSION 0x1003000402000000 // lib version 10.3_0.4.2
#define SML_COMBINED_MODEL_MAX_MODEL_NUM 5

#define NUM_MAX_SETTING 10
#define SML_N_MAX_SUPPORTED_CHANNEL 2

// extends old listen_detection_entry
#define SML_MACRO_NONE "#NONE#"

// [SML 10.2] for BIE
#define SML_BIE_MAX_INPUT_RECORDINGS_SIZE 15
#define SML_BIE_MAX_DAYS_2_GET_DB_SAMPLES_INFO 1000
#define SML_BIE_DB_PATH_MAX_STRING_LEN (512)
#define SML_BIE_DB_PATH_WITH_FILENAME_MAX_STRING_LEN (1024)
#define SML_BIE_N_MAX_POSITIVE_SELECTED 20

// SVA 2.0
// Keyword & User Identifier as zero terminated strings
typedef char * keywordId_t;
typedef char * userId_t;
typedef uint8_t * sml_t;
// [SML 10.2] for BIE
typedef uint8_t* sml_bie_t;

// denotes that a particular entry in confidence level array is not active
static const uint8_t  NO_CONF_LEVEL = 0;

/*====================== List of Enumerations ========================
    1. listen_status_enum
    2. listen_model_enum
    3. listen_detection_status_enum
    4. listen_detection_type_enum
    5. SML_CONFIG_STRUCTURE_ID
    6. SML_MODEL_TYPE_ID
    7. SML_LANGUAGE_MODEL_TYPE_ID
    8. sml_model_lib_match_result_enum
    9. sml_udk_text_quality_result_enum
====================================================================*/
// [SVA1] Used to get status/error_code via return of SML APIs
typedef enum {
    kSucess                      = 0,
    kFailed                      = 1,
    kBadParam                    = 2,
    kKeywordNotFound             = 3,
    kUserNotFound                = 4,
    kUserKwPairNotActive         = 5,
    kSMVersionUnsupported        = 6,
    kUserDataForKwAlreadyPresent = 7,
    kDuplicateKeyword            = 8,
    kDuplicateUserKeywordPair    = 9,
    kMaxKeywordsExceeded         = 10,
    kMaxUsersExceeded            = 11,
    kEventStructUnsupported      = 12,
    kLastKeyword                 = 13,
    kNoSignal                    = 14,
    kLowSnr                      = 15,
    kRecordingTooShort           = 16,
    kRecordingTooLong            = 17,
    kNeedRetrain                 = 18,
    kUserUDKPairNotRemoved       = 19,
    kCannotCreateUserUDK         = 20,
    kOutputArrayTooSmall         = 21,
    kTooManyAbnormalUserScores   = 22,
    kWrongModel                  = 23,
    kWrongModelAndIndicator      = 24,
    kDuplicateModel              = 25,
    kChoppedSample               = 26,
    kSecondStageKeywordNotFound  = 27,
    kClippedSample               = 28,
    kBadUdkRecordingQuality      = 29,
} listen_status_enum;

// [SVA1]
// %%% the numbering - names are up to you, as long as type + version is unique between SVA 1.0 and 2.0 SMs
typedef enum {
    kKeywordModel = 1,              // Keyword model
    kUserKeywordModel = 2,          // Userkeyword model
    kTargetSoundModel = 3,
    kMultiUserKeywordModel = 4,     // Multiple Keyword models
    kKeywordModelWithVop = 5,       // 1st Stage KW/User model + 2nd Stage User model
    kSecondStageKeywordModel = 6,   // 1st/2nd Stage Combined Keyword Model
    kSecondStageKeywordModelWithVop = 7,  // 1st/2nd Stage Combined UserKeyword
    kSecondStageTextIndependentModel = 8,  // text independent model
    kSecondStageMMA = 9,  // text independent model
} listen_model_enum;

// [SVA1]
typedef enum {
    kSuccess = 0,
    kFailure = 1
} listen_detection_status_enum;

// [SVA2]
typedef enum {
    kSingleKWDetectionEvent = 1,         /* SVA 1.0 model */
    kMultiKWDetectionEvent = 2,          /* SVA 2.0 model */
} listen_detection_type_enum;

// [SVA4.3] configuration structure ID
// used to smlInit/smlGet/smlSet/smlProcess
typedef enum _SML_CONFIG_STRUCTURE_ID {
    SML_CONFIG_ID_VERSION                      = 0,
    SML_CONFIG_ID_PARSING                      = 1,
    SML_CONFIG_ID_ONLINE_VAD_INIT              = 2,
    SML_CONFIG_ID_ONLINE_VAD_REINIT            = 3,
    SML_CONFIG_ID_ONLINE_VAD_SET_PARAM         = 4,
    SML_CONFIG_ID_ONLINE_VAD_PROCESS           = 5,
    SML_CONFIG_ID_ONLINE_VAD_GET_RESULT        = 6,
    SML_CONFIG_ID_ONLINE_VAD_RELEASE           = 7,
    SML_CONFIG_ID_SET_PDK_PARAMS               = 8,
    SML_CONFIG_ID_SET_UDK_PARAMS               = 9,
    SML_CONFIG_ID_REQ_MEM_INFO                 = 10,
    SML_CONFIG_ID_OTP                          = 11,
    SML_CONFIG_ID_DEBUG                        = 12,
    SML_CONFIG_ID_EAI_SCRATCH_MEM_INFO         = 13,
    SML_CONFIG_ID_GET_MODEL_SIZE               = 14,
    SML_CONFIG_ID_MODEL_SERIALIZE              = 15,
    SML_CONFIG_ID_RELEASE                      = 16,
    SML_CONFIG_ID_COMPATIBILITY_CHECK          = 17,
    SML_CONFIG_ID_TIUV_INIT                    = 18,
    SML_CONFIG_ID_SET_TIUV_PARAMS              = 19,
    SML_CONFIG_ID_TIUV_SPEECH_QUALITY_CHECKING = 20,
    SML_CONFIG_ID_TIUV_GET_MODEL_SIZE          = 21,
    SML_CONFIG_ID_TIUV_MODEL_CREATION          = 22,
    SML_CONFIG_ID_TIUV_RELEASE                 = 23,
    SML_CONFIG_ID_TIUV_REINIT                  = 24,

    SML_CONFIG_ID_COMBINED_MODEL_INIT          = 25,
    SML_CONFIG_ID_COMBINED_MODEL_RELEASE       = 26,
    SML_CONFIG_ID_SET_TFVA_PARAMS              = 27,
    SML_CONFIG_ID_TFVA_GET_EXEMPLARS_INFO      = 28,
    SML_CONFIG_ID_TFVA_RELEASE_EXEMPLARS_INFO  = 29,
    SML_CONFIG_ID_TFVA_ENROLL_EXEMPLARS        = 30,
} SML_CONFIG_STRUCTURE_ID;

// [SVA4.3] used to combined model merging/parsing
typedef enum _SML_MODEL_TYPE_ID {
    SML_MODEL_ID_NONE                  = 0x0000,
    SML_MODEL_ID_SVA_F_STAGE           = 0x0001,
    SML_MODEL_ID_SVA_S_STAGE_PDK       = 0x0002,
    SML_MODEL_ID_SVA_S_STAGE_USER      = 0x0004,
    SML_MODEL_ID_SVA_S_STAGE_RNN       = 0x0008,
    SML_MODEL_ID_SVA_S_STAGE_UBM       = 0x0010,
    SML_MODEL_ID_SVA_F_STAGE_INTERNAL  = 0x0020,
    SML_MODEL_ID_SVA_S_STAGE_UDK       = 0x0040,
    SML_MODEL_ID_SVA_S_STAGE_CTIUV     = 0x0080,
    SML_MODEL_ID_SVA_S_STAGE_TFVA      = 0x0100, // [SML 10.1]
    SML_MODEL_ID_SVA_VAD               = 0x0200, // [SML 10.1]
    SML_MODEL_ID_SVA_S_STAGE_MMA       = 0x0400, // [SML 10.3]
    SML_MODEL_ID_SVA_END               = 0x0F00,
    SML_MODEL_ID_CUSTOM_START          = 0x1000,
    SML_MODEL_ID_CUSTOM_END            = 0xF000,
} SML_MODEL_TYPE_ID;

// [SVA7] used to language model merging/parsing
typedef enum _SML_LANGUAGE_MODEL_TYPE_ID {
    SML_LANGUAGE_MODEL_ID_NONE = 0x0000,
    SML_LANGUAGE_MODEL_ID_GMM = 0x0001,
    SML_LANGUAGE_MODEL_ID_RNN_A = 0x0002,
    SML_LANGUAGE_MODEL_ID_RNN_T = 0x0004,
    SML_LANGUAGE_MODEL_ID_UDK7_A = 0x0008,
    SML_LANGUAGE_MODEL_ID_UDK7_U = 0x0010,
    SML_LANGUAGE_MODEL_ID_STAGE2_UBM = 0x0020,
    SML_LANGUAGE_MODEL_ID_UDK7_D = 0x0040, // [SML 9]
    SML_LANGUAGE_MODEL_ID_TFVA = 0x0080, // [SML 10.1]
    SML_LANGUAGE_MODEL_ID_VAD = 0x0100, // [SML 10.1]
    SML_LANGUAGE_MODEL_ID_END = 0x8000,
} SML_LANGUAGE_MODEL_TYPE_ID;

// [SVA9] Used to get algo/lib match result based on target
typedef enum {
    kResultModelLibMatch                   = 0x00010000,
    kResultModelLibMismatch                = 0x00010001,
    kResultEaiModelLibMismatch             = 0x00010002,
} sml_model_lib_match_result_enum;

/* [SVA9] Used to get UDK test input's result status
   this result is set to textQualityResult in sml_udk_params_t
   1. smlSet(SML_CONFIG_ID_SET_UDK_PARAMS) */
typedef enum {
    kSvaUdkTextInputQualityPass = 0x00000000,
    kSvaUdkTextInputTooSmallSyllables = 0x00020001,
    kSvaUdkTextInputTooManySyllables = 0x00020002,
    kSvaUdkTextInputFail = 0x00020003,
} sml_udk_text_quality_result_enum;

/*================== List of Input data structure ====================
    1.listen_user_recording
    2.listen_model_type
    3.listen_detection_event_v1
    4.listen_confidence_levels
    5.listen_detection_event_v2
    6.listen_detection_event_type
    6.listen_event_payload
    7.listen_language_model_type
    8.listen_sound_model_info
    9.listen_sound_model_header
    10.sml_version_t
    11.sml_parsed_model_t
    12.sml_vad_result_t
    13.qualityCheckResult_t
    14.listen_single_language_model_type
    15.sml_maj_min_version_ui8_t
    16.sml_model_lib_match_result_t
    16.sml_tiuv_init_cfg_struct_t
    17.sml_speech_quality_result_t
    18.sml_tiuv_process_struct_t
====================================================================*/
/* [SVA1] Used to input audio data to APIs.
    1. findKeywordEndPosition()
    2. verifyUserRecording()
    3. verifyUserRecordingExt()
    4. createUserKeywordModel()
    5. checkUserRecording()
    6. getUserDefinedKeywordSize()
    7. createUserDefinedKeywordModel()
    8. checkRecordingsQuality()
    9. tuneUserDefinedKeywordModelThreshold()
    10. smlProcess(SML_CONFIG_ID_TIUV_SPEECH_QUALITY_CHECKING) */
typedef struct {
    int16_t *data;              /* Audio samples ( in Raw PCM format: 16kHz, 16bit, mono ) */
    uint32_t n_samples;         /* number of audio samples */
} listen_user_recording;

/* [SVA1] Used to input model data to APIs.
    1. findKeywordEndPosition()
    2. verifyUserRecording()
    3. verifyUserRecordingExt()
    4. getUserKeywordModelSize()
    5. createUserKeywordModel()
    6. getUserDefinedKeywordSize()
    7. createUserDefinedKeywordModel()
    7. tuneUserDefinedKeywordModelThreshold()
    8. getStrippedUserKeywordModelSize()
    10. stripUserKeywordModel()
    11. getSizeAfterDeleting()
    12. deleteFromModel()
    13. getMergedModelSize()
    14. mergeModels()
    15. parseDetectionEventData()
    16. querySoundModel()
    17. getSoundModelHeader()
    18. getKeywordPhrases()
    19. getUserNames()
    20. getBinaryModelSize()
    21. getSortedKeywordStatesUserKeywordModelSize()
    22. sortKeywordStatesOfUserKeywordModel() */
typedef struct {
    uint8_t *data;              /* block of memory containing Model data */
    uint32_t size;              /* size of memory allocated for Model data */
} listen_model_type;

/* [SVA 1] Duplicates existing SVA1.0 typedef
    Do not include listen_detection_entry_v1 in SVA 1.0 header if both headers included */
typedef struct {
    char keyword[MAX_STRING_LEN];
    uint16_t keywordConfidenceLevel;
    uint16_t userConfidenceLevel;
} listen_detection_event_v1;

/* [SVA2] Legacy (not sure which layer used this features)
    %%% this should match the 'sensitivity' data structure input in VoiceWakeupParamType */
typedef struct {
    uint8_t   size;          // number of keyword plus activePair confidence levels set
    uint8_t   *pConfLevels;  // level of each keyword and each active user+keyword pair
} listen_confidence_levels;

// [SVA2] Legacy
typedef struct {
    char     keywordPhrase[MAX_STRING_LEN]; /* string containing phrase string of keyword with highest confidence score */
    char     userName[MAX_STRING_LEN];  /* string containing name of user with highest confidence score */

    uint8_t  highestKeywordConfidenceLevel;  // set to zero if detection status is Failed
    uint8_t  highestUserConfidenceLevel;     // set to zero if detection status is Failed

    listen_confidence_levels  pairConfidenceLevels; // confidence levels of ALL pair (active or not)
} listen_detection_event_v2;

/* [SVA2] Legacy
    modified for SVA 2.0 - this should override SVA 1.0 typedef
    1. parseDetectionEventData() */
typedef struct {
    // %%% uint16_t version;
    listen_detection_type_enum   detection_data_type;
    // data structure filled is based on detection_data_type
    union {
        listen_detection_event_v1 event_v1;  // for SVA 1.0
        listen_detection_event_v2 event_v2;  // for SVA 2.0
    } event;
} listen_detection_event_type;

/* [SVA2] Legacy
    1. parseDetectionEventData() */
typedef struct {
    listen_detection_status_enum status; // SUCCESS or FAILURE
    uint32_t size;               // size in bytes of payload data
                                 // just contains result confidence level values
    uint8_t *data;               // block of memory containing data payload
} listen_event_payload;

/* [SVA2] [UDK-UV] Used to set language model info for UDK-UV APIs.
    1. checkUserRecording()
    2. getUserDefinedKeywordSize()
    3. createUserDefinedKeywordModel()
    4. checkRecordingsQuality()
    5. mergeLanguageModel()
    6. getParsedLanguageModelSizes()
    7. parseMergedLanguageModel() */
typedef struct {
    uint8_t *data;              /* block of memory containing Model data */
    uint32_t size;              /* size of memory allocated for Model data */
} listen_language_model_type;

/* [SVA 2] [Query API] Used to get model's high-level info.
    1. querySoundModel(...) */
typedef struct {
    listen_model_enum type;     /* model type: Keyword, User, TargetSound */
    uint32_t          version;  /* model version */
    uint32_t          size;     /* total size of the model: header + payload size */
} listen_sound_model_info;

/* [SVA 2] [Query API] Used to get model's detailed info (mostly GMMSVA related).
    1. getSoundModelHeader(...)
    2. releaseSoundModelHeader(...) */
typedef struct {
    uint16_t                numKeywords;  // total number of keywords
    uint16_t                numUsers;     // total number of users
    uint16_t                numActiveUserKeywordPairs; //total number of active user+keyword pairs in SM
    bool                    isStripped; // if corresponding keyword is stripped or not
    uint16_t                *langPerKw; // Language code of each keyword
    /* number active Users per keyword - included as convenience */
    uint16_t                *numUsersSetPerKw;
    bool                    *isUserDefinedKeyword;
    //Ordered 'truth' table of all possible pairs of users for each keyword.
    // * Active entries marked with 1, inactive 0.keywordPhrase
    // * 16-bit short (rather than boolean) is used to match SM model data size
    uint16_t                **userKeywordPairFlags;
    uint16_t                model_indicator; // For SM 3.0, indicate which models were combined
} listen_sound_model_header;

/* [SVA4] Used to get SML version info
    1. smlGet(SML_CONFIG_ID_VERSION) */
typedef struct sml_version {
    uint64_t version;
} sml_version_t;

// [SVA 4.3] Used to get parsed model from given initialized combined model.
typedef struct sml_individual_model_info {
    uint8_t *data;
    uint32_t size;
    uint32_t type;
    uint16_t versionMajor; // [As of SVA9] 1st Byte for Algo, 2nd byte for eAI model builder
    uint16_t versionMinor; // [As of SVA9] 1st Byte for Algo, 2nd byte for eAI model builder
} sml_individual_model_info_t;

/* [SVA 4.3] Used to get parsed model from given initialized combined model.
    1. smlGet(SML_CONFIG_ID_PARSING) */
typedef struct sml_parsed_info {
    uint32_t nModels = 0;
    sml_individual_model_info parsed_model[SML_COMBINED_MODEL_MAX_MODEL_NUM];
} sml_parsed_model_t;

/* [SVA5] [PDK-UV/UDK-UV/TI-UV] Used to get Real-Time/Online VAD result.
    1. smlGet(SML_CONFIG_ID_ONLINE_VAD_GET_RESULT) */
typedef struct sml_vad_result {
    uint32_t is_detected;  // Value 1 indicates keyword end is detected, Value 0 indicates keyword is not detected.
    uint32_t start_index;  // keyword start position in the order of 10ms from the beginning  of input recording samples
    uint32_t end_index;    // keyword end position in the order of 10ms from the beginning  of input recording samples
    float snr;             // SNR with given real-time audio input computed with estimated start - end voice activity indices
} sml_vad_result_t;

/* [SVA5.1] [PDK-UV] Used to get input recording's quality/stats.
    1. VerifyUserRecordingExt(...) */
typedef struct {
    bool isEpdFilteredSegmentSet;
    bool isLowSnrSet;
    float epdSnr;
    int epdStart;                // with guard frames
    int epdEnd;                  // with guard frames
    int exactEpdStart;
    int exactEpdEnd;
    int16_t keywordConfidenceLevel;
    float epdPeakLevel;
    float epdRmsLevel;
    uint32_t n_epdSamplesClipping;
    float percentageEpdSamplesClipping;
    int keywordStart;
    int keywordEnd;
} qualityCheckResult_t;

/* [SVA7] [UDK-UV] Used to merge/parse the combined language model.
    1. mergeLanguageModel()
    1. parseMergedLanguageModel() */
typedef struct {
    uint8_t *data;              /* block of memory containing Model data */
    uint32_t size;              /* size of memory allocated for Model data */
    uint32_t type;
    uint16_t version_major;
    uint16_t version_minor;
    uint32_t reserved[2];
} listen_single_language_model_type;

// [SVA9] [Compatibility Checking]
typedef struct _sml_maj_min_version_ui8 {
    uint8_t majorVersion;
    uint8_t minorVersion;
} sml_maj_min_version_ui8_t;

/* [SVA9] [Compatibility Checking] Used to get Algo/Lib-Model compatibility checking result.
    1. smlGet(SML_CONFIG_ID_COMPATIBILITY_CHECK) */
typedef struct sml_model_lib_match_result {
    uint64_t smlVersion;
    uint64_t stage2UvWrapperLibVersion;
    sml_maj_min_version_ui8_t eaiRuntimeVersion;
    sml_maj_min_version_ui8_t fSvaModelVersion;
    sml_maj_min_version_ui8_t fSvaModelEaiVersion;
    sml_maj_min_version_ui8_t fSvaInternalModelVersion;
    sml_maj_min_version_ui8_t fSvaInternalModelEaiVersion;
    sml_maj_min_version_ui8_t sPdkModelVersion;
    sml_maj_min_version_ui8_t sPdkModelEaiVersion;
    sml_maj_min_version_ui8_t sRnnModelVersion;
    sml_maj_min_version_ui8_t sUdkModelVersion;
    sml_maj_min_version_ui8_t sUdkModelEaiVersion;
    sml_maj_min_version_ui8_t sUvModelVersion;
    sml_maj_min_version_ui8_t sUvModelEaiVersion;
    sml_maj_min_version_ui8_t sTfvaModelVersion;
    sml_maj_min_version_ui8_t sTfvaModelEaiVersion;
    sml_maj_min_version_ui8_t vadModelVersion;
    sml_maj_min_version_ui8_t vadModelEaiVersion;
    sml_maj_min_version_ui8_t sCtiuvModelVersion;
    sml_maj_min_version_ui8_t sCtiuvModelEaiVersion;
    sml_maj_min_version_ui8_t sMmaModelVersion;
    sml_maj_min_version_ui8_t sMmaModelEaiVersion;
    sml_maj_min_version_ui8_t reserved[2];

    uint32_t fSvaMatchResult;            // sml_model_lib_match_result_enum based
    uint32_t fSvaInternalMatchResult;    // sml_model_lib_match_result_enum based
    uint32_t sPdkMatchResult;            // sml_model_lib_match_result_enum based
    uint32_t sUdkMatchResult;            // sml_model_lib_match_result_enum based
    uint32_t sRnnMatchResult;            // sml_model_lib_match_result_enum based
    uint32_t sUvMatchResult;             // sml_model_lib_match_result_enum based
    uint32_t sTfvaMatchResult;           // sml_model_lib_match_result_enum based
    uint32_t vadMatchResult;             // sml_model_lib_match_result_enum based
    uint32_t sCtiuvMatchResult;           // sml_model_lib_match_result_enum based
    uint32_t sMmaMatchResult;           // sml_model_lib_match_result_enum based

    uint32_t reserved2[26];
} sml_model_lib_match_result_t;

/* [SVA9.2] [TI-UV] Used to initialize the instance.
    1. smlInit(SML_CONFIG_ID_TIUV_INIT) */
typedef struct sml_tiuv_init_cfg_struct {
    listen_model_type      model;
    userId_t               userId; // required when model is combined model
} sml_tiuv_init_cfg_struct_t;

/* [SVA9.2] [TI-UV] Used to get speech quality.
    1. smlProcess(SML_CONFIG_ID_TIUV_SPEECH_QUALITY_CHECKING) */
typedef struct sml_speech_quality_result {
    uint32_t detected;
    float snr;
    uint32_t totalSpeechFramesIn10ms;
    float speechClippingRatio;
    float speechRmsLevel;
    float speechPeakLevel;
    uint32_t reserved[10];
} sml_speech_quality_result_t;

/* [SVA9.2] [TI-UV] Used to create user-enrolled TI-UV model with qualified recordings.
    1. smlProcess(SML_CONFIG_ID_TIUV_MODEL_CREATION) */
typedef struct sml_tiuv_process_struct {
    uint32_t                     numUserRecording;
    listen_user_recording       **pUserRecordings;
} sml_tiuv_process_struct_t;

/* [SVA 10.0] [Multi-channel EPD] Used to create instance to support multi channel EPD
    1. this is not mandatory option, */
typedef struct sml_epd_init_cfg_struct {
    uint8_t numChannels = 1;
    uint8_t reserved_8b[7];
    uint32_t reserved[4];
} sml_epd_init_cfg_struct_t;


/* [SVA 10.1] [TFVA] Used to get estimated the size of User-Trained model
    1. So far, it could be used for 'get size' functionality
    2. Planning to be used for 'get model' functionality */
typedef struct sml_get_user_trained_model {
    uint8_t                 *inputModelData;     // split listen_model_type to be used to UDK-Usecase.
    uint32_t                 inputModelSize;
    keywordId_t              keywordId;
    userId_t                 userId;
    uint32_t                 numUserRecording;
    listen_user_recording  **pUserRecordings; // default is NULL for PDK-UV
    listen_model_type        outputModel;
    uint32_t                 reserved[16];      // to be used for new functionality support.
} sml_get_user_trained_model_t;

/* [SVA 10.1] [TFVA] Used to set Exemplar to model
    1. it requires to have input and output model
    2. Exemplar type could be positive and negative
    3. Keyword Spell is required */
typedef struct sml_tfva_enroll_sample {
    uint32_t                   isNegative; // positive or negative
    char                       exemplarSpell[MAX_STRING_LEN];
    listen_user_recording      userRecording;
    uint32_t                   reserved[8];   // reserved to support not implemented feature
} sml_tfva_enroll_sample_t;

typedef struct sml_get_tfva_kw_info {
    char *   keywordName;
    uint32_t keywordId;
    uint32_t numExemplars;
    uint32_t *exemplarType;
    char** exemplarName;
} sml_get_tfva_kw_info_t;

typedef struct sml_get_tfva_info {
    uint32_t                       numKeywords;
    sml_get_tfva_kw_info_t        *keywordInfo;
} sml_get_tfva_info_t;

typedef struct sml_enroll_tfva_exemplar_t {
    uint32_t                       keywordId = 0; // currently we support single KW usecase
    uint32_t                       numUserRecording;
    sml_tfva_enroll_sample_t      *pEnrollSamples;
    listen_model_type              outputModel;
    uint32_t                       reserved[16];      // to be used for new functionality support.
} sml_enroll_tfva_exemplar_t;

/* List of planned deprecated structures, since unused.
   [Notice] will be removed in formal SML 10
    1. sml_req_mem_struct_t
    2. sml_eai_model_req_mem_struct_t
    3. listen_data_type */
typedef struct sml_req_mem_struct {
    uint32_t required_mem_size;
    uint32_t reserved;
} sml_req_mem_struct_t;

typedef struct sml_eai_model_req_mem_struct {
    uint32_t required_mem_size;
    uint32_t reserved;
    uint8_t *buffer;
} sml_eai_model_req_mem_struct_t;

typedef struct {
    uint8_t *data;              /* block of memory containing binary data */
    uint32_t size;              /* size of memory allocated for binary data */
} listen_data_type;

/*============ List of Configurable Parameter structures =============
    1. listen_epd_params
    2. ada_params_t
    3. sml_pdk_params_t
    4. sml_udk_params_t
    5. sml_tiuv_params_t
====================================================================*/
// [SVA1] End Point Detection Parameters # size = 80
typedef struct {
    //state machine parameters
    float minSnrOnset;                  // The minimum snr of frame that speech segment starts
    float minSnrLeave;                  // The minimum snr of frame that speech segment ends
    float snrFloor;                     // The minimum snr value assumed in the end point detector
    float snrThresholds;                // The minimum snr value of speech to verify
    float forgettingFactorNoise;        // The forgetting factor used for noise estimation
    int32_t numFrameTransientFrame;         // the number of frames in the beginning that are used for noise estimate(valid only for online mode)
    float minEnergyFrameRatio;          // the number of frame are used for noise estimation = minenergyFrameRatio * #frames of input(valid only for batch mode)
    float minNoiseEnergy;

    //post processing parameters
    //Note:
    int32_t numMinFramesInPhrase;           // the minimum nubmer of samples for a speech phrase (targetted speech)
    int32_t numMinFramesInSpeech;           // [Unused] the minimum number of samples for a speech intereval
    int32_t numMaxFrameInSpeechGap;         // the maximum allowable number of samples for a speech gap
    int32_t numFramesInHead;                // the speech head
    int32_t numFramesInTail;                // the speech tail

    //feature
    int32_t preEmphasize;

    //corner case protection
    int32_t numMaxFrames;

    // for 1st stage EPD
    int32_t keyword_threshold;

    // # of audio channel
    uint8_t numChannels;

    // enable NNVAD, if it is contained to the model.
    uint8_t enableNnVad;

    int8_t reserved_8b[2];
    int32_t reserved[3];

} listen_epd_params;

typedef struct {
    uint8_t *pEPD;
    uint32_t indicator;
    uint32_t numChannels;
    uint32_t enableNnVad;
    uint32_t reserved[3];
    listen_model_type pModelData;
    listen_model_type pTempData;
    listen_epd_params epdParams;
} listen_epd_module;

// [SVA5] Audio Data Augmentation Parameters
typedef struct ada_params {
    /// Noise type
    //for PDK and UDK.So far there are 4 noise types which are car / music / party / radio
    // for example, noises = { 1, 1, 0, 1, 0, 0, 0, 0, 0, 0 }, then car/ music/ radio noises will be used to noise mixing.
    // if enable_car_noise = 1; then noises[0] = 1;
    // if enable_music_noise = 1; then noises[1] = 1;
    // if enable_party_noise = 1; then noises[2] = 1;
    // if enable_radio_noise = 1; then noises[3] = 1;
    bool noises[NUM_MAX_SETTING] = { 0, };

    /// SNR settings
    // number of snrs settings in num_snrs
    // index is same order as noises variable . If snr[0] for car noise is {6, 12}, then num_snrs[0] = 2;
    int32_t numSnrs[NUM_MAX_SETTING] = { 0, };
    int32_t snr[NUM_MAX_SETTING][NUM_MAX_SETTING] = { {0, }, };

    /// Number of Clean repetition.
    //Proportion of clean sample after noise mixing
    uint32_t numCleanRepeation = 0;

    /// Effects.
    // pitch
    bool enablePitch = false;

    // tempo
    bool enableTempo = false;

    // level
    bool enableLevel = false; // give level variation based on input audio level;

    // reverb
    bool enableReverb = false;

    // noise mixing option for VoP2. we support only exising noise type in SML.
    // noise order is [car, music, party, radio] from 0 to 3.
    uint32_t noiseTypeForVoP = 2; //default is 2 which is party
    float noiseSnrForVoP = 6.0; // default is 6.0

    // reserved variable for future updates such like external noise
    uint32_t reserved[20] = { 0, };
} ada_params_t;

// [SVA5] PDK-UV enrollment parameters
typedef struct sml_pdk_params {
    /// Number of guard frames;
    // For each individual sound model such like GMM - User / Vop2 / RNN and DNN - UV during user model training
    // Guard frames for estimated start-end indices from EPD;
    // [estimated start index of EPD - numGuardFramesEPD: estimated end index of EPD + numGuardFramesEPD]
    uint32_t numGuardFramesForEPD = 30;
    // Do 1st Stage SVA EPD processing to get more precise start-end indices after SML EPD.
    // For 3.0/4.0 sound model, we will use GMMSVA's start-end indices.
    // For 5.0 sound model, we will use PDK5 XS.
    uint32_t enableFstageEpd = false;
    // Guard frames for estimated start-end indices from 1st Stage
    // [estimated start index of 1st Stage - numGuardFramesFStageEPD: estimated end index of 1st Stage + numGuardFramesFStageEPD]
    uint32_t numGuardFramesForFStageEPD = 30;

    /// check sample is front/end-chopped or not.
    // if estimated 'start index from 1st stage' < 10ms * choppingFrameThreshold; then API suspected input is front-chopped.
    // if estimated '# of frmaes - end index from 1st stage' < 10ms * choppingFrameThreshold; then API suspected input is end-chopped.
    uint32_t checkChopped = false;
    uint32_t choppingFrameThreshold = 8;

    /// snr threshold for noisy samples for ADA.
    // if you have a plan to add noisy samples for user model training.
    // it is better to increase EPD snr threshold to 11.0 ~13.0.
    float snrThresholdForNoisySamples = 6.0;

    // PCM normalization for only VoP3.
    // For SM3/4, it will be always false even we set true.
    uint32_t doPcmNormalization = false;

    // Epd params for verifyUserRecording API and createPDKModel API.
    listen_epd_params epdParams;

    // Audio Data Augmentation for PDK model training.
    uint32_t enableAda = false;
    /// number of clean samples, which are mixed with all enable case in ADA
    // maximum enrollment sample is 11.
    /// noisy recordings are mixed with limited case such like pitch/tempo/level/reverb.
    // nNoisyRecordings = 11 - nCleanRecordings; default = 6;
    uint32_t nCleanRecordings = 5;
    ada_params_t adaParam;

    /// check sample is too many clipped or not
    uint32_t checkClipped = false;
    uint32_t nClippingThreshold = 160; // 10ms, but not consecutive
    float clippingRatioThreshold = 0.004; // 0.4% of filtered sample.

    // enable zero paddings for PDK XS to get reliable result.
    // run PDK XS with 180 (unit 10ms) zero frames first, then processing actual input.
    uint32_t enableZeroProcessingForPdkXS = true;
    uint32_t nZerosPaddingFrames = 180;

    // for UV 72
    int32_t bEnableEPDForUv72 = true;

    // minimum required score to be considered as KW
    // otherwise it will be considered as no KW signal.
    int32_t minStg1KwThreshold = 15;

    // minimum required audio level to be used for enrollment
    float minAudioLevel = -60.0f;

    // Abnormal checking threshold (related to GMMSVA)
    // 0 means, accept all samples
    // 1 means, reject all samples.
    float abnormalCheckingThreshold = 0.5f;

    // enable 2nd stage PDK for quality checking
    // use epd params keyword threshold again.
    bool bEnableStage2Pdk = false;

    // if isStereo set to 1, then input is considered as 2 channel stereo (interleaved)
    bool bIsStereo = false;

    // keep stage1 internal model
    bool bKeepXsArmModel = false;

    // for enrollment in quality checking
    bool bEnableEnrollmentInQualityChecking = false;

    // pdk stage2 keyword threshold
    uint8_t stage2KwThreshold = 75;

    // uv stage2 consistency checking threshold
    int8_t stage2UvThreshold = 50;

    // enable TFVA enrollment
    // true ; enroll user's voice to model.
    // false ; use default template
    uint8_t bEnableTfvaEnrollment = true;

    // reserved memory
    uint8_t reserved_8b[5] = {0, };
    uint32_t reserved[12] = { 0, };
} sml_pdk_params_t;

// [SVA5] UDK-UV enrollment parameters
typedef struct sml_udk_params {
    // Number of guard frames;
    // For 1st Stage UDK-UV, it is better to use tightly segmented vectors.
    // For 2nd Stage UV, it is better to have tolerance before/after keywords.
    uint32_t numGuardFramesForFstageUV = 0;
    uint32_t numGuradFramesForSstageUV = 30;
    // Minimum phoneme length, if length(phoneme network) < min_phoneme_length, then failed to model language sequence.
    uint32_t minPhonemeLength = 3;
    // Maximum phoneme length, if length(phoneme network) > max_phoneme_length, then failed to model language sequence.
    uint32_t maxPhonemeLength = 45;

    // PCM normalization for VoP3.
    // For SM3/4, it will be always false even we set true.
    uint32_t doPcmNormalization = false;

    // Epd params for checkUserRecording, getUDKModelSize and createUDKModel API.
    listen_epd_params epdParams;

    // Audio Data Augmentation for KW part of UDK model training
    uint32_t enableAdaForKW = false;
    ada_params_t adaParamForKW;

    // Audio Data Augmentation for UV part of UDK model training
    uint32_t enableAdaForUser = false;
    ada_params_t adaParamForUser;

    // for UDK 7.0
    uint32_t numPreGuardFramesForSstageUDK = 30;
    uint32_t numPostGuardFramesForSstageUDK = 70;
    char textInput[MAX_STRING_LEN] = { 0, }; // MAX_STRING_LEN = 200

    // for UV 72
    int32_t bEnableEPDForUv72 = true;

    // for UDK7.0 audio quality checking
    int32_t qualityCheckingThresholdForSstageUDK = 30;

    // for udk 7.0 text quality checking
    int32_t textQualityResult = 0;

    // Abnormal checking threshold (related to GMMSVA)
    // 0 means, accept all samples
    // 1 means, reject all samples.
    float abnormalCheckingThreshold = 0.8f;

    // [SVA10] add missing configurable parameters
    bool bEnableUdk7InputSegment = false;

    uint8_t reserved_8b[7] = {0, };

    uint32_t vadThresholdQ20 = 838860;
    uint32_t reserved[13] = { 0, };
} sml_udk_params_t;

// [SVA9.2] TI-UV enrollment parameters
typedef struct sml_tiuv_params {
    uint32_t maxAudioFrames = 3000;
    uint32_t numPreGuardFrames = 15; // 150ms
    uint32_t numPostGuardFrames = 15; // 150ms
    uint32_t segmentOverlapFrames = 0;
    uint32_t minSpeechFrames = 10;
    int32_t  vadThresholdQ20 = 838860;
    int32_t  vadNumHangoverFrames = 70;
    uint32_t onlineMode = 0;
    float snrThreshold = 12.0f;
    float rmsThreshold = -50.0f;
    uint32_t reserved[10] = {0, };
} sml_tiuv_params_t;

// [SVA10.1] TFVA parameters
typedef struct sml_tfva_params {
    uint32_t minSpeechFrames = 10;
    float    snrThreshold = 6.0;
    uint32_t numGuardFrames = 15; // 150ms
    int32_t  vadThresholdQ20 = 838860; // 0.8
    int32_t  vadNumHangoverFrames = 70; // 700ms
    uint32_t reserved[11] = {0, };
} sml_tfva_params_t;

// [SML 10.2] for BIE
typedef enum _sml_bie_status_enum {
    kBieSuccess = 0,
    kBieFail = 100,
    kBieInvalidParam = 101,
    kBieNullRef = 102,
    kBieWrongSize = 103,
    kBieWrongModel = 104,
    kBieWrongData = 105,
    kBieWrongModelAndIndicator = 106,
    kBieUserNotFound = 107,
    kBieUserKwPairNotActive = 108,
    kBieSMVersionUnsupported = 109,
    kBieMaxKeywordsExceeded = 110,
    kBieMaxUsersExceeded = 111,
    kBieBaseDbFileNotExist = 112,
    kBieDbFileCannotCreate = 113,
    kBieDbFileNotExist = 114,
    kBieUnsupportedSelectionCriteria = 115,
    kBieErrorCodeSmlUnMapped = 116,
    kBieErrorCodeUnMapped = 117,
    kBieInvalidTimestamp = 118,  // timestamp is out of order (new sample older than newest stored)
} sml_bie_status_enum;

typedef struct sml_bie_config {
    listen_model_type* sml_udm_model_inp_ptr;
    char* db_path;
    int32_t reserved[4];
} sml_bie_config_t;

typedef struct sml_bie_memory_config {
    uint32_t lib_static_mem_size;
    uint32_t lib_scratch_mem_size;
    uint32_t lib_stack_mem_size;
    uint32_t reserved;
} sml_bie_memory_config_t;

typedef struct sml_bie_lib_version {
    uint64_t sml_bie_lib_version;
    uint64_t sml_bie_db_lib_version;
    uint64_t sml_lib_version;
    uint64_t reserved;
} sml_bie_lib_version_t;

typedef enum _SML_BIE_INPUT_DATA_TYPE {
    SML_BIE_INPUT_DATA_TYPE_ID_NONE = 0,
    SML_BIE_INPUT_DATA_TYPE_ID_ENROLLMENT = 1,
    SML_BIE_INPUT_DATA_TYPE_ID_TARGET = 2,
} SML_BIE_INPUT_DATA_TYPE;

typedef struct sml_bie_recording {
    int16_t* data;              /* Stage2 PDK buffer Audio samples (in Raw PCM format: 16kHz, 16bit, mono ) */
    uint32_t n_samples;         /* number of audio samples */
    uint32_t sample_timestamp_in_epoch; /* in seconds */
    int32_t reserved[4];
} sml_bie_recording_t;

typedef struct sml_bie_data_and_qual_check_inp_cfg {
    sml_bie_recording_t* recordings_ptr[SML_BIE_MAX_INPUT_RECORDINGS_SIZE];
    uint32_t num_recordings;
    uint32_t timestamp_in_epoch; /* in seconds */
    int32_t reserved[8];
} sml_bie_data_and_qual_check_inp_cfg_t;

// [SML 10.3] BIE quality check flags � bit set means that check FAILED
#define SML_BIE_QUAL_FLAG_CLIP_FAIL     (1u << 0)  // clipping check failed
#define SML_BIE_QUAL_FLAG_RMS_FAIL      (1u << 1)  // RMS out of range
#define SML_BIE_QUAL_FLAG_PDK_FAIL      (1u << 2)  // PDK KW not detected
#define SML_BIE_QUAL_FLAG_SNR_FAIL      (1u << 3)  // SNR below threshold
#define SML_BIE_QUAL_FLAG_UV_GRAY       (1u << 4)  // UV score in gray zone
#define SML_BIE_QUAL_FLAG_UV_INVALID    (1u << 5)  // UV score invalid (<-100)
#define SML_BIE_QUAL_FLAG_TIMESTAMP_FAIL  (1u << 6)  // timestamp out of order

typedef struct sml_bie_qual_check_output_info {
    int32_t is_store_sample_in_db;
    int32_t is_sample_positive;
    int32_t is_sample_negative; // for future
    float snr;
    float rms;                 // [SML 10.3] speech RMS in dB
    int16_t pdk_score;         // [SML 10.3] PDK 2nd-stage confidence score [0,100]
    int16_t reserved16;        // [SML 10.3] reserved for future int16_t field
    int32_t uv_score;          // [SML 10.3] UV score; INT32_MIN if UV not run
    uint32_t qual_check_flags; // [SML 10.3] bitmask: bit set = that check failed (SML_BIE_QUAL_FLAG_*)
    int32_t reserved[6];       // [SML 10.3] was reserved[10], 4 slots consumed above
} sml_bie_qual_check_output_info_t;

typedef struct sml_bie_check_and_store_sample_in_db_output {
    uint32_t stored_sample_data_type;      // based on SML_BIE_INPUT_DATA_TYPE
    int32_t is_sample_stored_in_db;
    uint32_t sample_timestamp_in_epoch;    // sml_bie_recording_t based
    uint32_t sample_timestamp_in_mmddyyyy; // sml_bie_recording_t based
    uint32_t sample_timestamp_in_hhmmss;   // sml_bie_recording_t based
    int32_t reserved[9];
    sml_bie_qual_check_output_info_t qual_check_output;
} sml_bie_check_and_store_sample_in_db_output_t;

typedef struct sml_bie_db_info_out {
    uint32_t n_total;
    uint32_t n_ini_enrolls;
    uint32_t n_positive;
    uint32_t n_negative;
    uint32_t n_pre_negative;
    uint32_t n_bie_run;

    int32_t db_samples_timespan_in_days; // newest - oldest
    int32_t db_samples_timespan_in_days_since_last_enrollment; // newest - enroll

    int32_t n_positive_above_high_snr_thresh;
    int32_t n_positive_btw_medium_high_snr_thresh;
    int32_t n_positive_btw_low_medium_snr_thresh;
    int32_t n_positive_below_low_snr_thresh;

    uint32_t n_positive_samples_in_each_day_arr[SML_BIE_MAX_DAYS_2_GET_DB_SAMPLES_INFO]; // ordered in latest to oldest
    int32_t n_positive_samples_in_each_day_arr_size; // number of elements filled in the vector

    int32_t reserved[9];
} sml_bie_db_info_out_t;

typedef struct sml_bie_params {
    // if bIsStereo4Enrolls set to true, then input is considered as 2 channel stereo (interleaved)
    bool bIsStereo4Enrolls = false;
    bool bIsStereo4Detections = false;

    //======== Quality check & Data collection related(booleans) ========
    bool bEnableStage2Pdk = true;
    bool isPdkKwBufferBasedOnPrePostExtraTol = true;
    bool isEnablePdkStg2ScoresCheck = true;
    bool isSnrCompuationPdkBased = false;
    bool isSnrComputationBasic = true;
    bool isEnableSignalRmsCheck = true;
    // 8b - total 8b

    //======== Samples Selection Criteria related (booleans) ========
    bool isIncludeInitialEnrolls = true;
    bool isFixedUvThresholdOffset = true;

    // Not used currently (maybe in future)
    bool isIgnorePositiveUvThresholdOffset = true;
    bool isIncludePreviousBieSelectedEnrolls = false;
    bool isTrackContUvScoresLow = false;
    // When isTrackContUvScoresLow is true
    bool isAllowSelectNewEnrollsFromContUvScoresLow = false; // ignore the uv scores check during selection
    bool isIgnorePositiveUvThreshOffset4ContUvScoresLow = true;
    bool isResetDbAfterBieUpdate = false;
    bool enableZeroPaddingForPdk2ndStg = true;
    uint8_t reserved_8b[3] = { 0, };
    // 12b - total 20b

    //======== Quality check & Data collection related ========
    uint32_t preTol4stg2KwBufferIn10Ms = 48; // 48
    uint32_t postTol4stg2KwBufferIn10Ms = 36;
    uint32_t extraData4stg2KwBufferIn10Ms = 15;

    // Not used currently (maybe in future)
    int32_t pdkKwStartOffsetInMsec = 100; // offset is before the start ind
    int32_t pdkKwEndOffsetInMsec = 100; // offset is after the end ind

    // Not used currently (maybe in future)
    int32_t noiseSamplesOffsetAtAudioStartInMsec = 0; // for some devices, the initial audio might be 0's or unreliable
    int32_t noiseDuration2Consider4BasicSnrInMsec = 100; // consider at start and end for for basic snr computation

    int32_t speechStartOffsetInMsec = 100;

    // Not used currently (maybe in future)
    float snrThreshold4Stage2Pdk = 6.0f;
    float minAudioLevel4Stage2Pdk = -60.0f;
    int32_t pdkStg2Thresh4Collection = 75;

    float snrThreshInDb4Collection = 12.0f;
    float signalRmsThreshInDb4Collection = 70.0f;
    // minimum required audio level to be used with basic (not pdk based)
    float minAudioLevel4Collection = -60.0f;
    int32_t uvStage2Thresh4NegativeLabel = 10;
    int32_t uvStg2Thresh4Collection = 30;
    // 16*4b - total 84b

    //======== Samples Selection Criteria related ========
    uint32_t numInitialEnrolls2Include = 3;
    uint32_t totalNumEnrolls2Select4Bie = 5; // 2 new enrolls
    int32_t selectionCrieriaNum = 1;

    int32_t pdkStg2Thresh4Selection = 75;
    float snrThreshHighInDb = 12.0f;
    float snrThreshMediumInDb = 12.0f;
    float snrThreshLowInDb = 12.0f;
    float signalRmsThreshLowInDb = 70.0f;
    float signalRmsThreshMediumInDb = 70.0f;
    float signalRmsThreshHighInDb = 70.0f;
    int32_t uvStg2ThreshHigh = 30;
    int32_t uvStg2ThreshMedium = 30;
    int32_t uvStg2ThreshLow = 30;
    uint32_t minGapReqBetweenSelectedSamplesIndays = 0;

    int32_t fixedUvThresholdOffset = 0;
    int32_t minTimeSpanInDays2Consider4Bie = 0; // newest - oldest sample timestamp difference
    // Not used currently (maybe in future)
    float iarTuning4ThresholdAdjustment = 10.0f; // i.e., 10%  // when isFixedUvThresholdOffset = 0, needs pre-negative stored data in db
    // 17*4b - total 152b

    //======== Some previously used for EPD, SNR, PDK based ========
    uint32_t numGuardFramesForEPD = 30;
    uint32_t enableFstageEpd = false;
    uint32_t numGuardFramesForFStageEPD = 30;

    uint32_t checkChopped = false;
    uint32_t choppingFrameThreshold = 8;
    listen_epd_params epdParams;

    uint32_t checkClipped = true;
    uint32_t nClippingThreshold = 160; // 10ms, but not consecutive
    float clippingRatioThreshold = 0.004; // 0.4% of filtered sample.
    uint32_t enableZeroProcessingForPdkXS = false;
    uint32_t nZerosPaddingFrames = 180;
    uint32_t nZeroPad10msFrames4Pdk2ndStg = 30;
    // 31*4b - total 276b

    //========  reserved memory ========
    uint32_t reserved[39] = { 0, };
    // 39*4b - total 432b

} sml_bie_params_t;

typedef struct sml_bie_check_status_ready {
    uint32_t timestamp_in_epoch; // in seconds (input)
    int32_t is_ready;
    uint32_t debug_var;
    int32_t reserved[6];
} sml_bie_check_status_ready_t;

typedef struct sml_bie_size_4_bie_updated_model {
    uint32_t model_size; // size of memory to be allocated for updated BIE Model data
    int32_t reserved[3];
} sml_bie_size_4_bie_updated_model_t;

typedef struct sml_bie_generate_updated_model_inp_cfg {
    listen_model_type* bie_updated_udm_model_ptr; // ptr where updated udm model will be stored in memory, so the memory is allocated using size from sml_bie_size_4_bie_updated_model_t
                                                  // using the process API with SML_BIE_CONFIG_ID_RUN_BIE
    uint32_t timestamp_in_epoch; // in seconds
    int32_t reserved[3];
} sml_bie_generate_updated_model_inp_cfg_t;

typedef struct sml_bie_generate_updated_model_out {
    int32_t is_bie_udm_model_generated;
    int32_t debug_var;
    uint32_t pos_selected_timestamp_in_epoch_arr[SML_BIE_N_MAX_POSITIVE_SELECTED];
    int32_t pos_selected_timestamp_in_epoch_arr_filled_size;
    int32_t reserved[10];
} sml_bie_generate_updated_model_out_t;

typedef struct sml_bie_size_4_restore_ini_model {
    uint32_t model_size; // size of memory to be allocated for restoring initial enrolled model data
    int32_t reserved[3];
} sml_bie_size_4_restore_ini_model_t;

typedef struct sml_bie_restore_ini_model_inp_cfg {
    listen_model_type* bie_restored_ini_udm_model_ptr; // ptr where restored udm model will be stored in memory, so the memory is allocated using size from sml_bie_size_4_restore_ini_model_t
                                                  // using the process API with SML_BIE_CONFIG_ID_RESTORE_INITIAL_ENROLL_MODEL
    uint32_t timestamp_in_epoch; // in seconds
    int32_t reserved[3];
} sml_bie_restore_ini_model_inp_cfg_t;

typedef struct sml_bie_restore_ini_model_out {
    int32_t is_restored_initial_udm_model;
    int32_t reserved[3];
} sml_bie_restore_ini_model_out_t;

typedef enum _SML_BIE_CONFIG_STRUCTURE_ID {
    SML_BIE_CONFIG_ID_VERSION = 1000,

    SML_BIE_CONFIG_ID_CONFIG = 1001,
    SML_BIE_CONFIG_ID_REQ_MEM_INFO = 1002,
    SML_BIE_CONFIG_ID_INIT = 1003,
    SML_BIE_CONFIG_ID_SET_PARAMS = 1004,

    SML_BIE_CONFIG_ID_STORE_INITIAL_ENROLL_SAMPLES_2_DB = 1005,
    SML_BIE_CONFIG_ID_QUAL_CHECK_AND_STORE_DETECTION_SAMPLE_2_DB = 1006,

    SML_BIE_CONFIG_ID_DB_INFO = 1007,
    SML_BIE_CONFIG_ID_CHECK_BIE_STATUS_READY = 1008,

    SML_BIE_CONFIG_ID_GET_BIE_UPDATED_MODEL_SIZE = 1009,
    SML_BIE_CONFIG_ID_RUN_BIE = 1010,
    SML_BIE_CONFIG_ID_RESTORE_INITIAL_ENROLL_MODEL_GET_SIZE = 1011,
    SML_BIE_CONFIG_ID_RESTORE_INITIAL_ENROLL_MODEL = 1012,

    SML_BIE_CONFIG_ID_DB_RESET = 1013,
    SML_BIE_CONFIG_ID_RELEASE = 1014,
    SML_BIE_CONFIG_ID_REINIT = 1015, // To reinit with updated udm model
    SML_BIE_CONFIG_ID_DELETE_DB = 1016,
    SML_BIE_CONFIG_ID_RESTORE_INITIAL_ENROLL_MODEL_AND_DELETE_DB = 1017,
    SML_BIE_CONFIG_ID_DB_RESET_EXCEPT_INITIAL_ENROLLS = 1018,
} SML_BIE_CONFIG_STRUCTURE_ID;

// List of APIs
//
/*
*   Notes:
*       1. The client code that calls getKeywordPhrases(), getUserNames() must allocate DstStr as [MAX_STRING_LEN]
*       2. The client code that calls getUserKeywordModelSize(), createUserDefinedKeywordModel(),
*           createUserKeywordModel() should assign meaningful string for keywordId or userId, empty string is not recommended.
*       3. verifyUserRecording() should be called before calling createUserKeywordModel(). If pConfidenceLevel returned
*           in verifyUserRecording() is below a CONFIDENCE_THRESHOLD value, the recording should be rejected and not used
*           to a create user model. The client code should decide the CONFIDENCE_THRESHOLD value, a recommended value range for
*           CONFIDENCE_THRESHOLD is 60~70.
*
*/

    /*
    * findKeywordEndPosition
    *
    * Returns the keyword end position of user recordings from the keyword model
    * the keyword model finds the keyword end position by using keyword end finding algorithm inside SVA
    *
    * Param [in]  pKeywordModel - pointer to keyword model data which will be used to find keyword end
    * Param [in]  keywordId - null terminated string contains keyword phrase string
    * Param [in]  pUserRecording - a single recording of user speaking keyword
                                   other speech such as following command may follows
    * Param [out] pKendPosition - returns keyword end position from the start of user recording in number of samples
    *
    * Return - status
    *       kBadParam - When any input pointer (except pEpdParameter) is NULL
    *       kKeywordNotFound - When keywordId not exist in the model
    *       kSMVersionUnsupported - When pKeywordModel is not 2.0 model
    */
DllFunc listen_status_enum CDECLARE findKeywordEndPosition(
                listen_model_type           *pKeywordModel,
                keywordId_t                 keywordId,
                listen_user_recording       *pUserRecording,
                uint32_t                    *pKendPosition);

    /*
    * verifyUserRecording
    *
    * Returns the confidence level ( 0 ~ 100 ) that user recording matches keyword
    * User data is to be appended for a specific keyword in the model
    * // will be updated or removed
    * if input is SM 3.0 which combiend with GMM and other sound models,
    * then parsing to GMM model and run same procedure.
    *
    * Param [in]  pKeywordModel - pointer to user-independent keyword model data
    * Param [in]  keywordId - null terminated string contains keyword phrase string
    * Param [in]  listen_epd_params - epd parameter
                                      if null is passing, default epd parameter will be used internally
    * Param [in]  pUserRecording - a single recording of user speaking keyword
    * Param [out] pConfidenceLevel - returns confidence level returned by keyword detection
    *
    * Return - status
    *       kBadParam - When any input pointer (except pEpdParameter) is NULL
    *       kKeywordNotFound - When keywordId not exist in the model
    *       kSMVersionUnsupported - When pKeywordModel is not 2.0 (have to contain GMM) model
    *       kLowSnr - When user recording is too noisy
    *       kNoSignal - When user recording is non-speech
    */

DllFunc listen_status_enum CDECLARE verifyUserRecording(
        listen_model_type           *pKeywordModel,
        keywordId_t                 keywordId, // add for SVA 2.0
        listen_epd_params           *pEpdParameter,
        listen_user_recording       *pUserRecording,
        int16_t                     *pConfidenceLevel);

/*
* verifyUserRecordingExt
*
* Returns the confidence level ( 0 ~ 100 ) that user recording matches keyword
* User data is to be appended for a specific keyword in the model
* // will be updated or removed
* if input is SM 3.0 which combiend with GMM and other sound models,
* then parsing to GMM model and run same procedure.
*
* Param [in]  pKeywordModel - pointer to user-independent keyword model data
* Param [in]  keywordId - null terminated string contains keyword phrase string
* Param [in]  listen_epd_params - epd parameter
if null is passing, default epd parameter will be used internally
* Param [in]  pUserRecording - a single recording of user speaking keyword
* Param [in]  isNoisySample - if sample is noisy one, which is latter number of 'N' clean smaple, default is 0.
* Param [out] pConfidenceLevel - returns confidence level returned by keyword detection
*
* Return - status
*       kBadParam - When any input pointer (except pEpdParameter) is NULL
*       kKeywordNotFound - When keywordId not exist in the model
*       kSMVersionUnsupported - When pKeywordModel is not 2.0 (have to contain GMM) model
*       kLowSnr - When user recording is too noisy
*       kNoSignal - When user recording is non-speech
*/

DllFunc listen_status_enum CDECLARE verifyUserRecordingExt(
    listen_model_type           *pKeywordModel,
    keywordId_t                 keywordId, // add for SVA1.5
    listen_epd_params           *pEpdParameter,
    listen_user_recording       *pUserRecording,
    uint32_t                    isNoisySample,
    qualityCheckResult_t        *pQualityCheckResult);

    /*
    * checkUserRecording
    *
    * Returns the status of user recordings that if user recording has problem with SNR(Signal Noise Ratio) and length
    *
    * Param [in]  pLanguageModel - pointer to language model
    * Param [in]  pEpdParameter - pointer to EPD parameters
    *                            Default parameter will be used if eEpdParameter is NULL
    * Param [in]  pUserRecording - User recording that is going to be tested
    * Param [out]  pOutSnr - SNR of user recording
    * Param [in]  maxPhonemeLength (optional parameter) - maximum phoneme length allowed for each user recording
    *                                                   - It is optional parameter, whose default value is 0.
    *
    * Return - status
    *       kBadParam - When any input pointer (except pEpdParameter) is NULL
    *         kLowSnr   - When user recording is too noisy
    *         kNoSignal - When user recording is non-speech
    *       kRecordingTooShort - When user recording is too short
    */
DllFunc listen_status_enum CDECLARE checkUserRecording(
        listen_language_model_type  *pLanguageModel,
        listen_epd_params           *pEpdParameter,
        listen_user_recording       *pUserRecording,
        float                       *pOutSnr,
        uint32_t                    maxPhonemeLength = 0);

    /*
    * checkRecordingsQuality
    *
    * Returns the status of the last user recording in recording array that
    * if user recording has problem with SNR(Signal Noise Ratio) and length
    * Check the consistency of the input recordings if numUserRecording > 1
    *
    * Param [in]  pLanguageModel - pointer to language model
    * Param [in]  pEpdParameter - pointer to EPD parameters
    *                            Default parameter will be used if eEpdParameter is NULL
    * Param [in]  numUserRecording - number of input recordings
    * Param [in]  pUserRecordings - User recordings those are going to be tested
    * Param [out]  pOutSnr - SNR of user recording
    *
    * Return - status
    *       kBadParam - When any input pointer (except pEpdParameter) is NULL
    *         kLowSnr   - When user recording is too noisy
    *         kNoSignal - When user recording is non-speech
    *       kRecordingTooShort - When user recording is too short
    */

DllFunc listen_status_enum CDECLARE checkRecordingsQuality(
        listen_language_model_type  *pLanguageModel,
        listen_epd_params           *pEpdParameter,
        uint32_t                     numUserRecording,
        listen_user_recording       *pUserRecordings[],
        float                       *pOutSnr);

    /*
    * tuneUserDefinedKeywordModelThreshold
    *
    * This function tunes threshold of user defined keyword.
    *
    * This function can be used when programmer want to make testing stage after training stage of user defined keyword
    * even though threshold of user defined keyword is automatically tunned when create user defined keyword,
    * this function can be useful when tune more threshold of user defined keyword
    *
    * Param [in]  pUserDefinedKeyword - pointer to user defined keyword
    * Param [in]  keywordId - keyword spell
    * Param [in]  pUserRecording - user recording from testing stage
    * Param [out]  pOutputUserDefinedKeyword - tunned user defined keyword
    *
    * Return - listen_status_enum
    * Return - status
    *       kBadParam - When any input pointer is NULL, or pUserDefinedKeyword is not UDK
    *       kKeywordNotFound - When keywordId not exist in the model
    */
DllFunc listen_status_enum CDECLARE tuneUserDefinedKeywordModelThreshold(
        listen_model_type           *pUserDefinedKeyword,
        keywordId_t                 keywordId,
        listen_user_recording       *pUserRecording,
        listen_model_type           *pOutputUserDefinedKeyword);

    /*
    * getUserDefinedKeywordSize
    *
    * Get the size required to hold user defined keyword model that extends given keyword model
    * with give user data
    *
    * Param [in]  pUserDefinedKeyword - pointer to previous user defined keyword
                                        if pUserDefinedKeyword is NULL, this will create new user defined keyword model
                                        if pUserDefinedKeyword is not NULL, this will train incrementally ( not supported now )

    * Param [in]  keywordId - keyword spell of user defined keyword
    * Param [in]  userId - user spell of user defined keyword
    * Param [in]  pEpdParameter - epd parameter which is used for chopping user recording.
                                   if eEpdParameter is NULL, default parameter will be used
    * Param [in]  numUserRecording - number of user recording
    * Param [in]  pUserRecordings[] -  multiple recording of user speaking keyword
    * Param [in]  pLanguageModel - language model
    * Param [out]  pOutputSize - pointer to where output model size will be written
    *
    * Return - listen_status_enum
    * Return - status
    *       kBadParam - When any input pointer (except pUserDefinedKeyword, pEpdParameter) is NULL, or pLanguageModel is fake
    *       kNoSignal - When user recording is non-speech
    */
DllFunc listen_status_enum CDECLARE getUserDefinedKeywordSize(
        listen_model_type           *pUserDefinedKeyword,
        keywordId_t                 keywordId,
        userId_t                    userId,
        listen_epd_params           *pEpdParameter,
        uint32_t                    numUserRecording,
        listen_user_recording       *pUserRecordings[],
        listen_language_model_type  *pLanguageModel,
        uint32_t                    *pOutputSize);

/*Added to get the size of LanguageModel + AcousticModel + ThresholdModel
* Get the size of language model, acoustic model, and threshold model
* to compute the size of merged model
* Param [in] language_model - language model for GMM UDK creation
* Param [in] acoustic_model - acoustic model for RNN UDK creation
* Param [in] threshold_model - threshold model for RNN UDK creation
* Param [out] nMergedModelSize - size of the merged model
*/
DllFunc listen_status_enum CDECLARE getMergedLanguageModelSize(
                                                                uint32_t nModels,
                                                                listen_single_language_model_type *pModels[],
                                                                uint32_t *pMergedModelSize);

/*Added to create MergedModel
* from LanguageModel, AcousticModel, and ThresholdModel
* Param [in] language_model - language model for GMM UDK creation
* Param [in] acoustic_model - acoustic model for RNN UDK creation
* Param [in] threshold_model - threshold model for RNN UDK creation
* Param [out] pMergedModel - Merged language acoustic threshold model
*/
DllFunc listen_status_enum CDECLARE mergeLanguageModel(
                                                        uint32_t nModels,
                                                        listen_single_language_model_type *pModels[],
                                                        listen_language_model_type *pMergedModel);

/*Added for parsing language model, acoustic model, and threshold model from the input merged_language_acoustic_threshold model
* Param [in] pMergedModel - input model contains language model, acoustic model, and threshold model
* Param [out] language_model - language model (used for GMM UDK)
* Param [out] acoustic_model - acoustic model (used for RNN UDK)
* Param [out] threshold_model - threshold model (used for RNN UDK)
*/
DllFunc listen_status_enum CDECLARE getParsedLanguageModelSizes(
                                                                listen_language_model_type *pMergedModel,
                                                                uint32_t model_type,
                                                                uint32_t *pModelSize);

/*Added to get individual language model sizes
* Param [in] pMergedModel - merged_language_acoustic_threshold_model
* Param [out]  LanguageModelsize - language model size
* Param [out]  AcousticModelsize - acoustic model size
* Param [out]  ThresholdModelsize - threshold model size
*/
DllFunc listen_status_enum CDECLARE parseMergedLanguageModel(
                                                            listen_language_model_type *pMergedModel,
                                                            uint32_t                          nModels,
                                                            listen_single_language_model_type *pModels[]);
   /* createUserDefinedKeywordModel
    *
    * Description : Create User Defined Keyword Model
    *
    * Param [in]  pUserDefinedKeyword - pointer to previous user defined keyword
                                        if pUserDefinedKeyword is NULL, this will create new user defined keyword model
                                        if pUserDefinedKeyword is not NULL, this will train incrementally ( not supported now )

    * Param [in]  keywordId - keyword spell of user defined keyword
    * Param [in]  userId - user spell of user defined keyword
    * Param [in]  pEpdParameter - epd parameter which is used for chopping user recording.
                                   if eEpdParameter is NULL, default parameter will be used
    * Param [in]  numUserRecording - number of user recording
    * Param [in]  pUserRecordings[] - multiple recording of user speaking keyword
    * Param [in]  pMergedModel - can contain only GMM UDK language model or GMM UDK language model + RNN UDK models( acoustic + thtreshold models)
    * Param [out] pOutputUserDefinedKeyword - pointer to where output model will be written
    * Param [out] pMatchingScore - pointer to matching score
    *
    * Return - listen_status_enum
    * Return - status
    *       kBadParam - When any input pointer (except pUserDefinedKeyword, pEpdParameter) is NULL, or pLanguageModel is fake
    *       kNoSignal - When user recording is non-speech
    *       kCannotCreateUserUDK - When creation process fails somewhere
    *       kOutputArrayTooSmall - When output size is smaller than actual udk model size
    */
DllFunc listen_status_enum CDECLARE createUserDefinedKeywordModel(
        listen_model_type           *pUserDefinedKeyword,
        keywordId_t                 keywordId,
        userId_t                    userId,
        listen_epd_params           *pEpdParameter,
        uint32_t                     numUserRecording,
        listen_user_recording       *pUserRecordings[],
        listen_language_model_type *pLanguageModel,
        listen_model_type           *pOutputUserDefinedKeyword,
        int16_t                     *pMatchingScore);

    /*
    * getStrippedUserKeywordModelSize
    *
    * Return stripped model size
    *
    * Param[in] pModel - pointer to (user)keyword model data
    * Param[out] nStrippedModelSize - return model size of stripped model
    *
    * Return - status
    *           kBadParam - When any input pointer is NULL
    *           kSMVersionUnsupported - When pModel is not 2.0 model
    *
    */
DllFunc listen_status_enum CDECLARE getStrippedUserKeywordModelSize(
        listen_model_type           *pModel,
        uint32_t                    *nStrippedModelSize);

    /*
    * stripUserKeywordModel
    *
    * Return stripped model
    *
    * Param[in] pModel - pointer to (user)keyword model data
    * Param[out] pStrippedModel - pointer to stripped model data
    *
    * Return - status
    *           kBadParam - When any input pointer is NULL
    *           kSMVersionUnsupported - When pModel is not 2.0 model
    *
    */
DllFunc listen_status_enum CDECLARE stripUserKeywordModel(
        listen_model_type           *pModel,
        listen_model_type           *pStrippedModel);

    /*
    * getUserKeywordModelSize
    *
    * Get the size required to hold user-keyword model that extends given keyword model
    * with give user data
    *
    * Param [in]  pKeywordModel - pointer to keyword model data
    * Param [in]  keywordId - null terminated string containing keyword phrase string
    * Param [in]  userId - null terminated string containing user name string
    * Param [out] nUserKeywordModelSize - size of user keyword model
    *
    * Return - status
    *       kBadParam - When any input pointer is NULL
    *       kKeywordNotFound - When keywordId not exist in the model
    *       kSMVersionUnsupported - When pKeywordModel is not 2.0/3.0/4.0/5.0/6.0 model
    */
DllFunc listen_status_enum CDECLARE getUserKeywordModelSize(
        listen_model_type           *pKeywordModel,
        keywordId_t                 keywordId, // add for SVA 2.0
        userId_t                    userId, // add for SVA 2.0
        uint32_t                    *nUserKeywordModelSize);

    /*
    * getUserKeywordModelSizeExt
    *
    * Extension API to get the size required to hold user-keyword model that extends given keyword model
    * with give user data
    *
    * Param [in]  pKeywordModel - pointer to keyword model data
    * Param [in]  keywordId - null terminated string containing keyword phrase string
    * Param [in]  userId - null terminated string containing user name string
    * Param [in]  numUserRecording - number of user recordings
    * Param [in]  pUserRecordings - multiple recording of user speaking keyword
    * Param [out] nUserKeywordModelSize - size of user keyword model
    *
    * Return - status
    *       kBadParam - When any input pointer is NULL
    *       kKeywordNotFound - When keywordId not exist in the model
    *       kSMVersionUnsupported - When pKeywordModel is not 2.0/3.0/4.0/5.0/6.0 model
    */
DllFunc listen_status_enum CDECLARE getUserKeywordModelSizeExt(
    listen_model_type           *pKeywordModel,
    keywordId_t                  keywordId, // add for SVA1.5
    userId_t                     userId,    // add for SVA1.5
    uint32_t                     numUserRecording,
    listen_user_recording       *pUserRecordings[],
    uint32_t                    *nUserKeywordModelSize);

    /*
    * createUserKeywordModel
    *
    * Create a user keyword model
    * Writes the user keyword model into given memory location
    *
    * Param [in]  pKeywordModel - pointer to Keyword model  or User keyword model data
                                if it is keyword model, create user-keyword model
                                if it is user keyword model, incrementally train user keyword model
    * Param [in]  keywordId - user data is to be appended for keyword in model with given identifier
    * Param [in]  userId - identifier of user data is created
    *            If identifier is already used, will replace existing user data with newly created data.
    *            The User Name is passed to this function so that if this is the first time user data is
    *            being added for a new user, the User's Name can be stored in the SM
    * Param [in]  pEpdParameter - end point detection parameter
    *                             if eEpdParameter is NULL, default parameter will be used
    * Param [in]  numUserRecording - number of user recordings
    * Param [in]  pUserRecordings - multiple recording of user speaking keyword
    * Param [out] pUserKeywordModel - pointer to where user keyword model data is to be written
    * Param [out] pUserMatchingScore - pointer to user matching score
    * Return - status
    *       kBadParam - When any input pointer (except pEpdParameter) is NULL
    *       kKeywordNotFound - When keywordId not exist in the model
    *       kSMVersionUnsupported - When pKeywordModel is not 2.0 or 3.0 model
    *        kLowSnr    - When user recording is too noisy
    *        kNoSignal - When user recording is non-speech
    *       kCannotCreateUserUDK - When pKeywordModel is UDK model
    */
DllFunc listen_status_enum CDECLARE createUserKeywordModel(
        listen_model_type           *pKeywordModel,
        keywordId_t                 keywordId, // add for SVA 2.0
        userId_t                    userId, // add for SVA 2.0
        listen_epd_params           *pEpdParameter,
        uint32_t                    numUserRecording,
        listen_user_recording       *pUserRecordings[],
        listen_model_type           *pUserKeywordModel,
        int16_t                     *pUserMatchingScore);

// Since size of new SM after removing data will be less than or equal to size of
// input SM, this function could be optional and size of pInputModel could be used
// to allocate memory for pResultModel when deleteFromModel() called.
    /*
    * getSizeAfterDeleting
    *
    * Return the size of sound model after removing data from a given SM for either
    * a keyword, a user, or a specific user+keyword pair.
    *
    * Param [in]  pInputModel - pointer to sound model
    * Param [in]  keywordId - data for this keyword in model with given identifier is removed
    *           If userId is 'null', then all keyword-only data and all user data associated
    *           with the given non-null keywordId is removed.
    *           If userId is also non-null, then only data associated with the userId+keywordId
    *           pair is removed.
    * Param [in]  userId - all data for this user in model with given identifier is removed
    *           If keywordId is 'null', then all all user data for the given non-null userId
    *           is removed.
    *           If keywordId is also non-null, then only data associated with the userId+keywordId
    *           pair is removed.
    * Param [out]  nOutputModelSize - outputs size of resulting soundmodel after removing data.
    * Return - status
    *       kBadParam - When any input pointer (except keywordId, userId) is NULL
    *       kLastKeyword - When pInputModel has only one keyword
    *       kSMVersionUnsupported - When pInputModel is not 2.0 model
    *       kKeywordNotFound - When keywordId not exist in the model
    *       kUserNotFound - When userId not exist in the model
    *       kUserKWPairNotActive - When <keywordId, userId> pair not exist in the model
    *       kUserUDKPairNotRemoved - When <keywordId, userId> pair to delete is UDK
    */
DllFunc listen_status_enum CDECLARE getSizeAfterDeleting(
        listen_model_type           *pInputModel,
        keywordId_t                 keywordId, // add for SVA 2.0
        userId_t                    userId, // add for SVA 2.0
        uint32_t                    *nOutputModelSize);

// If getSizeAfterDeleting() supported, call it get size of new sound model after
// removing desired data from given input sound model, and
// allocate ResultModel with this size
// Otherwise, use size of input SoundModel since size of ResultModel will be
// less than or equal to size of input SoundModel.
    /*
    * deleteFromModel
    *
    * Return a new sound model after removing data from a given SM for a keyword, a user,
    * or a user+keyword pair.
    *
    * Param [in]  pInputModel - pointer to sound model
    * Param [in]  keywordId - data for this keyword in model with given identifier is removed
    *           If userId is 'null', then all keyword-only data and all user data associated
    *           with the given non-null keywordId is removed.
    *           If userId is also non-null, then only data associated with the userId+keywordId
    *           pair is removed.
    * Param [in]  userId - all data for this user in model with given identifier is removed
    *           If keywordId is 'null', then all all user data for the given non-null userId
    *           is removed.
    *           If keywordId is also non-null, then only data associated with the userId+keywordId
    *           pair is removed.
    * Param [out]  pResultModel - pointer to where user keyword model data is to be written
    * Return - status
    *       kBadParam - When any input pointer (except keywordId, userId) is NULL
    *       kLastKeyword - When pInputModel has only one keyword
    *       kSMVersionUnsupported - When pInputModel is not 2.0 or 3.0 model
    *       kKeywordNotFound - When keywordId not exist in the model
    *       kUserNotFound - When userId not exist in the model
    *       kUserKWPairNotActive - When <keywordId, userId> pair not exist in the model
    *       kUserUDKPairNotRemoved - When <keywordId, userId> pair to delete is UDK
    */
DllFunc listen_status_enum CDECLARE deleteFromModel(
        listen_model_type           *pInputModel,
        keywordId_t                 keywordId, // add for SVA 2.0
        userId_t                    userId, // add for SVA 2.0
        listen_model_type           *pResultModel);

    /*
    * getMergedModelSize
    *
    * Return the size of sound model after merging required models
    *
    * Param [in]  numModels - number of model files to be merged
    * Param [in]  pModels - array of pointers to Keyword or User keyword model data
    * Param [out]  nOutputModelSize - outputs size of resulting soundmodel after merging models
    *
    * Return - status
    *       kBadParam - When any input pointer is NULL
    *       kSMVersionUnsupported - When pInputModel is not 2.0 model
    *       kDuplicateKeyword - When same keywordId exists in more than 1 model
    *       kDuplicateUserKeywordPair
    *       kMaxKeywordsExceeded
    *       kMaxUsersExceeded,
    */
DllFunc listen_status_enum CDECLARE getMergedModelSize(
        uint16_t                    numModels,
        listen_model_type           *pModels[],
        uint32_t                    *nOutputModelSize);

    /*
    * mergeModels
    *
    * merges two or more Sound Models
    *
    * Writes the new merged model into given memory location
    *
    * Param [in]  numModels - number of model files to be merged
    * Param [in]  pModels - array of pointers to Keyword or User keyword model data
    * Param [out]  pMergedModel - pointer to where merged model data is to be written
    * Return - status
    *       kBadParam - When any input pointer is NULL
    *       kSMVersionUnsupported - When pInputModel is not 2.0 model
    *       kDuplicateKeyword - When same keywordId exists in more than 1 model
    *       kDuplicateUserKeywordPair - N/A to current version
    *       kMaxKeywordsExceeded - N/A to current version
    *       kMaxUsersExceeded - N/A to current version
    */
DllFunc listen_status_enum CDECLARE mergeModels(
        uint16_t                    numModels,
        listen_model_type       *pModels[],
        listen_model_type       *pMergedModel);

    /*
    * parseDetectionEventData
    *
    * parse event payload into detection event.
    *
    * Version of input SM will detemine DetectionType created/returned
    *
    * Param [in]  pUserKeywordModel - pointer to keyword or user keyword model data
    * Param [in]  pEventPayload - pointer to received event payload data
    * Param [out] pDetectEvent - pointer to where detection event data is to be written
    * Return - status
    *       kBadParam - When any input pointer is NULL
    *       kSMVersionUnsupported - When pUserKeywordModel is not 2.0 model
    *       kEventStructUnsupported - When pEventPayload->size != numKeywords + numActiveUsers
    */

DllFunc listen_status_enum CDECLARE parseDetectionEventData(
        listen_model_type           *pUserKeywordModel,
        listen_event_payload        *pEventPayload,
        listen_detection_event_type *pDetectionEvent);

// Declared in both SVA 1.0 and SVA 2.0 versions and SML 3.0 of ListenSoundModelMLib
//
    /*
    * querySoundModel
    *
    * Returns the information about a sound model
    * Sound model could be of any type: Keyword, UserKeyword, TargetSound,...
    * Sound model could be any versions
    *
    * Param [in] pSoundModel - pointer to model data
    * Param [out] pListenSoundModelInfo - returns information about the give sound model
    *
    * Return - status
    *       kBadParam - When any input pointer is NULL
    *       kFailed - When input model failed to be decoded
    *        kSMVersionUnsupported - When pSoundModel is fake model (invalid model other than 1.0 model, 2.0 model and 3.0 model)
    */
DllFunc listen_status_enum CDECLARE querySoundModel(
        listen_model_type           *pSoundModel,
        listen_sound_model_info     *pListenSoundModelInfo);

    /*
    * getSoundModelHeader
    *
    * Returns additional information about the sound model
    * Sound model could be of any type: Keyword, UserKeyword, TargetSound,...
    * Keyword
    *
    * Param [in] pSoundModel - pointer to model data
    * Param [out] pListenSoundModelHeader - returns header field from sound model
    *
    * Return - status
    *       kBadParam - When any input pointer is NULL
    *       kSMVersionUnsupported - When pSoundModel is not 2.0 or 3.0 model
    */

DllFunc listen_status_enum CDECLARE getSoundModelHeader(
        listen_model_type           *pSoundModel,
        listen_sound_model_header   *pListenSoundModelHeader);

    /*
    * release sound model header
    *
    * deallocate sound model header
    * Return - status
    *       kBadParam - When any input pointer is NULL
    */
DllFunc listen_status_enum CDECLARE releaseSoundModelHeader(
        listen_sound_model_header   *pListenSoundModelHeader);

    /*
    * getKeywordPhrases
    *
    * Get keyword phrase string for all Keywords defined in given SM 2.0 / 3.0
    *
    * App calling this function must allocate memory for all phrases
    * by getting the number of keywords from querySoundModel() and allocating
    * totalNumKeywords*MAX_STRING_LEN
    * This function copies phrases into this allocated keywords array
    *
    * Param [in]  pSoundModel - pointer to model data
    * Param [in/out] numKeywords - [in]  number of string entries allocated in keywords array
    *                             [out] number of keyword phrase strings copied keyword array
    * Param [out] keywords - array of keyword phrase null-terminated strings
    *
    * Return - status
    *       kBadParam - When any input pointer is NULL, or numKeywords < real keywords number
    *       kSMVersionUnsupported - When pSoundModel is not 2.0 or 3.0 model
    */
DllFunc listen_status_enum CDECLARE getKeywordPhrases(
        listen_model_type           *pSoundModel,
        uint16_t                    *numKeywords,
        keywordId_t                 *keywords);

    /*
    * getUserNames
    *
    * Get user names for user data associated with a given SM 2.0 / 3.0
    *
    * App calling this function must allocate memory for all names
    * by getting the number of users  from querySoundModel() and allocating
    * totalNumUsers*MAX_STRING_LEN
    * This function copies names into this allocated keywords array
    *
    * Param [in]  pSoundModel - pointer to model data
    * Param [in/out] numUsers - [in]  number of string entries allocated in users array
    *                          [out] number of user name strings copied users array
    * Param [out] users - array of user name null-terminated strings
    *
    * Return - status
    *       kBadParam - When any input pointer is NULL, or numUsers < real users number, or pSoundModel is keyword-only model
    *       kSMVersionUnsupported - When pSoundModel is not 2.0 or 3.0 model
    */
DllFunc listen_status_enum CDECLARE getUserNames(
        listen_model_type           *pSoundModel,
        uint16_t                        *numUsers,
        userId_t                        *users);

    /*
    * loadConfParams
    *
    * Load configurable parameters to the sound model library
    *
    * Param [in] pConfData - pointer to param data
    * Param [in] confDataSize - size of memory allocated for param data
    *
    * Return - status
    *       kBadParam - When any input pointer is NULL
    */
DllFunc listen_status_enum CDECLARE loadConfParams(
        uint8_t                     *pConfData,
        uint32_t                    confDataSize);
    /*
    * getBinaryModelSize
    *
    * Return binary model size
    *
    * Param[in] pListenModel - pointer to (user)keyword model data
    * Param[out] nBinaryModelSize - return model size of binary model
    *
    * Return - status
    *           kBadParam - When any input pointer is NULL
    *           kSMVersionUnsupported - When pModel is not 2.0 or 3.0 model
    *
    */

DllFunc listen_status_enum CDECLARE getBinaryModelSize(
        listen_model_type           *pListenModel,
        uint32_t                    *nBinaryModelSize);

    /*
    * getSortedKeywordStatesUserKeywordModelSize
    *
    * Return sorted model size
    *
    * Param[in] pModel - pointer to (user)keyword model data
    * Param[out] nSortedModelSize - return model size of sorted keyword states model
    *
    * Return - status
    *           kBadParam - When any input pointer is NULL
    *
    */

DllFunc listen_status_enum CDECLARE getSortedKeywordStatesUserKeywordModelSize(
    listen_model_type           *pModel,
    uint32_t                    *nSortedModelSize);

    /*
    * sortKeywordStatesOfUserKeywordModel
    *
    * Return sorted model
    *
    * Param[in] pInputModel - pointer to (user)keyword model data
    * Param[out] pSortedModel - pointer to sorted keyword states model data
    *
    * Return - status
    *           kBadParam - When any input pointer is NULL
    *           kSMVersionUnsupported - when pModel is not 2.0 model
    *
    */

DllFunc listen_status_enum CDECLARE sortKeywordStatesOfUserKeywordModel(
        listen_model_type           *pInputModel,
        listen_model_type           *pSortedModel);

/*
* smlInit
*
* Initialize the input binary model
*
* Param[in/ouput] pSmlModel   - pointer to initialized model.
* Param[in] configId          - Id for which model type should be initialized
                                SML_CONFIG_ID_ONLINE_VAD_INIT is only used.
* Param[in] pConfig           - Input data strcuture which is corresponding to config ID
* Param[in] configStructSize  - Size of input data structure
* Param[in] pStaticMemory     - pointer for scratch memory
* Param[in] staticMemorySize - Size of scratch memory size
*
* Return - status
*           kFailed   - When memory allocation failure
*           kBadParam - When any input pointer is NULL or
*                       input argument size is different to correspondant structure.
*           kSMVersionUnsupported - when input model is not combined.
*
*/
DllFunc listen_status_enum CDECLARE smlInit(
    sml_t            **pSmlModel,
    uint32_t         configId,
    int8_t           *pConfig,
    uint32_t         configStructSize,
    int8_t           *pStaticMemory,
    uint32_t         staticMemorySize);

/*
* smlSet
*
* Set configuration to initialized model
*
* Param[in] pSmlModel         - pointer to initialized model.
* Param[in] configId          - SML_CONFIG_STRUCTURE_ID to be used
* Param[in] pConfig           - Input data strcuture which is corresponding to config ID
* Param[in] configSize        - Size of input data structure
*
* Return - status
*           kFailed   - When memory allocation failure
*           kBadParam - When any input pointer is NULL or
*                       input argument size is different to correspondant structure.
*           kSMVersionUnsupported - when input model is not combined.
*
*/
DllFunc listen_status_enum CDECLARE smlSet(
    sml_t            *pSmlModel,
    uint32_t         configId,
    int8_t           *pConfig,
    uint32_t         configSize);

/*
* smlSet
*
* Get configuration/result from initialized model
*
* Param[in]      pSmlModel             - pointer to initialized model.
* Param[in]      configId              - SML_CONFIG_STRUCTURE_ID to be used
* Param[in/out]  pConfig               - Input/Output data strcuture, which is corresponding to config Id,
                                         to be filled
* Param[in]      configSize            - Size of input data structure
* Param[out]     getConfigFilledSize   - Size of filled structure size
*
* Return - status
*           kFailed   - When memory allocation failure
*           kBadParam - When any input pointer is NULL or
*                       input argument size is different to correspondant structure.
*           kSMVersionUnsupported - when input model is not combined.
*
*/
DllFunc listen_status_enum CDECLARE smlGet(
    sml_t            *pSmlModel,
    uint32_t         configId,
    int8_t           *pConfig,
    uint32_t         configSize,
    uint32_t         *getConfigFilledSize);

/*
* smlProcess
*
* Process input data to initialized model.
*
* Param[in]         pSmlModel          - pointer to initialized model.
* Param[out]        pOutputData        - Unused, Set to be Null/0
* Param[in]         pInputData         - pointer to input data (i.e. raw audio data)
* Param[out]        outputDataSize     - Unused, Set to be Null/0
* Param[in]         inputDataSize      - input data size
* Param[out]        outputDataId       - Unused, Set to be Null/0
* Param[in]         inputDataId        - SML_CONFIG_STRUCTURE_ID to be used
*
* Return - status
*           kFailed   - When memory allocation failure
*           kBadParam - When any input pointer is NULL or
*                       input argument size is different to correspondant structure.
*           kSMVersionUnsupported - when input model is not combined.
*
*/
DllFunc listen_status_enum CDECLARE smlProcess(
    sml_t            *pSmlModel,
    int8_t           *pOutputData,
    int8_t           *pInputData,
    uint32_t         outputDataSize,
    uint32_t         inputDataSize,
    uint32_t         outputDataId,
    uint32_t         inputDataId);

// [SML 10.2] for BIE
DllFunc sml_bie_status_enum CDECLARE smlBieGetReq(
    uint32_t         memoryConfigId,
    int8_t           *pMemoryConfig,
    uint32_t         memoryConfigStructSize,
    uint32_t         configId,
    int8_t           *pConfig,
    uint32_t         configStructSize
);

DllFunc sml_bie_status_enum CDECLARE smlBieInit(
    sml_bie_t        *pSmlBie,
    uint32_t         configId,
    int8_t           *pConfig,
    uint32_t         configStructSize,
    int8_t           *pStaticMemory,
    uint32_t         staticMemorySize);

// pSmlBie corresponds to initialized sml bie instance
DllFunc sml_bie_status_enum CDECLARE smlBieSet(
    sml_bie_t        pSmlBie,
    uint32_t         configId,
    int8_t           *pConfig,
    uint32_t         configSize);

// pSmlBie corresponds to initialized sml bie instance
DllFunc sml_bie_status_enum CDECLARE smlBieGet(
    sml_bie_t        pSmlBie,
    uint32_t         configId,
    int8_t           *pConfig,
    uint32_t         configSize,
    uint32_t         *getConfigFilledSize);

// pSmlBie corresponds to initialized sml bie instance
DllFunc sml_bie_status_enum CDECLARE smlBieProcess(
    sml_bie_t        pSmlBie,
    int8_t           *pOutputData,
    int8_t           *pInputData,
    uint32_t         outputDataSize,
    uint32_t         inputDataSize,
    uint32_t         outputDataId,
    uint32_t         inputDataId);

#ifdef __cplusplus
};
#endif

#endif /* __LISTEN_SOUND_MODEL_LIB_V10_H__ */

