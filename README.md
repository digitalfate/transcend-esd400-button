# Transcend ESD400 Backup Button Handler

Lightweight C utility for Linux that intercepts the physical **"One Touch Auto-Backup"** button press on the **Transcend ESD400** external SSD via `libusb` and triggers a custom user script.

Tested on **Ubuntu 24.04 (riscv64)**, compatible with standard Linux architectures (`x86_64`, `arm64`, `riscv64`).

## Dependencies

* `gcc` and `make`
* `libusb-1.0` development library
* `pkg-config`

On Ubuntu / Debian, install them with:
```bash
sudo apt update
sudo apt install build-essential libusb-1.0-0-dev pkg-config
```

## Build & Install

1. Clone or download this repository:
   ```bash
   git clone https://github.com
   cd transcend-esd400-button
   ```

2. Compile the binary:
   ```bash
   make
   ```

3. *(Optional)* Install system-wide to `/usr/local/bin`:
   ```bash
   sudo make install
   ```

## Usage

Run the utility (requires root privileges or a configured `udev` rule to access the USB device):

```bash
sudo ./esd400-button /path/to/your/backup-script.sh
```

*(Note: Update the command-line arguments above if your binary accepts parameters differently).*

## License

This project is licensed under the MIT License.
