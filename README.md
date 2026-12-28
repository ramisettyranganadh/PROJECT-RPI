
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

dependency.sh  meta-application  meta-dataloader  meta-platform  poky  README.md  ToolsInstallations
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI$ git clone -b scarthgap \
https://github.com/agherzan/meta-raspberrypi.git
Cloning into 'meta-raspberrypi'...
remote: Enumerating objects: 13378, done.
remote: Counting objects: 100% (2558/2558), done.
remote: Compressing objects: 100% (1097/1097), done.
remote: Total 13378 (delta 1842), reused 1507 (delta 1455), pack-reused 10820 (from 3)
Receiving objects: 100% (13378/13378), 4.36 MiB | 5.82 MiB/s, done.
Resolving deltas: 100% (7444/7444), done.
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI$ git clone -b scarthgap \
https://github.com/openembedded/meta-openembedded.git
Cloning into 'meta-openembedded'...
remote: Enumerating objects: 361210, done.
remote: Counting objects: 100% (9624/9624), done.
remote: Compressing objects: 100% (1933/1933), done.
remote: Total 361210 (delta 8279), reused 8210 (delta 7660), pack-reused 351586 (from 2)
Receiving objects: 100% (361210/361210), 103.05 MiB | 10.30 MiB/s, done.
Resolving deltas: 100% (220983/220983), done.
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI$ git -C meta-raspberrypi branch --show-current
git -C meta-raspberrypi log -1 --oneline
scarthgap
6c594d1 (HEAD -> scarthgap, origin/scarthgap) rpi-eeprom: Update to v2025.07.17-2712
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI$ git -C meta-openembedded branch --show-current
git -C meta-openembedded log -1 --oneline
scarthgap
4cfdccb464 (HEAD -> scarthgap, origin/scarthgap) ttf-noto-emoji: disable git LFS fetching
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI$ ls meta-raspberrypi/conf/machine/ | grep raspberrypi5
raspberrypi5.conf
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI$ 
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI$ ls
dependency.sh  meta-application  meta-dataloader  meta-openembedded  meta-platform  meta-raspberrypi  poky  README.md  ToolsInstallations
ranganadh@LEGION:~/Ranganadh/Yocto/PROJECT-RPI$ 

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
