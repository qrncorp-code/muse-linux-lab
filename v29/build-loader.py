"""Build a standalone loader with the queued Security bridge. No profile access."""
from pathlib import Path
import subprocess as sp, tempfile,os,hashlib
os.chdir(Path(__file__).resolve().parent)
def change(s,old,new):
 if s.count(old)!=1:raise RuntimeError('Unexpected loader layout: '+old)
 return s.replace(old,new)
def write(p,s,mode=0o700):
 with tempfile.NamedTemporaryFile(dir='.',delete=False) as f:
  f.write(s.encode());os.fchmod(f.fileno(),mode)
 os.replace(f.name,p)
for manifest in ['original.sha256','stage29.sha256']:
 sp.run(['sha256sum','-c',manifest],check=True)
with tempfile.TemporaryDirectory(dir='.') as folder:
 d=Path(folder)
 s=change(Path('map.c').read_text(),'slide(r,f);','slide(r,f);if(r.address==0x7ff840000000)setup167();')
 (d/'map.c').write_text(s)
 s='#include "queue173.h"\n'+Path('darwin.h').read_text()
 s=change(s,'} *trace;','_Atomic unsigned rejected164; Queue173 queue173;unsigned native194,reason194;} *trace;')
 s=change(s,'static int trial(int direct){','#include "bridge175.h"\nstatic int trial(int direct){')
 s=change(s,' start27();',''' static Pipe173 pump;
 if(!getenv("SEND164")||!getenv("RECV164"))return 1;
 int tx173=atoi(getenv("SEND164")),rx173=atoi(getenv("RECV164"));
 assert(tx173>2&&rx173>2&&tx173!=rx173&&nonblock173(tx173)&&nonblock173(rx173));
 start27();''')
 s=change(s,'if(!(tick%100)){report143();','''pump173(&trace->queue173,&pump,tx173,rx173);
 if(!(tick%100)){report143();''')
 s=change(s,' report145();\n stop27();',' output155();report145();\n stop27();')
 s=change(s,'setup150();setup151();','setup150();setup151();setup194();')
 h=Path('swift14.h').read_text().replace('#include "resolver150.h"','')
 h=change(h,'#include "watch16.h"','#include "watch16.h"\n#include "default195.h"')
 h=change(h,'(U)handler16','(U)handler195')
 h=change(h,'(U)cancel16','(U)cancel195')
 h=change(h,'};\n for(U p=0x10494d000',',{0x7ff80c0d0d60,(U)create195}};\n for(U p=0x10494d000')
 (d/'swift14.h').write_text('#include "resolver150.h"\n#include "reach194.h"\n'+h)
 w=Path('watch16.h').read_text()
 (d/'watch16.h').write_text('static _Thread_local U observed194;\n'+change(w,' __atomic_fetch_add(&trace->paths16',' value=path194(p,value,observed194==p);__atomic_fetch_add(&trace->paths16'))
 s=change(s,'if(!(tick%100)){report143();','''if(!(tick%100)){
 static unsigned prev197;
 if(trace->paths16!=prev197){
  prev197=trace->paths16;
  printf("Route197 raw=%u reason=%u effective=%u queries=%u\\n",trace->native194,trace->reason194,trace->status16,prev197);fflush(stdout);
 }
 report143();''')
 s=change(s,'#include "tlv.h"','#include "tlv.h"\n#include "tlv197.h"')
 s=change(s,'  if(getenv("SWITCH_TEST84"))','  init197();\n  if(getenv("SWITCH_TEST84"))')
 s=change(s,'  swift14();','  if(getenv("TEST197")){test197();trace->confirmed197=1;}\n  swift14();')
 s=change(s,'Queue173 queue173;', 'Queue173 queue173;unsigned confirmed197;')
 s=change(s,'output155();report145();',r'printf("TLV197 reverse=%u\n",trace->confirmed197);output155();report145();')
 (d/'threads.h').write_bytes(Path('threads200.h').read_bytes())
 (d/'darwin.h').write_text(s)
 (d/'mach.h').write_bytes(Path('mach.h').read_bytes())
 sp.run(['gcc','-Wall','-Werror','-pthread','-O2','-ffile-prefix-map='+folder+'=/opt/muse-test/v29/tmpf523syz2','-I'+folder,'-I.',str(d/'map.c'),'-o',str(d/'map')],check=True)
 (d/'map').chmod(0o755)
 os.replace(d/'map','map200')
