#! /bin/sh

cd `dirname $0`
make -C compile PLATFORM=arm-qemu -j12 $@

