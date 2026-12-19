#!/bin/sh
set -u

# Settings
LBU_CONF=/etc/lbu/lbu.conf
PICOTP_VID=2e8a
PICOTP_PID=000a

# Find RP2040 tty device
DEV="/dev/null"
for tty in /sys/class/tty/ttyACM*; do
    [ -e "$tty" ] || continue
    d="$tty/device/.."
    if [ "$(cat "$d/idVendor" 2>/dev/null)" = "$PICOTP_VID" ] && [ "$(cat "$d/idProduct" 2>/dev/null)" = "$PICOTP_PID" ]; then
        DEV="/dev/$(basename "$tty")"
        break
    fi
done
if [ -z "$DEV" ] || [ "$DEV" = "/dev/null" ]; then
    echo "Could not find RP2040 device!" >&2
else
    echo "Found RP2040 device: $DEV"
fi

# Get apkovl password
password=$(. "$LBU_CONF" && echo "$PASSWORD")
if [ -z "$password" ]; then
    echo "Could not read password from: $LBU_CONF" >&2
else
    echo "Read password from: $LBU_CONF"
fi

# Send password to RP2040
{
    echo "SET"
    echo "$password"
} > "$DEV"
if [ "$?" -ne 0 ]; then
    echo "Could not send password to: $DEV" >&2
else
    echo "Sent password to: $DEV"
fi

# Reboot
echo reboot
