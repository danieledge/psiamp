/* settest.c - pa_tbuf_ok, the test PsiAmp.ini's skin name passes before it
 * is copied (a damaged file's descriptor type, length or maximum).
 *   make settest && ./settest */
#include <stdio.h>
#include "pacore.h"

void *pa_alloc(int n) { (void)n; return 0; }
void pa_free(void *p) { (void)p; }

int main(void)
{
	/* EPOC's descriptor types (top 4 bits): EBufC 0, EPtrC 1, EPtr 2, EBuf 3 */
	const unsigned cur[2] = { 3u << 28, 128 };          /* TBuf<128>, empty */
	static const struct { unsigned w0, w1; int want; const char *what; } t[] = {
		{ (3u << 28) | 10, 128, 1, "TBuf<128>, 10 characters" },
		{ (3u << 28) | 128, 128, 1, "full" },
		{ (3u << 28) | 129, 128, 0, "longer than its room" },
		{ (2u << 28) | 10, 128, 0, "type EPtr (a pointer read from the text)" },
		{ (1u << 28) | 0, 128, 0, "type EPtrC" },
		{ (0u << 28) | 10, 128, 0, "type EBufC" },
		{ (3u << 28) | 10, 64, 0, "another maximum" },
		{ 0, 0, 1, "0.06's file: all zero" },
		{ (3u << 28), 0, 1, "maximum 0 with a type, no text" },
		{ 5, 0, 0, "maximum 0, a length" },
		{ 0xffffffffu, 0xffffffffu, 0, "all ones" },
	};
	int i, fails = 0;
	for (i = 0; i < (int)(sizeof t / sizeof t[0]); i++) {
		unsigned s[2]; int got;
		s[0] = t[i].w0; s[1] = t[i].w1;
		got = pa_tbuf_ok(s, cur);
		if (got != t[i].want) fails++;
		printf("%-45s %s%s\n", t[i].what, got ? "taken" : "refused", got != t[i].want ? "  FAIL" : "");
	}
	printf(fails ? "settest: %d FAILED\n" : "settest: all passed\n", fails);
	return fails != 0;
}
