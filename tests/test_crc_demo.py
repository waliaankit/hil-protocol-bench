import subprocess

def test_crc_catches_double_byte_error():
    result = subprocess.run(
        ["./build/crc_demo"],
        capture_output=True,
        text=True,
        check=True,
    )
    assert "Clean CRC-8: 12" in result.stdout
    assert "Error caught!" in result.stdout
