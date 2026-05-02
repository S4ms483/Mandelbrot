import matplotlib.pyplot as plt
import numpy as np


with open('data/output1_O2.txt', 'r') as f:
    y = [float(line) for line in f if line.strip()]

x = np.linspace(0, 100, len(y))

plt.plot(x, y, label = "-O2")

with open('data/output1_O3.txt', 'r') as f:
    y = [float(line) for line in f if line.strip()]
plt.plot(x, y, label = "-O3")

plt.xlabel('Run number')
plt.ylabel('Tics')
plt.title('Naive variant')
plt.legend()
plt.savefig('data/1.png')

#------------------------------------------------------
plt.figure()

with open('data/output2_O2.txt', 'r') as f:
    y = [float(line) for line in f if line.strip()]
plt.plot(x, y, label = "-O2")

with open('data/output2_O3.txt', 'r') as f:
    y = [float(line) for line in f if line.strip()]
plt.plot(x, y, label = "-O3")

plt.xlabel('Run number')
plt.ylabel('Tics')
plt.title('Array variant')
plt.legend()
plt.savefig('data/2.png')

# ----------------------------------------------------
plt.figure()

with open('data/output3_O2.txt', 'r') as f:
    y = [float(line) for line in f if line.strip()]
plt.plot(x, y, label = "-O2")

with open('data/output3_O3.txt', 'r') as f:
    y = [float(line) for line in f if line.strip()]
plt.plot(x, y, label = "-O3")

plt.xlabel('Run number')
plt.ylabel('Tics')
plt.title('Intrinsics variant')
plt.legend()
plt.savefig('data/3.png')