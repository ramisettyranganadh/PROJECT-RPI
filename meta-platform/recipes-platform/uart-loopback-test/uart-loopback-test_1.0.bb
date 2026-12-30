SUMMARY = "Raspberry Pi 5 UART Loopback Test"
LICENSE = "CLOSED"

FILESEXTRAPATHS:prepend := "${THISDIR}/../system-manager/files:"

SRC_URI = " \
    file://uart_loopback_test.cpp \
    file://uart_driver.cpp \
    file://uart_driver.h \
"

S = "${WORKDIR}"

do_compile() {
    ${CXX} ${CXXFLAGS} \
        ${S}/uart_loopback_test.cpp \
        ${S}/uart_driver.cpp \
        ${LDFLAGS} \
        -o uart-loopback-test
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 uart-loopback-test \
        ${D}${bindir}/uart-loopback-test
}
