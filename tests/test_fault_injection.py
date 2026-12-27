import subprocess
from fault_proxy.injector import flip_bit, make_frame

def send(raw: bytes) -> str:
    result = subprocess.run(
        ["./build/crc_receiver"],
        input=raw,
        capture_output=True,
        check=True,
    )
    return result.stdout.decode().strip()

def test_generated_frames_accepted():
    assert send(make_frame(0x01, 0x2A)) == "OK"
    assert send(make_frame(0x02, 0xFF)) == "OK"

def test_all_32_single_bit_flips_caught():
    clean = make_frame(0x01, 0x2A)
    for byte_idx in range(4):
        for bit_idx in range(8):
            broken = flip_bit(clean, byte_idx, bit_idx)
            reply = send(broken)
            if byte_idx == 0:
                assert reply.startswith("BAD_SYNC"), f"byte {byte_idx} bit {bit_idx}: {reply}"
            else:
                assert reply.startswith("BAD_CRC"), f"byte {byte_idx} bit {bit_idx}: {reply}"
