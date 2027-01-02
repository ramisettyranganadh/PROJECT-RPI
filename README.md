# PROJECT-RPI

Yocto Scarthgap image for Raspberry Pi 5. The image includes the platform
services, Qt dashboard, HDMI plus LCDWiki MPI3501 SPI display support, and a
dashboard-only HTTPS updater.

## 1. Install build dependencies

On Ubuntu, install the Yocto host packages:

```sh
sudo apt update
sudo apt install -y \
    gawk wget git diffstat unzip texinfo gcc build-essential chrpath socat \
    cpio python3 python3-pip python3-pexpect python3-git python3-jinja2 \
    xz-utils debianutils iputils-ping libegl1-mesa-dev libsdl2-dev \
    python3-subunit zstd liblz4-tool file locales
```

## 2. Get the project and pinned layers

For a new checkout:

```sh
git clone --recurse-submodules \
    --branch raspberrypi5 \
    https://github.com/ramisettyranganadh/PROJECT-RPI.git
cd PROJECT-RPI
```

For an existing checkout:

```sh
git pull --ff-only
git submodule update --init --recursive
```

Upstream layers are pinned as submodules. Project layers (`meta-platform`,
`meta-application`, `meta-bootloader`, and `meta-dataloader`) are tracked in
this repository.

## 3. Configure and build

Start with a fresh build directory so the project configuration replaces
Poky's defaults:

```sh
source poky/oe-init-build-env build-rpi5
cp ../config/bblayers.conf.sample conf/bblayers.conf
cp ../config/local.conf conf/local.conf
bitbake-layers show-layers
bitbake rpi5-platform-image
```

The generated build directory is ignored by Git. The build downloads sources
and can take a long time; keep network access and sufficient disk space
available.

The image, compressed WIC file, bmap, and package manifest are generated under:

```text
build-rpi5/tmp/deploy/images/raspberrypi5/
```

## 4. Flash the image

On the build host, locate the SD card and identify its **whole-disk** device:

```sh
lsblk -o NAME,SIZE,MODEL,TRAN,TYPE,MOUNTPOINTS
```

Use the matching timestamped `.wic.bz2` image and `.wic.bmap` from the deploy
directory. Unmount any mounted partitions on the card. Set `DEVICE` to the
verified whole-disk device (not a partition), then inspect it again before
writing:

```sh
sudo apt install -y bmap-tools
# Run from the repository root in a host terminal.
cd build-rpi5/tmp/deploy/images/raspberrypi5
IMAGE="$(ls -1t rpi5-platform-image-raspberrypi5.rootfs-*.wic.bz2 | head -n 1)"
BMAP="${IMAGE%.bz2}.bmap"
DEVICE=/dev/sdX

ls -lh "$IMAGE" "$BMAP"
lsblk -o NAME,SIZE,MODEL,TRAN,TYPE,MOUNTPOINTS "$DEVICE"
```

Replace `/dev/sdX` with the verified SD-card device. Check the displayed image
and device before proceeding. **The following command erases the selected
device.** Proceed only after confirming `DEVICE` is the SD card:

```sh
sudo bmaptool copy --bmap "$BMAP" "$IMAGE" "$DEVICE"
sync
sudo udisksctl power-off -b "$DEVICE"
```

Wait for the power-off command to finish before removing the card. If it reports
that the device is busy, unmount any card partitions and retry. If your host
does not provide `udisksctl`, use its desktop eject option or wait until all
disk activity has stopped before removing it. Then insert the card into the Pi
and connect HDMI, the SPI TFT, and power.

## 5. Check the Pi, displays, and touch

After boot:

```sh
systemctl status rpi5-gui.service rpi5-gui-tft.service --no-pager
ls -l /dev/fb* /dev/input/tft-touch
```

The dashboard has a **Touch test** area. Tap it on the TFT and check the
reported coordinates, including the corners. The display and touch setup is
configured in [`meta-platform`](./meta-platform/recipes-bsp/bootfiles/rpi-config_git.bbappend)
and [`meta-application`](./meta-application/recipes-application/rpi5-gui).
Physical panel orientation and touch alignment must be confirmed on the
device.

If either display or touch does not work, inspect:

```sh
journalctl -b -u rpi5-gui.service -u rpi5-gui-tft.service --no-pager
systemctl --failed
```

## 6. Configure dashboard updates over Ethernet

The updater installs only the `rpi5-gui` RPM; it does not update the OS. An
HTTPS update server is required. Publish the RPM and manifest from the same
HTTPS origin, using a certificate trusted by the Pi.

The image includes dashboard version `1.1-r0`, so publishing that same version
will not offer an update. For a new release, rename the GUI recipe in
[`meta-application/recipes-application/rpi5-gui`](./meta-application/recipes-application/rpi5-gui)
to use the new version (for example, `rpi5-gui_1.2.bb`), build it with
`bitbake rpi5-gui`, and publish the resulting RPM. The manifest version must
exactly match the RPM's version and release. The example below shows a
hypothetical `1.2-r0` release.

Configure `/etc/rpi5-dataloader.conf` on the Pi:

```ini
MANIFEST_URL=https://updates.example.com/rpi5-gui.json
```

The manifest must declare the RPM version, URL, and SHA-256 digest:

```json
{
  "package": "rpi5-gui",
  "version": "1.2-r0",
  "url": "https://updates.example.com/rpi5-gui-1.2-r0.cortexa76.rpm",
  "sha256": "<sha256-of-the-rpm>"
}
```

Generate the digest on the build host with:

```sh
sha256sum build-rpi5/tmp/deploy/rpm/cortexa76/rpi5-gui-1.2-r0.cortexa76.rpm
```

On the dashboard, select **Check for updates**, then **Install** if an update
is available. To troubleshoot:

```sh
systemctl status rpi5-dashboard-updater.service --no-pager
journalctl -b -u rpi5-dashboard-updater.service --no-pager
cat /var/lib/rpi5-dashboard-updater/status.json
```

This package updater does not provide automatic rollback. Use an A/B update
design for whole-image upgrades.
