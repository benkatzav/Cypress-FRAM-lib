#!/bin/sh

BASEDIR=$(dirname "$0")


cd ${BASEDIR}/..

rm -frv autom4te.cache/ .libs/ m4/ .deps/
rm -frv src/.deps/ src/.libs/

rm src/libframlib_la-libfram.lo src/libframlib_la-libfram.o src/test_fram_out-testFRAM.o src/.dirstamp src/fram_dss_app_out-framDssApp.o
rm Makefile.in configure config.status config.log aclocal.m4 Makefile compile depcomp install-sh missing libframlib.la ar-lib config.h config.h.in config.h.in~ config.sub config.guess stamp-h1 ltmain.sh test_fram.out fram_dss_app.out
