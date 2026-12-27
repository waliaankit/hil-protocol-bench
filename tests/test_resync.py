import subprocess
from fault_proxy.injector import crc8, flip_bit, make_frame

def run_stream(chunks: list[bytes]) -> list[str]:
    replies = []
    with subprocess.Popen(
        ["./build/device_resync"],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
    ) as proc:
        for chunk in chunks:
            proc.stdin.write(chunk)
            proc.stdin.flush()
            replies.append(proc.stdout.readline().decode().strip())
        proc.stdin.close()
        assert proc.wait(timeout=2) == 0
    return replies

def test_recovers_after_junk_bytes():
    clean = make_frame(0x01, 0x2A)
    replies = run_stream([clean, bytes([0xFF, 0x12]) + clean, clean])
    assert replies == ["OK", "OK", "OK"]

def test_still_catches_bad_crc_after_resync():
    clean = make_frame(0x01, 0x2A)
    bad = flip_bit(clean, 2, 0)
    replies = run_stream([bytes([0x99]) + bad, clean])
    assert replies == [
        f"BAD_CRC: got {bad[3]}, expected {crc8(bad[:3])}",
        "OK",
    ]

def test_reports_truncated_frame_at_eof():
    short = make_frame(0x01, 0x2A)[:3]
    result = subprocess.run(
        ["./build/device_resync"],
        input=short,
        capture_output=True,
        check=True,
    )
    assert result.stdout.decode().strip() == "BAD_LENGTH: got 3"
