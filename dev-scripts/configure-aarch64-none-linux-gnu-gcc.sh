#!/bin/bash
set -e

BASEDIR=$(dirname "$0")
cd ${BASEDIR}/..

TARGET=aarch64-poky-linux

./configure \
--host=${TARGET}



