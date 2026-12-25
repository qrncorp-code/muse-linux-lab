import tempfile,os,struct
def unpack66(payload):
 if not 0<len(payload)<=64*1024*1024:raise ValueError
 rows=[];i=0
 while i<len(payload):
  n,size=struct.unpack_from('<II',payload,i);i+=8
  if len(rows)>=16 or not 1<=n<=255 or i+n+size>len(payload):raise ValueError
  name=payload[i:i+n].decode('utf8');i+=n
  if not name.isprintable() or name in ('.','..') or '/' in name:raise ValueError
  rows.append((name,memoryview(payload)[i:i+size]));i+=size
 return rows
pending66=None
def chooser66(v,req):
 global pending66
 if pending66 is not None or v.get_uri()!='https://muse.ai/' or not Boot61.touched or os.getenv('MUSE_PROXY57')!='1':
  req.cancel();return True
 pending66=req
 print('PICK66 multi' if req.get_select_multiple() else 'PICK66 single',flush=True)
 return True
def finish66(payload):
 global pending66
 req,pending66=pending66,None
 if req is None:return False
 try:
  rows=unpack66(payload)
  if not req.get_select_multiple() and len(rows)!=1:raise ValueError
  paths=[]
  for name,data in rows:
   path=os.path.join(tempfile.mkdtemp(dir='/tmp'),name)
   with open(path,'xb') as f:f.write(data)
   paths.append(path)
  req.select_files(paths)
 except (ValueError,OSError,struct.error):req.cancel()
 return False
