# PicOTP

## Introduction

PicOTP is a firmware that turns a USB-connected rp2040 device into a tiny, volatile secret holder. 
It stores exactly one secret in sram and forgets it the moment it's read, after a timeout, or when 
power is lost.

It's meant for things like feeding an unlock password to a full-disk encrypted server across an 
unattended reboot. E.g. generate a new LUKS password, store it on the rp2040, reboot, read it 
out from the rp2040, unlock disk(s) and remove the password from LUKS.

To ensure the secret is fully forgotten and does not persist somewhere due to a programming error, 
the rp2040 is rebooted whenever the secret is to be forgotten (when it is read out, or when it 
times out). Nothing is stored to flash, so cutting power will also forget the secret.

## Hardware

Built for the [Pimoroni Tiny 2040](https://shop.pimoroni.com/products/tiny-2040) (RP2040), using its 
onboard RGB LED for status:

| Color  | Meaning |
|--------|---------|
| Green  | Idle, waiting for a command |
| Blue   | Receiving a secret |
| Red    | Secret stored |
| White  | Secret read, about to reboot |

The core firmware doesn't depend on Tiny 2040-specific hardware and probably works just fine with 
other similar rp2040 USB-devices, just edit config.h and CMakeLists.txt as needed.

## Protocol

Plain ASCII over USB serial. Two commands are supported:

**`SET`**
```
SET
<secret>
```
Sends the command on one line, the secret on the next. Overwrites whatever was previously stored, if any.
Schedules a reboot so the secret will be forgotten from the rp2040 after a while.

**`GET`**
```
GET
```
Reads out the stored secret and reboots the device immediately so the secret will be forgotten from 
the rp2040.

### Example

Using [picocom](https://github.com/npat-efault/picocom) to talk to the device directly:

```
user@host:~# picocom -b 115200 --omap crlf --echo /dev/ttyACM0
...
Terminal ready
SET
foobar
Secret (6 bytes) is set.

Ready to receive command.
GET
foobar
```

## Troubleshooting

**Device spams "Unknown command." in a tight loop with no input, and eventually disconnects:** check whether a getty is configured to respawn on the device's tty. On OpenRC/sysvinit hosts:
```
grep ttyACM /etc/inittab
```
If a line like `ttyACM0::respawn:/sbin/getty ...` shows up, remove it — the getty fights the firmware over the same port every time it (re)spawns, which looks exactly like random noise and spontaneous reboots. Reload init after removing it (`kill -HUP 1`) rather than rebooting the whole host.

**The getty line keeps coming back after every reboot, even after removing it from `/etc/inittab`:** this is `mdev` re-adding it, not a persistence issue. Alpine's `mdev` has a hotplug rule meant for USB-to-serial console adapters: whenever a new tty device node appears, it appends a respawn line to `/etc/inittab` and HUPs init automatically. Since the picotp device re-enumerates on every boot, the line gets reinserted every time regardless of your edit. Check:
```
grep -i tty /etc/mdev.conf
```
and narrow or remove whichever rule matches `ttyACM*` so it stops firing for this device (keep it for `ttyUSB*` etc. if you rely on it elsewhere). Remember to `lbu commit` the fix — in diskless mode, an uncommitted edit reverts on reboot just as surely as mdev re-adding it would.

# Alpine Linux (diskless)

Host-side integration for Alpine Linux in diskless mode, used to feed the apkovl decryption
password to the host across an unattended reboot. The pieces live under `scripts/alpine/`,
laid out as a direct drop-in onto the root filesystem.

**Requires [mkinitfs-dropbear](https://github.com/jarpatus/alpine-mkinitfs-dropbear) to be
installed first** — it provides the `dropbear` mkinitfs feature and the
`/etc/mkinitfs/unpack.d/` hook mechanism that `picotp.sh` relies on. picotp will not work
without it.

1. Copy the drop-in files onto the host:
   ```
   cp -a scripts/alpine/etc/mkinitfs/features.d/picotp.modules /etc/mkinitfs/features.d/
   cp -a scripts/alpine/etc/mkinitfs/unpack.d/picotp.sh         /etc/mkinitfs/unpack.d/
   cp -a scripts/alpine/usr/local/sbin/reboot-picotp             /usr/local/sbin/
   ```
2. Add the `picotp` feature to `/etc/mkinitfs/mkinitfs.conf`'s `features=` line (see
   `scripts/alpine/etc/mkinitfs/mkinitfs.conf.picotp` for an example) — merge it in, don't
   overwrite your existing `mkinitfs.conf`.
3. Regenerate the initramfs so the new feature and hook are actually baked in (stock `mkinitfs`
   is enough, no custom invocation needed):
   ```
   mkinitfs
   ```
4. Persist everything:
   ```
   lbu commit
   ```

From then on, run `/usr/local/sbin/reboot-picotp` before rebooting the host — it reads the
apkovl password from `/etc/lbu/lbu.conf`, sends it to the picotp device, and reboots
unconditionally regardless of whether the send succeeded.

