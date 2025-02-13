acdbdata_headers := acdbdata/kvh2xml.h

acdbdata_includedir = $(includedir)/acdbdata
acdbdata_include_HEADERS = $(acdbdata_headers)

capiv2_headers := capiv2_api/capi_v2_extn.h
capiv2_headers += capiv2_api/capi_v2.h
capiv2_headers += capiv2_api/capi_v2_types.h
capiv2_headers += capiv2_api/mmdefs.h
capiv2_headers += capiv2_api/capi_v2_events.h
capiv2_headers += capiv2_api/capi_v2_properties.h

capiv2_includedir = $(includedir)/capiv2_api
capiv2_include_HEADERS = $(capiv2_headers)

audiolisten_headers := audio-listen/ListenSoundModelLib.h
audiolisten_headers += audio-listen/lsm_server_wrapper.h

audiolisten_includedir = $(includedir)/audio-listen
audiolisten_include_HEADERS = $(audiolisten_headers)

vuidmgr_headers := vui-dmgr/vui_dmgr_audio_intf.h

vuidmg_includedir = $(includedir)/vuidmgr-headers
vuidmg_include_HEADERS = $(vuidmgr_headers)

pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = mm-audio-headers.pc
EXTRA_DIST = $(pkgconfig_DATA)
