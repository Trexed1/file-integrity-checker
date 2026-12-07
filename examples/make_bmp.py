"""Create the two small, deterministic BMP inputs in a new output directory."""

import argparse
import struct
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("output", type=Path, help="directory for the two new BMPs")
directory = parser.parse_args().output
directory.mkdir(parents=True, exist_ok=True)

width = height = 4
pixel_offset = 54
pixels = bytearray()
for row in range(height):
    for column in range(width):
        # BMP stores rows bottom-up and each pixel in blue, green, red order.
        pixels.extend((48 + row * 24, 96, 128 + column * 24))

file_header = struct.pack("<2sIHHI", b"BM", pixel_offset + len(pixels), 0, 0, pixel_offset)
image_header = struct.pack(
    "<IiiHHIIiiII", 40, width, height, 1, 24, 0, len(pixels), 2835, 2835, 0, 0
)
original = directory / "original.bmp"
modified = directory / "modified.bmp"
with original.open("xb") as output:
    output.write(file_header + image_header + pixels)

pixels[2] ^= 1
with modified.open("xb") as output:
    output.write(file_header + image_header + pixels)
