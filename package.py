"""Use DOS 8.3 names, CRLF text and stored entries for old UNZIP versions."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED

with ZipFile('build/DOSonline!.zip','w') as out:
    out.write('build/ONLINE.COM','ONLINE.COM')
    out.writestr('MANUAL.TXT',Path('Manual.md').read_text('ascii').replace('\n','\r\n').encode('ascii'))
with ZipFile('build/DOSonline!.zip') as check:
    assert not check.testzip()
    assert check.read('ONLINE.COM')==Path('build/ONLINE.COM').read_bytes()
with ZipFile('build/DOSonline!-Source.zip','w',ZIP_DEFLATED) as out:
    for path in [*Path('src').glob('*.[chS]'), *Path('tests').glob('*.*'),
                 'Makefile','com.ld','README.md','Manual.md','package.py']:
        out.write(path,'DOSonline!/'+str(path))
