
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
# Root filesystem size: 8 GiB
IMAGE_ROOTFS_SIZE = "8388608"
# Root filesystem overhead
IMAGE_OVERHEAD_FACTOR = "1.0"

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
bitbake -e core-image-base | grep '^IMAGE_ROOTFS_SIZE='
bitbake -e core-image-base | grep '^IMAGE_OVERHEAD_FACTOR='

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
ls -lh core-image-base-raspberrypi5.rootfs.wic.bz2
bzip2 -dc core-image-base-raspberrypi5.rootfs.wic.bz2 | wc -c

STEP 8: Flash Yocto Linux to a MicroSD Card
Insert the microSD card and execute:
lsblk -o NAME,SIZE,MODEL,TRAN,TYPE,MOUNTPOINTS
sudo apt update
sudo apt install -y bmap-tools
command -v bmaptool
bmaptool --version

ls -lh core-image-base-raspberrypi5.rootfs.wic.*
lsblk -o NAME,SIZE,MODEL,TRAN,TYPE,MOUNTPOINTS /dev/sda
sudo umount /dev/sda1
sudo umount /dev/sda2
sudo bmaptool copy \
    --bmap core-image-base-raspberrypi5.rootfs.wic.bmap \
    core-image-base-raspberrypi5.rootfs.wic.bz2 \
    /dev/sda
sync
lsblk -o NAME,SIZE,FSTYPE,LABEL,MOUNTPOINTS /dev/sda
udisksctl power-off -b /dev/sda

After flashing succeeds:
Safely eject the microSD card.
Insert it into the Raspberry Pi 5.
Connect the HDMI monitor.
Connect the USB keyboard.
Connect Ethernet if available.
Connect the Raspberry Pi 5 power supply.

STEP 9: Raspberry Pi 5 Boot Verification

Poky (Yocto Project Reference Distro) 10.22 raspberrypi5 tty1

raspberrypi5 login: root

echo "========== KERNEL =========="
uname -a
echo "========== ARCHITECTURE =========="
uname -m
echo "========== OS =========="
cat /etc/os-release
echo "========== MEMORY =========="
free -h
echo "========== STORAGE =========="
lsblk
echo "========== SYSTEMD =========="
systemctl is-system-running
echo "========== NETWORK =========="
ip addr
echo "========== BOOT ERRORS =========="
journalctl -b -p err --no-pager

echo "========== DEVICE GROUPS =========="
grep -E '^(i2c|spi|gpio):' /etc/group
echo "========== DRM DEVICES =========="
ls -l /dev/dri/
echo "========== FRAMEBUFFER =========="
ls -l /dev/fb*
echo "========== FAILED SERVICES =========="
systemctl --failed
echo "========== STORAGE =========="
cat /proc/partitions
echo "========== ROOT FILESYSTEM =========="
df -h
echo "========== ETHERNET =========="
cat /sys/class/net/eth0/carrier

df -h .
bunzip2 -kc core-image-base-raspberrypi5.rootfs.wic.bz2 \
    > core-image-base-rpi5-inspect.wic
fdisk -l core-image-base-rpi5-inspect.wic
rm core-image-base-rpi5-inspect.wic

STEP 10: Platform Software Development
cd ~/Ranganadh/Yocto/PROJECT-RPI
ls -ld meta-platform meta-bootloader meta-dataloader meta-application
SHELL>
for layer in meta-platform meta-bootloader meta-dataloader meta-application
do
    echo "========== $layer =========="
    find "$layer" -maxdepth 3 -type f | sort
done
for layer in meta-platform meta-bootloader meta-dataloader meta-application
do
    echo "========== $layer =========="

    if [ -f "$layer/conf/layer.conf" ]; then
        cat "$layer/conf/layer.conf"
    else
        echo "Layer configuration not created"
    fi
done

cd ~/Ranganadh/Yocto/PROJECT-RPI
source poky/oe-init-build-env build-rpi5
bitbake-layers add-layer ../meta-platform
bitbake-layers add-layer ../meta-bootloader
bitbake-layers add-layer ../meta-dataloader
bitbake-layers add-layer ../meta-application
bitbake-layers show-layers
bitbake -p
bitbake -e core-image-base | grep -E '^(MACHINE|DISTRO|INIT_MANAGER|IMAGE_ROOTFS_SIZE)='

cd ~/Ranganadh/Yocto/PROJECT-RPI
mkdir -p meta-platform/recipes-platform/system-manager/files
meta-platform/
└── recipes-platform/
    └── system-manager/
        ├── system-manager_1.0.bb
        └── files/
            ├── system-manager.cpp
            └── system-manager.service
vi meta-platform/recipes-platform/system-manager/files/system-manager.cpp
vi meta-platform/recipes-platform/system-manager/files/system-manager.service
vi meta-platform/recipes-platform/system-manager/system-manager_1.0.bb

cd ~/Ranganadh/Yocto/PROJECT-RPI
source poky/oe-init-build-env build-rpi5
bitbake-layers show-recipes system-manager
bitbake system-manager

echo "========== USER NAMESPACE =========="
cat /proc/sys/kernel/unprivileged_userns_clone
echo "========== APPARMOR RESTRICTION =========="
cat /proc/sys/kernel/apparmor_restrict_unprivileged_userns
echo "========== VIRTUALIZATION =========="
systemd-detect-virt
echo "========== UID MAP =========="
cat /proc/self/uid_map
echo "========== APPARMOR LOGS =========="
sudo journalctl -k --since "15 minutes ago" --no-pager | grep -Ei 'apparmor|userns|DENIED'

sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=0
cat /proc/sys/kernel/apparmor_restrict_unprivileged_userns
source poky/oe-init-build-env build-rpi5
bitbake system-manager

cd ~/Ranganadh/Yocto/PROJECT-RPI
vi meta-platform/recipes-core/images/rpi5-platform-image.bb

source poky/oe-init-build-env build-rpi5
bitbake-layers show-recipes rpi5-platform-image
bitbake -e rpi5-platform-image | grep '^IMAGE_INSTALL='
bitbake rpi5-platform-image
sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=1
cat /proc/sys/kernel/apparmor_restrict_unprivileged_userns

ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI/build-rpi5$ \bitbake-layers show-recipes rpi5-platform-image
NOTE: Starting bitbake server...
Loading cache: 100% |############################################################################################################| Time: 0:00:00
Loaded 4769 entries from dependency cache.
Parsing recipes: 100% |##########################################################################################################| Time: 0:00:00
Parsing of 2852 .bb files complete (2851 cached, 1 parsed). 4770 targets, 154 skipped, 0 masked, 0 errors.
=== Matching recipes: ===
rpi5-platform-image:
  meta-platform        1.0
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI/build-rpi5$ bitbake -e rpi5-platform-image | grep '^IMAGE_INSTALL='
IMAGE_INSTALL="    packagegroup-core-boot     packagegroup-base-extended               system-manager"
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI/build-rpi5$ bitbake rpi5-platform-image
Loading cache: 100% |############################################################################################################| Time: 0:00:00
Loaded 4770 entries from dependency cache.
NOTE: Resolving any missing task queue dependencies

Build Configuration:
BB_VERSION           = "2.8.1"
BUILD_SYS            = "x86_64-linux"
NATIVELSBSTRING      = "universal"
TARGET_SYS           = "aarch64-poky-linux"
MACHINE              = "raspberrypi5"
DISTRO               = "poky"
DISTRO_VERSION       = "5.0.22"
TUNE_FEATURES        = "aarch64 crypto cortexa76"
TARGET_FPU           = ""
meta                 
meta-poky            
meta-yocto-bsp       = "scarthgap:682da15addebe9292c26e9d0f3877fd2712fa7b5"
meta-raspberrypi     = "scarthgap:6c594d124ffb271742df6d846f7cea64962f1b45"
meta-oe              
meta-python          
meta-networking      
meta-multimedia      = "scarthgap:4cfdccb464215941c86909ed2539908d6e264adb"
meta-platform        
meta-bootloader      
meta-dataloader      
meta-application     = "raspberrypi5:3e7b64309a88acaa4ec8d4a791aa67bbf6facf1a"

Sstate summary: Wanted 5 Local 0 Mirrors 0 Missed 5 Current 2600 (0% match, 99% complete)#############################           | ETA:  0:00:00
Initialising tasks: 100% |#######################################################################################################| Time: 0:00:01
NOTE: Executing Tasks
ERROR: PermissionError: [Errno 1] Operation not permitted

During handling of the above exception, another exception occurred:

Traceback (most recent call last):
  File "/home/ranganadh/Ranganadh/Yocto/PROJECT-RPI/poky/bitbake/bin/bitbake-worker", line 278, in child
    bb.utils.disable_network(uid, gid)
  File "/home/ranganadh/Ranganadh/Yocto/PROJECT-RPI/poky/bitbake/lib/bb/utils.py", line 1706, in disable_network
    with open("/proc/self/uid_map", "w") as f:
PermissionError: [Errno 1] Operation not permitted

ERROR: Task (/home/ranganadh/Ranganadh/Yocto/PROJECT-RPI/meta-platform/recipes-core/images/rpi5-platform-image.bb:do_collect_spdx_deps) failed with exit code '1'
NOTE: Tasks Summary: Attempted 4557 tasks of which 4553 didn't need to be rerun and 1 failed.

Summary: 1 task failed:
  /home/ranganadh/Ranganadh/Yocto/PROJECT-RPI/meta-platform/recipes-core/images/rpi5-platform-image.bb:do_collect_spdx_deps
Summary: There was 1 ERROR message, returning a non-zero exit code.
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI/build-rpi5$ sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=0
kernel.apparmor_restrict_unprivileged_userns = 0
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI/build-rpi5$ bitbake rpi5-platform-image
Loading cache: 100% |############################################################################################################| Time: 0:00:00
Loaded 4770 entries from dependency cache.
NOTE: Resolving any missing task queue dependencies

Build Configuration:
BB_VERSION           = "2.8.1"
BUILD_SYS            = "x86_64-linux"
NATIVELSBSTRING      = "universal"
TARGET_SYS           = "aarch64-poky-linux"
MACHINE              = "raspberrypi5"
DISTRO               = "poky"
DISTRO_VERSION       = "5.0.22"
TUNE_FEATURES        = "aarch64 crypto cortexa76"
TARGET_FPU           = ""
meta                 
meta-poky            
meta-yocto-bsp       = "scarthgap:682da15addebe9292c26e9d0f3877fd2712fa7b5"
meta-raspberrypi     = "scarthgap:6c594d124ffb271742df6d846f7cea64962f1b45"
meta-oe              
meta-python          
meta-networking      
meta-multimedia      = "scarthgap:4cfdccb464215941c86909ed2539908d6e264adb"
meta-platform        
meta-bootloader      
meta-dataloader      
meta-application     = "raspberrypi5:3e7b64309a88acaa4ec8d4a791aa67bbf6facf1a"

Sstate summary: Wanted 4 Local 0 Mirrors 0 Missed 4 Current 2601 (0% match, 99% complete)#############################           | ETA:  0:00:00
Initialising tasks: 100% |#######################################################################################################| Time: 0:00:01
NOTE: Executing Tasks
NOTE: Tasks Summary: Attempted 5406 tasks of which 5391 didn't need to be rerun and all succeeded.
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI/build-rpi5$ sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=1
kernel.apparmor_restrict_unprivileged_userns = 1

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
