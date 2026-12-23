# Actor faces derived from the CC0 MakeHuman base. All parts rest facing -Y.
skin=mat('Skin','b87753');denim=mat('Denim','303c4b');hair=mat('Hair','2b221f');sclera=mat('Sclera','e7d9ca')
def loft(rows,m):
 vs=[];fs=[]
 for j,(z,w,d,y) in enumerate(rows):
  for i in range(32):
   a=i*pi/16;t=1+.022*cos(a*7+j*.37)
   vs.append((w*cos(a)*t,d*sin(a)*t+y,z))
   if j:
    k=j*32+i;l=j*32+(i+1)%32;fs.append((k-32,l-32,l,k))
 mesh=b.data.meshes.new('Tailoring');mesh.from_pydata(vs,[],fs);mesh.materials.append(m)
 for f in mesh.polygons:f.use_smooth=True
 ob=b.data.objects.new('Garment',mesh);scene.collection.objects.link(ob)
vs=[];fs=[];body=False
for l in open(art/'base.obj'):
 a=l.split()
 if not a:continue
 if a[0]=='v':
  x,z,y=map(float,a[1:]);vs.append((.104*x,-.104*y,.104*(z+8.18)))
 if a[0]=='g':body=a[1]=='body'
 if a[0]=='f' and body:
  f=[int(i.split('/')[0])-1 for i in a[1:]]
  if min(vs[i][2] for i in f)>1.465:fs.append(f)
ids=sorted(set(i for f in fs for i in f));mp={v:i for i,v in enumerate(ids)}
mesh=b.data.meshes.new('Face');mesh.from_pydata([vs[i] for i in ids],[],[[mp[i] for i in f] for f in fs]);mesh.materials.append(skin)
for f in mesh.polygons:f.use_smooth=True
ob=b.data.objects.new('Face',mesh);scene.collection.objects.link(ob)
for k in (-1,1):
 orb((k*.032,-.13,1.608),(.033,.037,.03),sclera)
 orb((k*.032,-.148,1.608),(.013,.003,.014),hair)
 orb((k*.032,-.146,1.63),(.052,.006,.009),hair).rotation_euler.y=k*.12
orb((0,.013,1.602),(.185,.156,.25),hair)
loft([(1.642,.104,.134,-.029),(1.65,.11,.137,-.029),(1.68,.11,.137,-.029),(1.72,.096,.121,-.027),(1.754,.062,.078,-.025),(1.769,0,0,-.02)],olive)
orb((0,-.166,1.651),(.208,.164,.016),olive).rotation_euler.x=.088
cyl((0,0,1.458),(.131,.13,.162),skin)
loft([(.81,0,0,0),(.825,.184,.153,0),(.849,.196,.149,0),(.89,.183,.14,0),(.927,.205,.154,0),(.96,.196,.148,0),(1.01,.19,.134,0),(1.17,.192,.144,0),(1.28,.22,.147,-.014),(1.36,.235,.141,0),(1.406,.206,.11,0),(1.434,.12,.103,0),(1.49,.095,.091,0),(1.49,0,0,0)],clay)
orb((0,.12,1.33),(.368,.201,.21),clay)
for k in [-1,1]:
 cyl((k*.048,-.147,1.304),(.006,.006,.189),linen)
 box((k*.087,-.145,1.22),(.096,.016,.113),clay,.007)
merge('Coat')
loft([(-.43,0,0,0),(-.406,.074,.08,0),(-.38,.079,.079,0),(-.35,.073,.08,0),(-.21,.082,.1,0),(-.1,.098,.122,0),(.02,.097,.12,0),(.069,0,0,0)],denim);merge('Thigh')
loft([(-.39,.067,.074,0),(-.364,.073,.082,0),(-.34,.062,.069,0),(-.3,.07,.078,0),(-.27,.068,.072,0),(-.14,.076,.082,.012),(-.034,.074,.081,0),(.025,.076,.079,0),(.056,0,0,0)],denim)
orb((0,0,-.379),(.145,.16,.169),walnut);orb((0,-.061,-.424),(.153,.308,.12),walnut)
box((0,-.058,-.463),(.155,.314,.039),iron,.019)
for j in range(5):cyl((0,-.056-j*.021,-.329-j*.009),(.008,.008,.092),wool).rotation_euler.y=pi/2
merge('Boot')
for name,length in [('Sleeve',.314),('Cuff',.27)]:
 loft([(-length-.042,0,0,0),(-length,.061,.061,0),(-length+.032,.066,.066,0),(-length+.05,.081,.075,0),(-length+.077,.073,.074,0),(-.12,.084,.085,0),(-.06,.09,.086,0),(.01,.087,.087,0),(.052,.067,.062,0),(.079,0,0,0)],clay);merge(name)
orb((0,0,0),(.088,.098,.126),iron)
for j in range(4):orb((0,-.038,.04-j*.023),(.08,.053,.025),iron)
orb((.038,-.018,.028),(.034,.057,.076),iron).rotation_euler.y=.47
merge('Glove')
for i,name in enumerate(['Broom','Mop','Sponge']):
 if i<2:
  cyl((0,0,.62),(.028,.028,1.2),walnut)
  cyl((0,0,.159),(.046,.046,.161),iron)
  box((0,0,.099),(.41,.105,.053),olive,.021)
  for j in range(22):
   o=cyl(((j-10.5)*.018,random.uniform(-.025,.025),.041),(.021,.058,.082),wool if not i else linen);o.rotation_euler.y=(10-j)*.021
 else:box((0,0,.032),(.183,.12,.061),wool,.024);box((0,0,.01),(.185,.124,.019),olive,.009)
 merge(name)
box((0,0,0),(.041,.024,.092),clay,.01)
box((0,0,.055),(.042,.026,.026),brass,.004)
cyl((.01,0,.07),(.016,.016,.023),iron).rotation_euler.x=pi/2
merge('Lighter')
orb((0,0,.021),(.016,.017,.046),light);merge('Flame')
cyl((0,0,0),(.009,.009,.102),linen).rotation_euler.x=pi/2
cyl((0,.043,0),(.0092,.0092,.02),wool).rotation_euler.x=pi/2
merge('Roll')
orb((0,0,0),(.009,.006,.009),light);merge('Coal')
for t,m in enumerate([wool,mat('Water','536665',.09,.37),walnut]):
 for j in range(21):
  x=random.uniform(-.28,.28);y=random.uniform(-.21,.21)
  r=random.uniform(.014,.04) if t==0 else random.uniform(.073,.24)
  orb((x,y,.01 if not t else .002),(r,r*.77,.022 if not t else .005),m)
 merge('Mess'+str(t))
