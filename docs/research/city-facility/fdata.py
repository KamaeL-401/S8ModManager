import struct, mmap

def lz4_block(src, start, end, out):
    i = start
    while i < end:
        token = src[i]; i += 1
        n = token >> 4
        if n == 15:
            while True:
                b = src[i]; i += 1; n += b
                if b != 255: break
        out += src[i:i + n]; i += n
        if i >= end: break
        offset = src[i] | (src[i + 1] << 8); i += 2
        m = token & 15
        if m == 15:
            while True:
                b = src[i]; i += 1; m += b
                if b != 255: break
        m += 4
        pos = len(out) - offset
        if offset >= m:
            out += out[pos:pos + m]
        else:
            chunk = bytes(out[pos:pos + offset])
            out += (chunk * (m // offset + 1))[:m]
    return i

def records(mm):
    at = 16
    while at + 48 <= len(mm) and mm[at:at + 8] == b"IDRK0000":
        size, = struct.unpack_from('<Q', mm, at + 8)
        stored, unpacked = struct.unpack_from('<QQ', mm, at + 16)
        meta, key, kind = struct.unpack_from('<III', mm, at + 32)
        yield at, size, stored, unpacked, meta, key, kind
        at = (at + size + 15) & ~15

def unpack(mm, rec):
    at, size, stored, unpacked = rec[:4]
    pos = at + size - stored
    if stored == unpacked:
        return bytes(mm[pos:pos + stored])
    out = bytearray()
    end = at + size
    while pos < end and len(out) < unpacked:
        ln, = struct.unpack_from('<H', mm, pos)
        lz4_block(mm, pos + 10, pos + 10 + ln, out)
        pos += 10 + ln
    return bytes(out)
