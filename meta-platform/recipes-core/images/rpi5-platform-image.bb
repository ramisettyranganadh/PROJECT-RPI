SUMMARY = "Custom Raspberry Pi 5 Platform Linux Image"
DESCRIPTION = "Yocto Linux image with custom platform software"

LICENSE = "MIT"

require recipes-core/images/core-image-base.bb

IMAGE_FEATURES:append = " package-management"
IMAGE_INSTALL:append = " system-manager ethernet-config uart-loopback-test rpi5-dashboard-updater"
IMAGE_INSTALL:append = " \
    rpi5-gui \
    weston \
    weston-init \
    qtwayland \
"
