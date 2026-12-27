SYNC = 0xAA

def crc8(data: bytes) -> int:
    crc = 0x00
    for byte in data:
        crc ^= byte
        for _ in range(8):
            if crc & 0x80:
                crc = ((crc << 1) ^ 0x07) & 0xFF
            else:
                crc = (crc << 1) & 0xFF
    return crc

def make_frame(cmd: int, val: int) -> bytes:
    header = bytes([SYNC, cmd, val])
    return header + bytes([crc8(header)])

def flip_bit(data: bytes, byte_idx: int, bit_idx: int) -> bytes:
    buf = bytearray(data)
    buf[byte_idx] ^= 1 << bit_idx
    return bytes(buf)
