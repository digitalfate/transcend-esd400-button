# Transcend ESD400 Backup Button Handler

Lightweight C daemon/utility for Linux that monitors the physical **"One Touch Auto-Backup"** button (`174c:07d1`) on the **Transcend ESD400** external SSD via `libusb` and runs a custom script in the background when pressed.

Tested on **Ubuntu 24.04 (riscv64)**, compatible with standard Linux architectures (`x86_64`, `arm64`, `riscv64`).

## Repository Contents

* `esd400-button.c` — main USB button polling utility
* `esd400-button.service` — `systemd` service unit
* `99-esd400.rules` — `udev` rule for USB device permissions
* `on-press.sh` — example user script executed on button press
* `Makefile` — build and installation script

## Dependencies

* `gcc` and `make`
* `libusb-1.0` development library
* `pkg-config`

On Ubuntu / Debian, install them with:
```bash
sudo apt update
sudo apt install build-essential libusb-1.0-0-dev pkg-config
```
## Protocol Details

The utility polls the button state via a USB control transfer to **EP0** (`174c:07d1`, ASMedia USB-SATA bridge):

* `bmRequestType`: `0x80` (`0xC0` also works)
* `bRequest`: `0x06` (`GET_DESCRIPTOR`)
* `wValue`: `0x03FF`
* `wIndex`: `0x0001`
* `wLength`: `16`

**Response payload:**
* `55 55 ...` — button released
* `AA AA ...` — button pressed

## Build & Install

1. Clone this repository:
   ```bash
   git clone https://github.com/digitalfate/transcend-esd400-button
   cd transcend-esd400-button
   ```

2. Compile the binary:
   ```bash
   make
   ```

3. Install the binary, `udev` rule, `systemd` unit, and default script:
   ```bash
   sudo make install
   ```

## Configuration & Usage

1. Edit `/etc/esd400-button/on-press.sh` to add your backup commands (e.g., `rsync` or custom scripts).
2. Enable and start the background service:
   ```bash
   sudo systemctl daemon-reload
   sudo systemctl enable --now esd400-button.service
   ```
3. Check service status or logs:
   ```bash
   sudo systemctl status esd400-button.service
   cat /var/log/esd400-button.log
   ```

## Uninstall

```bash
sudo systemctl disable --now esd400-button.service
sudo make uninstall
```

## License

This project is licensed under the MIT License.
