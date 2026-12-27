import subprocess
from fault_proxy.injector import crc8, flip_bit, make_frame

def test_handles_multiple_frames_live():
    clean = make_frame(0x01, 0x2A)
    bad_crc = flip_bit(clean, 2, 0)
    bad_sync = flip_bit(clean, 0, 0)

    replies = []
    with subprocess.Popen(
        ["./build/device_loop"],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
    ) as proc:
        for frame in (clean, bad_crc, bad_sync, clean):
            proc.stdin.write(frame)
            proc.stdin.flush()
            replies.append(proc.stdout.readline().decode().strip())
        proc.stdin.close()
        assert proc.wait(timeout=2) == 0

    assert replies == [
        "OK",
        f"BAD_CRC: got {bad_crc[3]}, expected {crc8(bad_crc[:3])}",
        "BAD_SYNC: got 0xAB",
        "OK",
    ]
