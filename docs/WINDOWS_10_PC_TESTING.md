# Phoenix X1 Desktop — Windows 10 PC Testing Guide

This is the first test target for Phoenix X1. Mobile/AOSP testing is deliberately postponed until the desktop prototype is stable.

## What this test is

The current repository has an experimental 32-bit x86 Multiboot2 kernel and GRUB ISO path. This guide tests that existing PC prototype in QEMU on a Windows 10 computer. It is not yet the finished graphical desktop and it is not the Raspberry Pi CM4 ARM64 image.

## Safe testing rule

Run Phoenix X1 inside QEMU first. Do not flash the ISO to a USB drive, change Windows boot settings, repartition a disk, or install it over Windows. Keep the Windows installation untouched.

## Recommended Windows setup

1. Use a 64-bit Windows 10 PC with hardware virtualization enabled in firmware.
2. Install WSL2 and Ubuntu from the Microsoft Store, or use an existing Ubuntu WSL2 installation.
3. Open Ubuntu and update packages:
   ```bash
   sudo apt update
   sudo apt install -y git build-essential gcc-multilib binutils nasm make grub-pc-bin xorriso mtools qemu-system-x86
   ```
4. Clone the repository:
   ```bash
   git clone https://github.com/Tajudeen001-security/JagX-Operating-System.git
   cd JagX-Operating-System
   ```
5. Build the PC prototype:
   ```bash
   cd kernel
   make clean
   make
   make iso
   ```
6. Start the ISO in QEMU:
   ```bash
   qemu-system-i386 -cdrom ../boot/jagx.iso -m 256M -serial stdio
   ```

If QEMU cannot open a graphical window from the WSL session, use the QEMU package's supported display backend on your PC, or run QEMU directly in Windows after downloading the official QEMU Windows build. Do not change the kernel build target to ARM64 for this PC test.

## What to record during testing

- Does the GRUB menu appear?
- Does the kernel start without resetting or hanging?
- Is serial output visible?
- Does the framebuffer/desktop appear?
- Do keyboard and mouse input work?
- Does the system remain stable for 10 minutes?
- Exact error text and a screenshot if anything fails.

## Next test stages

1. Build and boot the x86 PC prototype in QEMU.
2. Fix actual compile/boot failures before adding more features.
3. Add repeatable automated boot checks where possible.
4. Only after desktop stability, continue the separate ARM64 CM4 port.
5. Begin mobile/AOSP device testing later, as a separate phase.

## Current limitations

- The existing PC kernel is experimental and does not represent a production-ready operating system.
- A successful compile or ISO creation does not prove that every device driver, application, security feature, or graphical component works.
- The CM4 requires its own ARM64 boot path, board configuration, device tree, and hardware validation.
- The Android edition requires a real AOSP build and a supported device target; the launcher prototype alone is not an OS image.
