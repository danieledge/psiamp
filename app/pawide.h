// PAWIDE.H - (0.17) the Series 5mx's own layout, for a screen of 640 x 240:
// the player on the left and the playlist beside it, filling the screen,
// and a slim bar along the bottom of other programs. Light grey is the
// standard skin there, Dark the other; both are drawn straight onto the
// window in 16 greys, a part at a time, only when it changes. A classic
// skin (.wsz) uses the two windows of paview.cpp, as on the netBook.
#ifndef __PAWIDE_H__
#define __PAWIDE_H__

#include "psiamp.h"

// a layout's colours: all of them 16 greys
struct TPaPal
	{
	TRgb iBody;                  // the case
	TRgb iHi, iLo;               // a bevel's light and dark edges
	TRgb iPanel, iText;          // the display, the title and the playlist
	TRgb iButton, iGlyph;        // a button and what is on it
	TRgb iDown;                  // a button held down, or switched on
	TRgb iLabel;                 // words on the case
	TRgb iBar, iStripe, iBarText;    // the title bar (and the slim bar's case)
	TRgb iSel, iSelText;         // the playlist's chosen line
	TRgb iGroove;                // a slider's groove
	};

// what the window shows, so that only what has changed is drawn
struct TPaShown
	{
	TInt iState;                 // stopped, playing, paused
	TInt iTime;                  // the digits as one number
	TInt iInfo;                  // kbit/s, kHz and channels as one number
	TInt iPosX;                  // the position thumb
	TInt iVol;
	TInt iToggles;               // shuffle, repeat
	TInt iPressed;
	TInt iActive;
	TInt iList;                  // the playlist's version
	TInt iScroll;                // the title's offset
	TInt iVis;                   // the visualiser's kind
	TUint iTitle;                // the title text's sum
	TUint8 iBars[19];
	TUint8 iPeaks[19];
	};

// the parts of both windows that are the same: the fonts, the drawing of
// bevels, buttons, sliders and the large digits
class CPaFlatWin : public CCoeControl
	{
public:
	CPaFlatWin(CPaAppUi& aUi) : iUi(aUi), iPressed(-1) {}
	~CPaFlatWin();
	void Update();               // the parts that have changed, on screen
	void Repaint();              // all of it (a new skin)
protected:
	void FlatConstructL(const TRect& aRect);
	TPaPal Pal() const;
	virtual void Parts(CWindowGc& aGc, TBool aAll, TPaShown& aShown) const = 0;
	void Draw(const TRect& aRect) const;
	void Box(CWindowGc& aGc, const TRect& aRect, TRgb aColour) const;
	void Bevel(CWindowGc& aGc, const TRect& aRect, TRgb aFace, TBool aIn) const;
	void Text(CWindowGc& aGc, const CFont* aFont, const TDesC& aText, const TRect& aRect,
		TRgb aInk, TRgb aPaper, CGraphicsContext::TTextAlign aAlign, TInt aMargin) const;
	void Glyph(CWindowGc& aGc, TInt aGlyph, const TRect& aRect, TRgb aInk, TInt aSize) const;
	void Button(CWindowGc& aGc, const TRect& aRect, TInt aGlyph, TInt aSize, TBool aDown) const;
	void Slider(CWindowGc& aGc, const TRect& aRect, TInt aThumbX, TInt aThumbW) const;
	void TitleText(TDes& aText) const;
	void ClockText(TDes& aText) const;
protected:
	CPaAppUi& iUi;
	CFont* iBig;                 // the title strip and the playlist
	CFont* iBold;                // the current file, the time in the bar
	CFont* iMedium;              // buttons
	CFont* iSmall;               // the readouts
	TInt iPressed;               // the button held down (-1: none)
	TPaShown iShown;
	mutable TBool iStale;        // drawn by a redraw event: everything again at the next change
	};

class CPaWideWin : public CPaFlatWin
	{
public:
	CPaWideWin(CPaAppUi& aUi) : CPaFlatWin(aUi) {}
	void ConstructL();
	void Tick();                 // the title moved on
	void ShowSelected();         // the chosen line in view
	TInt Rows() const;
	TInt Top() const { return iTop; }
private:
	void Parts(CWindowGc& aGc, TBool aAll, TPaShown& aShown) const;
	void HandlePointerEventL(const TPointerEvent& aPointerEvent);
	TRect HitRect(TInt aHit) const;
	TInt Hit(const TPoint& aPoint) const;
	void TitleBar(CWindowGc& aGc, TBool aActive) const;
	void Digit(CWindowGc& aGc, TInt aX, TInt aDigit) const;
	void List(CWindowGc& aGc) const;
	void ScrollTo(TInt aTop);
	void ThumbRect(TRect& aThumb) const;
private:
	TInt iTop;                   // the playlist's first line
	TInt iDrag;                  // what the pen drags (-1: nothing)
	TInt iDragPosMs;
	TInt iDragY;                 // the scroll thumb: the pen below its top
	TInt iScroll;                // the title's scroll, in pixels
	TUint iTitleSum;
	TInt iTicks;
	};

class CPaBarWin : public CPaFlatWin
	{
public:
	CPaBarWin(CPaAppUi& aUi) : CPaFlatWin(aUi) {}
	void ConstructL();
	void Place();                // along the bottom, or the top
	void Tick();
private:
	void Parts(CWindowGc& aGc, TBool aAll, TPaShown& aShown) const;
	void HandlePointerEventL(const TPointerEvent& aPointerEvent);
	TInt Hit(const TPoint& aPoint) const;
	TRect HitRect(TInt aHit) const;
private:
	TInt iDrag;
	TInt iDragFromY;
	TInt iScroll;
	TUint iTitleSum;
	TInt iTicks;
	};

#endif
