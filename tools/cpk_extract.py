#!/usr/bin/env python3
"""Development-only: lists and extracts entries of the game's CRI CPK archives (read only).

    python tools/cpk_extract.py list DRACRO.CPK [substring ...]
    python tools/cpk_extract.py extract DRACRO.CPK OUTDIR substring [substring ...]

Names are matched case-insensitively as substrings of "dir/file". Extracted data goes where you point it: keep it
outside the repository, the game's files are not part of it. CRILAYLA-compressed entries are decompressed."""
import mmap
import struct
import sys
from pathlib import Path


def unmask(data):
    m, out = 0x655F, bytearray(len(data))
    for i, b in enumerate(data):
        out[i] = b ^ (m & 0xFF)
        m = (m * 0x4115) & 0xFFFF
    return bytes(out)


def utf_table(packet):
    if packet[:4] != b"@UTF":
        packet = unmask(packet)
    if packet[:4] != b"@UTF":
        raise ValueError("not a @UTF table")
    size, rows_off, str_off, data_off, name_off, ncols, row_w, nrows = struct.unpack_from(">IIIIIHHI", packet, 4)
    base = 8
    strings = packet[base + str_off:]

    def string(off):
        end = strings.index(b"\0", off)
        return strings[off:end].decode("utf-8", "replace")

    cols, pos = [], 32
    for _ in range(ncols):
        flags = packet[pos]
        pos += 1
        name = ""
        if flags & 0xF0:
            name = string(struct.unpack_from(">I", packet, pos)[0])
            pos += 4
        const = None
        kind = flags & 0x0F
        if (flags & 0xF0) == 0x30:
            const, pos = read_value(packet, pos, kind, strings, base + data_off)
        cols.append((name, flags & 0xF0, kind, const))
    rows = []
    for r in range(nrows):
        pos = base + rows_off + r * row_w
        row = {}
        for name, storage, kind, const in cols:
            if storage == 0x50:
                row[name], pos = read_value(packet, pos, kind, strings, base + data_off)
            elif storage == 0x30:
                row[name] = const
        rows.append(row)
    return rows


FORMATS = {0: ">B", 1: ">b", 2: ">H", 3: ">h", 4: ">I", 5: ">i", 6: ">Q", 7: ">q", 8: ">f", 9: ">d"}


def read_value(packet, pos, kind, strings, data_base):
    if kind in FORMATS:
        fmt = FORMATS[kind]
        return struct.unpack_from(fmt, packet, pos)[0], pos + struct.calcsize(fmt)
    if kind == 0xA:
        off = struct.unpack_from(">I", packet, pos)[0]
        return strings[off:strings.index(b"\0", off)].decode("utf-8", "replace"), pos + 4
    if kind == 0xB:
        off, size = struct.unpack_from(">II", packet, pos)
        return packet[data_base + off:data_base + off + size], pos + 8
    raise ValueError("column type %d" % kind)


def section(mm, offset, magic):
    head = mm[offset:offset + 16]
    if head[:4] != magic:
        raise ValueError("no %r section at %#x" % (magic, offset))
    size = struct.unpack_from("<Q", head, 8)[0]
    return utf_table(mm[offset + 16:offset + 16 + size])


def crilayla(data):
    if data[:8] != b"CRILAYLA":
        return data
    out_size, head_off = struct.unpack_from("<II", data, 8)
    out = bytearray(out_size + 0x100)
    out[:0x100] = data[head_off + 0x10:head_off + 0x110]
    end = 0x100 + out_size - 1
    state = {"pos": len(data) - 0x100 - 1, "pool": 0, "left": 0}

    def bits(n):
        value = produced = 0
        while produced < n:
            if state["left"] == 0:
                state["pool"] = data[state["pos"]]
                state["pos"] -= 1
                state["left"] = 8
            take = min(state["left"], n - produced)
            value = (value << take) | ((state["pool"] >> (state["left"] - take)) & ((1 << take) - 1))
            state["left"] -= take
            produced += take
        return value

    done = 0
    while done < out_size:
        if bits(1):
            offset, length = bits(13) + 3, 3
            level = 0
            for level, width in enumerate((2, 3, 5, 8)):
                this = bits(width)
                length += this
                if this != (1 << width) - 1:
                    break
            else:
                while True:
                    this = bits(8)
                    length += this
                    if this != 255:
                        break
            for _ in range(length):
                out[end - done] = out[end - done + offset]
                done += 1
        else:
            out[end - done] = bits(8)
            done += 1
    return bytes(out)


class Cpk:
    def __init__(self, path):
        self.file = open(path, "rb")
        self.mm = mmap.mmap(self.file.fileno(), 0, access=mmap.ACCESS_READ)
        header = section(self.mm, 0, b"CPK ")[0]
        toc_offset, content_offset = header.get("TocOffset") or 0, header.get("ContentOffset") or 0
        self.base = min(toc_offset, content_offset) if content_offset else toc_offset
        self.entries = []
        for row in section(self.mm, toc_offset, b"TOC "):
            name = (row.get("DirName") or "") + "/" + row["FileName"] if row.get("DirName") else row["FileName"]
            self.entries.append((name, row["FileSize"], row.get("ExtractSize") or row["FileSize"],
                                 self.base + row["FileOffset"]))

    def read(self, entry):
        _, size, _, offset = entry
        return crilayla(self.mm[offset:offset + size])


def matching(cpk, needles):
    needles = [n.lower() for n in needles]
    return [e for e in cpk.entries if not needles or any(n in e[0].lower() for n in needles)]


def main(argv):
    if len(argv) < 3 or argv[1] not in ("list", "extract"):
        print(__doc__)
        return 2
    cpk = Cpk(argv[2])
    if argv[1] == "list":
        for name, size, extract, _ in matching(cpk, argv[3:]):
            print("%10d %10d  %s" % (size, extract, name))
        return 0
    out = Path(argv[3])
    for entry in matching(cpk, argv[4:]):
        target = out / entry[0]
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(cpk.read(entry))
        print(entry[0])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
