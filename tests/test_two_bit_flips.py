from itertools import combinations
import subprocess
from fault_proxy.injector import flip_bit, make_frame

def xor_check(data: bytes) -> int:
    return data[0] ^ data[1] ^ data[2]

def send(raw: bytes) -> str:
    result = subprocess.run(
        ["./build/crc_receiver"],
        input=raw,
        capture_output=True,
        check=True,
    )
    return result.stdout.decode().strip()

def test_xor_vs_crc_on_two_bit_flips():
    clean = make_frame(0x01, 0x2A)
    xor_frame = bytes([clean[0], clean[1], clean[2], xor_check(clean)])
    positions = [(b, bit) for b in (1, 2, 3) for bit in range(8)]
    pairs = list(combinations(positions, 2))

    xor_missed = 0
    crc_missed = 0

    for (b1, bit1), (b2, bit2) in pairs:
        bad_xor = flip_bit(flip_bit(xor_frame, b1, bit1), b2, bit2)
        if xor_check(bad_xor) == bad_xor[3]:
            xor_missed += 1

        bad_crc = flip_bit(flip_bit(clean, b1, bit1), b2, bit2)
        if send(bad_crc) == "OK":
            crc_missed += 1

    print(f"\nPairs tested: {len(pairs)}")
    print(f"Slipped past XOR:   {xor_missed}")
    print(f"Slipped past CRC-8: {crc_missed}")

    assert xor_missed == 24
    assert crc_missed == 0
