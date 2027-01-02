#!/bin/sh

attempt=0
framebuffer=

while [ "${attempt}" -lt 60 ]; do
    for framebuffer_sysfs in /sys/class/graphics/fb*; do
        [ -r "${framebuffer_sysfs}/name" ] || continue

        IFS= read -r framebuffer_name < "${framebuffer_sysfs}/name"
        case "${framebuffer_name}" in
            *ili9486*)
                framebuffer="/dev/${framebuffer_sysfs##*/}"
                break
                ;;
        esac
    done

    if [ -n "${framebuffer}" ] && [ -e /dev/input/tft-touch ]; then
        break
    fi

    framebuffer=
    attempt=$((attempt + 1))
    sleep 1
done

if [ -z "${framebuffer}" ] || [ ! -e /dev/input/tft-touch ]; then
    echo "[GUI-TFT] ERROR: ILI9486 framebuffer or XPT2046 touchscreen not found" >&2
    exit 1
fi

echo "[GUI-TFT] Starting Qt dashboard on ${framebuffer}"

export QT_QPA_PLATFORM="linuxfb:fb=${framebuffer}"
export QT_QPA_GENERIC_PLUGINS="evdevtouch:/dev/input/tft-touch"
export QT_QUICK_BACKEND=software

exec /usr/bin/rpi5-gui
