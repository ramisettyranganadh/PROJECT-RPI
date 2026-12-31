SUMMARY = "Raspberry Pi 5 Platform System Manager"
DESCRIPTION = "Platform initialization and operating mode management"
LICENSE = "CLOSED"

SRC_URI = " \
    file://system-manager.cpp \
    file://post_manager.cpp \
    file://post_manager.h \
    file://health_monitor.cpp \
    file://health_monitor.h \
    file://communication_manager.cpp \
    file://communication_manager.h \
    file://system-manager.service \
    file://uart_driver.cpp \
    file://uart_driver.h \
    file://uart_protocol.cpp \
    file://uart_protocol.h \
    file://uart_frame_parser.cpp \
    file://uart_frame_parser.h \
"

S = "${WORKDIR}"

inherit systemd

SYSTEMD_SERVICE:${PN} = "system-manager.service"
SYSTEMD_AUTO_ENABLE = "enable"

do_compile() {
    ${CXX} ${CXXFLAGS} \
        ${S}/system-manager.cpp \
        ${S}/post_manager.cpp \
        ${S}/health_monitor.cpp \
        ${S}/communication_manager.cpp \
        ${S}/uart_driver.cpp \
        ${S}/uart_protocol.cpp \
        ${S}/uart_frame_parser.cpp \
        ${LDFLAGS} \
        -o system-manager
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 system-manager ${D}${bindir}/system-manager

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${S}/system-manager.service \
        ${D}${systemd_system_unitdir}/system-manager.service
}

FILES:${PN} += "${systemd_system_unitdir}/system-manager.service"
