
# PROJECT-RPI

STEP 1: Ubuntu Environment Verification

SHELL>
echo "========== UBUNTU VERSION =========="
lsb_release -a
echo "========== CPU ARCHITECTURE =========="
uname -m
echo "========== CPU CORES =========="
nproc
echo "========== MEMORY =========="
free -h
echo "========== DISK SPACE =========="
df -h ~
echo "========== GIT VERSION =========="
git --version

STEP 2: Install Yocto Build Dependencies

sudo apt update
sudo apt install -y \
    gawk \
    wget \
    git \
    diffstat \
    unzip \
    texinfo \
    gcc \
    build-essential \
    chrpath \
    socat \
    cpio \
    python3 \
    python3-pip \
    python3-pexpect \
    xz-utils \
    debianutils \
    iputils-ping \
    python3-git \
    python3-jinja2 \
    libegl1-mesa-dev \
    libsdl2-dev \
    pylint \
    xterm \
    python3-subunit \
    zstd \
    liblz4-tool \
    file \
    locales

git --version
gcc --version
make --version
python3 --version
tar --version

SHELL>
for tool in git gcc make python3 tar wget gawk \
            diffstat chrpath socat cpio unzip zstd; do
    if command -v "$tool" >/dev/null 2>&1; then
        echo "[PASS] $tool"
    else
        echo "[FAIL] $tool"
    fi
done

STEP 3: Download Yocto Scarthgap

cd ~/Ranganadh/Yocto/PROJECT-RPI
git clone -b scarthgap https://git.yoctoproject.org/poky
ls -l poky

SHELL>
echo "========== POKY VERSION =========="
git -C poky branch --show-current

echo "========== POKY COMMIT =========="
git -C poky log -1 --oneline

echo "========== BUILD SCRIPT =========="
ls -l poky/oe-init-build-env

STEP 4: Download Raspberry Pi 5 BSP and OpenEmbedded Layers

cd ~/Ranganadh/Yocto/PROJECT-RPI
git clone -b scarthgap \
https://github.com/agherzan/meta-raspberrypi.git
git clone -b scarthgap \
https://github.com/openembedded/meta-openembedded.git

SHELL>
echo "========== RASPBERRY PI BSP =========="
git -C meta-raspberrypi branch --show-current
git -C meta-raspberrypi log -1 --oneline

echo "========== OPENEMBEDDED =========="
git -C meta-openembedded branch --show-current
git -C meta-openembedded log -1 --oneline

ls meta-raspberrypi/conf/machine/ | grep raspberrypi5
raspberrypi5.conf
MACHINE = "raspberrypi5"

STEP 5: Initialize the Yocto Build Environment
cd ~/Ranganadh/Yocto/PROJECT-RPI
source poky/oe-init-build-env build-rpi5
vi conf/local.conf

Update or Add the below at the end of the File:
MACHINE = "raspberrypi5"
# Raspberry Pi 5 configuration
INIT_MANAGER = "systemd"
# Generate a bootable disk image
#IMAGE_FSTYPES:append = " wic.bz2"
# Build parallelism
BB_NUMBER_THREADS = "16"
PARALLEL_MAKE = "-j 16"
LICENSE_FLAGS_ACCEPTED:append = " synaptics-killswitch"
BB_GENERATE_MIRROR_TARBALLS = "1"
SOURCE_MIRROR_URL ?= "http://yoctoproject.org"
INHERIT += "own-mirrors"

SHELL>
bitbake-layers add-layer ../meta-raspberrypi
bitbake-layers add-layer ../meta-openembedded/meta-oe
bitbake-layers add-layer ../meta-openembedded/meta-python
bitbake-layers add-layer ../meta-openembedded/meta-networking
bitbake-layers add-layer ../meta-openembedded/meta-multimedia
bitbake-layers show-layers
bitbake -e core-image-base | grep '^MACHINE='
bitbake -e core-image-base | grep '^INIT_MANAGER='
bitbake -e core-image-base | grep '^IMAGE_FSTYPES='

STEP 6: Build Your First Raspberry Pi 5 Linux OS
bitbake -p
bitbake core-image-base
if pass:
ls -lh tmp/deploy/images/raspberrypi5/
if fail:
bitbake core-image-base 2>&1 | tee build-rpi5.log

STEP 7: Verify the Generated Raspberry Pi 5 OS Image
cd tmp/deploy/images/raspberrypi5/
ls -lh
find . -maxdepth 1 -name "*.wic.bz2" -printf "%f\n"
ls -lh *.wic.bz2
bzip2 -tv *.wic.bz2

STEP 8: Flash Yocto Linux to a MicroSD Card
Insert the microSD card and execute:
lsblk -o NAME,SIZE,MODEL,TRAN,TYPE,MOUNTPOINTS
command -v bmaptool
if not installed:
sudo apt install bmap-tools

ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI/build-rpi5/tmp/deploy/images/raspberrypi5$ lsblk -o NAME,SIZE,MODEL,TRAN,TYPE,MOUNTPOINTS
NAME          SIZE MODEL                      TRAN   TYPE MOUNTPOINTS
loop0           4K                                   loop /snap/bare/5
loop1         105M                                   loop /snap/core/17272
loop2       105.2M                                   loop /snap/core/17292
loop3          74M                                   loop /snap/core22/2955
loop4          74M                                   loop /snap/core22/3177
loop5        66.8M                                   loop /snap/core24/2124
loop6        66.8M                                   loop /snap/core24/2322
loop7       262.3M                                   loop /snap/firefox/9036
loop8        12.8M                                   loop /snap/firmware-updater/293
loop9        12.7M                                   loop /snap/firmware-updater/262
loop10      531.5M                                   loop /snap/gnome-42-2204/263
loop11      516.2M                                   loop /snap/gnome-42-2204/226
loop12      287.3M                                   loop /snap/firefox/9372
loop13      615.3M                                   loop /snap/gnome-46-2404/168
loop14        616M                                   loop /snap/gnome-46-2404/188
loop15       91.7M                                   loop /snap/gtk-common-themes/1535
loop17        402M                                   loop /snap/mesa-2404/1839
loop18       12.2M                                   loop /snap/snap-store/1216
loop19       44.7M                                   loop /snap/snapd/28254
loop20       32.5M                                   loop /snap/snapd/28332
loop21        576K                                   loop /snap/snapd-desktop-integration/315
loop22        828K                                   loop /snap/snapd-desktop-integration/391
loop23      222.9M                                   loop /snap/thunderbird/1294
loop24        230M                                   loop /snap/thunderbird/1359
loop25       11.9M                                   loop /snap/snap-store/1522
sda          29.5G Power Saving USB           usb    disk 
├─sda1        512M                                   part /media/ranganadh/bootfs
└─sda2         29G                                   part /media/ranganadh/rootfs
nvme0n1     953.9G SAMSUNG MZVLC1T0HFLU-00BL2 nvme   disk 
├─nvme0n1p1   260M                            nvme   part /boot/efi
├─nvme0n1p2    16M                            nvme   part 
├─nvme0n1p3 701.6G                            nvme   part 
├─nvme0n1p4   250G                            nvme   part 
└─nvme0n1p5     2G                            nvme   part 
nvme1n1     931.5G CT1000E100SSD8             nvme   disk 
├─nvme1n1p1   487M                            nvme   part 
└─nvme1n1p2   931G                            nvme   part /
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI/build-rpi5/tmp/deploy/images/raspberrypi5$ command -v bmaptool
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI/build-rpi5/tmp/deploy/images/raspberrypi5$ 

--------------------------------------------------------------------------------------

https://docs.yoctoproject.org/brief-yoctoprojectqs/index.html

Setup: https://www.youtube.com/watch?v=VH4y-wBOCPk

SSH Remote: https://www.youtube.com/watch?v=ltckiBV9FXg

sudo apt install build-essential chrpath cpio debianutils diffstat file gawk gcc git iputils-ping libacl1 liblz4-tool locales python3 python3-git python3-jinja2 python3-pexpect python3-pip python3-subunit socat texinfo unzip wget xz-utils zstd

## Download Yocto Build Poky
1. git clone git://git.yoctoproject.org/poky
2. cd poky; git checkout origin/scarthgap

## Download Layer RaspberryPi
3. git clone https://git.yoctoproject.org/meta-raspberrypi
4. cd meta-raspberrypi; git checkout origin/scarthgap

## Compile Source Code
5. source oe-init-build-env
6. vi conf/bblayers.conf
   Add Layer (/home/ranganadh/GITHUB/PROJECT27/YoctoLinuxPI3/poky/meta-raspberrypi)
7. vi conf/local.conf
   Add Machine or Drivers
   MACHINE ??= "raspberrypi3"
   LICENSE_FLAGS_ACCEPTED = "synaptics-killswitch"
   GPU_MEM = "16"
9. sudo apparmor_parser -R /etc/apparmor.d/unprivileged_userns
10. bitbake -c clean openssl; bitbake openssl; bitbake -c clean sqlite3; bitbake sqlite3;
11. sudo apparmor_parser -R /etc/apparmor.d/unprivileged_userns;bitbake rpi-test-image -c cleanall;
12. bitbake rpi-test-image

## Add Recipe for WIFI configuration
1. Add IMAGE_INSTALL_append = " wpa-supplicant" in local.conf
2. Create wpa_supplicant.conf in recipes-connectivity/wifi-config/files
         ctrl_interface=DIR=/var/run/wpa_supplicant GROUP=netdev
         update_config=1
         country=<Your_Country_Code>  # e.g., US, IN, etc.
         network={
             ssid="<Your_WiFi_SSID>"
             psk="<Your_WiFi_Password>"
         }
3. Create Recipe wifi-config in recipes-connectivity/wifi-config and create wifi-config.bb then add below contents
         DESCRIPTION = "WiFi configuration"
         LICENSE = "CLOSED"
         
         SRC_URI = "file://wpa_supplicant.conf"
         FILES_${PN} += "/etc/wpa_supplicant.conf"
         
         do_install() {
             install -d ${D}/etc
             install -m 0644 ${WORKDIR}/wpa_supplicant.conf ${D}/etc/wpa_supplicant.conf
}
4. Create .bbapend file in recipes-connectivity/wpa_supplicant as wpa-supplicant.bbappend then add below contents
         SYSTEMD_AUTO_ENABLE:wpa-supplicant = "enable"
         SYSTEMD_SERVICE:wpa-supplicant = "wpa_supplicant.service"

## Add Recipe for SSH configuration
5. IMAGE_INSTALL:append = " openssh"
6. mkdir -p meta-yourlayer/recipes-connectivity/openssh/
7. touch meta-yourlayer/recipes-connectivity/openssh/openssh_%.bbappend then add below contents
8. SYSTEMD_AUTO_ENABLE:append = " sshd"
   SYSTEMD_SERVICE:append = " sshd.service"
9. INHERIT += "extrausers"
   EXTRA_USERS_PARAMS = "usermod -P <password> root;" in local.conf

## Add Recipe for LCD configuration
10. IMAGE_INSTALL:append = " lcd-utils"

11. bitbake rpi-test-image

12. cd tmp/deploy/images/raspberrypi3; ls -l *.wic*
13. bzip2 -d -f rpi-test-image-raspberrypi3.rootfs.wic.bz2
14. ls -l *.wic*

## Flash RaspberryPi3 Image
13. ls -l /dev/sda
14. gparted &
15. sudo dd if=rpi-test-image-raspberrypi3.rootfs.wic of=/dev/mmcblk0 status=progress bs=4M
16. or sudo bmaptool copy rpi-test-image-raspberrypi3.rootfs.wic /dev/mmcblk0
17. cd /media/ranganadh/boot
18. vi config.txt ->
    enable uart=1
    dtparam=spi=on
    dtoverlay=spi0-1cs  # For SPI0 with 1 chip select
    #dtoverlay=spi0-1cs,cs0_pin=8,cs0_spidev=disabled
    sudo reboot

## Remote Access Raspberry Pi
1. ssh ranganadh@192.168.1.5 or ranganadh@raspberrypi.local

## Multiple Screens on Raspberry Pi via SSH
1. sudo apt-get install screen
2. screen -S session1
3. screen -r session1
4. screen -S session2
5. screen -ls
6. screen -XS my_session kill

## Copy Files between Raspberry Pi and Main Machine
1. scp myfile.txt ranganadh@192.168.1.5:project/
2. scp ranganadh@192.168.1.5:myfile.txt

https://www.raspberrypi.com/documentation/computers/linux_kernel.html#building
