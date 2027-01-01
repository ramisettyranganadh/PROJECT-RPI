SUMMARY = "Custom Raspberry Pi 5 Platform Linux Image"
DESCRIPTION = "Yocto Linux image with custom platform software"

LICENSE = "MIT"

require recipes-core/images/core-image-base.bb

IMAGE_INSTALL:append = " system-manager ethernet-config uart-loopback-test"
IMAGE_INSTALL:append = " \
    rpi5-gui \
    weston \
    weston-init \
    qtwayland \
"
