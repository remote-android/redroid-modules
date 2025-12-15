#!/bin/bash
set -e

echo "Loading ashmem_linux..."
sudo insmod ashmem/ashmem_linux.ko

echo "Loading binder_linux..."
sudo insmod binder/binder_linux.ko

echo "Modules loaded successfully!"
lsmod | grep -E "binder|ashmem"
