# HIL Protocol Test Bench
![CI](https://github.com/waliaankit/hil-protocol-bench/actions/workflows/ci.yml/badge.svg)

Deterministic C11 binary framing and automated Python (`pytest`) fault-injection harness for 4-byte protocol frames (`[0xAA, CMD, VAL, CRC]`).

## Protocol Format

Each frame is fixed at 4 bytes:

| Byte | Field | Description |
| :--- | :--- | :--- |
| 0 | `SYNC` | Fixed start marker (`0xAA`) |
| 1 | `CMD` | Command byte |
| 2 | `VAL` | Payload value byte |
| 3 | `CRC-8` | Checksum over bytes 0–2 (polynomial `0x07`, initial value `0x00`) |

## Project Structure

- `bitframe/` — Shared CRC-8 (`0x07`) library (`bitframe.h`, `bitframe.c`) and standalone XOR vs CRC-8 demos (`frame_demo.c`, `crc_demo.c`)
- `device_sim/` — Simulated C11 receivers:
  - `crc_receiver.c` — Single-frame validator (length, `0xAA` sync byte, CRC-8)
  - `device_loop.c` — Continuous `stdin`/`stdout` loop for multi-frame sessions
  - `device_resync.c` — Byte-scanning receiver that discards stray junk bytes until `0xAA`
- `fault_proxy/` — Python frame encoder, CRC-8 helper, and bit-flip injector (`__init__.py`, `injector.py`)
- `tests/` — 12 automated `pytest` tests across 6 files:
  - `test_crc_demo.py` — Verifies CRC-8 demo catches double-byte corruption that fools XOR
  - `test_crc_receiver.py` — Valid frame, double-byte corruption, short frame, and bad sync byte
  - `test_fault_injection.py` — Generated frame acceptance and all 32 single-bit flips
  - `test_two_bit_flips.py` — Exhaustive XOR vs CRC-8 comparison across 276 double-bit flip pairs
  - `test_device_loop.py` — Live multi-frame streaming via `subprocess.Popen`
  - `test_resync.py` — Recovery after junk bytes, bad CRC after resync, and truncated EOF frame
- `Makefile` — Strict C11 build (`-std=c11 -Wall -Wextra -Werror -Ibitframe`) and test runner

## Requirements

- `gcc` (C11)
- `make`
- `python` (3.x)
- `pytest`

## Build & Run Tests

Build all 5 C binaries and run all 12 automated tests from a clean state:

```bash
make clean && make test
```

To remove generated binaries without rebuilding:

```bash
make clean
```

## Receiver Responses

| Output | Meaning |
| :--- | :--- |
| `OK` | Valid frame length, `0xAA` sync byte, and CRC-8 checksum |
| `BAD_LENGTH: got <n>` | Fewer than 4 bytes received before EOF |
| `BAD_SYNC: got 0x<XX>` | First byte was not `0xAA` (`crc_receiver` and `device_loop`; `device_resync` skips non-`0xAA` bytes) |
| `BAD_CRC: got <rx>, expected <calc>` | Checksum mismatch against CRC-8 (`0x07`) |

## Verified Results

All **12/12 tests pass** (`0.36s` on Arch Linux / WSL2):

- **Single-bit flips:** 32/32 caught (`BAD_SYNC` on byte 0, `BAD_CRC` on bytes 1–3)
- **Double-bit flips (bytes 1–3, 276 pairs):** **24** slipped past simple XOR; **0** slipped past CRC-8 (`0x07`)
- **Live streaming & resync:** Handles multiple back-to-back frames over a live pipe and recovers cleanly from stray junk bytes ahead of `0xAA`

## Planned Next Steps

- Virtual serial (PTY) transport
- Localhost TCP transport
- Payload escaping (COBS/SLIP) to handle `0xAA` appearing inside payload bytes
