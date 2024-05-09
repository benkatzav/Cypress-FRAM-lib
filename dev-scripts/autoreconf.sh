#!/bin/bash
set -e

BASEDIR=$(dirname "$0")
cd ${BASEDIR}/..

aclocal
autoreconf -i
automake --add-missing
