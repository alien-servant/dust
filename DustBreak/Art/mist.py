"""Use the rounded ember geometry for translucent exhalation particles."""
import json,struct,copy
from pathlib import Path
file=Path(__file__).resolve().parents[1]/'Content/Loft/Shift.glb'
raw=file.read_bytes()
length=struct.unpack_from('<I',raw,12)[0]
scene=json.loads(raw[20:20+length])
if not any(node['name']=='Mist' for node in scene['nodes']):
 coal=next(n for n in scene['nodes'] if n['name']=='Coal')
 mesh=copy.deepcopy(scene['meshes'][coal['mesh']]);mesh['name']='Mist'
 for p in mesh['primitives']:p['material']=len(scene['materials'])
 scene['materials'].append(dict(name='Mist',alphaMode='BLEND',pbrMetallicRoughness=dict(baseColorFactor=[.79,.84,.9,.045],metallicFactor=0,roughnessFactor=1)))
 scene['scenes'][0]['nodes'].append(len(scene['nodes']))
 scene['nodes'].append(dict(name='Mist',mesh=len(scene['meshes'])))
 scene['meshes'].append(mesh)
 encoded=json.dumps(scene,separators=(',',':')).encode()
 encoded+=b' '*(-len(encoded)%4)
 file.write_bytes(struct.pack('<4sIII4s',b'glTF',2,len(raw)+len(encoded)-length,len(encoded),b'JSON')+encoded+raw[20+length:])
