from link import *
import json
seen=set()
def walk(path,im):
 if not im or im.base in seen:return
 seen.add(im.base)
 for lib in im.libs[1:]:walk(lib,image(lib))
 print('{(void*)'+hex(im.base)+','+json.dumps(path)+',NULL,%d},'%int(im.base>0x700000000000))
for module in ["WebPrivacy","ReminderKit","WritingToolsUI"]:
 path=f"/System/Library/PrivateFrameworks/{module}.framework/Versions/A/{module}"
 walk(path,image(path))
path="/System/Library/Frameworks/ScreenTime.framework/Versions/A/ScreenTime"
walk(path,image(path))
walk('/Applications/Muse.app/Contents/MacOS/Muse',program(app+'MacOS/Muse')[2])
