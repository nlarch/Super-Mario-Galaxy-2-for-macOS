import os,sys,time
f=os.open(sys.argv[1],os.O_RDWR|os.O_NONBLOCK)
for c in sys.argv[2:]:
    if c.startswith('w'): time.sleep(float(c[1:])); continue
    os.write(f,(c.replace('_',' ')+'\n').encode())
