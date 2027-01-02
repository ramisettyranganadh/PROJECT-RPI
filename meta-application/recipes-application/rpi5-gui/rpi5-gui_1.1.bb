SUMMARY = "Raspberry Pi 5 Qt Quick Dashboard"
DESCRIPTION = "Qt 6 QML GUI for the custom Raspberry Pi 5 platform"
LICENSE = "CLOSED"

SRC_URI = " \
    file://CMakeLists.txt \
    file://main.cpp \
    file://dashboardupdater.h \
    file://dashboardupdater.cpp \
    file://Main.qml \
    file://rpi5-gui.service \
    file://start-rpi5-gui.sh \
    file://rpi5-gui-tft.service \
    file://start-rpi5-gui-tft.sh \
    file://70-rpi5-tft-touch.rules \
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
    qtbase-plugins \
    qtdeclarative \
"

SYSTEMD_SERVICE:${PN} = "rpi5-gui.service rpi5-gui-tft.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install:append() {
    install -d ${D}${bindir}

    install -m 0755 ${WORKDIR}/start-rpi5-gui.sh \
        ${D}${bindir}/start-rpi5-gui.sh

    install -m 0755 ${WORKDIR}/start-rpi5-gui-tft.sh \
        ${D}${bindir}/start-rpi5-gui-tft.sh

    install -d ${D}${systemd_system_unitdir}

    install -m 0644 ${WORKDIR}/rpi5-gui.service \
        ${D}${systemd_system_unitdir}/rpi5-gui.service
    install -m 0644 ${WORKDIR}/rpi5-gui-tft.service \
        ${D}${systemd_system_unitdir}/rpi5-gui-tft.service

    install -d ${D}${sysconfdir}/udev/rules.d
    install -m 0644 ${WORKDIR}/70-rpi5-tft-touch.rules \
        ${D}${sysconfdir}/udev/rules.d/70-rpi5-tft-touch.rules
}

FILES:${PN} += " \
    ${bindir}/start-rpi5-gui.sh \
    ${bindir}/start-rpi5-gui-tft.sh \
    ${bindir}/rpi5-gui \
    ${systemd_system_unitdir}/rpi5-gui.service \
    ${systemd_system_unitdir}/rpi5-gui-tft.service \
    ${sysconfdir}/udev/rules.d/70-rpi5-tft-touch.rules \
"
