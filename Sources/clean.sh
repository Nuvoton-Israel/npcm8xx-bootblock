#!/bin/sh
# SPDX-License-Identifier: MIT
# Copyright (c) 2024 Nuvoton Technology Corporation
# All rights reserved

set -e

find ./ -type f -name "*.o" -exec rm -vf {} +
find ./ -type f -name "*.o.d" -exec rm -vf {} +
find ./ -type f -name "*.d" -exec rm -vf {} +

rm -rf ./Images
