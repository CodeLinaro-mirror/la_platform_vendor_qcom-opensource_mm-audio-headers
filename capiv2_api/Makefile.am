capi_v2_headers := capi_v2_extn.h
capi_v2_headers += capi_v2.h
capi_v2_headers += capi_v2_types.h
capi_v2_headers += mmdefs.h
capi_v2_headers += capi_v2_events.h
capi_v2_headers += capi_v2_properties.h

capiv2_includedir = $(includedir)/capiv2_api
capiv2_include_HEADERS = $(capi_v2_headers)

pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = capiv2-api-headers.pc
EXTRA_DIST = $(pkgconfig_DATA)
