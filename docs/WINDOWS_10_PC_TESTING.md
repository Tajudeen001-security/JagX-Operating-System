# Phoenix X1 Desktop — Windows 10 PC Testing Guide

This is the first test target for Phoenix X1. Mobile/AOSP testing is deliberately postponed until the desktop prototype is stable.

## What this test is

The current repository has an experimental 32-bit x86 Multiboot2 kernel and GRUB ISO path. This guide tests that existing PC prototype in QEMU on a Windows 10 computer. It is not yet the finished graphical desktop and it is not the Raspberry Pi CM4 ARM64 image.

## Safe testing rule

Run Phoenix X1 inside QEMU first. Do not flash the ISO to a USB drive, change Windows boot settings, repartition a disk, or install it over Windows. Keep the Windows installation untouched.

## Download the successful GitHub build

The GitHub Actions workflow produces an artifact named `phoenix-x1-pc-test-images` and retains it for 14 days.

1. Open the repository's [Actions page](https://github.com/Tajudeen001-security/JagX-Operating-System/actions).
2. Open the successful run named **JagX OS desktop build and CI** (use the latest run with a green check).
3. Scroll to **Artifacts** and download `phoenix-x1-pc-test-images`.
4. Extract the ZIP archive. It should contain `jagx.iso` and `jagx.kernel`.
5. Keep the extracted files in a simple folder, for example `C:\\PhoenixX1-Test\\`.

Do not use an artifact from a failed or older run when a newer successful build is available.

## Option A — Run QEMU directly on Windows 10

1. Install a Windows build of QEMU from its official distribution source. During installation, note the folder containing `qemu-system-i386.exe`.
2. Open PowerShell.
3. Change to the folder containing the extracted ISO. Example:
   ```powershell
   cd C:\\PhoenixX1-Test
   ```
4. Start the virtual PC:
   ```powershell
   & "C:\\Program Files\\qemu\\qemu-system-i386.exe" -machine pc -m 512M -cdrom .\\jagx.iso -boot d -vga std -no-reboot
   ```
   If QEMU was installed in a different folder, replace only the executable path with its actual location.
5. A QEMU window should open. Observe the GRUB boot screen and then the kernel display. Do not select any option that writes to your physical disk.

To close the virtual machine, close the QEMU window. The `-no-reboot` option makes a guest reset easier to notice.

## Option B — Build in WSL2 Ubuntu

Use this if you want to rebuild the source yourself rather than use the downloadable artifact.

1. Install WSL2 and Ubuntu.
2. Open Ubuntu and install dependencies:
   ```bash
   sudo apt update
   sudo apt install -y git build-essential gcc-multilib binutils nasm make grub-pc-bin xorriso mtools
   ```
3. Clone the repository:
   ```bash
   git clone https://github.com/Tajudeen001-security/JagX-Operating-System.git
   cd JagX-Operating-System
   ```
4. Build the PC prototype:
   ```bash
   cd kernel
   make clean
   make
   make iso
   ```
5. The ISO will be at `boot/jagx.iso` relative to the repository root. On Windows, open the WSL files through File Explorer using `\\\\wsl$\\Ubuntu\\home\\<your-linux-user>\\JagX-Operating-System\\boot\\`, then run that ISO with Windows QEMU using Option A.

The current kernel console is VGA-based. Use a visible QEMU display; do not expect the kernel messages to appear in a serial terminal.

## What to record during testing

- Does the GRUB menu appear?
- Does the kernel start without resetting or hanging?
- Does the JagX OS text console appear?
- Does the framebuffer/desktop or lock screen appear?
- Do keyboard and mouse input work?
- Does the system remain stable for 10 minutes?
- Exact error text and a screenshot if anything fails.

A successful compile and ISO creation are not proof of a successful boot. Record what actually appears in the QEMU window.

## Next test stages

1. Boot the downloaded x86 PC prototype in QEMU.
2. Fix actual boot or runtime failures before adding more features.
3. Add repeatable automated boot checks after the guest has a reliable test signal.
4. Only after desktop stability, continue the separate ARM64 CM4 port.
5. Begin mobile/AOSP device testing later, as a separate phase.

## Current limitations

- The existing PC kernel is experimental and does not represent a production-ready operating system.
- A successful compile or ISO creation does not prove that every device driver, application, security feature, or graphical component works.
- The CM4 requires its own ARM64 boot path, board configuration, device tree, and hardware validation.
- The Android edition requires a real AOSP build and a supported device target; the launcher prototype alone is not an OS image.
