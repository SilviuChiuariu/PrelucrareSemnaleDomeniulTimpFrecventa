
import numpy as np
from scipy.signal import hilbert

a=[]

f=open("waveData.txt",'r')
for line in f:
    a.append(int(line))

analytic_signal = hilbert(a) #signal este vectorul aferent semnalului analizat
amplitude_envelope = np.abs(analytic_signal) #amplitude_envelope este anvelopa semnalului

np.savetxt("anvelopaDone.txt", amplitude_envelope, fmt="%2.0f")
