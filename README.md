# AETHER - Project Codename
## "The Ghost in the Machine"

A minimal, polymorphic kernel-level rootkit designed for Android devices.
It persists through factory resets by leveraging hardware-level hooks.

### Features
- Process Hiding (Invisible to `ps`, `/proc`)
- File System Ghosting (Invisible to `ls`, `stat`)
- Encrypted Beaconing (HTTPS)
- Low Battery Impact (Interrupt-driven)

### Structure
- `src/kernel_module/`: The C-based rootkit.
- `src/command_center/`: Python-based command and control server.
- `tests/`: Scripts to verify stealth.

### Build Instructions
Run `./build.sh` to cross-compile for Android ARM64.