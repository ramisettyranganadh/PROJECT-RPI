SUMMARY = "Static Ethernet configuration for Raspberry Pi 5"
DESCRIPTION = "Installs systemd-networkd configuration for eth0"
LICENSE = "CLOSED"

SRC_URI = "file://20-eth0.network"

S = "${WORKDIR}"

inherit allarch

do_install() {
    install -d ${D}${sysconfdir}/systemd/network

    install -m 0644 ${WORKDIR}/20-eth0.network \
        ${D}${sysconfdir}/systemd/network/20-eth0.network
}

FILES:${PN} = "${sysconfdir}/systemd/network/20-eth0.network"

RDEPENDS:${PN} = "systemd-networkd"
