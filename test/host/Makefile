# test/host: PsiAmp's decoder (Helix) and sound path on the PC
H = ../../helix
SRC = $(wildcard $(H)/real/*.c) $(H)/mp3dec.c $(H)/mp3tabs.c ../../engine/pacore.c padec.c
padec: $(SRC)
	gcc -O2 -DPSIAMP_HOST -I$(H)/pub -I$(H)/real -I../../engine -o $@ $(SRC)
rstest: ../../engine/pacore.c rstest.c
	gcc -O2 -DPSIAMP_HOST -I../../engine -o $@ $^ -lm
settest: ../../engine/pacore.c settest.c
	gcc -O2 -DPSIAMP_HOST -I../../engine -o $@ $^
clean:
	rm -f padec rstest settest
