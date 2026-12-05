# JagX OS experimental x86 Multiboot2 kernel.
# This target is for PC/QEMU development. It is not the CM4 ARM64 target.

ifeq ($(shell command -v i686-elf-gcc 2>/dev/null),)
  CC := gcc -m32
else
  CC := i686-elf-gcc
endif

ifeq ($(shell command -v i686-elf-ld 2>/dev/null),)
  LD := ld -m elf_i386
else
  LD := i686-elf-ld
endif

NASM ?= nasm

CFLAGS = -std=gnu99 -ffreestanding -O2 -Wall -Wextra -fno-stack-protector -fno-pic -mno-red-zone \
  -I arch/x86_64 -I mm -I fs -I syscall -I ../compositor -I ../net -I ../userland -I ../crypto \
  -I ../mobile -I ../mobile/hal -I ../apps -I ../i18n -I ../drivers -I ../pkg -I ../browser -I ../sdk \
  -I ../auth -I ../system
LDFLAGS = -T linker.ld -nostdlib
OBJS = arch/x86_64/boot.o arch/x86_64/gdt.o arch/x86_64/idt.o arch/x86_64/pic.o \
  arch/x86_64/timer.o arch/x86_64/keyboard.o arch/x86_64/mouse.o arch/x86_64/irq.o \
  arch/x86_64/console.o arch/x86_64/framebuffer.o arch/x86_64/multiboot.o \
  arch/x86_64/boot_verify.o arch/x86_64/kernel.o \
  mm/pmm.o mm/heap.o mm/paging.o fs/ramfs.o syscall/syscall.o \
  ../compositor/compositor.o ../net/net.o ../net/virtio_net.o ../net/dns.o ../net/tcp.o \
  ../net/ipv4.o ../net/udp.o ../net/http.o ../net/arp.o ../net/dhcp.o ../net/tls.o ../net/tls_crypto.o \
  ../net/wifi_hotspot.o \
  ../userland/process.o ../crypto/sha256.o ../crypto/aead.o ../crypto/chacha20poly1305.o \
  ../mobile/control_center.o ../mobile/settings.o ../mobile/gallery.o \
  ../mobile/screenshot.o ../mobile/screencast.o ../mobile/features.o \
  ../mobile/notifications.o ../mobile/filemanager.o ../mobile/statusbar.o ../mobile/lockscreen.o \
  ../mobile/launcher.o \
  ../mobile/hal/camera.o ../mobile/hal/lights.o ../mobile/hal/radio.o ../mobile/hal/wifi.o \
  ../apps/notepad.o ../apps/paint.o ../apps/sheet.o ../apps/database.o ../apps/office.o \
  ../apps/terminal.o ../apps/calc.o ../apps/calendar.o ../apps/contacts.o ../apps/ide.o ../apps/forms.o \
  ../apps/noder.o ../apps/phone.o ../apps/messages.o ../apps/social.o ../apps/browser_app.o ../apps/store.o \
  ../browser/search.o \
  ../i18n/lang.o ../drivers/driver.o ../drivers/stubs.o \
  ../pkg/jagxpkg.o ../pkg/bundle_apps.o \
  ../auth/auth.o ../system/power.o ../system/power_menu.o

.PHONY: all clean run iso
all: jagx.kernel

jagx.kernel: $(OBJS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.asm
	$(NASM) -f elf32 $< -o $@

clean:
	rm -f $(OBJS) jagx.kernel

run: jagx.kernel
	qemu-system-i386 -kernel jagx.kernel -m 256M -serial stdio \
	  -netdev user,id=n0 -device virtio-net-pci,netdev=n0

iso: jagx.kernel
	cd ../boot && bash build-iso.sh
