# Makefile.am for Fram device CY15B128Q
## Designed to be used with GNU autotools (automake/autoconf)

#########################################
#										#
# create test_fram.out		            #
#										#
#########################################
ACLOCAL_AMFLAGS = -I m4

bin_PROGRAMS = test_fram.out

test_fram_out_CFLAGS = $(AM_CFLAGS)

#
test_fram_out_SOURCES =
test_fram_out_SOURCES += src/testFRAM.c

#
test_fram_out_INCLUDE_DIRS =
test_fram_out_INCLUDE_DIRS += -I/$(srcdir)/../include

#
test_fram_out_CFLAGS += $(test_fram_out_INCLUDE_DIRS)

test_fram_out_LDADD = libframlib.la

#########################################
#										#
# create fram_htp_test.out		        #
#										#
#########################################

bin_PROGRAMS += fram_htp_test.out

fram_htp_test_out_CFLAGS = $(AM_CFLAGS)

#
fram_htp_test_out_SOURCES =
fram_htp_test_out_SOURCES += src/framHtpTest.c

#
fram_htp_test_out_INCLUDE_DIRS =
fram_htp_test_out_INCLUDE_DIRS += -I/$(srcdir)/../include

#
fram_htp_test_out_CFLAGS += $(fram_htp_test_out_INCLUDE_DIRS)

fram_htp_test_out_LDADD = libframlib.la

#########################################
#										#
# create fram_dss_app.out		        #
#										#
#########################################

bin_PROGRAMS += fram_dss_app.out

fram_dss_app_out_CFLAGS = $(AM_CFLAGS)

#
fram_dss_app_out_SOURCES =
fram_dss_app_out_SOURCES += src/framDssApp.c

#
fram_dss_app_out_INCLUDE_DIRS =
fram_dss_app_out_INCLUDE_DIRS += -I/$(srcdir)/../include

#
fram_dss_app_out_CFLAGS += $(fram_dss_app_out_INCLUDE_DIRS) -Wno-unused-result

fram_dss_app_out_LDADD = libframlib.la


lib_LTLIBRARIES = libframlib.la
libframlib_la_SOURCES = src/libfram.c 
libframlib_la_CFLAGS = -I$(top_srcdir)/include

include_HEADERS = \
    include/libfram.h
