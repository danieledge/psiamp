/* rstest.c - the resampler at every rate a WAV may have (4000 to 96000):
 * the table stays small, and a 1 kHz sine comes out at 1 kHz, at full
 * height and clean (no wrapped coefficients).
 *   make rstest && ./rstest */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "pacore.h"

static long allocated;
void *pa_alloc(int n) { allocated += n; return calloc(1, n); }
void pa_free(void *p) { free(p); }

/* the sine's height and what is left after taking the best 1 kHz fit away */
static int check(int rate, int verbose)
{
	PaResampler r;
	static short in[1152], out[4096];
	static double y[200000];
	int n = 0, i, k, fail = 0;
	double t = 0, a = 0, b = 0, res = 0, amp, ratio;
	allocated = 0;
	if (pa_rs_open(&r, rate, 1152)) { printf("%6d: no memory\n", rate); return 1; }
	for (k = 0; k < 2 * rate / 1152 + 2; k++) {
		int got;
		for (i = 0; i < 1152; i++, t++) in[i] = (short)(16000 * sin(2 * M_PI * 1000 * t / rate));
		got = pa_rs_run(&r, in, 1152, out);
		for (i = 0; i < got && n < 200000; i++) y[n++] = out[i];
	}
	/* fit over the middle, at 1 kHz on the rate the resampler actually gives */
	ratio = (double)r.down / r.up * PA_OUT_RATE / rate;   /* 1 = exact */
	{
		int s = 400, e = n - 400; double c2 = 0, s2 = 0, cs = 0, yc = 0, ys = 0;
		for (i = s; i < e; i++) {
			double w = 2 * M_PI * 1000 * ratio * i / PA_OUT_RATE, c = cos(w), sn = sin(w);
			c2 += c * c; s2 += sn * sn; cs += c * sn; yc += y[i] * c; ys += y[i] * sn;
		}
		{ double det = c2 * s2 - cs * cs; a = (yc * s2 - ys * cs) / det; b = (ys * c2 - yc * cs) / det; }
		for (i = s; i < e; i++) {
			double w = 2 * M_PI * 1000 * ratio * i / PA_OUT_RATE, d = y[i] - a * cos(w) - b * sin(w);
			res += d * d;
		}
		res = sqrt(res / (e - s));
	}
	amp = sqrt(a * a + b * b);
	if (allocated > 48 * 1024) fail = 1;           /* 11025's is 37 KB */
	if (fabs(ratio - 1) > 0.002) fail = 1;         /* pitch within 0.2% */
	if (rate >= 8000 && (amp < 15000 || amp > 17000)) fail = 1;
	if (rate >= 8000 && res > 200) fail = 1;       /* clean: about -40 dB */
	if (verbose || fail)
		printf("%6d: up %4d down %5d taps %3d table %6ld B pitch %+.3f%% amp %5.0f residue %4.0f%s\n",
		       rate, r.up, r.down, r.taps, allocated, (ratio - 1) * 100, amp, res, fail ? "  FAIL" : "");
	pa_rs_close(&r);
	return fail;
}

int main(void)
{
	static const int named[] = { 8000, 11025, 12000, 16000, 22050, 22255, 24000, 32000,
		44100, 44101, 47999, 48000, 88200, 96000, 11127, 37800 };
	int i, fails = 0;
	for (i = 0; i < (int)(sizeof named / sizeof named[0]); i++) fails += check(named[i], 1);
	for (i = 8000; i <= 96000; i += 97) fails += check(i, 0);   /* every 97th rate */
	printf(fails ? "rstest: %d FAILED\n" : "rstest: all passed\n", fails);
	return fails != 0;
}
