"""Validate and pretty-print JSON files."""
import argparse,json,sys
from pathlib import Path
def format_json(source,indent=2,sort_keys=False):
    return json.dumps(json.loads(source),indent=indent,sort_keys=sort_keys,ensure_ascii=False)+"\n"
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("file",type=Path);p.add_argument("--indent",type=int,default=2);p.add_argument("--sort-keys",action="store_true");p.add_argument("--in-place",action="store_true");a=p.parse_args()
    if not 0<=a.indent<=8:p.error("--indent must be between 0 and 8")
    try:
        result=format_json(a.file.read_text(encoding="utf-8"),a.indent,a.sort_keys)
        if a.in_place:a.file.write_text(result,encoding="utf-8")
        else:sys.stdout.write(result)
    except (OSError,UnicodeError,json.JSONDecodeError) as e:print(f"jsonfmt: {e}",file=sys.stderr);return 1
    return 0
if __name__=="__main__":raise SystemExit(main())
