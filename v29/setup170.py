"""Prepare only the disposable probe prefix while its launchd is stopped."""
from pathlib import Path
import os,plistlib
root=Path(os.environ['TEST_PREFIX170'])
assert os.getuid()==root.stat().st_uid!=0
if (root/'.init.pid').exists():
 pid=int((root/'.init.pid').read_text().strip())
 assert not Path(f'/proc/{pid}').exists()
system=Path('/usr/libexec/darling/System/Library')
rel=Path('LaunchDaemons/com.apple.trustd.plist')
job=plistlib.loads((system/rel).read_bytes())
assert job['UserName']=='_trustd'
job['EnvironmentVariables']['DYLD_INSERT_LIBRARIES']='/Volumes/SystemRoot/opt/mac-launcher/muse18-compat/exp/plist157.dylib:/Volumes/SystemRoot/opt/mac-launcher/muse18-compat/exp/pipe162.dylib'
if os.getenv('DIAGNOSTIC156')=='1':job['EnvironmentVariables']['DYLD_INSERT_LIBRARIES']+=':/Volumes/SystemRoot/opt/mac-launcher/muse18-compat/exp/exception160.dylib:/Volumes/SystemRoot/opt/mac-launcher/muse18-compat/exp/diagnostic161.dylib'
job.update(StandardOutPath='/tmp/daemon156.out',StandardErrorPath='/tmp/daemon156.err')
dest=root/'System/Library'/rel
dest.write_bytes(plistlib.dumps(job))
dest.chmod(0o644)
db=system/'DirectoryServices/DefaultLocalDB/Default'
u=plistlib.loads((db/'users/_trustd.plist').read_bytes())
g=plistlib.loads((db/'groups/_trustd.plist').read_bytes())
assert u['uid']==u['gid']==g['gid']==['282'] and u['shell']==['/usr/bin/false'] and u['home']==['/var/empty']
for file,line in {'passwd':'_trustd:*:282:282:Trust Evaluation:/var/empty:/usr/bin/false',
'master.passwd':'_trustd:*:282:282::0:0:Trust Evaluation:/var/empty:/usr/bin/false',
'group':'_trustd:*:282:'}.items():
 path=root/'private/etc'/file
 assert path.is_file() and not path.is_symlink() and path.resolve().is_relative_to(root)
 lines=path.read_text().splitlines()
 if line in lines:continue
 assert not any(x.startswith('_trustd:') or x.split(':')[2:3]==['282'] for x in lines)
 with path.open('a') as f:
  if not path.read_bytes().endswith(b'\n'):f.write('\n')
  f.write(line+'\n')
# Isolate runs with an empty public issuer cache. Archive only the test DB.
dbdir=root/'private/var/protected/trustd/private'
assert dbdir.resolve()==dbdir
if dbdir.exists() and os.getenv("WARM162")!="1":
 import tempfile
 archive=Path(tempfile.mkdtemp(prefix="ca-run-",dir=root))
 for x in dbdir.glob("caissuercache.sqlite3*"):
  assert x.is_file() and not x.is_symlink()
  x.rename(archive/x.name)
