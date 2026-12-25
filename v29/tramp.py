from pathlib import Path
import sys,hashlib
def emit():
 b=Path('tramp.dylib').read_bytes()
 assert hashlib.sha256(b).hexdigest()==Path('tramp.sha256').read_text().split()[0]
 data=b[98304:98304+72576]
 assert data[:4]==bytes.fromhex('cffaedfe')
 print('seg 0x300000000 86016 72576',flush=True)
 sys.stdout.buffer.write(data)
if __name__=='__main__':emit()
