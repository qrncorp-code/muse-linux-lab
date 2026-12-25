"""Classify observed startup ordering; no IDs, addresses, or message text."""
import re,json
from pathlib import Path
def inspect(lines):
 events={}
 for i,line in enumerate(lines):
  if re.match(r'Native150 socketCalls=\d+ connectCalls=\d+ path=\d+ queries=[1-9]',line):events.setdefault('path_query',i)
  if re.match(r'Native150 lookupClass=(8|9) count=[1-9]',line):events.setdefault('gateway_lookup',i)
  if re.match(r'Native151 opened=[1-9]',line):events.setdefault('socket',i)
  if re.match(r'Native151 opened=\d+ connecting=\d+ connected=[1-9]',line):events.setdefault('tcp',i)
  if line.startswith('Browser startup '):events.setdefault('webkit',i)
  if line.startswith('Browser init149 node='):events.setdefault('config',i)
  if line=='Browser state connected':events.setdefault('chat',i)
  if line.startswith('Native152 SecTrustEvaluateWithError '):events.setdefault('trust_evaluated',i)
  if line=='Browser startup retry-ready':events.setdefault('retry',i)
 stage='no_retry_observed'
 if 'chat' in events:stage='connected_once'
 elif 'config' in events:stage='configuration_received'
 elif 'tcp' in events:stage='tcp_connected'
 elif 'socket' in events:stage='socket_created'
 elif 'gateway_lookup' in events:stage='lookup_seen'
 elif 'retry' in events:stage='retry_before_gateway'
 return dict(stage=stage,first_seen=sorted(events,key=events.get))
def save(log,folder):
 import os,tempfile
 folder.mkdir(mode=0o700,exist_ok=True)
 with log.open(errors='replace') as f:
  snapshot=inspect(line.rstrip('\n') for line in f)
  snapshot['last_write_ns']=os.fstat(f.fileno()).st_mtime_ns
 with tempfile.NamedTemporaryFile('w',dir=folder,delete=False) as tmp:
  json.dump(snapshot,tmp)
 os.replace(tmp.name,folder/(str(snapshot['last_write_ns'])+'.json'))
 for item in sorted(folder.glob('[0-9]*.json'),reverse=True)[12:]:item.unlink()
if __name__=='__main__':
 import sys
 log=Path('status24.log')
 if sys.argv[1:]==['--archive']:save(log,Path('/var/lib/muse-startup192'))
 else:
  with log.open(errors='replace') as f:print(json.dumps(inspect(line.rstrip('\n') for line in f)))
