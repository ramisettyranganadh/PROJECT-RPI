SUMMARY = "HTTPS package updater for the Raspberry Pi 5 Qt dashboard"
DESCRIPTION = "Validates and installs dashboard RPM updates announced by a trusted HTTPS manifest"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = " \
    file://rpi5-dashboard-updater.py \
    file://rpi5-dashboard-updater.service \
    file://rpi5-dataloader.conf \
"

S = "${WORKDIR}"

inherit systemd

RDEPENDS:${PN} += " \
    python3-core \
    python3-json \
    python3-netclient \
    python3-unixadmin \
    ca-certificates \
    rpm \
"

SYSTEMD_SERVICE:${PN} = "rpi5-dashboard-updater.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install() {
    install -d ${D}${bindir} ${D}${sysconfdir} ${D}${systemd_system_unitdir}

    install -m 0755 ${WORKDIR}/rpi5-dashboard-updater.py \
        ${D}${bindir}/rpi5-dashboard-updater
    install -m 0644 ${WORKDIR}/rpi5-dashboard-updater.service \
        ${D}${systemd_system_unitdir}/rpi5-dashboard-updater.service
    install -m 0644 ${WORKDIR}/rpi5-dataloader.conf \
        ${D}${sysconfdir}/rpi5-dataloader.conf
}

CONFFILES:${PN} += "${sysconfdir}/rpi5-dataloader.conf"

FILES:${PN} += " \
    ${bindir}/rpi5-dashboard-updater \
    ${systemd_system_unitdir}/rpi5-dashboard-updater.service \
    ${sysconfdir}/rpi5-dataloader.conf \
"
