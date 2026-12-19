# picotp

## Introduction

picotp is RP2040 firmware that turns a USB-connected microcontroller into a tiny, volatile secret holder. It stores exactly one secret in SRAM — never in flash — and forgets it the moment it's read, after a timeout, or when power is lost.

It's meant for things like feeding a one-time LUKS/FDE unlock password to a server across an unattended reboot: generate a fresh secret, store it on the device, trigger the reboot, and have the secret be read back exactly once during boot. The firmware itself doesn't know or care what the secret is for — it just holds an opaque string until it's consumed or expires.

## Hardware

Built for the [Pimoroni Tiny 2040](https://shop.pimoroni.com/products/tiny-2040) (RP2040), using its onboard RGB LED for status:

| Color  | Meaning |
|--------|---------|
| Green  | Idle, waiting for a command |
| Blue   | Receiving a secret (mid-`SET`) |
| Red    | Secret stored, armed |
| White  | Dispensing (`GET` in progress, about to reboot) |

The core firmware doesn't depend on Tiny 2040-specific hardware. Pin numbers and LED polarity live in `config.h` and can be edited directly for a different RP2040 board.

## Protocol

Plain ASCII lines over USB CDC serial, no framing, no authentication. Two commands:

**`SET`**
```
SET
<secret>
```
Sends the command on one line, the secret on the next. Overwrites whatever was previously stored. Responds with:
```
Secret (N bytes) is set.
```

**`GET`**
```
GET
```
Returns the stored secret on one line, then wipes it and reboots the device. If `GET` is never called, the secret is automatically forgotten (and the device reboots) after a configurable timeout.

Unrecognized input gets:
```
Unknown command.
```
