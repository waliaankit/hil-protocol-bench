# HIL Protocol Test Bench

Deterministic C11 binary framing and automated Python (`pytest`) fault-injection harness for 4-byte protocol frames (`[0xAA, CMD, VAL, CRC]`).

## Project Structure
- `bitframe/` — Shared CRC-8 (`0x07`) library (`bitframe.h`, `bitframe.c`) plus standalone XOR vs CRC-8 demos (`frame_demo.c`, `crc_demo.c`)
- `device_sim/` — Simulated C11 receivers: single-frame (`crc_receiver.c`), continuous loop (`device_loop.c`), and `0xAA` junk-byte resync (`device_resync.c`)
- `fault_proxy/` — Python frame encoder, CRC-8 helper, and bit-flip injector (`injector.py`)
- `tests/` — 12 automated `pytest` checks covering single-bit flips, double-bit flips, sync validation, live `Popen` streaming, and resync recovery

## Build & Run Tests
Requires `gcc`, `make`, `python`, and `pytest`.

```bash
make clean && make test# HIL Protocol Test Bench

Deterministic C11 binary framing and fault-injection test harness over virtual serial (PTY) and localhost TCP.
