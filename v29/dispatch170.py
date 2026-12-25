# Isolated compatibility test of darling-libdispatch 49e1d6c, serial drain.
from pathlib import Path
import hashlib,os,sys
root=Path(os.environ['TEST_PREFIX170'])
assert os.getuid()==root.stat().st_uid!=0
pid=root/'.init.pid'
if pid.exists():assert not Path('/proc',str(int(pid.read_text()))).exists()
rel='usr/lib/system/libdispatch.dylib'
target=root/rel
assert target.resolve()==target
data=bytearray((Path('/usr/libexec/darling')/rel).read_bytes())
assert hashlib.sha256(data).hexdigest()=='0b072fca6001452670a7c1946ad51930adfbef07a2077f403a7902fbd2980087'
# Keep the workloop local. Replace redundant spill/reload with null and
# DISPATCH_WLH_ANON checks, branching to the existing no-QoS-change path.
assert data[0x48626:0x4863b]==bytes.fromhex('488b85a8f8ffff 488985a0f8ffff 488b85a0f8ffff')
data[0x48626:0x4863b]=bytes.fromhex('4885c0 7471 4883f8fc 746b')+b'\x90'*10
if sys.argv[1]=='install':
 with target.open('xb') as f:f.write(data)
 target.chmod(0o755)
elif sys.argv[1]=='remove':
 assert target.read_bytes()==data
 target.unlink()
