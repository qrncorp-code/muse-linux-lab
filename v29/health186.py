"""Local diagnostics. Successful prerequisites cannot prove an end-to-end action."""
import json,re,subprocess,time
from pathlib import Path
def assess(lines,pulse,now):
 def last(prefix,pattern):
  for s in reversed(lines):
   if s.startswith(prefix):return re.fullmatch(pattern,s[len(prefix):])
 def bit(m):
  return None if not m else m[1]=='1'
 def access(name):
  m=last('Native143 '+name+' ',r'count=(\d+) true=(\d+)')
  if m and int(m[1])>0:
   if m[2]=='0':return False
   if m[1]==m[2]:return True
 result={}
 result['live']=pulse.get('state')=='connected' and 0<=now-pulse.get('time',-100)<12
 result['chat']=bool(last('Browser state ', 'connected') and last('Browser skeleton ','False'))
 result['extension']=bool(last('Browser extension ','ready'))
 # "result ok" is emitted separately, after the config.
 m=last('Browser init149 node=',r'([01]) authorized=([01]|unknown) gateway=([01])')
 result['node']=bit(m)
 result['gateway']=None if not m else m[3]=='1'
 result['authorization_at_init']=None if not m or m[2]=='unknown' else m[2]=='1'
 m=last('Native152 SecTrustEvaluateWithError ',r'failed=(\d+) ok=(\d+)')
 result['trust_observed']=None if not m or (int(m[1])>0)==(int(m[2])>0) else int(m[2])>0
 result['accessibility']=access('AXIsProcessTrusted')
 result['screen']=access('CGPreflightScreenCaptureAccess')
 return result
def main():
 root=Path(__file__).resolve().parent
 log=root/'status24.log'
 before=log.stat().st_ino
 base=subprocess.run(['bash','check159'],cwd=root,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,timeout=45)
 pulse=json.loads(Path('/run/muse-pulse/status.json').read_text())
 flags=assess(log.read_text(errors='replace').splitlines(),pulse,time.monotonic())
 flags['workspace']=base.returncode==0 and before==log.stat().st_ino
 print(json.dumps(dict(checks=flags,end_to_end='unverified')))
 if not all(flags[k] for k in ('workspace','live','chat','extension')):return 2
 return 0 if all(flags.values()) else 3
if __name__=='__main__':raise SystemExit(main())
