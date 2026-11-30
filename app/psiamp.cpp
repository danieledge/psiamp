// PSIAMP.CPP - PsiAmp's program: the playlist, the commands, the keys in
// other programs, the windows' places, the settings.
#include <e32std.h>
#include <e32math.h>
#include <e32keys.h>
#include <f32file.h>
#include <apgtask.h>
#include <apgwgnam.h>
#include <coemain.h>
#include <eikenv.h>
#include <eikmenup.h>
#include <eikmenub.h>
#include <eikdialg.h>
#include <eikcfdlg.h>
#include <eiklabel.h>
#include <eikchlst.h>
#include <eikchkbx.h>
#include <eikmfne.h>
#include <eikmenu.hrh>
#include <eikcmds.hrh>
#include <eikon.rsg>
#include <e32hal.h>
#include <t32alm.h>
#include <psiamp.rsg>
#include "psiamp.h"
#include "pawide.h"
#include "psihelp.h"                 // Tools > Help on PsiAmp (Coda's Help dialog)
#include "psisafe.h"                 // settings written beside, then put in place
#include "psierr.h"                  // an error as words for a message (0.12: psion-core's, build.sh copies it)
#include "psimem.h"                  // (0.10) short of memory: core's words (trim, sleep)

// the keys PsiAmp takes in every program (with Ctrl and Fn held, as Coda's
// screenshot key, Ctrl+Fn+P): show or put away, play or pause, previous, next
struct TPaKey { TUint iScan; TUint iCode; };
static const TPaKey KPaKeys[4] = { { 'A', 'A' - '@' }, { 'X', 'X' - '@' }, { 'Z', 'Z' - '@' }, { 'B', 'B' - '@' } };
const TUint KPaKeyMods = EModifierCtrl | EModifierFunc;
const TUint KPaKeyMask = EModifierCtrl | EModifierFunc | EModifierShift;
const TInt KPaMaxSkins = 5;           // (Coda, EPOC, these and Other skin: 8 items, a menu's most)
const TInt KPaMaxSkinsSmall = 4;      // (0.17) the Series 5mx: Light, Dark, Classic, these and Other skin

// ===========================================================================
// Dialogs
// ===========================================================================

// Tools > Help on PsiAmp (Shift+Ctrl+H). British English, the user's words,
// the keys as the keyboard prints them; what the code does, nothing more
static const TPsiHelpTopic KPaHelp[] =
	{
	{ "Playing",
	  "PsiAmp plays MP3 and WAV files and M3U playlists. Tap one on the System screen, or use "
	  "File > Open file (Ctrl+O) or Open folder (Shift+Ctrl+O). Add file and Add folder put more on "
	  "the playlist.\n\n"
	  "The buttons play, pause and stop; so do Space, X, C and V. Left and Right move 5 s in the "
	  "track, Ctrl+Left and Ctrl+Right (or Z and B) go to the previous and next track, and + and - "
	  "set the volume. Play > Go to time (Ctrl+G) goes to a time in the track.\n\n"
	  "Shuffle (Shift+Ctrl+X) and Repeat (Shift+Ctrl+R) are on the Play menu. With Repeat off, "
	  "PsiAmp stops at the end of the playlist, shuffled or not." },
	{ "The playlist",
	  "The playlist shows under the player (View > Show playlist, Ctrl+L). Up and Down choose a file, "
	  "Enter plays it and Del takes it off; with the pen, one tap chooses and a second plays. The "
	  "buttons under it add, remove, sort and save.\n\n"
	  "File > Save playlist (Ctrl+S) saves it as an M3U file. PsiAmp keeps its playlist, and the "
	  "place in the track, for next time." },
	{ "In other programs",
	  "Press Esc or the minimise button to play in the background. PsiAmp's close button, "
	  "or File > Close (Ctrl+E), ends it.\n\n"
	  "From any program, Ctrl+Fn+A shows PsiAmp or puts it away, Ctrl+Fn+X plays or pauses, "
	  "Ctrl+Fn+Z goes to the previous track and Ctrl+Fn+B to the next. Tools > Preferences (Ctrl+K) "
	  "turns these keys off.\n\n"
	  "View > Keep on top keeps the player over other programs without taking their keys. While it "
	  "plays, the netBook stays on, and PsiAmp pauses for an alarm." },
	{ "Skins",
	  "View > Skin chooses the look: Coda, EPOC colours (the theme's colours), or a classic "
	  "Winamp 2 skin (a .wsz file) in a Skins folder on the Internal disk or the card; "
	  "Other skin opens any other. K in the player goes round them.\n\n"
	  "View > Double size (Ctrl+M) switches between the two sizes." },
	{ "The sound",
	  "The netBook plays only 8 kHz mono sound. PsiAmp converts all files. "
	  "Tools > Speed test says how much of the processor playing the "
	  "file takes." },
	};

// (0.17) the Series 5mx's: its layout, the bar and what its processor manages
static const TPsiHelpTopic KPaHelpSmall[] =
	{
	{ "Playing",
	  "PsiAmp plays MP3 and WAV files and M3U playlists. Tap one on the System screen, or use "
	  "File > Open file (Ctrl+O) or Open folder (Shift+Ctrl+O). Add file and Add folder put more on "
	  "the playlist.\n\n"
	  "The buttons play, pause and stop; so do Space, X, C and V. Left and Right move 5 s in the "
	  "track, Ctrl+Left and Ctrl+Right (or Z and B) go to the previous and next track, and + and - "
	  "set the volume. Play > Go to time (Ctrl+G) goes to a time in the track.\n\n"
	  "Shuffle (Shift+Ctrl+X) and Repeat (Shift+Ctrl+R) are on the Play menu. With Repeat off, "
	  "PsiAmp stops at the end of the playlist, shuffled or not." },
	{ "The playlist",
	  "The playlist is beside the player. Up and Down choose a file. Enter plays it and Del takes it "
	  "off. With the pen, one tap chooses and a second plays. ADD, REM, MISC and LIST open menus. "
	  "SHUF and REP turn Shuffle and Repeat on or off.\n\n"
	  "File > Save playlist (Ctrl+S) saves it as an M3U file. PsiAmp keeps its playlist and the "
	  "place in the track for next time." },
	{ "The bar",
	  "View > Show as bar (Ctrl+M or Shift+Ctrl+W) shows PsiAmp as a bar along the bottom of the "
	  "screen. W and the middle button on the title bar do the same. The program used before "
	  "PsiAmp gets the keys.\n\n"
	  "Tap the arrow on the bar to open the player. Tap the line to put the bar away. The music "
	  "plays on. Drag the title on the bar to move it to the top or the bottom.\n\n"
	  "With View > Keep on top on, the bar shows whenever another program is in front." },
	{ "In other programs",
	  "Press Esc or tap the minimise button to play in the background. PsiAmp's close button, "
	  "or File > Close (Ctrl+E), ends it.\n\n"
	  "From any program, Ctrl+Fn+A shows PsiAmp or puts it away. From the bar it opens the player. "
	  "Ctrl+Fn+X plays or pauses, Ctrl+Fn+Z goes to the previous track and Ctrl+Fn+B to the next. "
	  "Tools > Preferences (Ctrl+K) turns these keys off.\n\n"
	  "While it plays, the Psion stays on. PsiAmp pauses for an alarm." },
	{ "Skins",
	  "View > Skin chooses the look. Light and Dark fill the screen. Classic is a smaller player "
	  "with the playlist under it.\n\n"
	  "A Winamp 2 skin (a .wsz file) in a Skins folder on the Internal disk or the card uses the "
	  "classic player. Other skin opens any other. K in the player goes round them.\n\n"
	  "In the classic player, View > Double size (Ctrl+M) switches between the two sizes." },
	{ "The sound",
	  "PsiAmp plays 8 kHz mono sound. It converts all files.\n\n"
	  "Mono MP3 files at 22 kHz or lower play best on the Series 5mx. Files at 44 kHz may break "
	  "up. A-law WAV files at 8 kHz use the least processor time.\n\n"
	  "Tools > Speed test says how much of the processor playing the file takes." },
	};

// Coda's About (the same layout in every Coda program): the name and
// version bold, what it is, the copyright, the coffee line; then Helix's
// notice and where the source is. Left-aligned, at a fixed width.
class CPaAboutDialog : public CEikDialog
	{
private:
	void PreLayoutDynInitL()
		{
		TBuf<24> name;
		name.Format(_L("PsiAmp %S"), &KPaVersion);
		CEikLabel* l = (CEikLabel*)Control(EPaDlgAboutName);
		l->SetTextL(name);
		l->SetFont(iEikonEnv->TitleFont());
		// "part of Coda" only on Coda's netBook (its image has PsiBattHook.bin),
		// as every bundled program's About (psion-core psiabout.h)
		TEntry e;
		TBool coda = iEikonEnv->FsSession().Entry(_L("Z:\\System\\Libs\\PsiBattHook.bin"), e) == KErrNone;
		((CEikLabel*)Control(EPaDlgAboutCopy))->SetTextL(coda
			? _L("\xa9 Dan Edge 2026 - part of Coda for the Psion netBook")
			: _L("\xa9 Dan Edge 2026"));
		// the RealNetworks Public Source License's object code notice
		((CEikLabel*)Control(EPaDlgAboutHelix))->SetTextL(_L("Helix DNA Client technology included."));
		((CEikLabel*)Control(EPaDlgAboutHelix2))->SetTextL(_L("Copyright \xa9 RealNetworks, Inc., 1995-2002. All rights reserved."));
		// and where the source is (RPSL 2.1(e)): PsiAmp's own code under MIT,
		// Helix's under the RPSL, zlib's under its licence (Licences.txt)
		((CEikLabel*)Control(EPaDlgAboutSource))->SetTextL(_L("Source and licences: github.com/danieledge/psiamp"));
		}
	// (0.09) never sized by its text: 490 pixels wide, centred
	void SetSizeAndPositionL(const TSize& aSize)
		{
		TSize screen = iEikonEnv->ScreenDevice()->SizeInPixels();
		TSize size(Min(490, screen.iWidth - 8), Min(aSize.iHeight, screen.iHeight - 8));
		SetCornerAndSizeL(EHCenterVCenter, size);
		}
	};

class CPaGoToDialog : public CEikDialog
	{
public:
	CPaGoToDialog(TInt& aMs, TInt aMax) : iMs(aMs), iMax(aMax) {}
private:
	void PreLayoutDynInitL()
		{
		CEikDurationEditor* d = (CEikDurationEditor*)Control(EPaDlgTime);
		TInt max = iMax / 1000;
		if (max < 1)
			max = 1;
		d->SetMinimumAndMaximum(TTimeIntervalSeconds(0), TTimeIntervalSeconds(max));
		d->SetDuration(TTimeIntervalSeconds(iMs / 1000));
		}
	TBool OkToExitL(TInt /*aButtonId*/)
		{
		CEikDurationEditor* d = (CEikDurationEditor*)Control(EPaDlgTime);
		iMs = d->Duration().Int() * 1000;
		return ETrue;
		}
	TInt& iMs;
	TInt iMax;
	};

class CPaPrefsDialog : public CEikDialog
	{
public:
	CPaPrefsDialog(TPaSettings& aSet) : iSet(aSet) {}
private:
	void PreLayoutDynInitL()
		{
		((CEikCheckBox*)Control(EPaDlgKeys))->SetState(iSet.iKeys ? CEikButtonBase::ESet : CEikButtonBase::EClear);
		((CEikChoiceList*)Control(EPaDlgVis))->SetCurrentItem(PaVisKind(iSet));
		((CEikChoiceList*)Control(EPaDlgTimeShown))->SetCurrentItem(iSet.iRemaining ? 1 : 0);
		}
	TBool OkToExitL(TInt /*aButtonId*/)
		{
		iSet.iKeys = ((CEikCheckBox*)Control(EPaDlgKeys))->State() == CEikButtonBase::ESet;
		// (0.09) only the kind here: on or off stays as View > Show visualiser has it
		TInt kind = ((CEikChoiceList*)Control(EPaDlgVis))->CurrentItem() ? 1 : 0;
		if (iSet.iVisMode == 2)
			iSet.iSpare[KPaSpareVisKind] = kind;
		else
			iSet.iVisMode = kind;
		iSet.iRemaining = ((CEikChoiceList*)Control(EPaDlgTimeShown))->CurrentItem();
		return ETrue;
		}
	TPaSettings& iSet;
	};

// ===========================================================================
// The document: no file of its own; a file it is given is played
// ===========================================================================

CFileStore* CPaDocument::OpenFileL(TBool aDoOpen, const TDesC& aFilename, RFs& /*aFs*/)
	{
	if (aDoOpen)
		{
		if (iAppUi)
			((CPaAppUi*)iAppUi)->OpenFileL(aFilename);
		else
			iStartFile = aFilename;
		}
	return NULL;
	}

// ===========================================================================
// The program
// ===========================================================================

CPaAppUi::~CPaAppUi()
	{
	// (0.06) only a PsiAmp that started saves: one that could not (not
	// enough memory for the skin, say) ended here with the playlist not yet
	// read, and wrote the empty one over the saved one
	if (iReady)
		{
		iSet.iTrack = iCurrent;
		iSet.iPosMs = iEngine->IsOpen() ? iEngine->PositionMs() : 0;
		SaveSettings();
		// (0.07) only a playlist that was read whole (or made here): one
		// that could not be read is left as it is, not overwritten
		if (iListOk)
			{
			TRAPD(err, SaveListL(KPaListFile));
			(void)err;
			}
		}
	PsiMemUnregister(iMemChunk, KUidPsiAmp.iUid);
	ReleaseKeys();
	if (iTicker)
		iTicker->Cancel();
	delete iTicker;
	if (iKeeper)
		iKeeper->Cancel();
	delete iKeeper;
	if (iAlarmsOpen)
		iAlarms.Close();
	if (iMain)
		{
		RemoveFromStack(iMain);
		delete iMain;
		}
	delete iListWin;
	delete iWide;
	delete iBar;
	delete iEngine;
	delete iSkin;
	delete iList;
	delete iTitles;
	delete iSkins;
	delete iPlayed;
	}

void CPaAppUi::ConstructL()
	{
	BaseConstructL();
	TTime now;
	now.HomeTime();
	iSeed = now.Int64();
	// (0.10) grown 256 at a time: a long playlist grew both by 16, some
	// hundreds of copies between the entries' own cells
	iList = new(ELeave) CDesCArrayFlat(256);
	iTitles = new(ELeave) CDesCArrayFlat(256);
	iSkins = new(ELeave) CDesCArrayFlat(4);
	TSize screen = iEikonEnv->ScreenDevice()->SizeInPixels();
	iSmall = screen.iWidth >= 640 && screen.iHeight < 400;
	LoadSettings();
	TEntry diag;
	iLogOn = iCoeEnv->FsSession().Entry(KPaDiagOn, diag) == KErrNone;
	iEngine = CPaEngine::NewL(iCoeEnv->FsSession(), *this);
	// (0.17) the Series 5mx's 36 MHz processor (the screen says which machine)
	iEngine->SetEconomy(iSmall);
	iEngine->SetVolume(iSet.iVolume);
	// the skin: the one chosen, else Coda (beside the program). Only one is
	// kept: Coda is opened again while another skin is read, for the parts
	// it lacks, and let go after (two skins are about 400 KB)
	TInt err = KErrNone;
	TFileName chosen(iSet.iSkin);
	TRAP(err, SetSkinL(chosen, EFalse));
	if (!iSkin)
		User::Leave(KErrNoMemory);
	if (!Wide() && !iSkin->Sheet(CPaSkin::EMain).iPix)
		{
		// (0.07) not even Coda: said (the window says so too)
		Log(_L("no skin could be read"));
		iEikonEnv->InfoMsg(_L("Part of PsiAmp is missing - install PsiAmp again"));
		}
	TRAP(err, LoadListL(KPaListFile, EFalse));
	iListOk = err == KErrNone || err == KErrNotFound || err == KErrPathNotFound;
	if (!iListOk)
		{
		// (0.07) kept as it is on the disk: not saved over at the end
		TBuf<64> m;
		m.Format(_L("playlist not read (%d): left as it is"), err);
		Log(m);
		iList->Reset();
		iTitles->Reset();
		iEikonEnv->InfoMsg(err == KErrNoMemory ? _L("Not enough memory for the playlist") : _L("Cannot read the playlist"));
		}
	if (err == KErrNotFound || err == KErrPathNotFound)
		{
		// the first start: the sample, Coda, beside the program, in the
		// playlist, so there is something to play. (Not in \System\Samples:
		// the Shell copies that folder into C:\Documents on a new C:)
		TParsePtrC app(Application()->AppFullName());
		TFileName sample(app.DriveAndPath());
		sample.Append(KPaSample);
		TEntry e;
		if (iCoeEnv->FsSession().Entry(sample, e) == KErrNone)
			AddFileL(sample);
		}
	iCurrent = iSet.iTrack >= 0 && iSet.iTrack < iList->Count() ? iSet.iTrack : 0;
	iMain = new(ELeave) CPaMainWin(*this);
	iMain->ConstructL();
	iListWin = new(ELeave) CPaListWin(*this);
	iListWin->ConstructL();
	if (iSmall)
		{
		iWide = new(ELeave) CPaWideWin(*this);
		iWide->ConstructL();
		iBar = new(ELeave) CPaBarWin(*this);
		iBar->ConstructL();
		}
	if (Wide())
		{
		// (0.17) Light and Dark: the classic windows' pictures let go
		iMain->LetGo();
		iListWin->LetGo();
		}
	AddToStackL(iMain);
	LayoutWindowsL();
	// (0.17) on the Series 5mx the decoder may take nearly all of the
	// processor: the display's tick is above it there, or the time stood
	// still while the music played
	iTicker = CPeriodic::NewL(iSmall ? CActive::EPriorityStandard : CActive::EPriorityLow);
	iKeeper = CPeriodic::NewL(CActive::EPriorityLow);
	iAlarmsOpen = iAlarms.Connect() == KErrNone;
	CaptureKeys();
	CPaDocument* doc = (CPaDocument*)Document();
	if (doc->iStartFile.Length())
		OpenFileL(doc->iStartFile);
	else if (iList->Count())
		{
		// where it was: the track, stopped at its place
		if (iEngine->Open((*iList)[iCurrent], iSet.iPosMs) == KErrNone)
			{
			iTitles->Delete(iCurrent);
			iTitles->InsertL(iCurrent, iEngine->Title());
			}
		}
	SetSelected(iCurrent);
	Compose(ETrue);
	iReady = ETrue;
	// (0.10) on the memory watcher's list: PsiAmp takes "trim" and "sleep"
	// (ProcessMessageL). Not there (an older Coda): nothing changes
	PsiMemRegister(iMemChunk, KUidPsiAmp.iUid);
	}

// Started with no file (the Extras bar, the System screen's program list): no
// document is made. With a file: it is played (OpenFileL)
TBool CPaAppUi::ProcessCommandParametersL(TApaCommand aCommand, TFileName& aDocumentName, const TDesC8& /*aTail*/)
	{
	if (aCommand == EApaCommandOpen && aDocumentName.Length())
		{
		TEntry e;
		if (iCoeEnv->FsSession().Entry(aDocumentName, e) == KErrNone)
			return ETrue;
		}
	aDocumentName.Zero();
	return EFalse;
	}

// (0.10) only in Coda's debug mode (Control panel > Diagnostics, PsiDiag.on):
// it was written on every machine, a line a track, 16 KB of C: for good
void CPaAppUi::Log(const TDesC& aText)
	{
	if (!iLogOn)
		return;
	RFs& fs = iCoeEnv->FsSession();
	RFile f;
	TInt err = f.Open(fs, KPaLog, EFileWrite | EFileShareAny);
	if (err == KErrNotFound || err == KErrPathNotFound)
		{
		fs.MkDirAll(KPaDir);
		err = f.Create(fs, KPaLog, EFileWrite | EFileShareAny);
		}
	if (err != KErrNone)
		return;
	TInt size = 0;
	f.Size(size);
	if (size > 16384)
		{
		f.SetSize(0);
		size = 0;
		}
	TTime now;
	now.HomeTime();
	TBuf<32> stamp;
	TRAPD(e2, now.FormatL(stamp, _L("%H:%T:%S ")));
	(void)e2;
	TBuf8<256> line;
	line.Copy(stamp);
	TInt room = line.MaxLength() - line.Length() - 2;
	TBuf8<256> text;
	text.Copy(PaLeft(aText, room));
	line.Append(text);
	line.Append(_L8("\r\n"));
	f.Write(size, line);
	f.Close();
	}

// ---- settings -------------------------------------------------------------

void CPaAppUi::LoadSettings()
	{
	// (0.07) the numbers zeroed, not the skin's name: Mem::FillZ over the
	// whole record set iSkin's maximum length to 0, so the skin chosen was
	// shown but never kept (Coda again at the next start)
	Mem::FillZ(&iSet, _FOFF(TPaSettings, iSkin));
	iSet.iSkin.Zero();
	iSet.iVersion = 1;
	iSet.iVolume = 80;
	iSet.iDouble = 1;
	// (0.14) on a screen of 240 lines (the Series 5mx) the player at double
	// size fills it: the playlist starts hidden (List shows it over the player)
	iSet.iPlaylist = iEikonEnv->ScreenDevice()->SizeInPixels().iHeight >= 400 ? 1 : 0;
	iSet.iKeys = 1;
	iSet.iMainX = iSet.iMainY = iSet.iListX = iSet.iListY = -1;
	RFile f;
	if (f.Open(iCoeEnv->FsSession(), KPaIni, EFileRead) != KErrNone)
		return;
	TPaSettings s;
	TPckg<TPaSettings> p(s);
	// (a damaged file's values are not taken: a text longer than its room
	// or a choice that is not in its list panics later)
	// (a file from 0.06 or before has the skin's maximum length 0 and no
	// skin: its numbers are taken)
	// (0.08) and the skin's descriptor type (the top 4 bits of its first
	// word) must be a TBuf's: with another type Copy() reads from wherever
	// the type says the text is (pa_tbuf_ok, tested on the PC)
	if (f.Read(p) == KErrNone && p.Length() == sizeof(s) && s.iVersion == 1 &&
		pa_tbuf_ok((const unsigned*)&s.iSkin, (const unsigned*)&iSet.iSkin) &&
		s.iVisMode >= 0 && s.iVisMode <= 2)
		{
		Mem::Copy(&iSet, &s, _FOFF(TPaSettings, iSkin));
		iSet.iSkin.Copy(s.iSkin);
		}
	f.Close();
	}

void CPaAppUi::SaveSettings()
	{
	// written beside it (PsiAmp.ini~), then put in its place: a full disk
	// or a reset part way leaves the last settings as they were
	TInt err = PsiSafeWrite(iCoeEnv->FsSession(), KPaIni, TPckgC<TPaSettings>(iSet));
	if (err != KErrNone && err != iSaveErr)
		{
		TBuf<48> m;
		m.Format(_L("settings not saved (%d)"), err);
		Log(m);
		}
	iSaveErr = err;
	}

// ---- the playlist ---------------------------------------------------------

TBool CPaAppUi::IsAudio(const TDesC& aName)
	{
	TParsePtrC p(aName);
	TPtrC x = p.Ext();
	return !x.CompareF(_L(".mp3")) || !x.CompareF(_L(".wav"));
	}

TBool CPaAppUi::IsList(const TDesC& aName)
	{
	TParsePtrC p(aName);
	return !p.Ext().CompareF(_L(".m3u"));
	}

void CPaAppUi::EntryName(TInt aIndex, TDes& aName) const
	{
	aName.Zero();
	if (aIndex < 0 || aIndex >= iList->Count())
		return;
	TPtrC t = (*iTitles)[aIndex];
	if (t.Length())
		{
		aName = PaLeft(t, aName.MaxLength());
		return;
		}
	TParsePtrC p((*iList)[aIndex]);
	aName = PaLeft(p.Name(), aName.MaxLength());
	}

void CPaAppUi::AddFileL(const TDesC& aName)
	{
	// (0.07) only a whole name with its disk and folder: the list's names
	// are parsed (TParsePtrC) to show and play them, and one that does not
	// parse panicked PsiAmp (FSCLIENT 24), from a playlist line such as
	// "D:Music\a.mp3"
	TParse p;
	if (p.Set(aName, NULL, NULL) != KErrNone || !p.DrivePresent() || aName.Length() < 3 || aName[2] != '\\')
		return;
	iList->AppendL(aName);
	iTitles->AppendL(KNullDesC);
	}

// the sound files in a folder, by name
void CPaAppUi::AddFolderL(const TDesC& aFolder)
	{
	CDir* dir = NULL;
	TFileName spec(aFolder);
	if (spec.Length() && spec[spec.Length() - 1] != '\\')
		spec.Append('\\');
	TFileName folder(spec);
	spec.Append('*');
	User::LeaveIfError(iCoeEnv->FsSession().GetDir(spec, KEntryAttNormal, ESortByName, dir));
	CleanupStack::PushL(dir);
	TInt added = 0;
	for (TInt i = 0; i < dir->Count(); i++)
		{
		const TEntry& e = (*dir)[i];
		if (e.IsDir() || !IsAudio(e.iName))
			continue;
		// (0.07) a name too long for the folder's (up to 256 letters in
		// all) is left out: it overflowed the name (USER 11)
		if (folder.Length() + e.iName.Length() > folder.MaxLength())
			continue;
		TFileName f(folder);
		f.Append(e.iName);
		AddFileL(f);
		added++;
		}
	CleanupStack::PopAndDestroy();
	TBuf<40> m;
	if (added == 1)
		m = _L("1 file added");
	else if (added)
		m.Format(_L("%d files added"), added);
	else
		m = _L("No MP3 or WAV files in this folder");
	iEikonEnv->InfoMsg(m);
	}

// (0.07) read a piece at a time, so a playlist of any length is read: it
// was refused over 256 KB, which PsiAmp itself could write (read as empty,
// then saved over)
void CPaAppUi::LoadListL(const TDesC& aM3u, TBool aAppend)
	{
	RFile f;
	User::LeaveIfError(f.Open(iCoeEnv->FsSession(), aM3u, EFileRead | EFileShareReadersOnly));
	CleanupClosePushL(f);
	const TInt KPiece = 4096;
	HBufC8* buf = HBufC8::NewLC(KPiece);
	TPtr8 p = buf->Des();
	if (!aAppend)
		{
		iList->Reset();
		iTitles->Reset();
		iCurrent = 0;
		}
	TFileName base(aM3u);
	TInt keep = 0;                               // the start of a line carried from the last piece
	TBool skip = EFalse;                         // in a line longer than a piece: to its end
	TBool first = ETrue;
	for (;;)
		{
		TPtr8 more((TUint8*)p.Ptr() + keep, 0, KPiece - keep);
		User::LeaveIfError(f.Read(more));
		TBool eof = more.Length() < KPiece - keep;
		p.SetLength(keep + more.Length());
		if (first && p.Length() >= 3 && p[0] == 0xef && p[1] == 0xbb && p[2] == 0xbf)
			{
			// (a UTF-8 mark at the start)
			p.Delete(0, 3);
			}
		first = EFalse;
		TInt at = 0;
		for (;;)
			{
			TInt end = at;
			while (end < p.Length() && p[end] != '\n' && p[end] != '\r')
				end++;
			if (end >= p.Length() && !eof)
				break;                           // (the rest with the next piece)
			if (!skip)
				ListLineL(p.Mid(at, end - at), base);
			skip = EFalse;
			at = end + 1;
			if (at >= p.Length())
				break;
			}
		if (eof)
			break;
		keep = at < p.Length() ? p.Length() - at : 0;
		if (keep >= KPiece)
			{
			// no line's end in a whole piece: not a name; to its end
			skip = ETrue;
			keep = 0;
			}
		else if (keep)
			Mem::Copy((TUint8*)p.Ptr(), p.Ptr() + at, keep);
		}
	CleanupStack::PopAndDestroy(2);
	}

// one line of a playlist: a file's name (relative to the list's folder if
// it has no disk), a comment or nothing
void CPaAppUi::ListLineL(TPtrC8 aLine, const TDesC& aM3u)
	{
	TPtrC8 line(aLine);
	// (spaces round the name)
	while (line.Length() && (line[0] == ' ' || line[0] == '\t'))
		line.Set(line.Mid(1));
	while (line.Length() && (line[line.Length() - 1] == ' ' || line[line.Length() - 1] == '\t'))
		line.Set(line.Left(line.Length() - 1));
	if (!line.Length() || line[0] == '#' || line.Length() > 200)
		return;
	TParsePtrC base(aM3u);
	TFileName name;
	name.Copy(line);
	for (TInt i = 0; i < name.Length(); i++)
		if (name[i] == '/')
			name[i] = '\\';
	if (!(name.Length() > 2 && name[1] == ':'))
		{
		// relative to the list's folder
		TFileName full(base.DriveAndPath());
		if (name.Length() && name[0] == '\\')
			full = base.Drive();
		if (full.Length() + name.Length() > full.MaxLength())
			return;                              // (too long to be a file's name)
		full.Append(name);
		name = full;
		}
	AddFileL(name);
	}

void CPaAppUi::SaveListL(const TDesC& aM3u)
	{
	RFs& fs = iCoeEnv->FsSession();
	TParsePtrC p(aM3u);
	fs.MkDirAll(p.DriveAndPath());
	// written beside it and put in its place when whole, so a full disk
	// does not leave half a playlist
	TFileName tmp(aM3u);
	if (tmp.Length() + 4 > tmp.MaxLength())
		User::Leave(KErrBadName);
	tmp.Append(_L(".tmp"));
	RFile f;
	User::LeaveIfError(f.Replace(fs, tmp, EFileWrite));
	CleanupClosePushL(f);
	TRAPD(err, WriteListL(f));
	CleanupStack::PopAndDestroy();
	if (err == KErrNone)
		err = fs.Replace(tmp, aM3u);
	if (err != KErrNone)
		{
		fs.Delete(tmp);
		User::Leave(err);
		}
	}

// (0.10) written 4 KB at a time: it was one write a line, thousands for a
// long list, as PsiAmp closed
void CPaAppUi::WriteListL(RFile& aFile)
	{
	RFile& f = aFile;
	HBufC8* buf = HBufC8::NewLC(4096);
	TPtr8 b = buf->Des();
	b.Copy(_L8("#EXTM3U\r\n"));
	for (TInt i = 0; i < iList->Count(); i++)
		{
		TBuf8<260> line;
		line.Copy((*iList)[i]);
		line.Append(_L8("\r\n"));
		if (b.Length() + line.Length() > b.MaxLength())
			{
			User::LeaveIfError(f.Write(b));
			b.Zero();
			}
		b.Append(line);
		}
	if (b.Length())
		User::LeaveIfError(f.Write(b));
	CleanupStack::PopAndDestroy();
	User::LeaveIfError(f.Flush());
	}

// a tapped file: an .m3u becomes the playlist; a skin (.wsz) is put on; a
// sound file is played, alone
void CPaAppUi::OpenFileL(const TDesC& aFileName)
	{
	TParsePtrC px(aFileName);
	if (!px.Ext().CompareF(_L(".wsz")))
		{
		SetSkinL(aFileName, ETrue);
		ShowL();
		return;
		}
	if (IsList(aFileName))
		{
		TRAPD(err, LoadListL(aFileName, EFalse));
		if (err != KErrNone)
			{
			// (0.08) the part read is shown, but the selection is put in
			// it (a later Del used the old list's place: E32USER-CBase 21)
			// and it is not saved over the playlist kept on the disk
			iListOk = EFalse;
			SetSelected(0);
			ComposeList();
			iEikonEnv->InfoMsg(_L("Cannot read this playlist"));
			return;
			}
		}
	else
		{
		iList->Reset();
		iTitles->Reset();
		iCurrent = 0;
		AddFileL(aFileName);
		}
	iListOk = ETrue;                             // (a new list: saved at the end)
	SetSelected(0);
	if (iList->Count())
		PlayIndexL(0);
	ShowL();
	}

// (0.07) a name the file dialog can start from: whole, with its disk and
// folder ("D:\Music\a.mp3", "D:\"), on a disk that is there. EIKON's dialog
// panicked (USER 22) on one without a disk, such as the EPOC skin's
// setting "*EPOC"
TBool CPaAppUi::StartsWell(const TDesC& aName)
	{
	TParse p;
	if (p.Set(aName, NULL, NULL) != KErrNone || !p.DrivePresent() || !p.PathPresent())
		return EFalse;
	TInt drive;
	TVolumeInfo v;
	return RFs::CharToDrive(aName[0], drive) == KErrNone && iCoeEnv->FsSession().Volume(v, drive) == KErrNone;
	}

TBool CPaAppUi::AskFileL(TFileName& aName, TInt aTitle)
	{
	// (0.07) every caller: a start that will not do is the playing file's,
	// else C:\Documents
	// (0.07) and not the ROM's Z: (the first start's sample is there): D:\
	// if there is a card, else C:\Documents
	if (!StartsWell(aName))
		{
		if (iList->Count() && iCurrent >= 0 && iCurrent < iList->Count() && StartsWell((*iList)[iCurrent]))
			aName = (*iList)[iCurrent];
		else
			aName.Zero();
		}
	// (0.09) the card's Documents folder, not its top (where the netBook's
	// own files are), else the Internal disk's
	if (!aName.Length() || aName[0] == 'Z' || aName[0] == 'z')
		{
		TEntry docs;
		if (StartsWell(_L("D:\\")) && iCoeEnv->FsSession().Entry(_L("D:\\Documents"), docs) == KErrNone && docs.IsDir())
			aName = _L("D:\\Documents\\");
		else
			aName = StartsWell(_L("D:\\")) ? _L("D:\\") : _L("C:\\Documents\\");
		}
	CEikFileOpenDialog* d = new(ELeave) CEikFileOpenDialog(&aName, aTitle);
	return d->ExecuteLD(R_EIK_DIALOG_FILE_OPEN);
	}

// ---- playing --------------------------------------------------------------

void CPaAppUi::PlayIndexL(TInt aIndex, TInt aStartMs)
	{
	TInt n = iList->Count();
	if (n == 0)
		{
		iEikonEnv->InfoMsg(_L("No files. Ctrl+O opens one"));
		return;
		}
	// a file that does not open: the next (each tried once)
	// (0.08) only the first that does not open is said and logged, then a
	// count: a playlist of missing files gave a message and a log write
	// for every one. And at most KPaMaxTries in a row are tried: each try
	// opens a file on the card, so a long playlist of missing files held
	// PsiAmp (and its keys) for minutes. Play goes on from the next one.
	const TInt KPaMaxTries = 100;
	TInt failed = 0;
	for (TInt tries = 0; tries < n && tries < KPaMaxTries; tries++)
		{
		if (aIndex < 0 || aIndex >= n)
			aIndex = 0;
		iCurrent = aIndex;
		TInt err = iEngine->Open((*iList)[aIndex], aStartMs);
		if (err == KErrNone)
			{
			TBuf<200> m;
			TBuf<128> t(iEngine->Title());
			m.Format(_L("play \"%S\": %d kbps, %d kHz, %d ch, %d ms"), &t, iEngine->Kbps(), iEngine->Khz(), iEngine->Channels(), iEngine->DurationMs());
			Log(m);
			if (failed > 1)
				{
				m.Format(_L("%d files before it did not open"), failed);
				Log(m);
				}
			iTitles->Delete(aIndex);
			iTitles->InsertL(aIndex, iEngine->Title());
			MarkPlayed(aIndex);
			iEngine->Play();
			SetSelected(aIndex);
			Compose(ETrue);
			StartTicks();
			return;
			}
		if (failed++)
			{
			aIndex++;
			aStartMs = 0;
			if (aIndex >= n && !iSet.iRepeat)
				break;
			continue;
			}
		TBuf<128> m;
		TParsePtrC p((*iList)[aIndex]);
		TPtrC nm = PaLeft(p.NameAndExt(), 60);
		if (err == KErrNotFound || err == KErrPathNotFound)
			m.Format(_L("\"%S\" not found"), &nm);
		else if (err == KErrNotSupported || err == KErrCorrupt)
			m.Format(_L("\"%S\" is not a file PsiAmp can play"), &nm);
		else
			{
			m.Format(_L("Cannot open \"%S\""), &nm);
			PsiErrTail(m, err);             // (0.12: nothing after the name when the reason is not known)
			}
		iEikonEnv->InfoMsg(m);
		TBuf<16> num;
		num.Format(_L(" (%d)"), err);           // (the number in the log only)
		if (m.Length() + num.Length() <= m.MaxLength())
			m.Append(num);
		Log(m);
		aIndex++;
		aStartMs = 0;
		if (aIndex >= n && !iSet.iRepeat)
			break;
		}
	if (failed > 1)
		{
		TBuf<64> m;
		if (failed >= KPaMaxTries && failed < n)
			m.Format(_L("%d files in a row did not open - stopped"), failed);
		else
			m.Format(_L("%d files did not open"), failed);
		iEikonEnv->InfoMsg(m);
		Log(m);
		}
	if (failed >= KPaMaxTries && failed < n && aIndex < n)
		iCurrent = aIndex;                       // (the first not tried: Play goes on from it)
	if (n)
		SetSelected(iCurrent);
	iEngine->Close();
	Compose(ETrue);
	}

void CPaAppUi::NextL(TBool aUser)
	{
	TInt n = iList->Count();
	if (n == 0)
		return;
	TInt next;
	if (iSet.iShuffle && n > 1)
		{
		// each file once, in a random order: with Repeat off it stops when
		// all have played (it went on for ever); Repeat, or Next pressed,
		// starts a new round
		TInt left = Unplayed();
		if (left == 0)
			{
			if (!iSet.iRepeat && !aUser)
				{
				iEngine->Stop();
				ForgetPlayed();                  // (Play again: a new round)
				Compose(ETrue);
				ComposeList();
				return;
				}
			ForgetPlayed();
			MarkPlayed(iCurrent);
			left = n - 1;
			}
		TInt k = (TInt)(((TUint)Math::Rand(iSeed)) % (TUint)left);
		next = -1;
		for (TInt i = 0; i < n && next < 0; i++)
			if (i != iCurrent && !Played(i) && k-- == 0)
				next = i;
		if (next < 0)
			next = (iCurrent + 1) % n;
		}
	else
		next = iCurrent + 1;
	if (next >= n)
		{
		if (!iSet.iRepeat && !aUser)
			{
			// the end of the list: stopped, at its start
			iEngine->Stop();
			Compose(ETrue);
			ComposeList();
			return;
			}
		next = 0;
		}
	PlayIndexL(next);
	}

// Shuffle's round: a byte a file, 1 once played. A list of another length
// (files added or taken off) is a new round
void CPaAppUi::MarkPlayed(TInt aIndex)
	{
	TInt n = iList->Count();
	if (aIndex < 0 || aIndex >= n)
		return;
	if (!iPlayed || iPlayed->Length() != n)
		{
		delete iPlayed;
		iPlayed = HBufC8::New(n);
		if (!iPlayed)
			return;                              // (no memory: no round; Unplayed says none are left)
		iPlayed->Des().FillZ(n);
		}
	iPlayed->Des()[aIndex] = 1;
	}

void CPaAppUi::ForgetPlayed()
	{
	delete iPlayed;
	iPlayed = NULL;
	}

TBool CPaAppUi::Played(TInt aIndex) const
	{
	return iPlayed && iPlayed->Length() == iList->Count() && (*iPlayed)[aIndex] != 0;
	}

// the files not played in this round, the one playing apart
TInt CPaAppUi::Unplayed() const
	{
	TInt n = iList->Count();
	if (!iPlayed || iPlayed->Length() != n)
		return n - 1;                            // (a new round: all but the one playing)
	TInt left = 0;
	for (TInt i = 0; i < n; i++)
		if (i != iCurrent && !(*iPlayed)[i])
			left++;
	return left;
	}

void CPaAppUi::PrevL()
	{
	TInt n = iList->Count();
	if (n == 0)
		return;
	// (more than 3 s in: the start of this track, as the players do)
	if (iEngine->IsOpen() && iEngine->PositionMs() > 3000)
		{
		iEngine->SeekMs(0);
		if (iEngine->State() != CPaEngine::EPlaying)
			iEngine->Play();
		return;
		}
	PlayIndexL(iCurrent > 0 ? iCurrent - 1 : n - 1);
	}

// a second play/pause within 0.4 s is not meant (nobody toggles that fast;
// the emulator sometimes delivers a key twice)
TBool CPaAppUi::TooSoon()
	{
	// (0.19) in ticks (1/64 s), as unsigned: after the clock is set back the
	// difference is large, not negative, and Pause is not refused
	TUint now = User::TickCount();
	TBool soon = now - iLastToggle < 26;
	if (!soon)
		iLastToggle = now;
	return soon;
	}

void CPaAppUi::PlayPauseL()
	{
	if (TooSoon())
		return;
	if (iEngine->State() == CPaEngine::EPlaying)
		iEngine->Pause();
	else if (iEngine->IsOpen())
		{
		iEngine->Play();
		StartTicks();
		}
	else
		PlayIndexL(iCurrent);
	}

void CPaAppUi::SetVolume(TInt aPercent)
	{
	iSet.iVolume = aPercent < 0 ? 0 : aPercent > 100 ? 100 : aPercent;
	iEngine->SetVolume(iSet.iVolume);
	}

// ---- MPaEngineObserver ----------------------------------------------------

void CPaAppUi::EngineChanged()
	{
	MemBusy();
	if (iTicker)
		StartTicks();
	if (iMain)
		Compose(ETrue);
	if (iListWin)
		ComposeList();
	}

void CPaAppUi::EngineTrackEnded()
	{
	TRAPD(err, NextL(EFalse));
	(void)err;
	}

void CPaAppUi::EngineMessage(const TDesC& aText)
	{
	iEikonEnv->InfoMsg(aText);
	Log(aText);
	}

// ---- the windows ----------------------------------------------------------

// (0.17) one place for what is seen: the bar when PsiAmp is over another
// program on the Series 5mx; else its layout there; else the player and,
// unless it is kept on top, the playlist (as before)
void CPaAppUi::ApplyViews()
	{
	TBool bar = BarShown();
	TBool wide = Wide();
	TBool classic = !bar && !wide && !iAway;
	if (iBar)
		{
		iBar->MakeVisible(bar);
		iWide->MakeVisible(wide && !bar);
		}
	iMain->MakeVisible(classic);
	iListWin->MakeVisible(classic && iSet.iPlaylist != 0 && !iPinned);
	}

void CPaAppUi::LayoutWindowsL()
	{
	if (Wide())
		{
		ApplyViews();
		iWide->Repaint();
		return;
		}
	iMain->LayoutL();
	iListWin->LayoutL();
	TSize scr = iEikonEnv->ScreenDevice()->SizeInPixels();
	TSize ms = iMain->Size(), ls = iListWin->Size();
	TPoint m(iSet.iMainX, iSet.iMainY), l(iSet.iListX, iSet.iListY);
	if (m.iX < 0 || m.iY < 0 || m.iX + ms.iWidth > scr.iWidth || m.iY + ms.iHeight > scr.iHeight)
		{
		// the standard places: the two together, in the middle, the list under the player
		TInt total = ms.iHeight + (iSet.iPlaylist ? ls.iHeight : 0);
		m.SetXY((scr.iWidth - ms.iWidth) / 2, Max(0, (scr.iHeight - total) / 2));
		l.SetXY(m.iX, m.iY + ms.iHeight);
		}
	if (l.iX < 0 || l.iY < 0 || l.iX + ls.iWidth > scr.iWidth || l.iY + ls.iHeight > scr.iHeight)
		l.SetXY(m.iX, Min(m.iY + ms.iHeight, scr.iHeight - ls.iHeight));
	iMain->SetPosition(m);
	iListWin->SetPosition(l);
	iSet.iMainX = m.iX; iSet.iMainY = m.iY;
	iSet.iListX = l.iX; iSet.iListY = l.iY;
	ApplyViews();
	iMain->DrawNow();
	if (iSet.iPlaylist)
		iListWin->DrawNow();
	}

// (0.17) the player in use brought up to date: aAll after a change of track,
// state or skin (the classic window composes itself whole; the others draw
// only what differs)
void CPaAppUi::Compose(TBool aAll)
	{
	if (!iMain)
		return;
	if (BarShown())
		iBar->Update();
	else if (Wide())
		iWide->Update();
	else
		iMain->Compose(aAll);
	}

void CPaAppUi::ComposeList()
	{
	if (!iListWin)
		return;
	iListVersion++;
	if (BarShown())
		return;
	if (Wide())
		iWide->Update();
	else
		iListWin->Compose();
	}

void CPaAppUi::SetSelected(TInt aIndex)
	{
	TInt n = Count();
	if (aIndex >= n) aIndex = n - 1;
	if (aIndex < 0) aIndex = 0;
	iSel = aIndex;
	if (!iListWin)
		return;
	if (iWide)
		iWide->ShowSelected();
	if (!Wide())
		iListWin->ShowCurrent();
	ComposeList();
	}

// a window dragged by its title bar; the playlist goes with the player when
// it is docked under it
void CPaAppUi::MoveWindows(CCoeControl* aWin, const TPoint& aBy)
	{
	TSize scr = iEikonEnv->ScreenDevice()->SizeInPixels();
	TPoint mp = iMain->Position(), lp = iListWin->Position();
	TBool docked = lp.iX == mp.iX && lp.iY == mp.iY + iMain->Size().iHeight;
	TPoint to = aWin->Position() + aBy;
	TSize sz = aWin->Size();
	if (to.iX < -sz.iWidth + 40) to.iX = -sz.iWidth + 40;
	if (to.iX > scr.iWidth - 40) to.iX = scr.iWidth - 40;
	if (to.iY < 0) to.iY = 0;
	if (to.iY > scr.iHeight - 20) to.iY = scr.iHeight - 20;
	TPoint by = to - aWin->Position();
	aWin->SetPosition(to);
	if (aWin == iMain && docked)
		iListWin->SetPosition(lp + by);
	else if (aWin == iListWin)
		{
		// snaps under the player when near it
		TPoint want(mp.iX, mp.iY + iMain->Size().iHeight);
		TPoint d = to - want;
		if (d.iX > -10 && d.iX < 10 && d.iY > -10 && d.iY < 10)
			iListWin->SetPosition(want);
		}
	iSet.iMainX = iMain->Position().iX; iSet.iMainY = iMain->Position().iY;
	iSet.iListX = iListWin->Position().iX; iSet.iListY = iListWin->Position().iY;
	}

void CPaAppUi::ShowMenuL()
	{
	if (MenuBar())
		MenuBar()->TryDisplayMenuBarL();
	}

void CPaAppUi::PopupL(TInt aResource, const TPoint& aScreenPos)
	{
	LaunchPopupMenuL(aResource, aScreenPos, EPopupTargetBottomLeft);
	}

// the playlist's keys: Up, Down, a page, the ends, Enter and Del
TKeyResponse CPaAppUi::HandleListKeyL(const TKeyEvent& aKeyEvent)
	{
	TInt n = Count();
	TInt rows = Wide() ? iWide->Rows() : iListWin->Rows();
	switch (aKeyEvent.iCode)
		{
	case EKeyUpArrow: SetSelected(iSel - 1); return EKeyWasConsumed;
	case EKeyDownArrow: SetSelected(iSel + 1); return EKeyWasConsumed;
	case EKeyPageUp: SetSelected(iSel - rows); return EKeyWasConsumed;
	case EKeyPageDown: SetSelected(iSel + rows); return EKeyWasConsumed;
	case EKeyHome: SetSelected(0); return EKeyWasConsumed;
	case EKeyEnd: SetSelected(n - 1); return EKeyWasConsumed;
	case EKeyEnter:
		if (n)
			PlayIndexL(iSel);
		return EKeyWasConsumed;
	case EKeyBackspace:
	case EKeyDelete:
		HandleCommandL(EPaCmdRemove);
		return EKeyWasConsumed;
		}
	return EKeyWasNotConsumed;
	}

// the player's keys, whichever layout is in use
TKeyResponse CPaAppUi::PlayerKeyL(const TKeyEvent& aKeyEvent, TEventCode aType)
	{
	if (aType != EEventKey)
		return EKeyWasNotConsumed;
	TUint code = aKeyEvent.iCode;
	TUint mods = aKeyEvent.iModifiers;
	TBool ctrl = (mods & EModifierCtrl) != 0;
	CPaEngine& e = *iEngine;
	// a key held down repeats only where that makes sense (moving, the
	// volume, the playlist's arrows): not the ones that switch something
	if (aKeyEvent.iRepeats && code != EKeyLeftArrow && code != EKeyRightArrow && code != EKeyUpArrow &&
		code != EKeyDownArrow && code != EKeyPageUp && code != EKeyPageDown && code != '+' && code != '=' && code != '-')
		return EKeyWasConsumed;
	switch (code)
		{
	case EKeyEscape:
		HideL();
		return EKeyWasConsumed;
	case ' ':
		PlayPauseL();
		return EKeyWasConsumed;
	case EKeyLeftArrow:
		if (ctrl)
			HandleCommandL(EPaCmdPrev);
		else if (e.IsOpen())
			e.SeekMs(e.PositionMs() - 5000);
		Compose(EFalse);
		return EKeyWasConsumed;
	case EKeyRightArrow:
		if (ctrl)
			HandleCommandL(EPaCmdNext);
		else if (e.IsOpen())
			e.SeekMs(e.PositionMs() + 5000);
		Compose(EFalse);
		return EKeyWasConsumed;
	case EKeyUpArrow:
	case EKeyDownArrow:
	case EKeyPageUp:
	case EKeyPageDown:
	case EKeyHome:
	case EKeyEnd:
	case EKeyEnter:
	case EKeyBackspace:
	case EKeyDelete:
		if ((Wide() || iSet.iPlaylist) && !ctrl)
			return HandleListKeyL(aKeyEvent);
		if (code == EKeyUpArrow || code == EKeyDownArrow)
			{
			SetVolume(iSet.iVolume + (code == EKeyUpArrow ? 5 : -5));
			Compose(EFalse);
			return EKeyWasConsumed;
			}
		if (code == EKeyEnter)
			{
			HandleCommandL(EPaCmdPlay);
			return EKeyWasConsumed;
			}
		return EKeyWasNotConsumed;
	case '+':
	case '=':
		SetVolume(iSet.iVolume + 5);
		Compose(EFalse);
		return EKeyWasConsumed;
	case '-':
		SetVolume(iSet.iVolume - 5);
		Compose(EFalse);
		return EKeyWasConsumed;
		}
	if (ctrl)
		return EKeyWasNotConsumed;
	// the classic players' keys
	switch (code >= 'A' && code <= 'Z' ? code + 32 : code)
		{
	case 'z': HandleCommandL(EPaCmdPrev); return EKeyWasConsumed;
	case 'x': HandleCommandL(EPaCmdPlay); return EKeyWasConsumed;
	case 'c': HandleCommandL(EPaCmdPause); return EKeyWasConsumed;
	case 'v': HandleCommandL(EPaCmdStop); return EKeyWasConsumed;
	case 'b': HandleCommandL(EPaCmdNext); return EKeyWasConsumed;
	case 's': HandleCommandL(EPaCmdShuffle); return EKeyWasConsumed;
	case 'r': HandleCommandL(EPaCmdRepeat); return EKeyWasConsumed;
	case 'l': HandleCommandL(EPaCmdOpenFile); return EKeyWasConsumed;
	case 'j': HandleCommandL(EPaCmdGoTo); return EKeyWasConsumed;
	case 'k': NextSkinL(); return EKeyWasConsumed;
	case 'w':
		if (!iSmall)
			break;
		HandleCommandL(EPaCmdBar);               // (0.17) the bar, as the players' Ctrl+W
		return EKeyWasConsumed;
		}
	return EKeyWasNotConsumed;
	}

// K in the player: the next skin (Coda, EPOC, then those found), named.
// (0.17) On the Series 5mx: Light, Dark, Classic, then those found
void CPaAppUi::NextSkinL()
	{
	FindSkinsL();
	TInt own = iSmall ? 3 : 2;                       // the skins of PsiAmp's own
	TInt at = 0;
	if (iSmall && iSet.iSkin == KPaDarkSetting)
		at = 1;
	else if (iSmall && iSet.iSkin == KPaClassicSetting)
		at = 2;
	else if (!iSmall && iSet.iSkin == KPaEpocSetting)
		at = 1;
	else
		for (TInt k = 0; k < iSkins->Count(); k++)
			if (!(*iSkins)[k].CompareF(iSet.iSkin))
				at = k + own;
	at = (at + 1) % (iSkins->Count() + own);
	TBuf<64> name;
	if (at == 0)
		{
		SetSkinL(KNullDesC, ETrue);
		name = iSmall ? _L("Light") : _L("Coda");
		}
	else if (at == 1)
		{
		SetSkinL(iSmall ? TPtrC(KPaDarkSetting) : TPtrC(KPaEpocSetting), ETrue);
		name = iSmall ? _L("Dark") : _L("EPOC");
		}
	else if (at < own)
		{
		SetSkinL(KPaClassicSetting, ETrue);
		name = _L("Classic");
		}
	else
		{
		TFileName f((*iSkins)[at - own]);
		SetSkinL(f, ETrue);
		TParsePtrC p(f);
		name = PaLeft(p.Name(), 50);
		}
	TBuf<80> m;
	m.Format(_L("Skin: %S"), &name);
	iEikonEnv->InfoMsg(m);
	SaveSettings();
	}

void CPaAppUi::ToggleVisL()
	{
	if (iSet.iVisMode != 2 && (iSet.iVisMode + 1) % 3 == 2)
		iSet.iSpare[KPaSpareVisKind] = iSet.iVisMode;     // (0.09: kept for View > Show visualiser)
	iSet.iVisMode = (iSet.iVisMode + 1) % 3;
	Compose(EFalse);
	}

// ---- in front, put away, kept on top ----------------------------------------

void CPaAppUi::SetOnTop(TBool aOn)
	{
	RWindowGroup& wg = iCoeEnv->RootWin();
	if (aOn == iPinned)
		return;
	// (0.17) on the Series 5mx, over another program is the slim bar: the
	// player would cover the whole screen there
	if (aOn && !iSmall && !TakeBackL())
		return;
	iPinned = aOn;
	if (aOn)
		{
		if (iSmall)
			{
			iBar->Place();
			ApplyViews();
			iBar->Repaint();
			}
		// over every program, without taking the keys from the one in use.
		// (0.17) The bar only above the programs: at the front of everything
		// it covered the Extras bar when that was opened
		wg.EnableReceiptOfFocus(EFalse);
		wg.SetOrdinalPosition(0, iSmall ? ECoeWinPriorityMedium : ECoeWinPriorityAlwaysAtFront);
		ApplyViews();
		}
	else
		{
		wg.SetOrdinalPosition(wg.OrdinalPosition(), ECoeWinPriorityNormal);
		wg.EnableReceiptOfFocus(ETrue);
		ApplyViews();
		}
	}

// (0.17) the Series 5mx: PsiAmp as the slim bar along the bottom, over the
// program that was in use before it, which gets the keys
void CPaAppUi::ShowBarL()
	{
	if (!iSmall)
		return;
	iHidden = EFalse;
	SetOnTop(ETrue);
	// the classic skin's pictures are not needed by the bar
	LetGo();
	Compose(ETrue);
	StartTicks();
	}

void CPaAppUi::ShowL()
	{
	iHidden = EFalse;
	SetOnTop(EFalse);
	TApaTask me(iCoeEnv->WsSession());
	me.SetWgId(iCoeEnv->RootWin().Identifier());
	me.BringToForeground();
	}

// (0.07) put away until shown again: with Keep on top on, the player came
// back on top at once (the foreground event comes after SendToBackground
// has returned, when a flag set round it had been cleared)
void CPaAppUi::HideL()
	{
	iHidden = ETrue;
	if (BarShown())
		{
		// (0.17) the bar put away: to the back first, so the player does
		// not flash up over the program in use
		RWindowGroup& wg = iCoeEnv->RootWin();
		iPinned = EFalse;
		wg.SetOrdinalPosition(-1, ECoeWinPriorityNormal);
		wg.EnableReceiptOfFocus(ETrue);
		LetGo();
		ApplyViews();
		StartTicks();
		return;
		}
	SetOnTop(EFalse);
	TApaTask me(iCoeEnv->WsSession());
	me.SetWgId(iCoeEnv->RootWin().Identifier());
	me.SendToBackground();
	}

void CPaAppUi::HandleForegroundEventL(TBool aForeground)
	{
	iInFront = aForeground;
	// (0.06) not before ConstructL has finished: when it fails (not enough
	// memory for the windows) Eikon says so in a dialog, the program comes
	// to the front for it with iListWin or iTicker still NULL, and this was
	// KERN-EXEC 3 in place of "Not enough memory"
	if (!iReady)
		return;
	if (aForeground)
		{
		iHidden = EFalse;
		if (!TakeBackL())
			{
			// (no memory for the skin: said; back where it was)
			HideL();
			return;
			}
		}
	iMain->SetActive(aForeground);
	iListWin->SetActive(aForeground);
	if (aForeground)
		SetOnTop(EFalse);
	else if (iSet.iOnTop && !iHidden)
		SetOnTop(ETrue);
	if (!aForeground && (!iPinned || iSmall))
		LetGo();
	ApplyViews();
	Compose(ETrue);
	ComposeList();
	StartTicks();
	}

// (0.10) Short of memory (core/ssh/psimem.h): the program that watches the
// free memory asks. Behind another program, "sleep" and "sleepnow" let go
// of the skin and the windows' pictures (about 500 KB at double size) even
// when PsiAmp is kept on top (it shows again when it is next brought to
// the front); the music plays on. Stopped, the sound's buffers are already
// given back (CPaEngine::Stop). Every word gives back the heap's free end.
void CPaAppUi::ProcessMessageL(TUid aUid, const TDesC8& aParams)
	{
	if (aUid.iUid != KPsiMemMsgUid)
		{
		CEikAppUi::ProcessMessageL(aUid, aParams);
		return;
		}
	TBool sleepNow = aParams == KPsiMemSleepNow;
	if (iReady && !iInFront && (sleepNow || aParams == KPsiMemSleep))
		LetGo();                             // (kept on top: its windows are hidden, and come back with it)
	User::Heap().Compress();
	if (sleepNow)
		{
		TBuf<32> why;
		if (iInFront)
			why.Copy(_L("it is in use"));
		PsiMemAnswer(iCoeEnv->WsSession(), KUidPsiAmp.iUid, why.Length() ? KPsiMemCannot : KPsiMemSlept, why);
		}
	}

// (0.07) behind other programs and not on top, nothing is seen: the skin
// and the two windows' pictures (about 500 KB at double size) are let go,
// and read again when PsiAmp comes back
void CPaAppUi::LetGo()
	{
	// (0.17) Light and Dark have no pictures to let go, and the bar of
	// the Series 5mx needs none of the classic skin's
	if (iAway || !iSkin || Wide())
		return;
	CPaSkin* none = NULL;
	TRAPD(err, none = CPaSkin::NewL());
	if (err != KErrNone)
		return;
	delete iSkin;
	iSkin = none;
	iAway = ETrue;
	ApplyViews();
	iMain->LetGo();
	iListWin->LetGo();
	User::Heap().Compress();                     // (given back to the system, not kept in the heap)
	}

// the skin and the pictures again (ETrue), or not enough memory: said
TBool CPaAppUi::TakeBackL()
	{
	if (!iAway)
		return ETrue;
	TFileName chosen(iSet.iSkin);
	TRAPD(err, SetSkinL(chosen, EFalse));
	iSet.iSkin = chosen;                         // (kept, even if Coda had to do this time)
	if (err == KErrNone)
		{
		TRAP(err, { iMain->LayoutL(); iListWin->LayoutL(); });
		}
	if (err != KErrNone)
		{
		iMain->LetGo();
		iListWin->LetGo();
		iEikonEnv->InfoMsg(_L("Not enough memory to show PsiAmp"));
		return EFalse;
		}
	iAway = EFalse;
	ApplyViews();
	return ETrue;
	}

// (0.07) the display's tick only while something on it moves: 10 a second
// while playing, 2 while paused (the time blinks), none when stopped; and
// only while it can be seen. The keeper, while playing, keeps the machine
// on and stops for an alarm
void CPaAppUi::StartTicks()
	{
	iTicker->Cancel();
	CPaEngine::TState st = iEngine->State();
	// (0.17) the bar needs no pictures; on the Series 5mx the display moves
	// less often: 5 times a second, the bar 3 times
	if ((iInFront || iPinned) && (!iAway || BarShown()) && st != CPaEngine::EStopped)
		{
		TInt us = st != CPaEngine::EPlaying ? 500000 : BarShown() ? 330000 : iSmall ? 200000 : 100000;
		iTicker->Start(us, us, TCallBack(Tick, this));
		}
	if (st == CPaEngine::EPlaying)
		{
		if (!iKeeper->IsActive())
			iKeeper->Start(0, 2000000, TCallBack(Keep, this));
		}
	else
		iKeeper->Cancel();
	}

TInt CPaAppUi::Keep(TAny* aSelf)
	{
	((CPaAppUi*)aSelf)->DoKeep();
	return ETrue;
	}

void CPaAppUi::DoKeep()
	{
	if (iEngine->State() != CPaEngine::EPlaying)
		return;
	// (0.07) the machine stays on while it plays (it switched off after
	// the auto switch-off time in the middle of a track)
	UserHal::ResetAutoSwitchOffTimer();
	// (0.07) an alarm due: paused, so that the sound device is free for
	// it (each alarm once: played on again, it is not paused again)
	if (!iAlarmsOpen || iAlarms.AlarmSoundState() != EAlarmSoundOn)
		return;
	TAlarmInfo info;
	if (iAlarms.AlarmInfo(info, RAlarmServer::EInfoNext) != KErrNone || info.iAlarmId == KNullAlarmID)
		return;
	TTime now;
	now.HomeTime();
	TTimeIntervalSeconds left;
	if (info.iAlarmTime.SecondsFrom(now, left) != KErrNone || left.Int() > 3 || left.Int() < -2)
		return;
	if (info.iAlarmId == iAlarmPaused && info.iAlarmTime == iAlarmPausedAt)
		return;
	iAlarmPaused = info.iAlarmId;
	iAlarmPausedAt = info.iAlarmTime;
	Log(_L("an alarm due: paused"));
	iEngine->Pause();
	iEikonEnv->InfoMsg(_L("Paused for an alarm"));
	}

TInt CPaAppUi::Tick(TAny* aSelf)
	{
	((CPaAppUi*)aSelf)->DoTick();
	return ETrue;
	}

void CPaAppUi::DoTick()
	{
	if (BarShown())
		{
		iBar->Tick();
		return;
		}
	if (Wide())
		{
		iWide->Tick();
		return;
		}
	iMain->Compose(EFalse);
	// (the list's running time, once a second, while playing)
	if (iEngine->State() == CPaEngine::EPlaying && ++iTickCount % (iSmall ? 5 : 10) == 0 && iSet.iPlaylist && !iPinned)
		iListWin->Compose();
	}

// ---- the keys in other programs -------------------------------------------

void CPaAppUi::CaptureKeys()
	{
	ReleaseKeys();
	if (!iSet.iKeys)
		return;
	RWindowGroup& wg = iCoeEnv->RootWin();
	TInt bad = 0;
	for (TInt i = 0; i < 4; i++)
		{
		TInt32 a = wg.CaptureKeyUpAndDowns(KPaKeys[i].iScan, KPaKeyMask, KPaKeyMods);
		TInt32 b = wg.CaptureKey(KPaKeys[i].iCode, KPaKeyMask, KPaKeyMods);
		iCap[iCapCount++] = a;
		iCap[iCapCount++] = b;
		if (a <= 0 || b <= 0)
			bad++;
		}
	if (bad)
		{
		Log(_L("some of Ctrl+Fn+A, X, Z, B are taken by another program"));
		iEikonEnv->InfoMsg(_L("Some PsiAmp keys are in use by another program"));
		}
	}

void CPaAppUi::ReleaseKeys()
	{
	RWindowGroup& wg = iCoeEnv->RootWin();
	for (TInt i = 0; i < iCapCount; i++)
		{
		if (iCap[i] <= 0)
			continue;
		if (i % 2 == 0)
			wg.CancelCaptureKeyUpAndDowns(iCap[i]);
		else
			wg.CancelCaptureKey(iCap[i]);
		}
	iCapCount = 0;
	}

void CPaAppUi::HandleWsEventL(const TWsEvent& aEvent, CCoeControl* aDestination)
	{
	TInt type = aEvent.Type();
	if (iSet.iKeys && (type == EEventKey || type == EEventKeyDown || type == EEventKeyUp))
		{
		const TKeyEvent* k = aEvent.Key();
		if ((k->iModifiers & KPaKeyMask) == KPaKeyMods)
			{
			for (TInt i = 0; i < 4; i++)
				{
				TBool mine = type == EEventKey ? k->iCode == KPaKeys[i].iCode : (TUint)k->iScanCode == KPaKeys[i].iScan;
				if (!mine)
					continue;
				if (type == EEventKey && k->iRepeats)
					return;                      // (held down: once is enough)
				if (type == EEventKey)
					{
					switch (i)
						{
					case 0:
						if (iInFront)
							HideL();
						else
							ShowL();
						break;
					case 1: PlayPauseL(); break;
					case 2: PrevL(); break;
					case 3: NextL(ETrue); break;
						}
					if (i && !iInFront && !BarShown())
						{
						// what happened, over the program in use
						TBuf<140> m;
						if (iEngine->State() == CPaEngine::EPlaying)
							{
							TBuf<128> t(iEngine->Title());
							m.Format(_L("Playing %S"), &t);
							}
						else
							m = iEngine->State() == CPaEngine::EPaused ? _L("Paused") : _L("Stopped");
						iEikonEnv->InfoMsg(m);
						}
					}
				return;
				}
			}
		}
	CEikAppUi::HandleWsEventL(aEvent, aDestination);
	}

// ---- skins ----------------------------------------------------------------

void CPaAppUi::FindSkinsL()
	{
	iSkins->Reset();
	RFs& fs = iCoeEnv->FsSession();
	static const TText* const KDirs[] = { _S("C:\\System\\Apps\\PsiAmp\\Skins\\"), _S("D:\\System\\Apps\\PsiAmp\\Skins\\"), _S("C:\\Skins\\"), _S("D:\\Skins\\") };
	TInt most = iSmall ? KPaMaxSkinsSmall : KPaMaxSkins;
	for (TInt d = 0; d < 4 && iSkins->Count() < most; d++)
		{
		TPtrC dir(KDirs[d]);
		TFileName spec(dir);
		spec.Append(_L("*.wsz"));
		CDir* list = NULL;
		if (fs.GetDir(spec, KEntryAttNormal, ESortByName, list) != KErrNone)
			continue;
		for (TInt i = 0; i < list->Count() && iSkins->Count() < most; i++)
			{
			TFileName f(dir);
			f.Append((*list)[i].iName);
			iSkins->AppendL(f);
			}
		delete list;
		}
	}

// Coda, as it is beside the program (NULL if it cannot be read)
CPaSkin* CPaAppUi::LoadCodaL()
	{
	CPaSkin* coda = CPaSkin::NewL();
	TParsePtrC app(Application()->AppFullName());
	TFileName name(app.DriveAndPath());
	name.Append(KPaSkinName);
	TInt err = coda->Load(iCoeEnv->FsSession(), name, NULL);
	if (err != KErrNone)
		{
		TBuf<64> m;
		m.Format(_L("Coda skin not found (%d)"), err);
		Log(m);
		}
	return coda;
	}

// a skin: "" Coda, KPaEpocSetting EPOC, else a .wsz; Coda's parts fill in
// what it lacks. On failure the skin in use stays (Coda at start-up).
// (0.17) On the Series 5mx "" and EPOC are Light and KPaDarkSetting Dark,
// which have no pictures; KPaClassicSetting is Coda in the classic windows
void CPaAppUi::SetSkinL(const TDesC& aWsz, TBool aRedraw)
	{
	if (iSmall && (aWsz.Length() == 0 || aWsz == KPaEpocSetting || aWsz == KPaDarkSetting))
		{
		CPaSkin* none = CPaSkin::NewL();
		delete iSkin;
		iSkin = none;
		iSet.iSkin = aWsz;
		iAway = EFalse;
		if (iMain)
			{
			iMain->LetGo();
			iListWin->LetGo();
			}
		if (aRedraw)
			{
			LayoutWindowsL();
			SetSelected(iSel);
			SaveSettings();
			}
		return;
		}
	CPaSkin* coda = LoadCodaL();
	CPaSkin* chosen = coda;
	TBool classic = aWsz == KPaClassicSetting;
	if (aWsz.Length() && !classic)
		{
		CleanupStack::PushL(coda);
		CPaSkin* s = CPaSkin::NewL();
		CleanupStack::PushL(s);
		TBool epoc = aWsz == KPaEpocSetting;
		TFileName wsz(aWsz);
		if (epoc)
			{
			TParsePtrC app(Application()->AppFullName());
			wsz = app.DriveAndPath();
			wsz.Append(KPaEpocName);
			}
		if (aRedraw)
			iEikonEnv->BusyMsgL(_L("Opening skin\x85"), EHLeftVBottom, TTimeIntervalMicroSeconds32(300000));
		TInt err = s->Load(iCoeEnv->FsSession(), wsz, coda, epoc);
		if (aRedraw)
			iEikonEnv->BusyMsgCancel();
		CleanupStack::Pop(2);
		if (err != KErrNone)
			{
			delete s;
			if (aRedraw)
				{
				delete coda;
				iEikonEnv->InfoMsg(err == KErrNoMemory ? _L("Not enough memory for this skin") : _L("Not a skin PsiAmp can read"));
				return;
				}
			iSet.iSkin.Zero();               // (at start-up: Coda)
			}
		else
			{
			delete coda;
			chosen = s;
			}
		}
	delete iSkin;
	iSkin = chosen;
	if (chosen == coda && !(classic && iSmall))
		iSet.iSkin.Zero();
	else
		iSet.iSkin = PaLeft(aWsz, iSet.iSkin.MaxLength());
	if (iSmall && iSet.iSkin.Length() == 0)
		iSet.iSkin = KPaClassicSetting;          // (a .wsz not read at the start: the classic player)
	if (aRedraw)
		{
		iAway = EFalse;
		LayoutWindowsL();
		Compose(ETrue);
		SetSelected(iSel);
		SaveSettings();
		}
	}

// ---- menus and commands ---------------------------------------------------

void CPaAppUi::DynInitMenuPaneL(TInt aMenuId, CEikMenuPane* aPane)
	{
	switch (aMenuId)
		{
	case R_PA_VIEW_MENU:
		aPane->SetItemButtonState(EPaCmdPlaylist, iSet.iPlaylist || Wide() ? EEikMenuItemSymbolOn : EEikMenuItemSymbolIndeterminate);
		// (0.17) Show as bar on the Series 5mx only; its own layout has the
		// one size, and always the playlist
		if (!iSmall)
			aPane->DeleteMenuItem(EPaCmdBar);
		if (Wide())
			{
			aPane->SetItemDimmed(EPaCmdPlaylist, ETrue);
			aPane->DeleteMenuItem(EPaCmdDouble);
			}
		else
			aPane->SetItemButtonState(EPaCmdDouble, iSet.iDouble ? EEikMenuItemSymbolOn : EEikMenuItemSymbolIndeterminate);
		aPane->SetItemButtonState(EPaCmdVisualiser, iSet.iVisMode != 2 ? EEikMenuItemSymbolOn : EEikMenuItemSymbolIndeterminate);
		aPane->SetItemButtonState(EPaCmdOnTop, iSet.iOnTop ? EEikMenuItemSymbolOn : EEikMenuItemSymbolIndeterminate);
		break;
	case R_PA_PLAY_MENU:
	case R_PA_MISC_POPUP:
		aPane->SetItemButtonState(EPaCmdShuffle, iSet.iShuffle ? EEikMenuItemSymbolOn : EEikMenuItemSymbolIndeterminate);
		aPane->SetItemButtonState(EPaCmdRepeat, iSet.iRepeat ? EEikMenuItemSymbolOn : EEikMenuItemSymbolIndeterminate);
		break;
	case R_PA_SKIN_MENU:
		{
		// Coda, the skins found, then Other skin (the pane only adds at its end)
		FindSkinsL();
		CEikMenuPane::TItem::SData other = aPane->ItemData(EPaCmdSkinOther);
		aPane->DeleteMenuItem(EPaCmdSkinOther);
		TInt n = iSkins->Count();
		aPane->ItemData(EPaCmdSkinStandard).iFlags = EEikMenuItemRadioStart;
		if (iSmall)
			{
			// (0.17) Light, Dark and Classic in place of Coda and EPOC
			aPane->DeleteMenuItem(EPaCmdSkinEpoc);
			aPane->ItemData(EPaCmdSkinStandard).iText = _L("Light");
			for (TInt s = 0; s < 2; s++)
				{
				CEikMenuPane::TItem::SData d;
				d.iCommandId = s ? EPaCmdSkinClassic : EPaCmdSkinDark;
				d.iCascadeId = 0;
				d.iFlags = !s || n ? EEikMenuItemRadioMiddle : EEikMenuItemRadioEnd | EEikMenuItemSeparatorAfter;
				d.iText = s ? _L("Classic") : _L("Dark");
				d.iExtraText.Zero();
				aPane->AddMenuItemL(d);
				}
			}
		else
			aPane->ItemData(EPaCmdSkinEpoc).iFlags = n ? EEikMenuItemRadioMiddle : EEikMenuItemRadioEnd | EEikMenuItemSeparatorAfter;
		for (TInt i = 0; i < n; i++)
			{
			CEikMenuPane::TItem::SData d;
			d.iCommandId = EPaCmdSkin0 + i;
			d.iCascadeId = 0;
			d.iFlags = i == n - 1 ? EEikMenuItemRadioEnd | EEikMenuItemSeparatorAfter : EEikMenuItemRadioMiddle;
			TParsePtrC p((*iSkins)[i]);
			d.iText = PaLeft(p.Name(), 40);
			d.iExtraText.Zero();
			aPane->AddMenuItemL(d);
			}
		aPane->AddMenuItemL(other);
		TInt on = EPaCmdSkinStandard;
		if (iSmall && iSet.iSkin == KPaDarkSetting)
			on = EPaCmdSkinDark;
		else if (iSmall && iSet.iSkin == KPaClassicSetting)
			on = EPaCmdSkinClassic;
		else if (!iSmall && iSet.iSkin == KPaEpocSetting)
			on = EPaCmdSkinEpoc;
		for (TInt k = 0; k < n; k++)
			if (!(*iSkins)[k].CompareF(iSet.iSkin))
				on = EPaCmdSkin0 + k;
		aPane->SetItemButtonState(on, EEikMenuItemSymbolOn);
		break;
		}
	default:
		break;
		}
	}

// (0.10) while a command runs (a dialog up, a file being read) PsiAmp is
// busy for the memory watcher: it is not put to sleep or closed then
void CPaAppUi::HandleCommandL(TInt aCommand)
	{
	iCommands++;
	MemBusy();
	CleanupStack::PushL(TCleanupItem(CommandDone, this));
	DoCommandL(aCommand);
	CleanupStack::PopAndDestroy();
	}

void CPaAppUi::CommandDone(TAny* aSelf)
	{
	CPaAppUi* ui = (CPaAppUi*)aSelf;
	ui->iCommands--;
	ui->MemBusy();
	}

// (0.10) busy: a command running, or the music playing (closing PsiAmp
// would stop it)
void CPaAppUi::MemBusy()
	{
	TBool busy = iCommands > 0 || (iEngine && iEngine->State() == CPaEngine::EPlaying);
	if (busy != iMemBusy)
		{
		iMemBusy = busy;
		PsiMemBusy(iMemChunk, KUidPsiAmp.iUid, busy);
		}
	}

void CPaAppUi::DoCommandL(TInt aCommand)
	{
	switch (aCommand)
		{
	case EPaCmdOpenFile:
	case EPaCmdAddFile:
		{
		TFileName name;
		if (!AskFileL(name, aCommand == EPaCmdOpenFile ? R_PA_OPEN_TITLE : R_PA_ADD_TITLE))
			break;
		if (aCommand == EPaCmdOpenFile)
			OpenFileL(name);
		else
			{
			TInt before = iList->Count();
			if (IsList(name))
				LoadListL(name, ETrue);
			else
				AddFileL(name);
			SetSelected(iList->Count() - 1);
			// (0.09) counted, as Add folder says it
			TInt added = iList->Count() - before;
			TBuf<32> m;
			if (added == 1)
				m = _L("1 file added");
			else
				m.Format(_L("%d files added"), added);
			iEikonEnv->InfoMsg(m);
			}
		break;
		}
	case EPaCmdOpenFolder:
	case EPaCmdAddFolder:
		{
		TFileName name;
		if (!AskFileL(name, aCommand == EPaCmdOpenFolder ? R_PA_OPEN_FOLDER_TITLE : R_PA_ADD_FOLDER_TITLE))
			break;
		TParsePtrC p(name);
		TInt was = iList->Count();
		if (aCommand == EPaCmdOpenFolder)
			{
			iEngine->Close();
			iList->Reset();
			iTitles->Reset();
			iCurrent = 0;                        // (a folder with no sound files leaves an empty list)
			was = 0;
			iListOk = ETrue;
			}
		AddFolderL(p.DriveAndPath());
		if (aCommand == EPaCmdOpenFolder && iList->Count())
			{
			// from the file chosen, if it is a sound file
			TInt start = 0;
			for (TInt i = 0; i < iList->Count(); i++)
				if (!(*iList)[i].CompareF(name))
					start = i;
			SetSelected(start);
			PlayIndexL(start);
			}
		else
			SetSelected(was);
		ComposeList();
		break;
		}
	case EPaCmdSavePlaylist:
		{
		if (iList->Count() == 0)
			{
			iEikonEnv->InfoMsg(_L("Nothing to save"));
			break;
			}
		TFileName name(_L("C:\\Documents\\Playlist.m3u"));
		CEikFileSaveAsDialog* d = new(ELeave) CEikFileSaveAsDialog(&name, NULL, R_PA_SAVE_TITLE);
		if (!d->ExecuteLD(R_EIK_DIALOG_FILE_SAVEAS))
			break;
		TParsePtrC p(name);
		if (p.Ext().Length() == 0)
			name.Append(_L(".m3u"));
		TRAPD(err, SaveListL(name));
		if (err == KErrNone)
			iEikonEnv->InfoMsg(_L("Saved"));
		else
			{
			TBuf<64> m;
			PsiErrMsg(m, _L("Playlist not saved"), err);
			iEikonEnv->InfoMsg(m);
			m.Format(_L("playlist not saved (%d)"), err);
			Log(m);
			}
		break;
		}
	case EPaCmdRemove:
		{
		TInt i = Selected();
		if (iList->Count() == 0)
			{
			iEikonEnv->InfoMsg(_L("Nothing to remove"));
			break;
			}
		if (i < 0 || i >= iList->Count())        // (0.08) a place in the list, whatever happened before
			i = iList->Count() - 1;
		if (i == iCurrent)
			iEngine->Close();
		iList->Delete(i);
		iTitles->Delete(i);
		ForgetPlayed();                      // (the files after it have moved)
		if (iCurrent > i)
			iCurrent--;
		if (iCurrent >= iList->Count())
			iCurrent = iList->Count() ? iList->Count() - 1 : 0;
		SetSelected(i);
		Compose(ETrue);
		break;
		}
	case EPaCmdClear:
		if (iList->Count() == 0)
			{
			iEikonEnv->InfoMsg(_L("Nothing to clear"));
			break;
			}
		if (!iEikonEnv->QueryWinL(_L("Every file will be taken off the playlist"), _L("Clear the playlist?")))
			break;
		iEngine->Close();
		iList->Reset();
		iTitles->Reset();
		iCurrent = 0;
		iListOk = ETrue;
		SetSelected(0);
		Compose(ETrue);
		break;
	case EPaCmdSort:
		{
		if (iList->Count() < 2)
			{
			iEikonEnv->InfoMsg(_L("Nothing to sort"));
			break;
			}
		// by name (a simple insertion sort: playlists are short), the playing one followed
		TFileName playing(iList->Count() ? (*iList)[iCurrent] : TPtrC());
		for (TInt i = 1; i < iList->Count(); i++)
			{
			TBuf<128> ni;
			EntryName(i, ni);
			TInt j = i;
			while (j > 0)
				{
				TBuf<128> nj;
				EntryName(j - 1, nj);
				if (nj.CompareF(ni) <= 0)
					break;
				j--;
				}
			if (j != i)
				{
				TFileName f((*iList)[i]);
				TBuf<128> t((*iTitles)[i]);
				iList->Delete(i);
				iTitles->Delete(i);
				iList->InsertL(j, f);
				iTitles->InsertL(j, t);
				}
			}
		for (TInt k = 0; k < iList->Count(); k++)
			if (!(*iList)[k].CompareF(playing))
				iCurrent = k;
		ForgetPlayed();                      // (the files have moved)
		SetSelected(iCurrent);
		Compose(ETrue);
		break;
		}
	case EPaCmdPlaylist:
		if (Wide())
			{
			iEikonEnv->InfoMsg(_L("The playlist is always shown"));
			break;
			}
		iSet.iPlaylist = !iSet.iPlaylist;
		ApplyViews();
		Compose(ETrue);
		if (iSet.iPlaylist)
			ComposeList();
		break;
	case EPaCmdBar:
		ShowBarL();
		break;
	case EEikCmdZoomIn:                          // the Zoom icons beside the screen:
	case EEikCmdZoomOut:                         // the two sizes, round
	case EPaCmdDouble:
		if (Wide())
			{
			ShowBarL();                          // (0.17) the Series 5mx's two sizes
			break;
			}
		iSet.iDouble = !iSet.iDouble;
		iSet.iMainX = iSet.iMainY = iSet.iListX = iSet.iListY = -1;     // (the standard places again)
		LayoutWindowsL();
		break;
	case EPaCmdVisualiser:
		// (0.09) off keeps its kind (Preferences) for when it is on again
		if (iSet.iVisMode == 2)
			iSet.iVisMode = PaVisKind(iSet);
		else
			{
			iSet.iSpare[KPaSpareVisKind] = iSet.iVisMode;
			iSet.iVisMode = 2;
			}
		Compose(EFalse);
		break;
	case EPaCmdOnTop:
		iSet.iOnTop = !iSet.iOnTop;
		iEikonEnv->InfoMsg(iSet.iOnTop ? _L("PsiAmp stays over other programs") : _L("PsiAmp goes behind other programs"));
		break;
	case EPaCmdSkinStandard:
		SetSkinL(KNullDesC, ETrue);
		break;
	case EPaCmdSkinEpoc:
		SetSkinL(KPaEpocSetting, ETrue);
		break;
	case EPaCmdSkinDark:
		SetSkinL(KPaDarkSetting, ETrue);
		break;
	case EPaCmdSkinClassic:
		SetSkinL(KPaClassicSetting, ETrue);
		break;
	case EPaCmdSkinOther:
		{
		// (0.07) from the skin in use when it is a file, else D:\ (the EPOC
		// skin's setting is "*EPOC", not a file's name)
		TFileName name(iSet.iSkin.Length() && iSet.iSkin.Left(1) != _L("*") ? TPtrC(iSet.iSkin) : TPtrC(_L("D:\\")));
		if (!AskFileL(name, R_PA_SKIN_TITLE))
			break;
		SetSkinL(name, ETrue);
		break;
		}
	case EPaCmdPlay:
		if (iEngine->IsOpen())
			{
			iEngine->Play();
			StartTicks();
			}
		else
			PlayIndexL(Selected());
		break;
	case EPaCmdPause:
		if (TooSoon())
			break;
		if (iEngine->State() == CPaEngine::EPlaying)
			iEngine->Pause();
		else if (iEngine->State() == CPaEngine::EPaused)
			{
			iEngine->Play();
			StartTicks();
			}
		break;
	case EPaCmdStop:
		iEngine->Stop();
		break;
	case EPaCmdPrev:
		PrevL();
		break;
	case EPaCmdNext:
		NextL(ETrue);
		break;
	case EPaCmdPlaySelected:
		PlayIndexL(Selected());
		break;
	case EPaCmdGoTo:
		GoToL();
		break;
	case EPaCmdShuffle:
		iSet.iShuffle = !iSet.iShuffle;
		ForgetPlayed();                          // (a new round, from the file playing)
		MarkPlayed(iCurrent);
		Compose(ETrue);
		iEikonEnv->InfoMsg(iSet.iShuffle ? _L("Shuffle on") : _L("Shuffle off"));
		break;
	case EPaCmdRepeat:
		iSet.iRepeat = !iSet.iRepeat;
		Compose(ETrue);
		iEikonEnv->InfoMsg(iSet.iRepeat ? _L("Repeat on") : _L("Repeat off"));
		break;
	case EPaCmdPrefs:
		PrefsL();
		break;
	case EPaCmdSpeedTest:
		SpeedTestL();
		break;
	case EPaCmdHelp:
		if (iSmall)
			PsiHelpL(KPaHelpSmall, sizeof(KPaHelpSmall) / sizeof(KPaHelpSmall[0]), _L("Help on PsiAmp"), R_PSI_HELP_DIALOG);
		else
			PsiHelpL(KPaHelp, sizeof(KPaHelp) / sizeof(KPaHelp[0]), _L("Help on PsiAmp"), R_PSI_HELP_DIALOG);
		break;
	case EPaCmdAbout:
		AboutL();
		break;
	case EPaCmdHide:
		HideL();
		break;
	case EEikCmdExit:
		Exit();
		break;
	default:
		if (aCommand >= EPaCmdSkin0 && aCommand < EPaCmdSkin0 + iSkins->Count())
			{
			TFileName f((*iSkins)[aCommand - EPaCmdSkin0]);
			SetSkinL(f, ETrue);
			}
		break;
		}
	SaveSettings();
	}

void CPaAppUi::GoToL()
	{
	if (!iEngine->IsOpen() || iEngine->DurationMs() <= 0)
		{
		iEikonEnv->InfoMsg(_L("Nothing to go to"));
		return;
		}
	TInt ms = iEngine->PositionMs();
	CEikDialog* d = new(ELeave) CPaGoToDialog(ms, iEngine->DurationMs());
	// (0.09) no hours for a track under an hour
	if (d->ExecuteLD(iEngine->DurationMs() < 3600000 ? R_PA_GOTO_SHORT_DIALOG : R_PA_GOTO_DIALOG))
		iEngine->SeekMs(ms);
	}

void CPaAppUi::PrefsL()
	{
	TPaSettings s = iSet;
	CEikDialog* d = new(ELeave) CPaPrefsDialog(s);
	if (!d->ExecuteLD(R_PA_PREFS_DIALOG))
		return;
	TBool keys = s.iKeys != iSet.iKeys;
	iSet = s;
	if (keys)
		CaptureKeys();
	Compose(ETrue);
	}

// decodes the file in use (a minute of it at most) as fast as it can, and
// says how much of the processor playing it takes; also in the log
void CPaAppUi::SpeedTestL()
	{
	if (!iEngine->IsOpen())
		{
		iEikonEnv->InfoMsg(_L("Nothing to test - open a file first"));
		return;
		}
	TBool was = iEngine->State() == CPaEngine::EPlaying;
	if (was)
		iEngine->Pause();
	iEikonEnv->BusyMsgL(_L("Decoding\x85"), EHLeftVBottom, TTimeIntervalMicroSeconds32(0));
	TInt sound = 0, taken = 0;
	TInt err = iEngine->SpeedTest(60000, sound, taken);
	iEikonEnv->BusyMsgCancel();
	if (err != KErrNone || sound <= 0)
		{
		iEikonEnv->InfoMsg(_L("Cannot decode this file"));
		return;
		}
	TInt pc = (taken * 100 + sound / 2) / sound;
	TBuf<128> line;
	line.Format(_L("%d.%d s of sound in %d.%d s - %d%% of the processor"),
		sound / 1000, (sound % 1000) / 100, taken / 1000, (taken % 1000) / 100, pc);
	TBuf<320> log;
	TBuf<128> title(iEngine->Title());
	log.Format(_L("speed test: %S, %d kbps, %d kHz, %d ch: %S"), &title, iEngine->Kbps(), iEngine->Khz(), iEngine->Channels(), &line);
	Log(log);
	iEikonEnv->InfoWinL(_L("Speed test"), line);
	if (was)
		{
		iEngine->Play();
		StartTicks();
		}
	}

void CPaAppUi::AboutL()
	{
	CEikDialog* d = new(ELeave) CPaAboutDialog;
	d->ExecuteLD(R_PA_ABOUT_DIALOG);
	}

// ===========================================================================

EXPORT_C CApaApplication* NewApplication()
	{
	return new CPaApplication;
	}

GLDEF_C TInt E32Dll(TDllReason)
	{
	return KErrNone;
	}
