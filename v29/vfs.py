import sys
from pathlib import Path
def emit():
    root=Path("resources")
    entries={"/":None}
    def add(path,source):
        for p in reversed(Path(path).parents):
            entries.setdefault(str(p),None)
        entries[path]=source
    for p in sorted(root.rglob('*')):
        if p.is_file() and not p.is_symlink() and not p.name.startswith('._'):
            path='/'+str(p.relative_to(root))
            add(path,p)
            if '.framework/Versions/' in path:
                import re
                add(re.sub(r'/Versions/[AC]/','/',path),p)
    add('/Applications/Muse.app/Contents/Info.plist',Path('/opt/mac-launcher/Muse.app/Contents/Info.plist'))
    for f in sorted(Path("extra").rglob("*")):
        if f.is_file() and not f.is_symlink():
            path="/"+str(f.relative_to("extra"))
            add(path,f)
            add(path.replace("/Versions/A/","/"),f)
    contents=Path("/opt/mac-launcher/Muse.app/Contents")
    for p in [contents/"MacOS/Muse",*sorted((contents/"Resources").rglob("*"),key=lambda p: ("ru.lproj" not in p.parts, str(p)))]:
        if p.is_file() and not p.is_symlink() and p.resolve().is_relative_to(contents.resolve()):
            add("/Applications/Muse.app/Contents/"+str(p.relative_to(contents)),p)
    for f in Path("fonts").glob("*"):
        if f.is_file(): add("/System/Library/Fonts/"+f.name,f)
    for path,p in entries.items():
        assert len(path.encode())<220
        print("vfs",p.stat().st_size if p else -1,path,flush=True)
        if p:sys.stdout.buffer.write(p.read_bytes())
if __name__=='__main__':emit()
