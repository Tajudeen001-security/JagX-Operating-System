# Phoenix X1 Architecture and Implementation Baseline

Status: architecture baseline, 2026-12-05
Owner: JagX Technologies / JRILICENSE

## Product definition

Phoenix X1 is one product family with two distinct operating-system editions:

1. **JagX OS (desktop / pure OS):** an independently bootable operating system built around the existing JagX kernel and system components.
2. **JagX Android Edition (mobile):** a separate AOSP-based operating-system product with JagX system UI, services, applications, and device integration.

The editions may share design tokens, app identity, account protocols, security requirements, application formats where practical, and JagX Intelligence interfaces. They must not share incompatible kernels, boot images, drivers, or platform-specific system services.

## Hardware decision to preserve

The initial prototype decision remains:

- Two Raspberry Pi Compute Module 4 units.
- One shared, compatible CM4 IO board for the prototype arrangement.
- Compatible DSI touchscreen and camera modules.
- USB-C power.
- 64 GB microSD storage.
- Battery, cellular/SIM, fingerprint hardware, and final chassis remain deferred until electrical, driver, and mechanical compatibility are verified.

Do not silently substitute x86 hardware or purchase dependent components before checking the selected CM4 variant, IO board, display, camera, power budget, and boot media.

## Important current-state findings

The repository currently contains an early custom kernel and system modules. Its kernel/Makefile currently selects an i686 / 32-bit x86 toolchain fallback (gcc -m32, as --32, ld -m elf_i386) and its boot object list is x86-specific. The kernel README mentions aarch64 exception-vector and MMU preparation, but that is not evidence of a bootable CM4 image.

**Therefore the current kernel build is not yet a CM4 bootable image.** Preserve the existing x86 prototype as a separate development target. Add an explicit ARM64/CM4 port rather than changing or deleting the existing boot path.

The Android companion repositories also need to be treated accurately: the current Android launcher work is not, by itself, an AOSP system image. The Capacitor-based launcher is a UI/launcher prototype; the AOSP edition requires a separate platform build, device configuration, kernel/vendor integration, and verified boot/update strategy.

## Architecture boundaries

### Shared JagX layer

- JagX visual design system, typography, icons, accessibility rules, and localization.
- JagX account and identity protocol (offline-safe sign-in state; no secrets embedded in images or apps).
- JagX Intelligence client interface with explicit offline/online capability detection and user-controlled network access.
- Shared app metadata, signing policy, update metadata, and developer documentation.
- Security baseline and release engineering policy.

### Pure JagX OS

- Existing kernel and boot flow retained as the current experimental x86 target.
- New ARM64 target for Raspberry Pi Compute Module 4, with its own boot configuration and board support.
- Hardware abstraction layer for display, input, storage, camera, networking, audio, and power.
- User-space services, compositor/window manager, package manager, settings, file manager, and applications.
- Do not claim hardware support until each device is tested on the actual board.

### JagX Android Edition

- AOSP source and supported Android device configuration kept separate from the launcher prototype.
- JagX System UI, launcher, settings, first-party applications, and JagX services layered on supported Android framework APIs.
- Device-specific kernel/vendor blobs and boot image handled according to the selected supported target.
- The existing Capacitor launcher remains a prototype and can inform the UI, but is not the Android OS base.

## Security requirements (release gates)

- Verified boot / integrity chain appropriate to each platform.
- Signed system and application packages.
- Encryption for user data where supported by the hardware and platform.
- Least-privilege services and application isolation.
- Explicit camera, microphone, location, and network permissions.
- Secure update transport, signature verification, rollback protection, and recovery path.
- No hard-coded production credentials, private signing keys, or secrets in the repository.
- Debug interfaces disabled or access-controlled in production builds.
- Dependency and source provenance recorded for releases.

A feature is not considered complete merely because its UI exists. It must have a working implementation, permission behavior, failure handling, and tests.

## Implementation sequence

### Phase 0 — repository and architecture baseline
- Keep the desktop kernel, Android launcher prototype, and AOSP edition clearly separated.
- Record the current boot architecture and known hardware gaps.
- Establish build and test instructions for each target.

### Phase 1 — reproducible builds and CI
- Make the existing x86 kernel build reproducible without changing its current behavior.
- Add CI that builds and archives the x86 kernel/ISO and runs static checks.
- Keep ARM64 and Android jobs separate; do not report them green until their toolchains and sources are actually configured.

### Phase 2 — CM4 ARM64 bring-up
- Confirm the exact CM4 module variant and IO-board revision.
- Document Raspberry Pi firmware/boot requirements and required device tree.
- Add an ARM64 boot target and minimal serial-console bring-up.
- Validate memory map, interrupt controller, timer, storage, display, and input incrementally.

### Phase 3 — desktop foundations
- Stabilize memory management, process isolation, filesystem, driver interfaces, logging, and crash recovery.
- Then mature compositor, window management, shell, and first-party applications.

### Phase 4 — Android platform foundation
- Select a supported AOSP release and a genuinely supported device target.
- Establish a reproducible AOSP build before layering JagX UI and services.
- Do not assume the CM4 is a supported Android target; verify board/vendor support separately.

### Phase 5 — shared services and applications
- Implement JagX account integration, offline-first settings, app installation/update, file handling, and JagX Intelligence adapters.
- Port applications independently to desktop and Android using appropriate native APIs.

### Phase 6 — security, validation, and release
- Run hardware tests, security checks, update/recovery tests, accessibility tests, and performance tests.
- Publish separate version numbers, images, checksums, release notes, and supported-hardware lists.

## Definition of done

A Phoenix X1 edition is ready for a public test release only when it has a reproducible build, boots on its declared target hardware, has working input/display/storage/network paths, supports recovery, verifies signed updates, documents known limitations, and passes its release test checklist.

## Change-control rule

Do not delete existing source, rewrite the current kernel, replace the selected CM4 hardware, or merge the two editions into one codebase as a shortcut. Make incremental, reviewable changes and preserve a working build at every milestone.
