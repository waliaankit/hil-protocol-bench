import subprocess

def send(raw: bytes) -> str:
    result = subprocess.run(
        ["./build/crc_receiver"],
        input=raw,
        capture_output=True,
        check=True,
    )
    return result.stdout.decode().strip()

def test_valid_frame():
    assert send(bytes([0xAA, 0x01, 0x2A, 12])) == "OK"

def test_double_byte_corruption():
    assert send(bytes([0xAA, 0x00, 0x2B, 12])) == "BAD_CRC: got 12, expected 30"

def test_short_frame():
    assert send(bytes([0xAA, 0x01, 0x2A])) == "BAD_LENGTH: got 3"

def test_bad_sync():
    assert send(bytes([0xBB, 0x01, 0x2A, 197])) == "BAD_SYNC: got 0xBB"
