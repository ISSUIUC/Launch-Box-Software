# Launch Box Code

## Getting Started

To begin, clone this repository onto your computer somewhere.

### Command Line
If you want to run SILSIM, you'll need `gcc` to be available on your path.
On Linux/macOS, `gcc` should be preinstalled.
On Windows, you'll need to install the newest version of MinGW-w64 and add its
`\bin` directory to your PATH environment variable.

To build or flash the Launch Box targets using the PlatformIO CLI:
- `pio run -e mcu_main_receiver` (or `-t upload`)
- `pio run -e mcu_main_control_center` (or `-t upload`)
- `pio run -e hw_test_receiver` (or `-t upload`)
- `pio run -e hw_test_control_center` (or `-t upload`)

To build all four targets at once, run `pio run`.

Note that if you never directly installed PlatformIO and instead are just using
the VSCode extension, these commands won't work until you install PlatformIO
manually.
