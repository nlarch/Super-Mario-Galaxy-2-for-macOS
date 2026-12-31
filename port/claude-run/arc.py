#!/usr/bin/python3
"""Liste les fichiers d'une archive RARC, compressée Yaz0 ou non."""
import re,struct,sys
def yaz0(b):
    size=struct.unpack('>I',b[4:8])[0]; out=bytearray(); i=16
    while len(out)<size:
        c=b[i]; i+=1
        for k in range(8):
            if len(out)>=size: break
            if c&(0x80>>k): out.append(b[i]); i+=1
            else:
                h=b[i]; l=b[i+1]; i+=2; d=((h&15)<<8|l)+1; n=h>>4
                if n==0: n=b[i]+0x12; i+=1
                else: n+=2
                for _ in range(n): out.append(out[-d])
    return bytes(out)
for p in sys.argv[1:]:
    b=open(p,'rb').read()
    if b[:4]==b'Yaz0': b=yaz0(b)
    print(p.split('/')[-1],len(b),b[:4],sorted(set(x.decode() for x in re.findall(rb'[A-Za-z0-9_]+\.(?:msbt|msbf)',b)))[:60])
