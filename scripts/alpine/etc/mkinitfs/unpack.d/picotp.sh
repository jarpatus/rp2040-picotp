#!/bin/sh
#
# PicOTP password getter. Reads a one-shot password from an RP2040 device
# over USB serial.
#
ovl="$1"
fifo="$2"
root="$3"
vid=2e8a
pid=000a
pass=
dev=

# Find PicOTP
for d in /sys/class/tty/ttyACM*; do
	[ -d "$d" ] || continue
	devdir="$d/device/.."
	[ "$(cat "$devdir/idVendor" 2>/dev/null)" = "$vid" ] || continue
	[ "$(cat "$devdir/idProduct" 2>/dev/null)" = "$pid" ] || continue
	dev="/dev/${d##*/}"
	break
done
if [ -z "$dev" ]; then
	printf 'PicOTP device not found!\n' >&2
	exit 0
else
	printf 'PicOTP device found: %s\n' "$dev" >&2
fi

# Send GET
printf 'Send GET to PicOTP for getting passphrase for %s...\n' "$ovl" >&2
exec 3<>"$dev"
printf 'GET\n' >&3

# Read response
read -r pass <&3
exec 3<&-

# If we got non-blank response, output it to fifo
[ -n "$pass" ] && printf '%s\n' "$pass" > "$fifo"
