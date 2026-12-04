"""Generate private glyph and alpha texture data from the local bitmap font."""
from pathlib import Path
from hashlib import sha256
import sys


root = Path(__file__).resolve().parents[1]
source, packed, pixels = (Path(arg).resolve() for arg in sys.argv[1:])
if not source.is_relative_to(root / 'NR_stock') or any(
        not path.is_relative_to(root / '.local') for path in (packed, pixels)):
    raise SystemExit('Read the original asset from NR_stock and keep both outputs under .local.')

with source.open('rb') as image:
    image.seek(0x38328)
    atlas = image.read(128 * 128)
if sha256(atlas).hexdigest() != '2e3c3d40329382548f1d0eebff1e5dd86e42638d52d61ad5854a8324cd3f4369':
    raise SystemExit('The Render Server bitmap font does not match the recovered image.')

masks = [sum((value >> 7) << bit for bit, value in enumerate(atlas[offset:offset + 8]))
         for offset in range(0, len(atlas), 8)]
for path, data in ((packed, masks), (pixels, atlas)):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(''.join(
        '    ' + ', '.join(f'0x{value:02x}' for value in data[row:row + 16]) + ',\n'
        for row in range(0, len(data), 16)), encoding='ascii')
