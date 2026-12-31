#!/usr/bin/python3
"""Extrait et affiche les tables BCSV d'une archive RARC Yaz0."""
import re,struct,sys
exec(open(sys.argv[0].replace('bcsvdump.py','arc.py')).read().split('for p in sys.argv')[0])
b=open(sys.argv[1],'rb').read()
if b[:4]==b'Yaz0': b=yaz0(b)
fo=struct.unpack('>I',b[8:12])[0]+0x20 if False else None
# RARC : en-tete 0x20, infos 0x20
data_off=struct.unpack('>I',b[0x0C:0x10])[0]+0x20
info=0x20
nnodes,noff,nfiles,foff,slen,soff=struct.unpack('>IIIIII',b[info:info+24])
foff+=info; soff+=info
names={}
for i in range(nfiles):
    e=b[foff+i*20:foff+i*20+20]
    idx,h,flags_nameoff,off,size=struct.unpack('>HHIII',e[:16])
    t=flags_nameoff>>24; no=flags_nameoff&0xffffff
    n=b[soff+no:b.index(b'\0',soff+no)].decode('latin1')
    if n.endswith('.bcsv'):
        d=b[data_off+off:data_off+off+size]
        rows,cols,dof,rsz=struct.unpack('>IIII',d[:16])
        print('==',n,'lignes',rows,'colonnes',cols)
        c=[]
        for k in range(cols):
            hh,mask,o,sh,ty=struct.unpack('>IIHBB',d[16+k*12:16+k*12+12]); c.append((hh,mask,o,sh,ty))
        sp=dof+rows*rsz
        for r in range(rows):
            row={}
            for hh,mask,o,sh,ty in c:
                at=dof+r*rsz+o
                if ty==6:
                    v=struct.unpack('>I',d[at:at+4])[0]; end=d.index(b'\0',sp+v); val=d[sp+v:end].decode('shift_jis','replace')
                elif ty==2:
                    val=struct.unpack('>f',d[at:at+4])[0]
                elif ty==0:
                    val=(struct.unpack('>I',d[at:at+4])[0]&mask)>>sh
                    if val>=1<<31: val-=1<<32
                else: val=d[at:at+4].hex()
                row[hex(hh)]=val
            print(' ',row)
