import numpy as np

from scipy.io import wavfile
samplerate, data = wavfile.read('C:\Users\student\Desktop/29.wav')
#sample rate =metadata
#data size/sample rate
#esantion punct din semnalul analogic care e transpus in semnal digital 
#frecventa de esantionare=nr esantioane/sec
#nsample/freq
#distanta dintre 2 esantioane=perioada

wavFileInfo = open("wafeInfo.txt", "a")
wavFileInfo.write(str(samplerate)+'\n')
wavFileInfo.write(str(data.size)+'\n')
wavFileInfo.close()

print(samplerate)
print(data.size)
print (data)

np.savetxt("waveData.txt", data, fmt="%2.0f")