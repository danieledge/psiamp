# PsiAmp

[![Buy me a coffee](https://img.shields.io/badge/Buy%20me%20a%20coffee-support-FFDD00?logo=buymeacoffee&logoColor=000)](https://buymeacoffee.com/danedge)

An MP3 and WAV player for the **Psion netBook** (EPOC R5, 640x480, 256 colours) and the **Series 5mx** (640x240, 16 greys; see *On the Series 5mx*), in the look of the classic skinned players of 1999: a small dark player with green LED digits, a scrolling title, a spectrum visualiser, bitrate and rate readouts, bevelled transport buttons, a position bar and a volume slider, and a playlist under it. It floats over the program in use and plays on when it is put away.

PsiAmp is part of [Coda](https://github.com/danieledge/PsiCoda), a new ROM for the netBook, where it is built in; `dist/PsiAmp.sis` installs it on a netBook with the stock ROM too.

- Decodes MP3 with RealNetworks' **Helix** fixed-point decoder (the netBook's StrongARM has no floating point), and plays WAV and M3U playlists.
- Draws **classic Winamp 2 skins** (`.wsz`), its own two (Coda and EPOC) built in.
- Telephone-quality sound: that is all the netBook's sound driver offers (see *What you hear*).

UID 0x01000AFA (the recogniser PsiAmp.mdl: 0x01000AFB). Version 0.20 (not released yet; the download is 0.04).

[![Download PsiAmp.sis](https://img.shields.io/badge/Download-PsiAmp.sis-2ea44f?logo=github)](dist/PsiAmp.sis)

## What's new in 0.20

- The Series 5mx has its own layout: the player on the left, the playlist beside it, a light grey skin as standard and a dark one.
- The Series 5mx has a slim bar over other programs.
- The Series 5mx decodes in an economy mode. It takes less than half the processor time of the full decoder.

## What's new in 0.19

- Damaged and cut-off MP3 files are read safely.
- Setting the clock while a track plays no longer moves the time.
- Pause works after the clock is set back.

## What's new in 0.18

- MP3 files at 8, 11.025 and 12 kHz play. They closed PsiAmp.

## What's new in 0.16

- Wording clean-up.

## What's new in 0.11

- Help: a topic that fits shows no scroll bar, and the text scrolls a whole line at a time, so the top line is never cut.

## What's new in 0.10

- Stopped, PsiAmp holds next to nothing: the file is closed (it can be moved or deleted, and the card is free), and the decoder and the sound's buffers are let go until Play. It used about 175 KB more from its start to its end, playing or not.
- When memory runs short, Coda can ask PsiAmp to let go of its skin and pictures while it is behind another program, even if it is kept on top; the music plays on.
- PsiAmp.log is only written in Coda's debug mode (Control panel > Diagnostics).
- Long playlists load and save faster.

## What's new in 0.09

- The skins' SHUFFLE button says SHUFFLE in full. PsiAmp's own skins (Coda and EPOC colours) leave out the EQ button and the balance, which did nothing; a `.wsz` skin keeps them. Their playlist's SEL button is PLAY, and plays the file chosen.
- The title bar's close button ends PsiAmp, as File > Close does; the minimise button puts it away and it plays on.
- Preferences: "Keys in other programs" is a tick box, with a note saying what the keys do; "Time shown"; the visualiser's kind is chosen here and View > Show visualiser turns it on or off.
- About PsiAmp has the layout of Coda's other programs. The Help shows 12 whole lines.
- Go to time has no hours field for a track under an hour. Open file and Open folder start in the card's Documents folder. Play's menu shows its keys (X, C, V). Messages name a file in quotes, and the empty playlist says the same thing everywhere.

## What's new in 0.08

- A WAV at a rate outside the usual ones (22,255 a second, say) plays cleanly: its sound was distorted and it took hundreds of KB of memory.
- A playlist of files that are all missing says how many did not open, once, instead of a message for each; the log has the first and the count. At most 100 missing files in a row are tried at once (a long playlist of missing files held PsiAmp for minutes); Play goes on from the next.
- A playlist that can only be read in part shows that part without leaving PsiAmp's playlist in a muddle, and is not saved over the playlist kept for next time.
- A damaged PsiAmp.ini is ignored in one more way.

## What's new in 0.07

- Tools > Help on PsiAmp (Shift+Ctrl+H): what PsiAmp does and its keys, in the same Help as Coda's other programs. About stays last on Tools, on Shift+Ctrl+A.
- Shuffle plays each file once in a random order; with Repeat off it stops when all have played (it went on for ever).
- The settings are written beside PsiAmp.ini and put in its place once whole, so a full disk or a reset part way through leaves the last ones.
- Messages say why in words ("Cannot open a.mp3 - the card is not in", "No sound - not enough memory") rather than a number; the number goes to PsiAmp.log. The log has the sound device's details and play requests once a session, not for every track.
- The skin you choose is kept: PsiAmp used to start in Coda again every time.
- View > Skin > Other skin… with the EPOC skin in use opens the file dialog at D:\ (it closed PsiAmp).
- A playlist line with a disk but no `\` after it (`D:Music\a.mp3`) is left out (it closed PsiAmp).
- The file dialogs start in C:\Documents when the disk they would start on is not there, and at D:\ rather than in the ROM.
- The machine stays on while PsiAmp plays, and PsiAmp pauses for an alarm so that it can sound.
- Put away (and not kept on top), PsiAmp lets go of its skin and pictures, about 400 KB, and reads them again when it comes back. With Keep on top on, Esc and the minimise button now put it away.
- Playlists of any length are read; a playlist that cannot be read is left as it is rather than saved over.
- A folder with a file whose name is too long for the folder is added without that file (it closed PsiAmp).
- Go to time and the position bar go to the time asked in a long MP3, not to the nearest 1% before it.
- If the sound device stops answering, PsiAmp plays on silently to the end of the track and tries it again at the next one.
- The display is only redrawn while something on it moves.
- If PsiAmp's own skin is missing, the window says so rather than staying black.
- Ctrl+S saves the playlist and Ctrl+P is left for printing, as in every EPOC program. Play, pause and stop are Space, X, C and V, and the buttons.

## What's new in 0.06

- Started with very little memory free, PsiAmp says "Not enough memory" and closes, where it used to end with "Program closed, KERN-EXEC 3". A start that fails no longer writes an empty playlist over the saved one.

## What's new in 0.05

- The About box has a quiet support line: buymeacoffee.com/danedge.

## What's new in 0.04

- The About box says where the source is (this repository) and under which licences, beside Helix's object code notice.
- `Licences.txt` (MIT and Helix's RPSL) is installed beside the program.
- PsiAmp's source is its own repository (it was part of Coda's).

## Screenshots

Taken in the netBook emulator at 2x. Only PsiAmp's own skins are shown.

<table>
<tr><td><b>Coda, the standard skin</b></td><td><b>EPOC, in the theme's colours</b></td></tr>
<tr>
<td><a href="docs/img/psiamp-coda.png"><img src="docs/img/psiamp-coda.png" alt="PsiAmp in its Coda skin: the player and the playlist, playing the sample" width="400"></a></td>
<td><a href="docs/img/psiamp-epoc.png"><img src="docs/img/psiamp-epoc.png" alt="PsiAmp in its EPOC skin: grey with navy title bars" width="400"></a></td>
</tr>
<tr><td><b>Over Word, playing on</b></td><td><b>About PsiAmp</b></td></tr>
<tr>
<td><a href="docs/img/psiamp-over-word.png"><img src="docs/img/psiamp-over-word.png" alt="PsiAmp floating over Word" width="400"></a></td>
<td><a href="docs/img/psiamp-about.png"><img src="docs/img/psiamp-about.png" alt="The About box: version, Helix's notice and the source address" width="400"></a></td>
</tr>
</table>

## On the Series 5mx

<table>
<tr><td><b>Light, the standard skin</b></td><td><b>Dark</b></td></tr>
<tr>
<td><a href="docs/img/2026-11-30-5mx/psiamp-5mx-light.png"><img src="docs/img/2026-11-30-5mx/psiamp-5mx-light.png" alt="PsiAmp filling the Series 5mx screen: the player on the left, the playlist on the right" width="400"></a></td>
<td><a href="docs/img/2026-11-30-5mx/psiamp-5mx-dark.png"><img src="docs/img/2026-11-30-5mx/psiamp-5mx-dark.png" alt="The same in the dark skin" width="400"></a></td>
</tr>
<tr><td><b>The bar over Word</b></td><td></td></tr>
<tr>
<td><a href="docs/img/2026-11-30-5mx/psiamp-5mx-bar-word.png"><img src="docs/img/2026-11-30-5mx/psiamp-5mx-bar-word.png" alt="The slim bar along the bottom of Word" width="400"></a></td>
<td></td>
</tr>
</table>

Screens from the 5mx emulator, with its greys stretched to black and white.

On a screen of 640 x 240 PsiAmp uses its own layout (`app/pawide.cpp`). It draws straight onto the screen in 16 greys, only what has changed, five times a second.

| | |
|---|---|
| Skins | Light (standard), Dark, Classic (the netBook's player), any `.wsz` in the classic player; K goes round them |
| The bar | View > Show as bar, Ctrl+M, Shift+Ctrl+W, W, the title bar's middle button, or the Zoom icons in Light and Dark |
| On the bar | previous, play, pause, stop, next, the time (tap for time remaining), the title (drag it to the top or bottom), volume, open the player, put away |
| Keys under the bar | the program in use keeps them; Ctrl+Fn+A opens the player, Ctrl+Fn+X, Z and B work as everywhere |
| Keep on top | the bar shows whenever another program is in front |
| Classic skins | Ctrl+M still changes the size; the shade button makes the bar |

The bar sits over programs but under the Extras bar. It leaves the right-hand toolbar and the System screen's disk button clear. Tapping PsiAmp on the Extras bar while the bar shows does not open the player: use the bar's arrow or Ctrl+Fn+A.

A skin setting from an earlier version carries over: Coda and EPOC colours become Light, a `.wsz` stays.

### Which files play on a 5mx

The 5mx has a 36 MHz ARM710T. In its economy mode PsiAmp decodes MP3 as mono at a half or a quarter of the file's rate (`helix/PSIAMP-CHANGES.txt`) and resamples with a shorter filter. On the PC, against ffmpeg, this measures the same as the full decoder (26 to 32 dB after A-law).

Speed test figures from the 5mx emulator, which charges the processor's instruction times but no memory waits or cache misses. A real 5mx will take more: allow 1.3 to 2 times these figures. **Not yet tried on a real 5mx.**

| File | Full decoder (0.16) | Economy | Likely on a real 5mx |
|---|---|---|---|
| MP3 48 kHz stereo 128k | | 79% | no, or breaks up |
| MP3 44.1 kHz stereo 192k | | 80% | no, or breaks up |
| MP3 44.1 kHz stereo 128k | 270% | 77% | doubtful |
| MP3 44.1 kHz mono 64k | 186% | 57% | marginal |
| MP3 22.05 kHz stereo 64k | | 58% | marginal |
| MP3 22.05 kHz mono 64k | 103% | 47% | likely |
| MP3 22.05 kHz mono 32k | 102% | 46% | likely |
| MP3 16 kHz mono 24k | 73% | 30% | yes |
| MP3 11.025 kHz mono 24k | closed PsiAmp | 40% | yes |
| MP3 8 kHz mono 16k | closed PsiAmp | 26% | yes |
| WAV 22.05 kHz mono 16-bit | | 29% | yes |
| WAV 8 kHz mono A-law | | 10% | yes |

For the least work, convert music to what the machine plays:

```sh
ffmpeg -i in.mp3 -ac 1 -ar 8000 -c:a pcm_alaw out.wav                 # 8 KB a second, about 10%
ffmpeg -i in.mp3 -ac 1 -ar 16000 -c:a libmp3lame -b:a 32k out.mp3     # 4 KB a second, about 30%
```

The machine plays nothing above 4 kHz, so little is lost against a 44 kHz file.

## What you hear

EPOC R5 on the netBook (and the 5mx, through the same `RDevSound`) plays sound one way only: A-law, 8,000 samples a second, mono, through the sound driver (ESound.ldd, `RDevSound`), which is what Record uses. The driver's own capabilities say so (`TSoundCaps`: maximum frequency 4000, volume 0 to 7 by value). So PsiAmp decodes the MP3 (Helix's fixed-point decoder), mixes it to mono, resamples it to 8,000 a second with a windowed-sinc filter (flat to 3.4 kHz, at least 60 dB down from 4.3 kHz, so no aliasing), and turns it into A-law. That is telephone quality: nothing above about 3.7 kHz, and A-law's 8-bit steps (about 38 dB signal to noise). Speech and simple music come through clearly; cymbals, sibilance and air are gone. Better would need a kernel driver that runs the UCB1200 codec at a higher rate, which the netBook's kernel does not offer.

## Using it

Install `dist/PsiAmp.sis` (to D: if you have a CF card). PsiAmp is on the Extras bar.

| | |
|---|---|
| Open a file | tap an MP3, WAV or M3U on the System screen, or File > Open file (Ctrl+O), or the eject button |
| A folder | File > Open folder (Shift+Ctrl+O; choose any file in it) or Add folder |
| Play, pause, stop | the buttons; Space; X, C, V |
| Previous, next | the buttons; Shift+Ctrl+B, Shift+Ctrl+N; Ctrl+Left, Ctrl+Right; Z, B |
| Move in the track | drag the position bar; Left and Right (5 s); Go to time (Ctrl+G) |
| Volume | drag the slider; + and -; Up and Down with the playlist hidden |
| The playlist | Up, Down, Enter plays, Del removes; one tap chooses, a second plays; ADD, REM, PLAY (SEL in a `.wsz`), MISC, LIST buttons |
| Shuffle, repeat | the buttons; Shift+Ctrl+X, Shift+Ctrl+R; S, R |
| Put away | Esc, or the title bar's minimise button (it plays on); its close button ends PsiAmp |
| From any program | Ctrl+Fn+A shows or puts it away; Ctrl+Fn+X play/pause, Ctrl+Fn+Z previous, Ctrl+Fn+B next (Tools > Preferences turns them off) |
| Double size | View > Double size (Ctrl+M), or the title bar's shade button; standard on the netBook (on the 5mx see below) |
| Keep on top | View > Keep on top: the player stays over other programs without taking their keys; a tap brings it forward |
| Skins | K cycles them; View > Skin: Coda (standard), EPOC colours (the theme's), any `.wsz` in `\System\Apps\PsiAmp\Skins\` or `\Skins\` on C: or D:, or Other skin |
| Speed test | Tools > Speed test: decodes a minute of the file in use as fast as it can and says how much of the processor playing it takes (also in the log) |
| Help | Tools > Help on PsiAmp (Shift+Ctrl+H) |
| About | Tools > About PsiAmp (Shift+Ctrl+A) |

The time shows elapsed or, tapped (or in Preferences), remaining. A tap on the visualiser changes it: spectrum, oscilloscope, off.

Settings are in `C:\System\Apps\PsiAmp\PsiAmp.ini`, the playlist in `PsiAmp.m3u` beside it, and a log (the sound device's capabilities and first play requests once a session, each track played, speed tests) in `PsiAmp.log`. On the first start the playlist holds the sample, Coda (`\System\Apps\PsiAmp\Coda.mp3`, beside the program).

## Skins

PsiAmp draws a classic Winamp 2 skin: a `.wsz` (a zip) of `main.bmp`, `titlebar.bmp`, `cbuttons.bmp`, `numbers.bmp` (or `nums_ex.bmp`), `text.bmp`, `playpaus.bmp`, `monoster.bmp`, `posbar.bmp`, `volume.bmp`, `balance.bmp`, `shufrep.bmp`, `pledit.bmp`, and `viscolor.txt` and `pledit.txt`, each sprite where those skins put it. What a skin lacks comes from Coda. Pictures are mapped to EPOC's 256 colours. There is no equaliser window, and the balance slider stays in the middle (one speaker); PsiAmp's own skins leave out the EQ button and the balance.

Coda, the standard skin, is our own drawing (`pkg/mkskin.py`): the case, the LED digits and the letters are made there; there is no logo. EPOC is drawn in key colours that PsiAmp replaces with the theme's as it loads. No other player's bitmaps, logo or names are used, and PsiAmp ships no skins but its own. Put your own skins on the card.

## Files

| | |
|---|---|
| `app/` | the program: `psiamp.cpp` (commands, playlist, keys, settings), `paengine.cpp` (decoder and sound device), `paview.cpp` (the two windows), `pawide.cpp` (the Series 5mx's layout and bar), `paskin.cpp` (skins in 256 colours), `pashim.cpp` (the C library the C code uses, over EUSER) |
| `engine/` | portable C, the same on the netBook and the PC: `pacore.c` (mono, resampling, A-law, the visualiser, WAV and ID3), `paskinc.c` (zip, BMP, the skin's text files), `pakernel.h` (the resampler's filter, from `mkkernel.py`) |
| `helix/` | RealNetworks' Helix fixed-point MP3 decoder (RPSL; see *Credits & licences*), with our changes marked |
| `rec/` | PsiAmp.mdl, the recogniser |
| `pkg/` | `mkskin.py` (Coda and EPOC), `mkicon.py`, `codaicon.py` and `aif8.py` (the icon, in Coda's icon style, and the .aif in colour), `mksample.py` (the sample) and `Coda.mp3` (what it made), `psiamp.pkg` |
| `test/` | `mkaudio.py` (test sounds, all synthesised), `mkskin2.py` (Amber, a test skin), `host/` (the decoder and sound path on the PC), `emu/` (the netBook emulator) |
| `core/` | [psion-core](https://github.com/danieledge/psion-core), the submodule: zlib, the BX check, the .aif writer, the build image |

## Building

Clone with the core submodule and use the `psion-build` Docker image (see psion-core's [docs/BUILDING.md](https://github.com/danieledge/psion-core/blob/main/docs/BUILDING.md)):

```sh
git clone --recurse-submodules https://github.com/danieledge/psiamp.git
cd psiamp
core/tools/docker/psibuild setup              # once: the image and the SDK
core/tools/docker/psibuild "bash build.sh"    # dist/PsiAmp.sis
```

The C (Helix, `engine/`, zlib's inflate) is built with its own flags (`-march=armv4 -mno-thumb-interwork`: smull and smlal, no BX, which the SA-1100 lacks) into `psiamphx.lib`, which the program's link takes as a library; it must hold no writable data (a program DLL cannot), which build.sh checks. The skins and the icon are drawn by Python at build time. The sample, `pkg/Coda.mp3`, is committed; `python3 pkg/mksample.py pkg/Coda.mp3` makes it again (it needs numpy and ffmpeg with libmp3lame).

`dist/PsiAmp.sis` is committed (build output otherwise goes to `build/` and `dist/`, which are not).

## Testing

- **On the PC** (`test/host`): `make`, then `padec IN NATIVE.wav NETBOOK.wav [LINEAR8K.wav]` runs the decoder and the whole sound path (`PA_ECONOMY=1`: as the 5mx does). It matches ffmpeg's decoder to within 2 LSB at 44.1 kHz stereo 128k, 22.05 kHz mono and 48 kHz 192k. `make rstest && ./rstest` checks the resampler at the rates a WAV may have (pitch, level, cleanness and table size); `make settest && ./settest` the check of a damaged PsiAmp.ini. `python3 test/mkaudio.py OUT` makes the test sounds.
- **In the netBook emulator** ([psionEmulators](https://github.com/joehaines/psionEmulators), beside this checkout or at `$PSION_EMU`): `test/emu/mkimg.sh OUT` builds PsiAmp and a test image with the test sounds (it uses Coda's image builder, a psion-netbook checkout beside this one, or `$CODA`); `python3 test/emu/emu.py OUT/card.img SHOTS SCRIPT` runs a script of taps and keys and saves screenshots. The emulator's sound driver never completes a request after the first four, so PsiAmp plays on there timed by its own clock, silently.

## Credits & licences

- **PsiAmp's own code** (everything but `helix/` and `core/`): MIT, Copyright (c) 2026 Daniel Edge ([`LICENSE`](LICENSE)).
- **Helix fixed-point MP3 decoder** (`helix/`): Copyright (c) 1995-2004 RealNetworks, Inc., under the RealNetworks Public Source License 1.0 ([`helix/RPSL.txt`](helix/RPSL.txt)) or the RealNetworks Community Source License ([`helix/RCSL.txt`](helix/RCSL.txt)). Taken from [libhelix-mp3](https://github.com/ultraembedded/libhelix-mp3). Our changes are listed in [`helix/PSIAMP-CHANGES.txt`](helix/PSIAMP-CHANGES.txt) and marked in each changed file; they are under the RPSL too. As the RPSL asks, the About box carries its object code notice ("Helix DNA Client technology included. Copyright © RealNetworks, Inc., 1995-2002. All rights reserved.") and the address of this source, and `PsiAmp.sis` installs the RPSL's text (`Licences.txt`). PsiAmp as a whole is distributed under the RPSL for the Helix code and MIT, one of the RPSL's compatible licences, for the rest.
- **zlib** (inflate, from psion-core): Jean-loup Gailly and Mark Adler, zlib licence.
- **Coda's skins, icon, sample tune and test sounds** are our own, made in code here.
- **Winamp** is named only to say which skin format PsiAmp reads; no Winamp or Nullsoft artwork is used.
- MP3's patents have expired (2017).

See [NOTICE.md](NOTICE.md) for the details.

## Support

If PsiAmp plays your music on the netBook and you'd like to say thanks, you can [buy me a coffee](https://buymeacoffee.com/danedge).
