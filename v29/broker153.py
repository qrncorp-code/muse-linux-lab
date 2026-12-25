"""Bound reads on the unbuffered bootstrap pipe, including partial replies."""
import os, select, time

def receive(pipe, size, seconds=6):
    deadline = time.monotonic() + seconds
    data = bytearray()
    while len(data) < size:
        left = deadline - time.monotonic()
        if left <= 0 or not select.select([pipe], [], [], left)[0]:
            raise TimeoutError('Darling bootstrap deadline')
        block = os.read(pipe.fileno(), size - len(data))
        if not block:
            raise EOFError('Darling bootstrap disconnected')
        data.extend(block)
    return bytes(data)
