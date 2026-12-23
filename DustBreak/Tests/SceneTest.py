import json,struct
from pathlib import Path
data=(Path(__file__).resolve().parents[1]/'Content/Loft/Shift.glb').read_bytes()
magic,version,size,n,kind=struct.unpack_from('<4sIII4s',data)
assert magic==b'glTF' and version==2 and len(data)==size and kind==b'JSON'
doc=json.loads(data[20:20+n]);bufsize=struct.unpack_from('<I',data,20+n)[0]
assert bufsize+28+n==len(data)
for view in doc['bufferViews']:assert view.get('byteOffset',0)+view['byteLength']<=bufsize
nodes={v['name']:v for v in doc['nodes'] if 'mesh' in v}
assert set('Coat Sleeve Cuff Thigh Boot Glove Lighter Coal Flame Mist Roll Loft Broom Mop Sponge Mess0 Mess1 Mess2 Room_Horizon'.split())<=nodes.keys()
assert len(nodes)==len(doc['meshes'])
for v in nodes.values():assert not set(v).intersection(('matrix','translation','rotation','scale'))
assert all('bufferView' in im for im in doc['images'])
print(len(nodes),'meshes,',len(doc['images']),'embedded textures,',sum(doc['accessors'][p['indices']]['count']//3 for m in doc['meshes'] for p in m['primitives']),'triangles in asset library')
print(*sorted(n for n in nodes if n.startswith('Room_')))
