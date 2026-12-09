"""Extract downloaded archives safely; run with system Python before the UE importer."""
from pathlib import Path
import io
import zipfile

ROOT = Path(__file__).resolve().parents[2]

def extract(archive, target):
    target.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(archive) as source:
        for info in source.infolist():
            dest = (target / info.filename).resolve()
            if not dest.is_relative_to(target.resolve()):
                raise ValueError(f'Unsafe archive member: {info.filename}')
            if info.is_dir():
                continue
            data = source.read(info)
            dest.parent.mkdir(parents=True, exist_ok=True)
            if not dest.exists():
                dest.write_bytes(data)
            if dest.suffix.lower() == '.zip':
                extract(io.BytesIO(data), dest.with_suffix(''))

if __name__ == '__main__':
    for archive in sorted((ROOT / 'MODEL 3D').glob('*.zip')):
        extract(archive, ROOT / 'MODEL 3D' / 'Extracted' / archive.stem)
        print(archive.stem)
