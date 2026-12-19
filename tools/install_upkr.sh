#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Same packer revision for local builds and both GitHub workflows.
set -eu
cargo install --locked --git https://github.com/exoticorn/upkr \
    --rev a9e56d9d50d1f64cab7590f2c584a12b173e7715 --root "${1:?install directory required}" upkr
test -x "$1/bin/upkr"
