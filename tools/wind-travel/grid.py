from pathlib import Path
import numpy as np,cv2

base=Path('out/wind-travel')
dest=base/'travel'
nav=np.load(base/'roads.npz')
_,regions=cv2.connectedComponents((nav['cost']>0).astype('u1'),connectivity=4)
assert regions.flat[nav['gates'][18]] and len(set(regions.flat[i] for i in nav['gates'] if i>=0))==1

with (dest/'roads.bin').open('wb') as out:
    out.write(b'W65D')
    nav['gates'].tofile(out)
    nav['xyz'].tofile(out)
    nav['cost'].tofile(out)
