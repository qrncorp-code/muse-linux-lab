"""Local speech worker. Audio is supplied only through stdin."""
import sys,os,fcntl,io,stat
from pathlib import Path
def transcribe(lang):
 if lang not in ('auto','ru','en','vi'):raise ValueError
 lock=Path.home()/'.local-transcription92.lock'
 with os.fdopen(os.open(lock,os.O_CREAT|os.O_WRONLY|os.O_NOFOLLOW|os.O_NONBLOCK,0o600),'wb') as fd:
  if not stat.S_ISREG(os.fstat(fd.fileno()).st_mode):raise ValueError
  try:fcntl.flock(fd,fcntl.LOCK_EX|fcntl.LOCK_NB)
  except BlockingIOError:sys.exit(3)
  import av,numpy as np
  limit=64*1024*1024
  raw=sys.stdin.buffer.read(limit+1)
  if len(raw)>limit:sys.exit(4)
  parts=[]
  count=0
  with av.open(io.BytesIO(raw),options={'protocol_whitelist':'pipe'}) as source:
   if source.format.name not in ('mov,mp4,m4a,3gp,3g2,mj2','matroska,webm','ogg','wav','mp3','flac','aac'):raise ValueError
   stream=source.streams.audio[0]
   stream.codec_context.thread_count=1
   rs=av.AudioResampler(format='flt',layout='mono',rate=16000)
   from itertools import chain
   for frame in chain(source.decode(stream),[None]):
    for chunk in rs.resample(frame):
     count+=chunk.samples
     if count>16000*600:sys.exit(4)
     parts.append(chunk.to_ndarray().flatten())
  del raw
  if not parts:return ''
  from faster_whisper import WhisperModel
  model=WhisperModel('/opt/muse-test/voice-model',device='cpu',compute_type='int8',cpu_threads=3,local_files_only=True)
  results,_=model.transcribe(np.concatenate(parts),language=None if lang=='auto' else lang,beam_size=3,vad_filter=True,condition_on_previous_text=False)
  return ' '.join(s.text.strip() for s in results).strip()
if __name__=='__main__':
 try:
  if os.getuid()==0:raise ValueError
  result=transcribe(sys.argv[1])
  if not result:sys.exit(5)
  sys.stdout.buffer.write(result.encode())
 except Exception:sys.exit(2)
