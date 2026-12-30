"""Find identical files under a directory. Never deletes anything."""
import argparse,hashlib
from collections import defaultdict
from pathlib import Path
def digest(path):
    h=hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda:stream.read(1024*1024),b""):h.update(chunk)
    return h.digest()
def find_duplicates(root):
    sizes=defaultdict(list)
    for path in root.rglob("*"):
        if path.is_file():
            try:sizes[path.stat().st_size].append(path)
            except OSError:pass
    groups=defaultdict(list)
    for paths in sizes.values():
        if len(paths)>1:
            for path in paths:
                try:groups[digest(path)].append(path)
                except OSError:pass
    return [g for g in groups.values() if len(g)>1]
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("directory",type=Path);a=p.parse_args()
    if not a.directory.is_dir():p.error("directory does not exist")
    groups=find_duplicates(a.directory)
    for i,group in enumerate(groups,1):
        print(f"\nDuplicate group {i}:")
        for path in group:print(f"  {path}")
    print(f"\n{len(groups)} duplicate group(s); nothing was deleted.")
    return 0
if __name__=="__main__":raise SystemExit(main())
