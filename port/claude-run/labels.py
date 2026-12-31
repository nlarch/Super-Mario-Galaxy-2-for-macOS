#!/usr/bin/python3
"""Liste les étiquettes MSBT et les entrées de flux MSBF d'une archive RARC."""
import struct,sys
exec(open(sys.argv[0].replace('labels.py','arc.py')).read().split('for p in sys.argv')[0])
def blocks(b):
    n=struct.unpack('>H',b[0xe:0x10])[0]; at=0x20; out={}
    for _ in range(n):
        tag=b[at:at+4]; size=struct.unpack('>I',b[at+4:at+8])[0]; out[tag]=b[at+0x10:at+0x10+size]; at=(at+0x10+size+15)&~15
    return out
def hashed(body,valuelen=4):
    n=struct.unpack('>I',body[:4])[0]; res=[]
    for i in range(n):
        c,o=struct.unpack('>II',body[4+i*8:12+i*8])
        for _ in range(c):
            l=body[o]; name=body[o+1:o+1+l].decode('latin1'); v=struct.unpack('>I',body[o+1+l:o+5+l])[0]; res.append((v,name)); o+=l+5
    return sorted(res)
for p in sys.argv[1:]:
    b=open(p,'rb').read()
    if b[:4]==b'Yaz0': b=yaz0(b)
    nodes=struct.unpack('>I',b[0x20+8:0x20+12])[0] if False else 0
    i=0
    while True:
        i=b.find(b'MsgStdBn',i)
        if i<0: break
        sz=struct.unpack('>I',b[i+0x12:i+0x16])[0]; bl=blocks(b[i:i+sz]); print(p.split('/')[-1],'MSBT',[x[1] for x in hashed(bl[b'LBL1'])][:80]); i+=8
    i=0
    while True:
        i=b.find(b'MsgFlwBn',i)
        if i<0: break
        sz=struct.unpack('>I',b[i+0x12:i+0x16])[0]; bl=blocks(b[i:i+sz]); print(p.split('/')[-1],'FEN',hashed(bl[b'FEN1'])[:60])
        f=bl[b'FLW2']; n,br=struct.unpack('>HH',f[:4]); print(' nodes',n,'br',br,[f[8+12*k:8+12*k+12].hex() for k in range(min(n,12))]); i+=8
