# picotp

## Introduction

Picotp is a firmware that turns a USB-connected rp2040 device into a tiny, volatile secret holder. 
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
