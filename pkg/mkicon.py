#!/usr/bin/env python3
"""pkg/mkicon.py - PsiAmp's icon and .aif, in Coda's icon style (0.13; the
UI review's style sheet 2.3): a pair of headphones, front on, drawn with
Coda's icon kit (codaicon.py, a copy of psion-netbook's
psiicons/art/codaicon.py, with epoc256.py, EPOC's palette) at 24, 32 and
48 pixels. The kit gives each shape its 1-pixel 333333 outline, its lighter
top-left and darker bottom-right edges and the 999999 drop shadow, and
checks the cube colours, the three hues and the margins.

The headphones: a blue (0066cc) band, grey sliders, orange (ff6600) cups;
at 32 and 48 the grey cushions inside the cups. At 24 the band is drawn
thicker so it stays whole.

    python3 pkg/mkicon.py DIST PSION_CORE [PREVIEW.png]   (PSION_CORE: core/)
        DIST/PsiAmp.aif: the name, the icon and the kinds of file it opens
        (audio/mpeg, audio/x-wav, audio/x-mpegurl and skins,
        interface/x-winamp-skin: PsiAmp.mdl recognises them, and the
        System screen then opens them in PsiAmp).
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import codaicon  # noqa: E402
from codaicon import BLUE, ORANGE, G1, G3  # noqa: E402
from aif8 import write_aif  # noqa: E402  (8 bpp colour, EPOC's palette, and the data types)

UID = 0x01000AFA


def headphones(c):
    # the object within y 2..44 and x 1..47 of the 48 grid (the kit's margins)
    c.arc(5, 3, 43, 41, 180, 360, 6, BLUE, only=(32, 48), edge=True)    # the band
    c.arc(5, 3, 43, 41, 180, 360, 9, BLUE, only=(24,), edge=True)
    c.rect(5, 19, 11, 27, G1, bevel=False)                               # the sliders
    c.rect(37, 19, 43, 27, G1, bevel=False)
    c.rect(1, 25, 12, 44, ORANGE)                                        # the cups
    c.rect(36, 25, 47, 44, ORANGE)
    c.rect(11, 28, 16, 41, G3, only=(32, 48), bevel=False)               # the cushions
    c.rect(32, 28, 37, 41, G3, only=(32, 48), bevel=False)


def icons():
    return codaicon.icons(headphones, 'PsiAmp')


if __name__ == '__main__':
    dist, core = sys.argv[1], sys.argv[2]
    ics = icons()
    types = [('audio/mpeg', 10000), ('audio/x-wav', 10000), ('audio/x-mpegurl', 10000), ('interface/x-winamp-skin', 10000)]
    print(write_aif(f'{dist}/PsiAmp.aif', core, UID, [(1, 'PsiAmp'), (10, 'PsiAmp')], ics, types), 'bytes')
    if len(sys.argv) > 3:
        codaicon.preview(sys.argv[3], [('PsiAmp', ics)])
