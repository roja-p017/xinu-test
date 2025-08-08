#! /bin/sh

cd `dirname $0`
qemu-system-arm -M versatilepb -cpu arm1176 -m 128M -nographic -kernel compile/xinu.boot
