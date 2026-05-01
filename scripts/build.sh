#!/usr/bin/env bash

#   export UXTARGET=<native|raspi>
#   enee408m_proj_config        # regenerates the build-* directory
#   enee408m_makeme             # invokes "make install"
#
#  run as:  ./scripts/build.sh native
#  run as:  ./scripts/build.sh raspi

set -e

target="${1:-native}"

if [ ! -f CMakeLists.txt ]; then
    >&2 echo "build.sh error: must be run from the top-level project directory"
    exit 1
fi

case "$target" in
    raspi)
        export UXTARGET=raspi
        echo "build.sh: configuring for Raspberry Pi cross-compilation"
        ;;
    native)
        export UXTARGET=native
        echo "build.sh: configuring for native compilation (enee408m server)"
        ;;
    *)
        >&2 echo "build.sh error: unknown target \"$target\""
        exit 1
        ;;
esac

enee408m_proj_config
enee408m_makeme
