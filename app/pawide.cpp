// PAWIDE.CPP - (0.17) the Series 5mx's layout (640 x 240): the player on the
// left, the playlist beside it, and the slim bar over other programs
// (pawide.h). Drawn straight onto the windows with the screen's own fonts:
// no skin bitmaps, and a tick of the display redraws only what has moved,
// which matters on a 36 MHz ARM710T that is also decoding the music.
#include <e32std.h>
#include <w32std.h>
#include <coemain.h>
#include <eikenv.h>
#include <eikcmds.hrh>
#include <psiamp.rsg>
#include "pawide.h"

// the two skins' greys, in TPaPal's order (16 greys: multiples of 17)
const TInt KPaPalSize = 15;
static const TUint8 KPaGreys[2][KPaPalSize] =
	{
	// body hi lo panel text button glyph down label bar stripe bartext sel seltext groove
	{ 153, 255, 51, 238, 0, 204, 0, 119, 0, 51, 187, 255, 34, 255, 85 },       // Light
	{ 51, 136, 0, 0, 255, 85, 255, 17, 255, 0, 119, 255, 221, 0, 0 }           // Dark
	};

// the pictures on buttons
enum TPaGlyph
	{
	EGlyphNone = -1, EGlyphPrev, EGlyphPlay, EGlyphPause, EGlyphStop, EGlyphNext, EGlyphEject,
	EGlyphUp, EGlyphDown, EGlyphMinimise, EGlyphBar, EGlyphClose, EGlyphOpen, EGlyphMenu
	};

// ===========================================================================
// What both windows share
// ===========================================================================

CPaFlatWin::~CPaFlatWin()
	{
	CWsScreenDevice* dev = iEikonEnv->ScreenDevice();
	if (iBig)
		dev->ReleaseFont(iBig);
	if (iBold)
		dev->ReleaseFont(iBold);
	if (iMedium)
		dev->ReleaseFont(iMedium);
	if (iSmall)
		dev->ReleaseFont(iSmall);
	}

static CFont* PaFontL(TInt aTwips, TBool aBold)
	{
	TFontSpec spec(_L("Arial"), aTwips);
	if (aBold)
		spec.iFontStyle.SetStrokeWeight(EStrokeWeightBold);
	CFont* font = NULL;
	User::LeaveIfError(CEikonEnv::Static()->ScreenDevice()->GetNearestFontInTwips(font, spec));
	return font;
	}

void CPaFlatWin::FlatConstructL(const TRect& aRect)
	{
	iBig = PaFontL(200, EFalse);
	iBold = PaFontL(200, ETrue);
	iMedium = PaFontL(150, ETrue);
	iSmall = PaFontL(140, EFalse);
	CreateWindowL();
	// the screen's 16 greys: a window is 4 unless it asks
	Window().SetRequiredDisplayMode(EGray16);
	EnableDragEvents();
	// a drag followed outside the window: the bar is 30 pixels high
	Window().SetPointerGrab(ETrue);
	SetRectL(aRect);
	MakeVisible(EFalse);
	ActivateL();
	}

TPaPal CPaFlatWin::Pal() const
	{
	const TUint8* g = KPaGreys[iUi.Settings().iSkin == KPaDarkSetting ? 1 : 0];
	TPaPal p;
	TRgb* to = &p.iBody;                          // (TPaPal is TRgbs alone)
	for (TInt i = 0; i < KPaPalSize; i++)
		to[i] = TRgb(g[i], g[i], g[i]);
	return p;
	}

void CPaFlatWin::Update()
	{
	if (!IsVisible() || !IsReadyToDraw())
		return;
	TBool all = iStale;
	iStale = EFalse;
	ActivateGc();
	Parts(SystemGc(), all, iShown);
	DeactivateGc();
	iCoeEnv->WsSession().Flush();
	}

void CPaFlatWin::Repaint()
	{
	iStale = ETrue;
	if (IsVisible() && IsReadyToDraw())
		DrawNow();
	}

// a redraw from the window server: everything, as it is now. What it did not
// cover on screen is drawn again at the next change (iStale)
void CPaFlatWin::Draw(const TRect& /*aRect*/) const
	{
	TPaShown shown;
	Mem::FillZ(&shown, sizeof(shown));
	Parts(SystemGc(), ETrue, shown);
	iStale = ETrue;
	}

void CPaFlatWin::Box(CWindowGc& aGc, const TRect& aRect, TRgb aColour) const
	{
	aGc.SetPenStyle(CGraphicsContext::ENullPen);
	aGc.SetBrushStyle(CGraphicsContext::ESolidBrush);
	aGc.SetBrushColor(aColour);
	aGc.DrawRect(aRect);
	}

// a raised or sunk face: two pixels of edge on the dark side, one on the
// light, so that it shows in 16 greys
void CPaFlatWin::Bevel(CWindowGc& aGc, const TRect& aRect, TRgb aFace, TBool aIn) const
	{
	const TPaPal& p = Pal();
	TRgb tl = aIn ? p.iLo : p.iHi;
	TRgb br = aIn ? p.iHi : p.iLo;
	Box(aGc, TRect(aRect.iTl.iX, aRect.iTl.iY, aRect.iBr.iX, aRect.iTl.iY + 2), tl);
	Box(aGc, TRect(aRect.iTl.iX, aRect.iTl.iY + 2, aRect.iTl.iX + 2, aRect.iBr.iY), tl);
	Box(aGc, TRect(aRect.iTl.iX + 2, aRect.iBr.iY - 2, aRect.iBr.iX, aRect.iBr.iY), br);
	Box(aGc, TRect(aRect.iBr.iX - 2, aRect.iTl.iY + 1, aRect.iBr.iX, aRect.iBr.iY - 2), br);
	Box(aGc, TRect(aRect.iTl.iX + 2, aRect.iTl.iY + 2, aRect.iBr.iX - 2, aRect.iBr.iY - 2), aFace);
	}

// one line of text on its own paper: drawn and cleared in one, so it does
// not flicker. aMargin may be negative (the scrolling title)
void CPaFlatWin::Text(CWindowGc& aGc, const CFont* aFont, const TDesC& aText, const TRect& aRect,
	TRgb aInk, TRgb aPaper, CGraphicsContext::TTextAlign aAlign, TInt aMargin) const
	{
	TInt baseline = (aRect.Height() - aFont->HeightInPixels()) / 2 + aFont->AscentInPixels();
	aGc.UseFont(aFont);
	aGc.SetPenStyle(CGraphicsContext::ESolidPen);
	aGc.SetPenColor(aInk);
	aGc.SetBrushStyle(CGraphicsContext::ESolidBrush);
	aGc.SetBrushColor(aPaper);
	aGc.DrawText(aText, aRect, baseline, aAlign, aMargin);
	aGc.DiscardFont();
	}

static void Triangle(CWindowGc& aGc, TInt aX0, TInt aY0, TInt aX1, TInt aY1, TInt aX2, TInt aY2)
	{
	TPoint p[3];
	p[0].SetXY(aX0, aY0);
	p[1].SetXY(aX1, aY1);
	p[2].SetXY(aX2, aY2);
	aGc.DrawPolygon(p, 3, CGraphicsContext::EAlternate);
	}

// a picture in the middle of aRect, aSize pixels high
void CPaFlatWin::Glyph(CWindowGc& aGc, TInt aGlyph, const TRect& aRect, TRgb aInk, TInt aSize) const
	{
	TInt cx = (aRect.iTl.iX + aRect.iBr.iX) / 2;
	TInt cy = (aRect.iTl.iY + aRect.iBr.iY) / 2;
	TInt h = aSize / 2;
	TInt bar = aSize / 5 + 1;
	aGc.SetPenStyle(CGraphicsContext::ESolidPen);
	aGc.SetPenColor(aInk);
	aGc.SetBrushStyle(CGraphicsContext::ESolidBrush);
	aGc.SetBrushColor(aInk);
	switch (aGlyph)
		{
	case EGlyphPlay:
		Triangle(aGc, cx - h + 1, cy - h, cx + h, cy, cx - h + 1, cy + h);
		break;
	case EGlyphPause:
		Box(aGc, TRect(cx - h, cy - h, cx - h + bar + 1, cy + h + 1), aInk);
		Box(aGc, TRect(cx + h - bar, cy - h, cx + h + 1, cy + h + 1), aInk);
		break;
	case EGlyphStop:
		Box(aGc, TRect(cx - h, cy - h, cx + h + 1, cy + h + 1), aInk);
		break;
	case EGlyphPrev:
		Box(aGc, TRect(cx - aSize + 1, cy - h, cx - aSize + 1 + bar, cy + h + 1), aInk);
		aGc.SetPenStyle(CGraphicsContext::ESolidPen);
		aGc.SetPenColor(aInk);
		aGc.SetBrushStyle(CGraphicsContext::ESolidBrush);
		aGc.SetBrushColor(aInk);
		Triangle(aGc, cx - aSize + bar + 1, cy, cx, cy - h, cx, cy + h);
		Triangle(aGc, cx, cy, cx + aSize - bar - 1, cy - h, cx + aSize - bar - 1, cy + h);
		break;
	case EGlyphNext:
		Triangle(aGc, cx, cy, cx - aSize + bar + 1, cy - h, cx - aSize + bar + 1, cy + h);
		Triangle(aGc, cx + aSize - bar - 1, cy, cx, cy - h, cx, cy + h);
		Box(aGc, TRect(cx + aSize - bar - 1, cy - h, cx + aSize - 1, cy + h + 1), aInk);
		break;
	case EGlyphEject:
		Triangle(aGc, cx - h - 4, cy + 1, cx, cy - h - 1, cx + h + 4, cy + 1);
		Box(aGc, TRect(cx - h - 4, cy + 3, cx + h + 5, cy + 3 + bar), aInk);
		break;
	case EGlyphUp:
		Triangle(aGc, cx - h - 1, cy + h / 2, cx, cy - h / 2 - 1, cx + h + 1, cy + h / 2);
		break;
	case EGlyphDown:
		Triangle(aGc, cx - h - 1, cy - h / 2, cx, cy + h / 2 + 1, cx + h + 1, cy - h / 2);
		break;
	case EGlyphMinimise:
		Box(aGc, TRect(cx - h - 1, cy + h - 2, cx + h + 2, cy + h + 1), aInk);
		break;
	case EGlyphBar:
		// a screen with a bar along its foot
		Box(aGc, TRect(cx - h - 2, cy - h, cx + h + 3, cy - h + 1), aInk);
		Box(aGc, TRect(cx - h - 2, cy - h, cx - h - 1, cy + h + 1), aInk);
		Box(aGc, TRect(cx + h + 2, cy - h, cx + h + 3, cy + h + 1), aInk);
		Box(aGc, TRect(cx - h - 2, cy + h - 3, cx + h + 3, cy + h + 1), aInk);
		break;
	case EGlyphClose:
		{
		for (TInt k = 0; k < 3; k++)
			{
			aGc.SetPenStyle(CGraphicsContext::ESolidPen);
			aGc.SetPenColor(aInk);
			aGc.DrawLine(TPoint(cx - h + k - 1, cy - h), TPoint(cx + h + k - 1, cy + h));
			aGc.DrawLine(TPoint(cx + h + k - 1, cy - h), TPoint(cx - h + k - 1, cy + h));
			}
		break;
		}
	case EGlyphOpen:
		// the bar's way back to the player: an arrow up from a line
		Box(aGc, TRect(cx - h - 2, cy - h - 1, cx + h + 3, cy - h + 2), aInk);
		aGc.SetPenStyle(CGraphicsContext::ESolidPen);
		aGc.SetPenColor(aInk);
		aGc.SetBrushStyle(CGraphicsContext::ESolidBrush);
		aGc.SetBrushColor(aInk);
		Triangle(aGc, cx - h - 2, cy + h + 1, cx, cy - h + 3, cx + h + 2, cy + h + 1);
		break;
	case EGlyphMenu:
		Box(aGc, TRect(cx - h, cy - 4, cx + h + 1, cy - 2), aInk);
		Box(aGc, TRect(cx - h, cy - 1, cx + h + 1, cy + 1), aInk);
		Box(aGc, TRect(cx - h, cy + 2, cx + h + 1, cy + 4), aInk);
		break;
	default:
		break;
		}
	}

void CPaFlatWin::Button(CWindowGc& aGc, const TRect& aRect, TInt aGlyph, TInt aSize, TBool aDown) const
	{
	const TPaPal& p = Pal();
	Bevel(aGc, aRect, aDown ? p.iDown : p.iButton, aDown);
	TRect r(aRect);
	if (aDown)
		r.Move(1, 1);
	Glyph(aGc, aGlyph, r, p.iGlyph, aSize);
	}

// a slider across aRect with its thumb at aThumbX: the case above and below
// the groove either side of it, then the thumb, so nothing is cleared first
void CPaFlatWin::Slider(CWindowGc& aGc, const TRect& aRect, TInt aThumbX, TInt aThumbW) const
	{
	const TPaPal& p = Pal();
	TInt mid = (aRect.iTl.iY + aRect.iBr.iY) / 2;
	for (TInt side = 0; side < 2; side++)
		{
		TInt x0 = side ? aThumbX + aThumbW : aRect.iTl.iX;
		TInt x1 = side ? aRect.iBr.iX : aThumbX;
		if (aThumbX < 0)
			{
			// no thumb (nothing open): the groove all the way
			x0 = aRect.iTl.iX;
			x1 = aRect.iBr.iX;
			}
		if (x1 <= x0)
			continue;
		Box(aGc, TRect(x0, aRect.iTl.iY, x1, mid - 4), p.iBody);
		Box(aGc, TRect(x0, mid - 4, x1, mid - 2), p.iLo);
		Box(aGc, TRect(x0, mid - 2, x1, mid + 2), p.iGroove);
		Box(aGc, TRect(x0, mid + 2, x1, mid + 4), p.iHi);
		Box(aGc, TRect(x0, mid + 4, x1, aRect.iBr.iY), p.iBody);
		}
	if (aThumbX < 0)
		return;
	TRect t(aThumbX, aRect.iTl.iY, aThumbX + aThumbW, aRect.iBr.iY);
	Bevel(aGc, t, p.iButton, EFalse);
	TInt cx = aThumbX + aThumbW / 2;
	for (TInt k = -4; k <= 4; k += 4)
		Box(aGc, TRect(cx + k - 1, t.iTl.iY + 4, cx + k, t.iBr.iY - 4), p.iGlyph);
	}

// "3. Artist - Title (3:42)", as the classic window's scrolling title
void CPaFlatWin::TitleText(TDes& aText) const
	{
	CPaEngine& e = iUi.Engine();
	aText.Zero();
	if (iUi.Count() == 0)
		{
		aText = _L("No files. Ctrl+O opens one");
		return;
		}
	TBuf<128> name;
	if (e.IsOpen())
		name = e.Title();
	else
		iUi.EntryName(iUi.Current(), name);
	aText.Format(_L("%d. %S"), iUi.Current() + 1, &name);
	if (e.IsOpen() && e.DurationMs() > 0)
		{
		TBuf<12> t;
		PaFormatTime(t, e.DurationMs());
		aText.Append(_L(" ("));
		aText.Append(t);
		aText.Append(')');
		}
	}

static TUint Sum(const TDesC& aText)
	{
	TUint s = aText.Length() + 1;
	for (TInt i = 0; i < aText.Length(); i++)
		s = s * 31 + aText[i];
	return s;
	}

// the title in a box: still when it fits, moved aScroll pixels on when not
// (its end follows on from "***")
static void ScrolledTitle(TDes& aText, const CFont* aFont, TInt aWidth, TInt& aScroll)
	{
	if (aFont->TextWidthInPixels(aText) <= aWidth)
		{
		aScroll = 0;
		return;
		}
	aText.Append(_L("  ***  "));
	TInt loop = aFont->TextWidthInPixels(aText);
	if (loop > 0)
		aScroll %= loop;
	TBuf<180> once;
	once = PaLeft(aText, once.MaxLength());
	aText.Append(PaLeft(once, aText.MaxLength() - aText.Length()));
	}

// the minutes and seconds shown, as one number; negative: nothing to show
static TInt Clock(CPaAppUi& aUi, TBool& aRemaining)
	{
	CPaEngine& e = aUi.Engine();
	aRemaining = EFalse;
	if (!e.IsOpen())
		return -1;
	TInt ms = e.State() == CPaEngine::EStopped ? 0 : e.PositionMs();
	if (aUi.Settings().iRemaining && e.DurationMs() > 0 && e.State() != CPaEngine::EStopped)
		{
		ms = e.DurationMs() - ms;
		aRemaining = ETrue;
		}
	if (ms < 0)
		ms = 0;
	TInt secs = ms / 1000;
	if (secs > 99 * 60 + 59)
		secs = 99 * 60 + 59;
	return secs;
	}

void CPaFlatWin::ClockText(TDes& aText) const
	{
	TBool rem;
	TInt s = Clock(iUi, rem);
	if (s < 0)
		aText = _L("--:--");
	else
		aText.Format(rem ? _L("-%d:%02d") : _L("%d:%02d"), s / 60, s % 60);
	}

// ===========================================================================
// The player and the playlist, filling the screen
// ===========================================================================

enum TPaWideHit
	{
	EWPrev, EWPlay, EWPause, EWStop, EWNext, EWEject,
	EWAdd, EWRem, EWMisc, EWLst, EWShuf, EWRep,
	EWOptions, EWMinimise, EWToBar, EWClose,
	EWTime, EWVis, EWPos, EWVol, EWList, EWUp, EWDown, EWThumb, EWCount
	};

const TInt KWButtons = EWClose + 1;
const TInt KWRows = 7, KWRowH = 26;
const TInt KWListTop = 25, KWListLeft = 264, KWListRight = 634, KWScrollW = 26;
const TInt KWPosX = 4, KWPosW = 252, KWPosThumb = 32;
const TInt KWVolX = 42, KWVolW = 126, KWVolThumb = 24;
const TInt KWTitleW = 244;

struct TPaBox { TInt16 iX0, iY0, iX1, iY1; };

// what is seen of each button, then where the pen finds it (bigger)
static const TPaBox KWSeen[KWButtons] =
	{
	{ 4, 166, 52, 204 }, { 55, 166, 103, 204 }, { 106, 166, 154, 204 }, { 157, 166, 205, 204 }, { 208, 166, 256, 204 },
	{ 180, 209, 256, 237 },
	{ 262, 212, 321, 237 }, { 325, 212, 384, 237 }, { 388, 212, 447, 237 }, { 451, 212, 510, 237 }, { 514, 212, 573, 237 }, { 577, 212, 636, 237 },
	{ 4, 2, 26, 19 }, { 544, 2, 572, 19 }, { 576, 2, 604, 19 }, { 608, 2, 636, 19 }
	};

static const TPaBox KWPen[EWCount] =
	{
	{ 0, 164, 54, 207 }, { 54, 164, 105, 207 }, { 105, 164, 156, 207 }, { 156, 164, 207, 207 }, { 207, 164, 259, 207 },
	{ 176, 207, 259, 240 },
	{ 260, 209, 323, 240 }, { 323, 209, 386, 240 }, { 386, 209, 449, 240 }, { 449, 209, 512, 240 }, { 512, 209, 575, 240 }, { 575, 209, 640, 240 },
	{ 0, 0, 40, 22 }, { 538, 0, 574, 22 }, { 574, 0, 606, 22 }, { 606, 0, 640, 22 },
	{ 4, 24, 200, 82 }, { 4, 82, 256, 114 }, { 0, 139, 260, 164 }, { 0, 207, 176, 240 },
	{ 262, 23, 636, 208 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }
	};

static TRect R(const TPaBox& aBox)
	{
	return TRect(aBox.iX0, aBox.iY0, aBox.iX1, aBox.iY1);
	}

void CPaWideWin::ConstructL()
	{
	iDrag = -1;
	FlatConstructL(TRect(0, 0, 640, 240));
	}

TInt CPaWideWin::Rows() const
	{
	return KWRows;
	}

void CPaWideWin::ScrollTo(TInt aTop)
	{
	TInt most = iUi.Count() - KWRows;
	if (aTop > most)
		aTop = most;
	if (aTop < 0)
		aTop = 0;
	iTop = aTop;
	}

void CPaWideWin::ShowSelected()
	{
	TInt sel = iUi.Selected();
	TInt top = iTop;
	if (sel < top)
		top = sel;
	else if (sel >= top + KWRows)
		top = sel - KWRows + 1;
	ScrollTo(top);
	}

// the scroll bar's handle (empty when the list fits)
void CPaWideWin::ThumbRect(TRect& aThumb) const
	{
	TInt n = iUi.Count();
	aThumb.SetRect(0, 0, 0, 0);
	if (n <= KWRows)
		return;
	TInt y0 = KWListTop + KWScrollW, track = KWRows * KWRowH - 2 * KWScrollW;
	TInt h = (track * KWRows) / n;
	if (h < 28)
		h = 28;
	TInt top = iTop > n - KWRows ? n - KWRows : iTop;
	TInt y = y0 + ((track - h) * top) / (n - KWRows);
	aThumb.SetRect(KWListRight - KWScrollW, y, KWListRight, y + h);
	}

TRect CPaWideWin::HitRect(TInt aHit) const
	{
	TInt x = KWListRight - KWScrollW, bottom = KWListTop + KWRows * KWRowH;
	switch (aHit)
		{
	case EWUp: return TRect(x - 4, KWListTop - 2, 636, KWListTop + KWScrollW);
	case EWDown: return TRect(x - 4, bottom - KWScrollW, 636, bottom + 1);
	case EWThumb: return TRect(x - 4, KWListTop + KWScrollW, 636, bottom - KWScrollW);
	default: return R(KWPen[aHit]);
		}
	}

TInt CPaWideWin::Hit(const TPoint& aPoint) const
	{
	if (iUi.Count() > KWRows)
		for (TInt s = EWUp; s <= EWThumb; s++)
			if (HitRect(s).Contains(aPoint))
				return s;
	for (TInt i = 0; i <= EWList; i++)
		if (HitRect(i).Contains(aPoint))
			return i;
	return -1;
	}

void CPaWideWin::TitleBar(CWindowGc& aGc, TBool aActive) const
	{
	const TPaPal& p = Pal();
	TRgb stripe = aActive ? p.iStripe : p.iDown;
	Box(aGc, TRect(0, 0, 640, 21), p.iBar);
	// the stripes either side of the name
	for (TInt y = 5; y <= 14; y += 3)
		{
		Box(aGc, TRect(34, y, 272, y + 1), stripe);
		Box(aGc, TRect(368, y, 534, y + 1), stripe);
		}
	Text(aGc, iMedium, _L("PSIAMP"), TRect(274, 2, 366, 19), p.iBarText, p.iBar, CGraphicsContext::ECenter, 0);
	}

void CPaWideWin::Digit(CWindowGc& aGc, TInt aX, TInt aDigit) const
	{
	// segments a to g, bits 0 to 6
	static const TUint8 KSegs[11] = { 0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f, 0 };
	const TPaPal& p = Pal();
	TUint on = KSegs[aDigit < 0 ? 10 : aDigit];
	const TInt y = 29, w = 30, h = 50, t = 7;
	const TInt mid = y + h / 2;
	TRect seg[7];
	seg[0].SetRect(aX + 3, y, aX + w - 3, y + t);                         // a
	seg[1].SetRect(aX + w - t, y + 4, aX + w, mid - 1);                   // b
	seg[2].SetRect(aX + w - t, mid + 1, aX + w, y + h - 4);               // c
	seg[3].SetRect(aX + 3, y + h - t, aX + w - 3, y + h);                 // d
	seg[4].SetRect(aX, mid + 1, aX + t, y + h - 4);                       // e
	seg[5].SetRect(aX, y + 4, aX + t, mid - 1);                           // f
	seg[6].SetRect(aX + t + 1, mid - t / 2, aX + w - t - 1, mid + t / 2 + 1);   // g
	// (each segment in ink or paper: they do not overlap, so none flickers)
	for (TInt i = 0; i < 7; i++)
		Box(aGc, seg[i], (on & (1 << i)) ? p.iText : p.iPanel);
	}

void CPaWideWin::List(CWindowGc& aGc) const
	{
	const TPaPal& p = Pal();
	TInt n = iUi.Count();
	TBool bar = n > KWRows;
	TInt right = bar ? KWListRight - KWScrollW - 2 : KWListRight;
	TInt top = iTop > n - KWRows ? Max(0, n - KWRows) : iTop;
	CPaEngine& e = iUi.Engine();
	for (TInt r = 0; r < KWRows; r++)
		{
		TInt i = top + r;
		TRect row(KWListLeft, KWListTop + r * KWRowH, right, KWListTop + (r + 1) * KWRowH);
		TBool sel = i < n && i == iUi.Selected();
		TRgb ink = sel ? p.iSelText : p.iText;
		TRgb paper = sel ? p.iSel : p.iPanel;
		if (i >= n)
			{
			if (n == 0 && r == 0)
				Text(aGc, iBig, _L("No files. Ctrl+O opens one"), row, ink, paper, CGraphicsContext::ELeft, 8);
			else
				Box(aGc, row, paper);
			continue;
			}
		TBool current = i == iUi.Current();
		const CFont* font = current ? iBold : iBig;
		TBuf<12> len;
		if (current && e.IsOpen() && e.DurationMs() > 0)
			PaFormatTime(len, e.DurationMs());
		TInt lenW = len.Length() ? font->TextWidthInPixels(len) + 12 : 0;
		TBuf<128> name;
		iUi.EntryName(i, name);
		TBuf<140> line;
		line.Format(_L("%d. %S"), i + 1, &name);
		TInt room = row.Width() - 22 - lenW - 4;
		if (font->TextWidthInPixels(line) > room)
			{
			TInt fit = font->TextCount(line, room - font->TextWidthInPixels(_L("\x85")));
			line.SetLength(Max(0, Min(fit, line.Length() - 1)));
			line.Append(TChar(0x85));
			}
		Box(aGc, TRect(row.iTl.iX, row.iTl.iY, row.iTl.iX + 20, row.iBr.iY), paper);
		if (current)
			Glyph(aGc, EGlyphPlay, TRect(row.iTl.iX + 3, row.iTl.iY, row.iTl.iX + 17, row.iBr.iY), ink, 12);
		Text(aGc, font, line, TRect(row.iTl.iX + 20, row.iTl.iY, row.iBr.iX - lenW, row.iBr.iY), ink, paper, CGraphicsContext::ELeft, 2);
		if (lenW)
			Text(aGc, font, len, TRect(row.iBr.iX - lenW, row.iTl.iY, row.iBr.iX, row.iBr.iY), ink, paper, CGraphicsContext::ERight, 6);
		}
	if (bar)
		{
		TInt x = KWListRight - KWScrollW, bottom = KWListTop + KWRows * KWRowH;
		Box(aGc, TRect(x - 2, KWListTop, x, bottom), p.iLo);
		Button(aGc, TRect(x, KWListTop, KWListRight, KWListTop + KWScrollW), EGlyphUp, 12, iPressed == EWUp);
		Button(aGc, TRect(x, bottom - KWScrollW, KWListRight, bottom), EGlyphDown, 12, iPressed == EWDown);
		TRect thumb;
		ThumbRect(thumb);
		Box(aGc, TRect(x, KWListTop + KWScrollW, KWListRight, thumb.iTl.iY), p.iBody);
		Box(aGc, TRect(x, thumb.iBr.iY, KWListRight, bottom - KWScrollW), p.iBody);
		Bevel(aGc, thumb, p.iButton, EFalse);
		}
	}

void CPaWideWin::Parts(CWindowGc& aGc, TBool aAll, TPaShown& aShown) const
	{
	const TPaPal& p = Pal();
	CPaEngine& e = iUi.Engine();
	TPaSettings& set = iUi.Settings();
	CPaEngine::TState st = e.State();
	TBool playing = st == CPaEngine::EPlaying;
	TBool active = iUi.InFront();

	if (aAll)
		{
		// the case, in strips round the panels (nothing is painted twice)
		Box(aGc, TRect(0, 21, 640, 23), p.iBody);
		Box(aGc, TRect(0, 23, 4, 208), p.iBody);
		Box(aGc, TRect(256, 23, 262, 240), p.iBody);
		Box(aGc, TRect(636, 23, 640, 240), p.iBody);
		Box(aGc, TRect(4, 23, 256, 24), p.iBody);
		Box(aGc, TRect(4, 112, 256, 115), p.iBody);
		Box(aGc, TRect(4, 138, 256, 139), p.iBody);
		Box(aGc, TRect(4, 164, 256, 207), p.iBody);
		Box(aGc, TRect(0, 207, 180, 240), p.iBody);
		Box(aGc, TRect(180, 207, 256, 240), p.iBody);
		Box(aGc, TRect(0, 139, 4, 164), p.iBody);
		Box(aGc, TRect(4, 139, 256, 143), p.iBody);
		Box(aGc, TRect(4, 161, 256, 164), p.iBody);
		Box(aGc, TRect(256, 139, 262, 164), p.iBody);
		Box(aGc, TRect(262, 208, 636, 240), p.iBody);
		// the display, the title and the playlist
		Bevel(aGc, TRect(4, 24, 256, 112), p.iPanel, ETrue);
		Bevel(aGc, TRect(4, 115, 256, 138), p.iPanel, ETrue);
		Bevel(aGc, TRect(262, 23, 636, 209), p.iPanel, ETrue);
		// the colon
		Box(aGc, TRect(116, 42, 124, 50), p.iText);
		Box(aGc, TRect(116, 60, 124, 68), p.iText);
		Text(aGc, iMedium, _L("Vol"), TRect(6, 213, 38, 235), p.iLabel, p.iBody, CGraphicsContext::ELeft, 0);
		}

	// the title bar and its buttons
	TBool bar = aAll || aShown.iActive != active;
	if (bar)
		TitleBar(aGc, active);

	// the buttons: those pressed, let go or switched
	TInt toggles = (set.iShuffle ? 1 : 0) | (set.iRepeat ? 2 : 0);
	static const TInt8 KGlyphs[6] = { EGlyphPrev, EGlyphPlay, EGlyphPause, EGlyphStop, EGlyphNext, EGlyphEject };
	static const TInt8 KTitleGlyphs[4] = { EGlyphMenu, EGlyphMinimise, EGlyphBar, EGlyphClose };
	for (TInt b = 0; b < KWButtons; b++)
		{
		TBool draw = aAll || (b >= EWOptions && bar);
		if (aShown.iPressed != iPressed && (b == iPressed || b == aShown.iPressed))
			draw = ETrue;
		if (aShown.iState != st && (b == EWPlay || b == EWPause))
			draw = ETrue;
		if (aShown.iToggles != toggles && (b == EWShuf || b == EWRep))
			draw = ETrue;
		if (!draw)
			continue;
		TRect r = R(KWSeen[b]);
		TBool down = b == iPressed;
		if (b <= EWEject)
			{
			down = down || (b == EWPlay && playing) || (b == EWPause && st == CPaEngine::EPaused);
			Button(aGc, r, KGlyphs[b], b == EWEject ? 12 : 16, down);
			}
		else if (b >= EWOptions)
			Button(aGc, r, KTitleGlyphs[b - EWOptions], 9, down);
		else
			{
			static const TText* const KLabels[6] = { _S("ADD"), _S("REM"), _S("MISC"), _S("LIST"), _S("SHUF"), _S("REP") };
			TBool on = (b == EWShuf && set.iShuffle) || (b == EWRep && set.iRepeat);
			TBool in = down || on;
			Bevel(aGc, r, in ? p.iDown : p.iButton, in);
			TRect t(r.iTl.iX + 3, r.iTl.iY + 3, r.iBr.iX - 3, r.iBr.iY - 3);
			if (b == EWShuf || b == EWRep)
				{
				// a lamp, filled when it is on
				TRect lamp(t.iTl.iX + 1, t.iTl.iY + 5, t.iTl.iX + 10, t.iTl.iY + 14);
				Box(aGc, TRect(t.iTl.iX, t.iTl.iY, t.iTl.iX + 12, t.iBr.iY), in ? p.iDown : p.iButton);
				Box(aGc, lamp, p.iGlyph);
				if (!on)
					{
					lamp.Shrink(2, 2);
					Box(aGc, lamp, in ? p.iDown : p.iButton);
					}
				t.iTl.iX += 12;
				}
			TRgb ink = in ? TRgb(255, 255, 255) : p.iGlyph;
			Text(aGc, iMedium, TPtrC(KLabels[b - EWAdd]), t, ink, in ? p.iDown : p.iButton, CGraphicsContext::ECenter, 0);
			}
		}

	// the play state
	if (aAll || aShown.iState != st)
		{
		TRect r(9, 40, 31, 68);
		Box(aGc, r, p.iPanel);
		Glyph(aGc, playing ? EGlyphPlay : st == CPaEngine::EPaused ? EGlyphPause : EGlyphStop, r, p.iText, 16);
		}

	// the time; in pause it blinks
	TBool rem;
	TInt secs = Clock(iUi, rem);
	if (st == CPaEngine::EPaused && (User::TickCount() / 32) % 2)
		secs = -1;
	TInt timeKey = secs < 0 ? 1 : (secs * 2 + (rem ? 1 : 0)) + 2;
	if (aAll || aShown.iTime != timeKey)
		{
		TInt m = secs / 60, s = secs % 60;
		static const TInt16 KX[4] = { 46, 81, 129, 164 };
		TInt d[4];
		d[0] = m / 10; d[1] = m % 10; d[2] = s / 10; d[3] = s % 10;
		for (TInt i = 0; i < 4; i++)
			Digit(aGc, KX[i], secs < 0 ? -1 : d[i]);
		Box(aGc, TRect(33, 51, 43, 57), rem && secs >= 0 ? p.iText : p.iPanel);
		}

	// the bit rate, the rate and the channels
	TBool open = e.IsOpen();
	TInt info = open ? e.Kbps() * 1000 + e.Khz() * 4 + e.Channels() : 0;
	if (aAll || aShown.iInfo != info)
		{
		TBuf<12> a, b, c;
		if (open && e.Kbps() > 0)
			a.Format(_L("%dk"), e.Kbps() > 9999 ? 9999 : e.Kbps());
		if (open && e.Khz() > 0)
			b.Format(_L("%d kHz"), e.Khz());
		if (open)
			c = e.Channels() == 2 ? _L("Stereo") : _L("Mono");
		Text(aGc, iSmall, a, TRect(199, 28, 253, 45), p.iText, p.iPanel, CGraphicsContext::ERight, 3);
		Text(aGc, iSmall, b, TRect(199, 45, 253, 62), p.iText, p.iPanel, CGraphicsContext::ERight, 3);
		Text(aGc, iSmall, c, TRect(199, 62, 253, 79), p.iText, p.iPanel, CGraphicsContext::ERight, 3);
		}

	// the visualiser: 19 bars with falling peaks, or the wave; each bar
	// drawn only when its height or its peak has moved
	TInt vis = set.iVisMode == 2 || !playing ? 2 : set.iVisMode;
	const TInt KVisY = 84, KVisH = 25, KVisX = 16;
	TBool visAll = aAll || aShown.iVis != vis;
	if (visAll)
		{
		Box(aGc, TRect(8, KVisY - 2, 252, KVisY + KVisH + 1), p.iPanel);
		Box(aGc, TRect(KVisX, KVisY + KVisH, KVisX + 19 * 12 - 2, KVisY + KVisH + 1), p.iText);
		Mem::FillZ(aShown.iBars, sizeof(aShown.iBars));
		Mem::FillZ(aShown.iPeaks, sizeof(aShown.iPeaks));
		}
	if (vis == 0)
		{
		TUint8 bars[19];
		e.Vis(bars, NULL);
		for (TInt i = 0; i < 19; i++)
			{
			TInt h = bars[i];
			TInt peak = aShown.iPeaks[i];
			if (h >= peak)
				peak = h;
			else
				peak = peak > 1 ? peak - 2 : 0;
			if (peak < h)
				peak = h;
			if (!visAll && h == aShown.iBars[i] && peak == aShown.iPeaks[i])
				continue;
			aShown.iBars[i] = (TUint8)h;
			aShown.iPeaks[i] = (TUint8)peak;
			TInt x = KVisX + i * 12;
			TInt top = KVisY + KVisH - (h * KVisH) / 16;
			TInt pk = KVisY + KVisH - (peak * KVisH) / 16;
			if (peak > h + 1)
				{
				Box(aGc, TRect(x, KVisY, x + 10, pk), p.iPanel);
				Box(aGc, TRect(x, pk, x + 10, pk + 2), p.iText);
				Box(aGc, TRect(x, pk + 2, x + 10, top), p.iPanel);
				}
			else
				Box(aGc, TRect(x, KVisY, x + 10, top), p.iPanel);
			Box(aGc, TRect(x, top, x + 10, KVisY + KVisH), p.iText);
			}
		}
	else if (vis == 1)
		{
		TUint8 scope[76];
		e.Vis(NULL, scope);
		Box(aGc, TRect(KVisX, KVisY, KVisX + 19 * 12 - 2, KVisY + KVisH), p.iPanel);
		for (TInt x = 0; x < 75; x++)
			{
			TInt y0 = KVisY + (scope[x] * (KVisH - 2)) / 15;
			TInt y1 = KVisY + (scope[x + 1] * (KVisH - 2)) / 15;
			TInt px = KVisX + x * 3;
			Box(aGc, TRect(px, Min(y0, y1), px + 3, Max(y0, y1) + 2), p.iText);
			}
		}

	// the title
	TBuf<340> title;
	TitleText(title);
	TUint sum = Sum(title);
	TInt scroll = iScroll;
	ScrolledTitle(title, iBold, KWTitleW - 8, scroll);
	if (aAll || aShown.iTitle != sum || aShown.iScroll != scroll)
		Text(aGc, iBold, title, TRect(6, 117, 254, 136), p.iText, p.iPanel, CGraphicsContext::ELeft, 4 - scroll);

	// the position
	TInt dur = e.DurationMs();
	TInt posX = -1;
	if (open && dur > 0)
		{
		TInt pos = iDrag == EWPos ? iDragPosMs : st == CPaEngine::EStopped ? 0 : e.PositionMs();
		if (pos > dur)
			pos = dur;
		posX = KWPosX + (pos / 100) * (KWPosW - KWPosThumb) / (dur / 100 + 1);
		}
	if (aAll || aShown.iPosX != posX + 2)
		Slider(aGc, TRect(KWPosX, 143, KWPosX + KWPosW, 161), posX, KWPosThumb);

	// the volume
	TInt volX = KWVolX + (set.iVolume * (KWVolW - KWVolThumb)) / 100;
	if (aAll || aShown.iVol != volX)
		Slider(aGc, TRect(KWVolX, 212, KWVolX + KWVolW, 234), volX, KWVolThumb);

	// the playlist
	TInt list = iUi.ListVersion() * 16 + (iPressed == EWUp ? 1 : iPressed == EWDown ? 2 : 0);
	if (aAll || aShown.iList != list)
		List(aGc);

	aShown.iState = st;
	aShown.iActive = active;
	aShown.iToggles = toggles;
	aShown.iPressed = iPressed;
	aShown.iTime = timeKey;
	aShown.iInfo = info;
	aShown.iVis = vis;
	aShown.iTitle = sum;
	aShown.iScroll = scroll;
	aShown.iPosX = posX + 2;
	aShown.iVol = volX;
	aShown.iList = list;
	}

void CPaWideWin::Tick()
	{
	// the title moves while playing, 8 pixels every other tick
	TBuf<340> title;
	TitleText(title);
	TUint sum = Sum(title);
	if (sum != iTitleSum)
		{
		iTitleSum = sum;
		iScroll = 0;
		iTicks = 0;
		}
	else if (iUi.Engine().State() == CPaEngine::EPlaying && (++iTicks & 1) == 0 && iTicks > 8)
		{
		TInt s = iScroll + 8;
		ScrolledTitle(title, iBold, KWTitleW - 8, s);
		iScroll = s;
		}
	Update();
	}

void CPaWideWin::HandlePointerEventL(const TPointerEvent& aPointerEvent)
	{
	TPoint at = aPointerEvent.iPosition;
	CPaEngine& e = iUi.Engine();
	if (!iUi.InFront())
		iUi.ShowL();
	switch (aPointerEvent.iType)
		{
	case TPointerEvent::EButton1Down:
		{
		TInt hit = Hit(at);
		iDrag = -1;
		if (hit == EWPos && e.IsOpen() && e.DurationMs() > 0)
			iDrag = EWPos;
		else if (hit == EWVol)
			iDrag = EWVol;
		else if (hit == EWTime)
			{
			iUi.Settings().iRemaining = !iUi.Settings().iRemaining;
			Update();
			}
		else if (hit == EWVis)
			iUi.ToggleVisL();
		else if (hit == EWList)
			{
			TInt r = (at.iY - KWListTop) / KWRowH;
			TInt i = iTop + r;
			if (at.iY >= KWListTop && r < KWRows && i < iUi.Count())
				{
				// one tap chooses; a tap on the chosen one plays it
				if (i == iUi.Selected())
					iUi.PlayIndexL(i);
				else
					iUi.SetSelected(i);
				}
			}
		else if (hit == EWThumb)
			{
			TRect thumb;
			ThumbRect(thumb);
			if (at.iY >= thumb.iTl.iY && at.iY < thumb.iBr.iY)
				{
				iDrag = EWThumb;
				iDragY = at.iY - thumb.iTl.iY;
				}
			else
				{
				// beside the handle: a page
				ScrollTo(iTop + (at.iY < thumb.iTl.iY ? -KWRows : KWRows));
				iUi.ComposeList();
				}
			}
		else if (hit >= 0)
			{
			iPressed = hit;
			Update();
			}
		if (iDrag < 0)
			break;
		}
	// fall through: a slider moves at once
	case TPointerEvent::EDrag:
		if (iDrag == EWPos && e.DurationMs() > 0)
			{
			TInt x = at.iX - KWPosX - KWPosThumb / 2;
			x = x < 0 ? 0 : x > KWPosW - KWPosThumb ? KWPosW - KWPosThumb : x;
			iDragPosMs = (x * (e.DurationMs() / 100)) / (KWPosW - KWPosThumb) * 100;
			Update();
			}
		else if (iDrag == EWVol)
			{
			TInt v = ((at.iX - KWVolX - KWVolThumb / 2) * 100) / (KWVolW - KWVolThumb);
			iUi.SetVolume(v);
			Update();
			}
		else if (iDrag == EWThumb)
			{
			TRect thumb;
			ThumbRect(thumb);
			TInt span = KWRows * KWRowH - 2 * KWScrollW - thumb.Height();
			TInt most = iUi.Count() - KWRows;
			if (span > 0 && most > 0)
				{
				TInt top = ((at.iY - iDragY - KWListTop - KWScrollW) * most + span / 2) / span;
				TInt was = iTop;
				ScrollTo(top);
				if (iTop != was)
					iUi.ComposeList();
				}
			}
		break;
	case TPointerEvent::EButton1Up:
		{
		if (iDrag == EWPos)
			{
			iDrag = -1;
			e.SeekMs(iDragPosMs);
			Update();
			}
		iDrag = -1;
		TInt was = iPressed;
		iPressed = -1;
		if (was < 0)
			break;
		Update();
		if (!HitRect(was).Contains(at))
			break;
		TPoint pop = PositionRelativeToScreen() + TPoint(KWSeen[was < KWButtons ? was : 0].iX0, 210);
		switch (was)
			{
		case EWPrev: iUi.HandleCommandL(EPaCmdPrev); break;
		case EWPlay: iUi.HandleCommandL(EPaCmdPlay); break;
		case EWPause: iUi.HandleCommandL(EPaCmdPause); break;
		case EWStop: iUi.HandleCommandL(EPaCmdStop); break;
		case EWNext: iUi.HandleCommandL(EPaCmdNext); break;
		case EWEject: iUi.HandleCommandL(EPaCmdOpenFile); break;
		case EWAdd: iUi.PopupL(R_PA_ADD_POPUP, pop); break;
		case EWRem: iUi.PopupL(R_PA_REM_POPUP, pop); break;
		case EWMisc: iUi.PopupL(R_PA_MISC_POPUP, pop); break;
		case EWLst: iUi.PopupL(R_PA_LIST_POPUP, pop); break;
		case EWShuf: iUi.HandleCommandL(EPaCmdShuffle); break;
		case EWRep: iUi.HandleCommandL(EPaCmdRepeat); break;
		case EWOptions: iUi.ShowMenuL(); break;
		case EWMinimise: iUi.HideL(); break;
		case EWToBar: iUi.HandleCommandL(EPaCmdBar); break;
		case EWClose: iUi.HandleCommandL(EEikCmdExit); break;
		case EWUp:
		case EWDown:
			ScrollTo(iTop + (was == EWUp ? -1 : 1));
			iUi.ComposeList();
			break;
			}
		break;
		}
	default:
		break;
		}
	}

// ===========================================================================
// The slim bar over other programs
// ===========================================================================

enum TPaBarHit
	{
	EBPrev, EBPlay, EBPause, EBStop, EBNext, EBOpen, EBAway, EBTime, EBTitle, EBVol, EBCount
	};

const TInt KBarW = 542, KBarH = 30, KBarX = 26;
const TInt KBVolX = 406, KBVolW = 64, KBVolThumb = 20;
const TInt KBTitleX = 240, KBTitleW = 160;

static const TPaBox KBSeen[EBCount] =
	{
	{ 3, 3, 33, 27 }, { 35, 3, 65, 27 }, { 67, 3, 97, 27 }, { 99, 3, 129, 27 }, { 131, 3, 161, 27 },
	{ 475, 3, 507, 27 }, { 509, 3, 539, 27 },
	{ 165, 3, 235, 27 }, { 238, 3, 402, 27 }, { 406, 3, 470, 27 }
	};

static const TPaBox KBPen[EBCount] =
	{
	{ 0, 0, 34, 30 }, { 34, 0, 66, 30 }, { 66, 0, 98, 30 }, { 98, 0, 130, 30 }, { 130, 0, 163, 30 },
	{ 473, 0, 508, 30 }, { 508, 0, 542, 30 },
	{ 163, 0, 237, 30 }, { 237, 0, 403, 30 }, { 403, 0, 473, 30 }
	};

void CPaBarWin::ConstructL()
	{
	iDrag = -1;
	FlatConstructL(TRect(TPoint(KBarX, 0), TSize(KBarW, KBarH)));
	Place();
	}

// along the bottom of the screen, or the top when it was dragged there; the
// disk button of the System screen and the other program's toolbar stay clear
void CPaBarWin::Place()
	{
	TSize screen = iEikonEnv->ScreenDevice()->SizeInPixels();
	TInt y = iUi.Settings().iSpare[KPaSpareBarTop] ? 0 : screen.iHeight - KBarH;
	SetPosition(TPoint(KBarX, y));
	}

TRect CPaBarWin::HitRect(TInt aHit) const
	{
	return R(KBPen[aHit]);
	}

TInt CPaBarWin::Hit(const TPoint& aPoint) const
	{
	for (TInt i = 0; i < EBCount; i++)
		if (HitRect(i).Contains(aPoint))
			return i;
	return -1;
	}

void CPaBarWin::Parts(CWindowGc& aGc, TBool aAll, TPaShown& aShown) const
	{
	const TPaPal& p = Pal();
	CPaEngine& e = iUi.Engine();
	TPaSettings& set = iUi.Settings();
	CPaEngine::TState st = e.State();
	TBool playing = st == CPaEngine::EPlaying;

	if (aAll)
		{
		// the bar's own case, with a light line round it so that it stands
		// out over a white page and a black one
		Box(aGc, TRect(0, 0, KBarW, 1), p.iStripe);
		Box(aGc, TRect(0, KBarH - 1, KBarW, KBarH), p.iStripe);
		Box(aGc, TRect(0, 1, 1, KBarH - 1), p.iStripe);
		Box(aGc, TRect(KBarW - 1, 1, KBarW, KBarH - 1), p.iStripe);
		Box(aGc, TRect(1, 1, KBarW - 1, 3), p.iBar);
		Box(aGc, TRect(1, 27, KBarW - 1, KBarH - 1), p.iBar);
		static const TInt16 KGaps[][2] = { { 1, 3 }, { 33, 35 }, { 65, 67 }, { 97, 99 }, { 129, 131 }, { 161, 165 },
			{ 235, 238 }, { 402, 406 }, { 470, 475 }, { 507, 509 }, { 539, 541 } };
		for (TInt g = 0; g < 11; g++)
			Box(aGc, TRect(KGaps[g][0], 3, KGaps[g][1], 27), p.iBar);
		Bevel(aGc, R(KBSeen[EBTime]), p.iPanel, ETrue);
		Bevel(aGc, R(KBSeen[EBTitle]), p.iPanel, ETrue);
		}

	static const TInt8 KGlyphs[7] = { EGlyphPrev, EGlyphPlay, EGlyphPause, EGlyphStop, EGlyphNext, EGlyphOpen, EGlyphMinimise };
	for (TInt b = EBPrev; b <= EBAway; b++)
		{
		TBool draw = aAll;
		if (aShown.iPressed != iPressed && (b == iPressed || b == aShown.iPressed))
			draw = ETrue;
		if (aShown.iState != st && (b == EBPlay || b == EBPause))
			draw = ETrue;
		if (!draw)
			continue;
		TBool down = b == iPressed || (b == EBPlay && playing) || (b == EBPause && st == CPaEngine::EPaused);
		Button(aGc, R(KBSeen[b]), KGlyphs[b], b >= EBOpen ? 10 : 12, down);
		}

	TBool rem;
	TInt secs = Clock(iUi, rem);
	TBool blink = st == CPaEngine::EPaused && (User::TickCount() / 32) % 2;
	TInt timeKey = blink ? 1 : secs < 0 ? 2 : (secs * 2 + (rem ? 1 : 0)) + 3;
	if (aAll || aShown.iTime != timeKey)
		{
		TBuf<12> t;
		if (!blink)
			ClockText(t);
		Text(aGc, iBold, t, TRect(167, 5, 233, 25), p.iText, p.iPanel, CGraphicsContext::ECenter, 0);
		}

	// the title, and under it a line as far as the track has got
	TBuf<340> title;
	TitleText(title);
	TUint sum = Sum(title);
	TInt scroll = iScroll;
	ScrolledTitle(title, iMedium, KBTitleW - 8, scroll);
	if (aAll || aShown.iTitle != sum || aShown.iScroll != scroll)
		Text(aGc, iMedium, title, TRect(KBTitleX, 5, KBTitleX + KBTitleW, 22), p.iText, p.iPanel, CGraphicsContext::ELeft, 3 - scroll);
	TInt dur = e.DurationMs();
	TInt posX = 0;
	if (e.IsOpen() && dur > 0 && st != CPaEngine::EStopped)
		posX = (e.PositionMs() / 100) * KBTitleW / (dur / 100 + 1);
	if (aAll || aShown.iPosX != posX + 2)
		{
		Box(aGc, TRect(KBTitleX, 22, KBTitleX + posX, 25), p.iText);
		Box(aGc, TRect(KBTitleX + posX, 22, KBTitleX + KBTitleW, 25), p.iPanel);
		}

	TInt volX = KBVolX + (set.iVolume * (KBVolW - KBVolThumb)) / 100;
	if (aAll || aShown.iVol != volX)
		{
		TRect r(KBVolX, 3, KBVolX + KBVolW, 27);
		Box(aGc, TRect(r.iTl.iX, 3, volX, 12), p.iBar);
		Box(aGc, TRect(r.iTl.iX, 12, volX, 18), p.iBody);
		Box(aGc, TRect(r.iTl.iX, 18, volX, 27), p.iBar);
		TInt after = volX + KBVolThumb;
		Box(aGc, TRect(after, 3, r.iBr.iX, 12), p.iBar);
		Box(aGc, TRect(after, 12, r.iBr.iX, 18), p.iBody);
		Box(aGc, TRect(after, 18, r.iBr.iX, 27), p.iBar);
		TRect t(volX, 4, after, 26);
		Bevel(aGc, t, p.iButton, EFalse);
		for (TInt k = -3; k <= 3; k += 3)
			Box(aGc, TRect(volX + 10 + k - 1, 8, volX + 10 + k, 22), p.iGlyph);
		}

	aShown.iState = st;
	aShown.iPressed = iPressed;
	aShown.iTime = timeKey;
	aShown.iTitle = sum;
	aShown.iScroll = scroll;
	aShown.iPosX = posX + 2;
	aShown.iVol = volX;
	}

void CPaBarWin::Tick()
	{
	TBuf<340> title;
	TitleText(title);
	TUint sum = Sum(title);
	if (sum != iTitleSum)
		{
		iTitleSum = sum;
		iScroll = 0;
		iTicks = 0;
		}
	else if (iUi.Engine().State() == CPaEngine::EPlaying && ++iTicks > 5)
		{
		TInt s = iScroll + 12;
		ScrolledTitle(title, iMedium, KBTitleW - 8, s);
		iScroll = s;
		}
	Update();
	}

// the bar takes no keys and no focus: the pen's buttons act where they are,
// and only its own button brings PsiAmp forward
void CPaBarWin::HandlePointerEventL(const TPointerEvent& aPointerEvent)
	{
	TPoint at = aPointerEvent.iPosition;
	switch (aPointerEvent.iType)
		{
	case TPointerEvent::EButton1Down:
		{
		TInt hit = Hit(at);
		iDrag = -1;
		if (hit == EBTime)
			{
			iUi.Settings().iRemaining = !iUi.Settings().iRemaining;
			Update();
			}
		else if (hit == EBTitle)
			{
			iDrag = EBTitle;
			iDragFromY = aPointerEvent.iParentPosition.iY;
			}
		else if (hit == EBVol)
			iDrag = EBVol;
		else if (hit >= 0)
			{
			iPressed = hit;
			Update();
			}
		if (iDrag != EBVol)
			break;
		}
	// fall through: the volume moves at once
	case TPointerEvent::EDrag:
		if (iDrag == EBVol)
			{
			iUi.SetVolume(((at.iX - KBVolX - KBVolThumb / 2) * 100) / (KBVolW - KBVolThumb));
			Update();
			}
		else if (iDrag == EBTitle)
			{
			// dragged by the title: to the top or the bottom of the screen,
			// whichever the pen is nearer, once it has moved
			TInt y = aPointerEvent.iParentPosition.iY;
			TInt by = y - iDragFromY;
			if (by > 24 || by < -24)
				{
				TInt top = y < iEikonEnv->ScreenDevice()->SizeInPixels().iHeight / 2 ? 1 : 0;
				if (top != iUi.Settings().iSpare[KPaSpareBarTop])
					{
					iUi.Settings().iSpare[KPaSpareBarTop] = top;
					Place();
					iDragFromY = y;
					}
				}
			}
		break;
	case TPointerEvent::EButton1Up:
		{
		if (iDrag >= 0)
			iUi.SaveSettings();
		iDrag = -1;
		TInt was = iPressed;
		iPressed = -1;
		if (was < 0)
			break;
		Update();
		if (!HitRect(was).Contains(at))
			break;
		switch (was)
			{
		case EBPrev: iUi.HandleCommandL(EPaCmdPrev); break;
		case EBPlay: iUi.HandleCommandL(EPaCmdPlay); break;
		case EBPause: iUi.HandleCommandL(EPaCmdPause); break;
		case EBStop: iUi.HandleCommandL(EPaCmdStop); break;
		case EBNext: iUi.HandleCommandL(EPaCmdNext); break;
		case EBOpen: iUi.ShowL(); break;
		case EBAway: iUi.HideL(); break;
			}
		break;
		}
	default:
		break;
		}
	}
