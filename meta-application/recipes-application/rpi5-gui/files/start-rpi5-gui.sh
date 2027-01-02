#!/bin/sh

XDG_RUNTIME_DIR="${XDG_RUNTIME_DIR:-/run/user/$(id -u)}"
WAYLAND_DISPLAY="${WAYLAND_DISPLAY:-wayland-0}"
export XDG_RUNTIME_DIR WAYLAND_DISPLAY

case "${WAYLAND_DISPLAY}" in
    /*) wayland_socket="${WAYLAND_DISPLAY}" ;;
    *) wayland_socket="${XDG_RUNTIME_DIR}/${WAYLAND_DISPLAY}" ;;
esac

echo "[GUI] Waiting for Weston socket at ${wayland_socket}..."

count=0

while [ ! -S "${wayland_socket}" ]; do
    count=$((count + 1))

    if [ "$count" -ge 30 ]; then
        echo "[GUI] ERROR: Weston socket timeout at ${wayland_socket}" >&2
        exit 1
    fi

    sleep 1
done

echo "[GUI] Weston socket available"

echo "[GUI] Starting Qt dashboard"

exec /usr/bin/rpi5-gui

