SUMMARY = "Raspberry Pi 5 Qt Quick Dashboard"
DESCRIPTION = "Qt 6 QML GUI for the custom Raspberry Pi 5 platform"
LICENSE = "CLOSED"

SRC_URI = " \
    file://CMakeLists.txt \
    file://main.cpp \
    file://Main.qml \
    file://rpi5-gui.service \
    file://start-rpi5-gui.sh \
"

S = "${WORKDIR}"

inherit qt6-cmake systemd

DEPENDS = " \
    qtbase \
    qtdeclarative \
    qtbase-native \
    qtdeclarative-native \
"

RDEPENDS:${PN} += " \
    qtbase \
    qtdeclarative \
"

SYSTEMD_SERVICE:${PN} = "rpi5-gui.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install:append() {
    install -d ${D}${bindir}

    install -m 0755 ${WORKDIR}/start-rpi5-gui.sh \
        ${D}${bindir}/start-rpi5-gui.sh

    install -d ${D}${systemd_system_unitdir}

    install -m 0644 ${WORKDIR}/rpi5-gui.service \
        ${D}${systemd_system_unitdir}/rpi5-gui.service
}

FILES:${PN} += " \
    ${bindir}/start-rpi5-gui.sh \
    ${systemd_system_unitdir}/rpi5-gui.service \
"
