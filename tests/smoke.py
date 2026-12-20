"""Exercise the actual DOS executable via DOSBox's virtual Hayes modem on X11."""
import os, socket, subprocess, time
from pathlib import Path
from tempfile import TemporaryDirectory


def xdo(*args):
    return subprocess.check_output(['xdotool',*args],text=True).strip()


def keys(*seq):
    xdo('key','--delay','75',*seq)
    time.sleep(.2)


def snapshot(name):
    if os.getenv('SNAPSHOTS'):
        subprocess.run(['xwd','-silent','-id',window,'-out',f'build/{name}.xwd'],check=True)


with socket.socket() as server, TemporaryDirectory() as tmp:
    server.bind(('127.0.0.1',0))
    server.listen(1)
    server.settimeout(5)
    port=str(server.getsockname()[1])
    log=Path(tmp)/'modem.log'
    with log.open('w') as stream:
        dos=subprocess.Popen(['dosbox','-conf','tests/dosbox.conf'],stdout=stream,
            stderr=subprocess.STDOUT,env=dict(os.environ,SDL_AUDIODRIVER='dummy',SDL_VIDEO_CENTERED='1'))
    try:
        time.sleep(2)
        window=xdo('search','--name','DOSBox').splitlines()[-1]
        xdo('windowfocus',window)
        keys('F3'); time.sleep(.5); snapshot('modem')
        keys('F5','Down','Right'); snapshot('settings')
        keys('Up','Up','Up','Return'); snapshot('applied')
        keys('F1'); xdo('type','--delay','55','127.0.0.1'); keys('Return','ctrl+u')
        xdo('type','--delay','55',port); keys('Return','Return')
        with server.accept()[0] as client:
            client.settimeout(4)
            time.sleep(.5)
            client.sendall(b'\r\n\033[1;32mWelcome to Test BBS!\033[0m\r\n\xc9\xcd\xcd\xbb\r\n\xc8\xcd\xcd\xbc\r\n\x07\033[5n')
            reply=b''
            while b'\x1b[0n' not in reply:
                chunk=client.recv(128)
                assert chunk,reply
                reply+=chunk
            keys('h','i','Return'); snapshot('bbs')
            assert client.recv(3,socket.MSG_WAITALL)==b'hi\r'
        keys('F8','y')
        assert dos.wait(timeout=5)==0
        assert 'Modem response: OK' in log.read_text()
        print('DOS modem, dialing, ANSI status reply, keyboard and exit passed')
    finally:
        if dos.poll() is None:
            dos.terminate(); dos.wait(timeout=5)
        print(log.read_text()[-800:])
