#!/bin/bash
BASEDIR=$(dirname "$0")

./dev-scripts/autoreconf.sh
./dev-scripts/configure-aarch64-none-linux-gnu-gcc.sh
make clean
make

