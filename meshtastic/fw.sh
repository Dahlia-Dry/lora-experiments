#!/usr/bin/env bash
# Build and flash Meshtastic for the field tests: stock firmware at the tag in
# VERSION, plus boards/ and, with --filter, the software link filter.
set -euo pipefail

usage() {
    cat <<USAGE
usage: fw.sh build|flash node|cohost [options]
       fw.sh push cohost [options]     build and copy to the gateway, whose launcher flashes it
       fw.sh push standard --file ELF --host USER@IP
  --filter B|C     add the link filter for architecture B or C
  --port PORT      node: serial port (default: PlatformIO auto-detect)
  --host USER@IP   cohost flash/push: the gateway's main host
  --file ELF       push standard: the standard co-host firmware (architecture A)
USAGE
    exit 1
}

[ $# -ge 2 ] || usage
action=$1 target=$2
shift 2
case $action in build | flash | push) ;; *) usage ;; esac
case $target in
standard) [ "$action" = push ] || usage ;;
node)
    [ "$action" != push ] || usage
    env_name=hybrid-node
    ;;
cohost) env_name=arch1_cohost ;;
*) usage ;;
esac

filter="" port="" host="" file=""
while [ $# -gt 0 ]; do
    [ $# -ge 2 ] || usage
    case $1 in
    --filter) filter=$2 ;;
    --port) port=$2 ;;
    --host) host=$2 ;;
    --file) file=$2 ;;
    *) usage ;;
    esac
    shift 2
done
case $filter in "" | B | C) ;; *) usage ;; esac
if [ "$action" != build ] && [ "$target" != node ] && [ -z "$host" ]; then
    echo "$action $target needs --host" >&2
    exit 1
fi

# Co-host images live on the gateway, one per architecture (see launcher.sh)
gateway_dir=/data/cohost
push_image() { # LOCAL_FILE NAME
    ssh "$host" "mkdir -p $gateway_dir && cat > $gateway_dir/$2.elf.tmp && mv $gateway_dir/$2.elf.tmp $gateway_dir/$2.elf" <"$1"
    echo "pushed $2.elf"
}
if [ "$target" = standard ]; then
    [ -f "$file" ] || { echo "push standard needs --file ELF" >&2; exit 1; }
    push_image "$file" standard
    exit 0
fi

# The VS Code PlatformIO extension installs pio here without putting it on PATH.
command -v pio >/dev/null || PATH="$HOME/.platformio/penv/bin:$PATH"
command -v pio >/dev/null || { echo "PlatformIO (pio) not found" >&2; exit 1; }

here=$(cd "$(dirname "$0")" && pwd)
version=$(tr -d '[:space:]' <"$here/VERSION")
fw=$here/../.build/meshtastic-firmware
repo=${FW_REPO:-https://github.com/meshtastic/firmware.git}

# Fetch once, then reset to the clean tag on every run
if [ ! -d "$fw/.git" ]; then
    mkdir -p "$(dirname "$fw")"
    git clone --depth 1 --branch "$version" "$repo" "$fw"
fi
git -C "$fw" rev-parse -q --verify "refs/tags/$version" >/dev/null ||
    git -C "$fw" fetch --depth 1 origin tag "$version"
git -C "$fw" checkout -q -f "$version"
git -C "$fw" clean -q -fd # keeps ignored files such as the .pio build cache
git -C "$fw" submodule update -q --init --recursive --force

cp -R "$here/boards/." "$fw/"

# ARCH-1 co-host needs a slower LoRa SPI clock (only takes effect when ARCH1_COHOST is defined)
git -C "$fw" apply "$here/patches/cohost-spi-clock.patch"

# Extra compiler flags for a one-off diagnostic build: FW_EXTRA_FLAGS="-D..." ./fw.sh ...
extra_flags=${FW_EXTRA_FLAGS:-}
unset PLATFORMIO_BUILD_FLAGS
if [ -n "$filter" ]; then
    cp "$here"/link-filter/*.h "$fw/src/mesh/"
    git -C "$fw" apply "$here/patches/link-filter-hook.patch"
    export PLATFORMIO_BUILD_FLAGS="-DLINK_FILTER -DLINK_ARCH_$filter"
fi
[ -z "$extra_flags" ] || export PLATFORMIO_BUILD_FLAGS="${PLATFORMIO_BUILD_FLAGS:+$PLATFORMIO_BUILD_FLAGS }$extra_flags"

echo "== $env_name, firmware $version, link filter: ${filter:-none}"
out=$fw/.pio/build/$env_name
rm -f "$out"/firmware-*.elf
cd "$fw"
pio run -e "$env_name"

[ "$action" != build ] || exit 0
if [ "$action" = push ]; then
    elf=$(ls "$out"/firmware-*.elf)
    if [ -n "$filter" ]; then
        push_image "$elf" "mesh_$(echo "$filter" | tr 'BC' 'bc')"
    else
        push_image "$elf" mesh_b # without a filter B and C use the same image
        push_image "$elf" mesh_c
    fi
elif [ "$target" = node ]; then
    pio run -e "$env_name" -t upload ${port:+--upload-port "$port"}
else
    elf=$(ls "$out"/firmware-*.elf)
    ssh "$host" 'cat > /tmp/cohost.elf' <"$elf"
    ssh "$host" cohost-tools flashswd /tmp/cohost.elf
fi
