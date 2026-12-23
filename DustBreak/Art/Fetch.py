import hashlib,json,os,urllib.request
from pathlib import Path
dest=Path(os.environ['DUST_ART'])
for name,(url,digest) in json.loads(Path(__file__).with_name('sources.json').read_text()).items():
 target=dest/name
 target.parent.mkdir(exist_ok=True,parents=True)
 data=target.read_bytes() if target.exists() else urllib.request.urlopen(url,timeout=90).read()
 if hashlib.sha256(data).hexdigest()!=digest:raise ValueError('Source changed: '+name)
 if not target.exists():target.write_bytes(data)
