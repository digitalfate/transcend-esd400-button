#!/bin/bash
# Triggered when the Backup button on Transcend ESD400 is pressed
set -e
exec >> /var/log/esd400-button.log 2>&1
echo "=== $(date) BUTTON PRESSED ==="

# Put your backup logic here. Examples:
# rsync -a /home/user/Documents /mnt/esd400/backup/
# systemctl start backup.service
# /usr/local/bin/my-backup.sh
