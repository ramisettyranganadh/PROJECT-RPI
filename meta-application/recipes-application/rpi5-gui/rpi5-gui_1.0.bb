SUMMARY = "Raspberry Pi 5 Qt Quick Dashboard"
DESCRIPTION = "Qt 6 QML GUI for the custom Raspberry Pi 5 platform"
LICENSE = "CLOSED"

SRC_URI = " \
    file://CMakeLists.txt \
    file://main.cpp \
    file://Main.qml \
"

S = "${WORKDIR}"

inherit qt6-cmake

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
