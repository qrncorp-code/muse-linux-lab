"""Offline transcription. Only mono 16kHz signed PCM enters the model."""
import sys,os
LIMIT=32000*180
def transcribe(data):
 import numpy as np
 if len(data)>LIMIT or len(data)<3200 or len(data)%2:raise ValueError
 audio=np.frombuffer(data,dtype='<i2').astype('float32')/32768
 if np.max(np.abs(audio))<0.001:return ''
 from faster_whisper import WhisperModel
 m=WhisperModel('/opt/muse-test/voice-model',device='cpu',compute_type='int8',cpu_threads=4,local_files_only=True)
 rows,_=m.transcribe(audio,beam_size=3,vad_filter=True,condition_on_previous_text=False)
 return ' '.join(t.text.strip() for t in rows).strip()
if __name__=='__main__':
 print(transcribe(sys.stdin.buffer.read(LIMIT+1)),end='')
