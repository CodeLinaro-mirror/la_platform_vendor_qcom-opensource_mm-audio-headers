pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = audio_memlogger.pc
EXTRA_DIST = $(pkgconfig_DATA)

AM_CFLAGS = -Wall -Werror

if BUILDSYSTEM_OPENWRT
AM_CFLAGS += -I .

armemlogger_sources = ./graph_queue.h \
              ./kpi_queue.h \
              ./mem_logger.h \
              ./pal_state_queue.h \
              ./spf_reset_queue.h

else
AM_CFLAGS += -I ${top_srcdir}

armemlogger_sources = ${top_srcdir}/graph_queue.h \
              ${top_srcdir}/kpi_queue.h \
              ${top_srcdir}/mem_logger.h \
              ${top_srcdir}/pal_state_queue.h \
              ${top_srcdir}/spf_reset_queue.h

endif

lib_includedir = $(includedir)/armemlogger
lib_include_HEADERS = $(armemlogger_sources)

lib_LTLIBRARIES = libarmemlogger.la
libarmemlogger_la_CC = @CC@
libarmemlogger_la_SOURCES = $(armemlogger_sources)
libarmemlogger_la_CFLAGS = $(AM_CFLAGS)
libarmemlogger_la_LDFLAGS = -shared -avoid-version