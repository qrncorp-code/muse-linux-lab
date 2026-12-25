"""Independent comparison only. No channel from this verifier to the guest."""
import os,socket,subprocess as sp,ssl,sys,tempfile,atexit
from pathlib import Path
def verify(packet):
    count=packet[0]
    if not 1<=count<=8: raise ValueError()
    parts=[]
    offset=1
    for _ in range(count):
        n=int.from_bytes(packet[offset:offset+2],'big')
        offset+=2
        if not n or offset+n>len(packet):raise ValueError()
        parts.append(ssl.DER_cert_to_PEM_cert(packet[offset:offset+n]))
        offset+=n
    if offset!=len(packet):raise ValueError()
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        leaf=Path(folder)/'leaf'
        chain=Path(folder)/'chain'
        leaf.write_text(parts[0])
        command=['/usr/bin/openssl','verify','-purpose','sslserver','-CAfile','/etc/ssl/certs/ca-certificates.crt','-no-CApath','-no-CAstore']
        if count>1:
            chain.write_text(''.join(parts[1:]))
            command+=['-untrusted',str(chain)]
        def run(host):
            return sp.run(command+['-verify_hostname',host,str(leaf)],capture_output=True,timeout=4,env={'LC_ALL':'C'})
        ok=run('hatch.metaaivm.com')
        wrong=run('mismatch.invalid')
        return count,int(ok.returncode==0),int(wrong.returncode!=0 and b'hostname mismatch' in wrong.stderr)
def connect():
    sender,reader=socket.socketpair(type=socket.SOCK_SEQPACKET)
    with reader:
        proc=sp.Popen(['setpriv','--reuid=nobody','--regid=nogroup','--clear-groups','--no-new-privs','/usr/bin/python3','-I','-c',Path(__file__).read_text(),str(reader.fileno())],pass_fds=(reader.fileno(),),env={},stdin=sp.DEVNULL,cwd='/')
    atexit.register(proc.wait)
    atexit.register(sender.close)
    return sender.fileno()
if __name__=='__main__':
    with socket.socket(fileno=int(sys.argv[1])) as reader:
        packet=reader.recv(65537)
        if packet:
            try: print('Native154 certificates=%d verified=%d mismatchRejected=%d'%verify(packet),flush=True)
            except Exception: print('Native154 invalidComparison=1',flush=True)
