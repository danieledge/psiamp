#!/usr/bin/env python3
"""engine/mkkernel.py - the low-pass kernel PsiAmp resamples with (pakernel.h).

The netBook plays 8000 samples a second (ESound.ldd's A-law), so every MP3
rate goes down to 8000: a Kaiser-windowed sinc, cut off at CUTOFF of the
output rate, HALF output samples each side, tabulated at STEPS points an
output sample (one side: it is symmetric), as 16-bit numbers. pacore.c
makes each phase's taps from it by linear interpolation, in integers (the
netBook has no FPU, and the SDK links no soft float).

(0.17) A second, short kernel for the Series 5mx's 36 MHz processor, which
cannot spare the long one's taps: SHORT_HALF output samples each side,
about 40 dB down from 4.6 kHz (A-law's own noise is about 38 dB down).
    python3 engine/mkkernel.py > engine/pakernel.h
"""
import numpy as np

HALF = 20          # output samples each side (the transition is about 8000 / HALF * 2.2 Hz wide)
STEPS = 256        # table points an output sample
CUTOFF = 0.46      # of the output rate: 3680 Hz at 8000 (-6 dB)
BETA = 7.0         # Kaiser: about 70 dB down in the stop band
SHORT_HALF = 6     # (0.17) the short kernel's
SHORT_CUTOFF = 0.44
SHORT_BETA = 4.0


def table(half, cutoff, beta):
    n = half * STEPS + 1
    u = np.arange(n) / STEPS                      # output samples from the centre
    h = 2 * cutoff * np.sinc(2 * cutoff * u) * np.kaiser(2 * n - 1, beta)[n - 1:]
    return n, np.round(h / h.max() * 32767).astype(int)


n, q = table(HALF, CUTOFF, BETA)
print('/* pakernel.h - made by engine/mkkernel.py: do not edit */')
print(f'#define PA_KHALF {HALF}')
print(f'#define PA_KSTEPS {STEPS}')
print(f'#define PA_KLEN {n}')
print('static const short paKernel[PA_KLEN] = {')
for i in range(0, n, 16):
    print('\t' + ', '.join(str(v) for v in q[i:i + 16]) + ',')
print('};')
n, q = table(SHORT_HALF, SHORT_CUTOFF, SHORT_BETA)
print(f'#define PA_SHALF {SHORT_HALF}')
print(f'#define PA_SLEN {n}')
print('static const short paKernelShort[PA_SLEN] = {')
for i in range(0, n, 16):
    print('\t' + ', '.join(str(v) for v in q[i:i + 16]) + ',')
print('};')
