"""Small geometric app icon generated locally with the standard library."""
import math
from pathlib import Path
import struct
import zlib


def build(path: Path):
    size = 256
    rows = bytearray()
    ivory, green, ring = (247, 248, 244), (36, 92, 76), (118, 161, 142)
    angle = math.radians(27)
    for y in range(size):
        rows.append(0)
        for x in range(size):
            channels = [0, 0, 0, 0]
            for dx, dy in ((.25, .25), (.75, .25), (.25, .75), (.75, .75)):
                px, py = x + dx - 128, y + dy - 128
                # Rounded square, planet and a tilted ellipse.
                outside = math.hypot(max(abs(px) - 79, 0), max(abs(py) - 79, 0)) > 39
                color = (*ivory, 0 if outside else 255)
                if px * px + py * py < 67 * 67:
                    color = (*green, 255)
                rx, ry = px * math.cos(angle) - py * math.sin(angle), px * math.sin(angle) + py * math.cos(angle)
                ellipse = (rx / 96) ** 2 + (ry / 29) ** 2
                if abs(ellipse - 1) < .12 and (ry > 0 or px * px + py * py > 67 * 67):
                    color = (*ring, 255)
                if math.hypot(px - 75, py + 69) < 6:
                    color = (*green, 255)
                channels = [a + b for a, b in zip(channels, color)]
            rows.extend(round(c / 4) for c in channels)

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    png = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0))
    png += chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b"")
    payload = b"ic08" + struct.pack(">I", len(png) + 8) + png
    path.write_bytes(b"icns" + struct.pack(">I", len(payload) + 8) + payload)
