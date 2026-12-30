"""Builds the playable game folder straight from the original CD (Extreme Air Fight, Dosch Design 1998): no installer,
no mounting, nothing written to Windows.

    python tools/build.py [--disc DISC] [--out game] [--force]

DISC is the CD's contents as a folder or its .iso image; default: the first .iso in iso/. The folder gets the program,
its settings and the films, sounds, pictures and levels (EAF), plus our ddraw.dll (build it first with build.bat) and
ExtremeAirFightRevived.ini. Temporary files go to scratch/build.
"""
import argparse
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TMP = ROOT / 'scratch' / 'build'
SEVEN_ZIP = (shutil.which('7z'), r'C:\Program Files\7-Zip\7z.exe', r'C:\Program Files (x86)\7-Zip\7z.exe')
DLL = ROOT / 'wrapper' / 'build' / 'ddraw' / 'Release' / 'ddraw.dll'
INI = ROOT / 'wrapper' / 'ExtremeAirFightRevived.ini'
PE_STAMP = 0x3590D7AE           # EAF.EXE of this disc (1998-06-24), the build the notes describe
PROGRAM = ('EAF.EXE', 'ActionPack.GO', 'EAF.GED', 'EAF.GFL')
DATA = ('Data', 'Levels', 'Pictures')   # in EAF
KEEP = INI.name, '*H.DAT'               # the player's settings and high scores, kept by --force


def disc_folder(disc):
    """The disc's files as a folder: disc itself, or extracted from its image."""
    if disc.is_dir():
        return disc
    seven = next((p for p in SEVEN_ZIP if p and Path(p).exists()), None)
    if not seven:
        sys.exit('7-Zip is needed to read the disc image')
    out = TMP / 'disc'
    subprocess.run([seven, 'x', '-y', f'-o{out}', str(disc), *PROGRAM, 'EAF'], check=True,
                   stdout=subprocess.DEVNULL)
    return out


def pe_stamp(path):
    d = path.read_bytes()[:0x400]
    pe = struct.unpack_from('<I', d, 0x3C)[0]
    return struct.unpack_from('<I', d, pe + 8)[0]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--disc', type=Path)
    ap.add_argument('--out', type=Path, default=ROOT / 'game')
    ap.add_argument('--force', action='store_true', help='rebuild an existing folder (keeps settings and scores)')
    a = ap.parse_args()

    disc = a.disc or next(iter(sorted((ROOT / 'iso').glob('*.iso'))), None)
    if not disc:
        sys.exit('give --disc (the CD folder or its .iso image)')
    if not DLL.exists():
        sys.exit(f'{DLL} is missing: run build.bat first')
    out = a.out.resolve()
    if out.exists() and any(out.iterdir()) and not a.force:
        sys.exit(f'{out} exists: use --force to rebuild it')
    shutil.rmtree(TMP, ignore_errors=True)
    TMP.mkdir(parents=True)

    print(f'disc: {disc}')
    src = disc_folder(disc.resolve())
    missing = [n for n in PROGRAM if not (src / n).exists()] + [n for n in DATA if not (src / 'EAF' / n).is_dir()]
    if missing:
        sys.exit(f'{src} is not the Extreme Air Fight CD, missing: {", ".join(missing)}')
    stamp = pe_stamp(src / 'EAF.EXE')
    if stamp != PE_STAMP:
        print(f'warning: EAF.EXE has PE time stamp 0x{stamp:08X}, not 0x{PE_STAMP:08X}: another build')

    keep = {p.name: p.read_bytes() for n in KEEP for p in out.glob(n)}
    if out.exists():
        shutil.rmtree(out)
    out.mkdir(parents=True)
    for n in PROGRAM:
        shutil.copyfile(src / n, out / n)
    shutil.copytree(src / 'EAF', out / 'EAF', copy_function=shutil.copyfile)
    shutil.copyfile(DLL, out / 'ddraw.dll')
    shutil.copyfile(INI, out / INI.name)
    for n, data in keep.items():
        (out / n).write_bytes(data)
    shutil.rmtree(TMP)
    files = [p for p in out.rglob('*') if p.is_file()]
    print(f'{out}: {len(files)} files, {sum(p.stat().st_size for p in files) / 1e6:.0f} MB')


if __name__ == '__main__':
    main()
