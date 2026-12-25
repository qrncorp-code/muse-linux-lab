from unittest.mock import patch
import desktop75,time
from pathlib import Path
assert desktop75.command('windows','')==['/usr/local/bin/linux-windows']
try:desktop75.command('windows','--extra')
except ValueError:pass
else:raise AssertionError
with patch.object(desktop75,'launch') as launch:
 line=b'WINDOW107\n'
 state={'desktop75':True,'click75':time.monotonic()-5}
 assert not desktop75.panel107(state,line)
 state['click75']=time.monotonic()
 assert not desktop75.panel107(state,line+b'payload')
 assert not desktop75.panel107(dict(state,desktop75=False),line)
 assert desktop75.panel107(state,line)
 assert not desktop75.panel107(state,line)
 state['click75']=time.monotonic()
 assert not desktop75.panel107(state,line)
 launch.assert_called_once_with('windows')
s=Path('testbridge67.py').read_text()
for args in ('action:"openCuaSystemSettings",permissionId:"accessibility",path:"/"','action:"openSystemPermissionSettings",permission:"screenRecording"'):
 exec(s.replace('action:"saveFile",filename:"test.txt",dataBase64:"YWJj"',args).replace('SAVE67 dGVzdC50eHQ= YWJj','DESK125 '+('access209' if 'accessibility' in args else 'screen209')).replace('SAVE67 ','DESK125 ').replace('save action','Linux panel'),{})
