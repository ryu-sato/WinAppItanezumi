/*======================================================================

	Itanezumi

	main.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>
#include <tchar.h>
#include <stdio.h>
#include <commctrl.h>
#include "general.h"
#include "resource.h"

#define  MB_ERR			MB_ICONEXCLAMATION | MB_OK
#define  MB_ASK			MB_ICONQUESTION    | MB_YESNOCANCEL

#define  ID_TIMER_PLAYING	10
#define  ID_TIMER_WAITING	20

	// 外部関数

/* Functions in option.c */

BOOL CALLBACK OptionDlgProc     (HWND, UINT, WPARAM, LPARAM) ;

/* Function in edit_data.c */

BOOL CALLBACK EditDataDlgProc   (HWND, UINT, WPARAM, LPARAM) ;

/* Functions in mhook.dll */

BOOL SetMouseHook               (HWND, UINT) ;
BOOL SetKeybdHook               (HWND, UINT) ;
void ResetMouseHook             (void) ;
void ResetKeybdHook             (void) ;

/* Functions in file.c */

BOOL FileOpenDlg                (HWND, char *, char *) ;
BOOL FileSaveDlg                (HWND, char *, char *) ;
void FileInitalize              (void);
BOOL FileSave                   (MOUSEDATA *) ;
BOOL FileRead                   (MOUSEDATA *) ;
void FileIniSetOption           (HWND, MOUSEDATA *) ;
void FileIniGetOption           (int *, int *, MOUSEDATA *) ;

BOOL FileTempSave               (MOUSEDATA *) ;
BOOL FileTempRead               (int, MOUSEDATA *) ;

/* Functions in progress_wnd.c */

LRESULT CALLBACK ProgWndProc    (HWND, UINT, WPARAM, LPARAM) ;
BOOL ProgWndRegist              (HINSTANCE) ;
void ProgWndCreate              (HWND, HINSTANCE, int, int, int, int) ;
BOOL ProgWndDestroy             (void) ;
void ProgSetPos                 (int, BOOL) ;
void ProgSetRange               (int, BOOL) ;

/* Functions in task_tray.c */

void TaskTrayInitalize          (UINT, UINT) ;
void TaskTrayAddIcon            (HWND, HICON, char *) ;
void TaskTrayModifyIcon         (HWND, HICON, char *) ;
void TaskTrayDeleteIcon         (void) ;
BOOL TaskTrayIconExist          (void) ;

/* Functions in display.c */

void DispDataTitle              (HDC, int, int) ;
void DispDataInfo               (HDC, int, int, RECT *, int, MOUSEDATA *) ;
void DispDataComment            (HDC, int, int, RECT *, char *) ;
void DispRecordingMsg           (HDC, int, int, RECT *, int, int) ;
void DispPlayingMsg             (HDC, int, int, RECT *, int, int) ;

/* Functions in status_wnd.c */

void StatusWndCreate            (HWND, HINSTANCE) ;
void StatusSetSize              (WPARAM, LPARAM) ;
void StatusSetText              (HINSTANCE, int, int) ;

/* Functions in this file */

LRESULT CALLBACK WindowProc     (HWND, UINT, WPARAM, LPARAM) ;
LRESULT CALLBACK MessageNormal  (HWND, UINT, WPARAM, LPARAM, HINSTANCE, UINT *) ;
LRESULT CALLBACK MessagePlay    (HWND, UINT, WPARAM, LPARAM, HINSTANCE, UINT *) ;
LRESULT CALLBACK MessageRecord  (HWND, UINT, WPARAM, LPARAM, HINSTANCE, UINT *) ;
static BOOL AskAboutSave        (HWND, char *) ;
static void SetNextAutoPlayTime (time_t *, UINT) ;
static int  MessageBoxPrintf    (HWND, UINT, const char *, ...) ;
static void SelectFont          (HDC) ;
static int  CheckAboutAutoPlay  (int, time_t) ;
static int  SetTimerInTime      (HWND, int, time_t, WNDPROC) ;
static BOOL DoExtraAction       (int) ;
static void ResetData           (MOUSEDATA *, int) ;
static void PopupMenu           (HWND, char *, UINT) ;
BOOL CALLBACK WaitDlgProc       (HWND, UINT, WPARAM, LPARAM) ;
BOOL DoBeforeRecord             (HWND, UINT, UINT) ;

void DataSetAction              (int, int, int, int, DWORD, int) ;
void DataGetAction              (int, int, MOUSEACTION *) ;
void DataInsertAction           (int, int, MOUSEACTION *) ;
void DataDeleteAction           (int, int) ;

/* Global variables */

MOUSEDATA          Data[NUMMOUSEDATA] ;
MOUSEDATA_SELECTED mds = {&Data[0], 0} ;

int WINAPI WinMain (HINSTANCE hInstance, HINSTANCE hPrevInst,
					LPSTR lpsCmdLine, int nCmdShow)
{
	const char szAppName[] = "ITANEZUMI" ;
	HWND       hWnd ;
	WNDCLASS   wc ;
	MSG        msg ;
	HACCEL     hAccel ;

	wc.style         = CS_HREDRAW | CS_VREDRAW ;
	wc.lpfnWndProc   = WindowProc ;
	wc.cbClsExtra    = 0 ;
	wc.cbWndExtra    = 0 ;
	wc.hInstance     = hInstance ;
	wc.hIcon         = LoadIcon (hInstance, "IDI_MAIN") ;
	wc.hCursor       = LoadCursor (NULL, IDC_ARROW) ;
	wc.hbrBackground = (HBRUSH) GetStockObject (WHITE_BRUSH) ;
	wc.lpszMenuName  = szAppName ;
	wc.lpszClassName = szAppName ;

	if (!RegisterClass (&wc))
		return 0 ;

	ProgWndRegist (hInstance) ;

	hWnd = CreateWindow (szAppName, szAppName,
						 WS_OVERLAPPED |
						 WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
						 0,
						 0,
						 403,
						 GetSystemMetrics (SM_CYBORDER) * 2 +
						 GetSystemMetrics (SM_CYMENU) +
						 GetSystemMetrics (SM_CYCAPTION) + CYLINE * 9 +
						 10 + 20,
						 NULL, NULL, hInstance, NULL) ;

	ShowWindow (hWnd, nCmdShow) ;
	UpdateWindow (hWnd) ;

	hAccel = LoadAccelerators (hInstance, szAppName) ;

	while (GetMessage (&msg, NULL, 0, 0))
	{
		if (!TranslateAccelerator (hWnd, hAccel, &msg))
		{
			TranslateMessage (&msg) ;
			DispatchMessage (&msg) ;
		}
	}
	return msg.wParam ;
}

//---- メインのウィンドウプロシージャ ------------------------------------
//
// WindowProc
//
// 引数
//		hWnd	:ウィンドウハンドル
//		uMsg	:ウィンドウメッセージ
//		wParam	:付加情報1
//		lParam	:付加情報2
//
//----------------------------------------------------------------------

LRESULT CALLBACK WindowProc (HWND hWnd, UINT uMsg,
							 WPARAM wParam, LPARAM lParam)
{
	static HINSTANCE hInst ;
	static UINT      uMode ;

	if (uMsg == WM_CREATE)
		hInst = ((LPCREATESTRUCT) lParam)->hInstance ;

	switch (uMode)
	{
	case MF_NORMAL:
		return MessageNormal (hWnd, uMsg, wParam, lParam, hInst, &uMode) ;

	case MF_PLAY:
		return MessagePlay (hWnd, uMsg, wParam, lParam, hInst, &uMode) ;

	case MF_RECORD:
		return MessageRecord (hWnd, uMsg, wParam, lParam, hInst, &uMode) ;
	}
}

//---- 通常時のメッセージ処理 -------------------------------------------
//
// MessageNoraml
//
// 引数
//		hWnd	:ウィンドウハンドル
//		uMsg	:ウィンドウメッセージ
//		wParam	:付加情報1
//		lParam	:付加情報2
//		hInst	:インスタンスハンドル
//		uMode	:モード
//
//----------------------------------------------------------------------

LRESULT CALLBACK MessageNormal (HWND hWnd, UINT uMsg, WPARAM wParam,
								LPARAM lParam, HINSTANCE hInst, UINT *uMode)
{
	static BOOL bChanged[NUMMOUSEDATA] ;
	PAINTSTRUCT ps ;
	HDC         hdc ;
	RECT        rect ;
	int         i, x, y, ret ;

	switch (uMsg)
	{
	case WM_CREATE:
		InitCommonControls () ;
		TaskTrayInitalize (IDM_TASKTRAY, IDI_TASKTRAY) ;
		FileInitalize () ;

		ProgWndCreate (hWnd, hInst, 5, POSY (7) + (CYLINE - 3) / 2, 387, 3) ;

		StatusWndCreate (hWnd, hInst) ;
		StatusSetText (hInst, IDS_STATUS_NORMAL, 0) ;

			// 設定の初期化

		FileIniGetOption (&x, &y, Data) ;

		SetWindowPos (hWnd, NULL, x, y, 0, 0,
					  SWP_NOSIZE | SWP_NOREDRAW | SWP_NOZORDER) ;

		for (i = 0; i < NUMMOUSEDATA; i++)
		{
			if(Data[i].szFileName[0])
			{
				if (!FileRead (&Data[i]))
				{
					MessageBoxPrintf (hWnd, MB_ERR, IDS_ERR_OPEN) ;
					Data[i].szFileName[0]  = '\0' ;
					Data[i].szFileTitle[0] = '\0' ;
				}
			}
			else
			{
//				if (!FileTempRead (i, &Data[i]))
					ResetData (&Data[i], i) ;
			}

			if (Data[i].option.bAutoPlay &&
				(ret = SetTimerInTime (hWnd, ID_TIMER + mds.iDataNo,
									   Data[i].option.tmAutoPlay, &WindowProc)) != -1)
			{
				MessageBoxPrintf (hWnd, MB_ERR, IDS_ERR_AUTOPLAYTIME, ret + 1) ;
				mds.md->option.bAutoPlay = FALSE ;
				SendMessage (hWnd, WM_COMMAND, IDM_EDIT_OPTION, 0) ;
			}
		}

	case WM_SIZE: // 常駐
		if (wParam == SIZE_MINIMIZED)
		{
			TaskTrayAddIcon (hWnd, LoadIcon (hInst, "IDI_MAIN"), IDS_APPNAME) ;
			ShowWindow (hWnd, SW_HIDE) ;
		}
		StatusSetSize (wParam, lParam) ;
		return 0 ;

	case IDM_TASKTRAY:
		if (wParam == IDI_TASKTRAY)
		{
			switch (lParam)
			{
			case WM_RBUTTONUP:
				PopupMenu (hWnd, "IDR_MENU_TASKTRAY", TPM_BOTTOMALIGN) ;
				return 0 ;

			case WM_LBUTTONDBLCLK:
				TaskTrayDeleteIcon () ;
				ShowWindow (hWnd, SW_SHOWNORMAL) ;
				return 0 ;
			}
		}
		return 0 ;

	case WM_CLOSE:
/*		for (i = 0; i < NUMMOUSEDATA; i++)
		{
			if (bChanged[i] && !AskAboutSave (hWnd, Data[i].szFileTitle))
				return 0 ;
		}
*/
		FileTempSave (&Data[0]) ;

		if (TaskTrayIconExist ())
			TaskTrayDeleteIcon () ;

		FileIniSetOption (hWnd, Data) ;

		ProgWndDestroy () ;
		DestroyWindow (hWnd) ;
		return 0 ;

	case WM_DESTROY:
		PostQuitMessage (0) ;
		return 0 ;

	case WM_TIMER:	// 自動再生
		mds.md->option.bAutoPlay = FALSE ;
		KillTimer (hWnd, wParam) ;

		SetNextAutoPlayTime (&mds.md->option.tmAutoPlay, mds.md->option.uAutoPlay) ;
		if (mds.md->option.uAutoPlay != IDC_AUTOPLAY_ONETIME)
		{
			if ((ret = SetTimerInTime (hWnd, wParam,
									   mds.md->option.tmAutoPlay, &WindowProc)) != -1)
			{
				MessageBoxPrintf (hWnd, MB_ERR, IDS_ERR_AUTOPLAYTIME, ret + 1) ;
				SendMessage (hWnd, WM_COMMAND, IDM_EDIT_OPTION, 0) ;
			}
			else
				mds.md->option.bAutoPlay = TRUE ;
		}

		SendMessage (hWnd, WM_COMMAND, IDM_PLAY1 + (wParam - ID_TIMER), 0) ;
		return 0 ;

	case WM_COMMAND:
	switch (LOWORD (wParam))
	{
	case IDM_FILE_EXIT:
		SendMessage (hWnd, WM_CLOSE, 0, 0) ;
		return 0 ;

	case IDM_FILE_NEW:
		if (bChanged[mds.iDataNo] && !AskAboutSave (hWnd, mds.md->szFileTitle))
			return 0 ;

		ResetData (mds.md, mds.iDataNo) ;
		bChanged[mds.iDataNo] = FALSE ;
		break ;

	case IDM_FILE_SAVE_ALL:
		for (i = 0; i < NUMMOUSEDATA; i++)
		{
			if (Data[i].szFileName[0] ||
				FileSaveDlg (hWnd, Data[i].szFileName,
							 Data[i].szFileTitle))
			{
				if (FileSave (&Data[i]))
					bChanged[mds.iDataNo] = FALSE ;
				else
				{
					MessageBoxPrintf (hWnd, MB_ERR, IDS_ERR_SAVE) ;
					mds.md->szFileName[0]  = '\0' ;
					mds.md->szFileTitle[0] = '\0' ;
				}
			}
		}
		return 0 ;

	case IDM_FILE_SAVE:
		if (mds.md->szFileName[0])
		{
			if (FileSave (mds.md))
				bChanged[mds.iDataNo] = FALSE ;
			else
			{
				MessageBoxPrintf (hWnd, MB_ERR, IDS_ERR_SAVE) ;
				mds.md->szFileName[0]  = '\0' ;
				mds.md->szFileTitle[0] = '\0' ;
			}
			return 0 ;
		}
	case IDM_FILE_SAVE_AS:
		if (FileSaveDlg (hWnd, mds.md->szFileName, mds.md->szFileTitle))
		{
			if (FileSave (mds.md))
				bChanged[mds.iDataNo] = FALSE ;
			else
			{
				MessageBoxPrintf (hWnd, MB_ERR, IDS_ERR_SAVE) ;
				mds.md->szFileName[0]  = '\0' ;
				mds.md->szFileTitle[0] = '\0' ;
			}
		}
		return 0 ;

	case IDM_FILE_OPEN:
		if (bChanged[mds.iDataNo] && !AskAboutSave (hWnd, mds.md->szFileTitle))
			return 0 ;

		if (FileOpenDlg (hWnd, mds.md->szFileName, mds.md->szFileTitle))
		{
			if (FileRead (mds.md))
				bChanged[mds.iDataNo] = FALSE ;
			else
			{
				MessageBoxPrintf (hWnd, MB_ERR, IDS_ERR_OPEN) ;
				mds.md->szFileName[0]  = '\0' ;
				mds.md->szFileTitle[0] = '\0' ;
			}
		}
		return 0 ;

	case IDM_EDIT_DATA:
		if (DialogBoxParam (hInst, "IDD_EDIT_DATA", hWnd,
							EditDataDlgProc, (LPARAM) &mds))
			bChanged[mds.iDataNo] = TRUE ;
		break ;

	case IDM_EDIT_OPTION:
		if (DialogBoxParam (hInst, "IDD_OPTION", hWnd,
							OptionDlgProc, (LPARAM) &mds))
		{
			if (mds.md->option.bAutoPlay &&
				(ret = SetTimerInTime (hWnd, ID_TIMER + mds.iDataNo,
									   mds.md->option.tmAutoPlay, &WindowProc)) != -1)
			{
				MessageBoxPrintf (hWnd, MB_ERR, IDS_ERR_AUTOPLAYTIME, ret + 1) ;
				mds.md->option.bAutoPlay = FALSE ;
				SendMessage (hWnd, WM_COMMAND, IDM_EDIT_OPTION, 0) ;
			}
			else
				bChanged[mds.iDataNo] = TRUE ;
		}
		break ;

	case IDM_PLAY1:
	case IDM_PLAY2:
	case IDM_PLAY3:
	case IDM_PLAY4:
	case IDM_PLAY5:
		StatusSetText (hInst, IDS_STATUS_PLAY, 0) ;
		mds.iDataNo = LOWORD (wParam) - IDM_PLAY1 ;
		mds.md      = &Data[mds.iDataNo] ;

		*uMode = MF_PLAY ;
		SetClassLong (hWnd, GCL_HICON, (LONG) LoadIcon (hInst, "IDI_PLAY")) ;
		TaskTrayModifyIcon (hWnd, LoadIcon (hInst, "IDI_PLAY"), IDS_PLAY) ;

		SendMessage (hWnd, WM_COMMAND, ID_PLAY_START, 0) ;
		return 0 ;

	case ID_PLAY_END:
		StatusSetText (hInst, IDS_STATUS_NORMAL, 0) ;

		if (!DoExtraAction (mds.md->option.iExtra))
			MessageBoxPrintf (hWnd, MB_ERR, IDS_ERR_EXTRAACTION) ;
		return 0 ;

	case IDM_RECORD1:
	case IDM_RECORD2:
	case IDM_RECORD3:
	case IDM_RECORD4:
	case IDM_RECORD5:
		mds.iDataNo = LOWORD (wParam) - IDM_RECORD1 ;
		mds.md      = &Data[mds.iDataNo] ;

		if (DoBeforeRecord (hWnd, mds.md->option.uRecord, mds.md->option.uWait))
		{
			*uMode = MF_RECORD ;
			SetClassLong (hWnd, GCL_HICON, (LONG) LoadIcon (hInst, "IDI_RECORD")) ;

			StatusSetText (hInst, IDS_STATUS_RECORD, mds.iDataNo + 1) ;
			SendMessage (hWnd, WM_COMMAND, ID_RECORD_START, 0) ;
		}
		return 0 ;

	case ID_RECORD_END:
		StatusSetText (hInst, IDS_STATUS_NORMAL, 0) ;

		if ((ret = CheckAboutAutoPlay (mds.iDataNo, mds.md->option.tmAutoPlay)) != -1)
		{
			MessageBoxPrintf (hWnd, MB_ERR, IDS_ERR_AUTOPLAYTIME, ret + 1) ;
			mds.md->option.bAutoPlay = FALSE ;
			SendMessage (hWnd, WM_COMMAND, IDM_EDIT_OPTION, 0) ;
		}
		bChanged[mds.iDataNo] = TRUE ;
		return 0 ;

	case IDM_HELP_APPLICATION:
		MessageBox (hWnd, "板ねずみ ver.1.2β", IDS_APPNAME, MB_ICONINFORMATION) ;
		return 0 ;

	case IDM_SHOW:
		SendMessage (hWnd, IDM_TASKTRAY, IDI_TASKTRAY, WM_LBUTTONDBLCLK) ;
		return 0 ;
	}
	break ;

	case WM_PAINT:
		hdc = BeginPaint (hWnd, &ps) ;
		SelectFont (hdc) ;
		DispDataTitle (hdc, MARGIN_LEFT * 2, POSY (0) + (CYLINE - 12) / 2) ;
		SetRect (&rect, MARGIN_LEFT, POSY (1) + (CYLINE - 4) / 2,
						        393, POSY (1) + (CYLINE - 4) / 2 + 4) ;
		FrameRect (hdc, &rect, CreateSolidBrush (COLOR_SEPALATE)) ;
		DeleteObject (SelectObject (hdc, GetStockObject (SYSTEM_FONT))) ;
		EndPaint (hWnd, &ps) ;
		break ;

	case WM_RBUTTONUP:
		if (HIWORD (lParam) <= POSY (2) || HIWORD (lParam) >= POSY (7))
			return 0 ;

		mds.iDataNo = (HIWORD (lParam) - (POSY (2))) / CYLINE ;
		mds.md      = &Data[mds.iDataNo] ;

		InvalidateRect (hWnd, NULL, FALSE) ;
		UpdateWindow (hWnd) ;

		PopupMenu (hWnd, "IDR_MENU_POPUP", TPM_RIGHTBUTTON) ;

	case WM_LBUTTONDOWN:
		mds.iDataNo = (max (POSY (2), min (POSY (7) - 1, HIWORD (lParam)))
							- (POSY (2))) / CYLINE ;
		mds.md      = &Data[mds.iDataNo] ;
		break ;

	case WM_KEYDOWN:
		if (wParam == VK_UP)
			mds.iDataNo-- ;

		if (wParam == VK_DOWN)
			mds.iDataNo++ ;

		mds.iDataNo = (mds.iDataNo + NUMMOUSEDATA) % NUMMOUSEDATA ;
		mds.md      = &Data[mds.iDataNo] ;
		break ;

	default:
		return DefWindowProc (hWnd, uMsg, wParam, lParam) ;
	}

	hdc = GetDC (hWnd) ;
	SelectFont (hdc) ;
	for (i = 0; i < NUMMOUSEDATA; i++)
	{
		SetRect (&rect, MARGIN_LEFT, POSY (2 + i), 393, POSY (2 + i + 1)) ;

		if (i == mds.iDataNo)
		{
			SetTextColor (hdc, GetSysColor (COLOR_HIGHLIGHTTEXT)) ;
			SetBkColor (hdc, GetSysColor (COLOR_HIGHLIGHT)) ;
			DispDataInfo (hdc, MARGIN_LEFT * 2, POSY (2 + i) + (CYLINE - 12) / 2,
						  &rect, i, &Data[i]) ;
			SetBkColor (hdc, RGB (255, 255, 255)) ;
			SetTextColor (hdc, RGB (0, 0, 0)) ;

			DrawFocusRect (hdc, &rect) ;
		}
		else
			DispDataInfo (hdc, MARGIN_LEFT * 2, POSY (2 + i) + (CYLINE - 12) / 2,
						  &rect, i, &Data[i]) ;
	}
	SetRect (&rect, MARGIN_LEFT, POSY (8), 393, POSY (9)) ;
	DispDataComment (hdc, MARGIN_LEFT * 2, POSY (8) + (CYLINE - 12) / 2,
					 &rect, mds.md->option.szComment) ;
	DeleteObject (SelectObject (hdc, GetStockObject (SYSTEM_FONT))) ;
	ReleaseDC (hWnd, hdc) ;

	return 0 ;
}

//---- 記録時のメッセージ処理 --------------------------------------------
//
// MessageRecord
//
// 引数
//		hWnd	:ウィンドウハンドル
//		uMsg	:ウィンドウメッセージ
//		wParam	:付加情報1
//		lParam	:付加情報2
//		hInst	:インスタンスハンドル
//		uMode	:モード
//
//----------------------------------------------------------------------

LRESULT CALLBACK MessageRecord (HWND hWnd, UINT uMsg, WPARAM wParam,
								LPARAM lParam, HINSTANCE hInst, UINT *uMode)
{
	static MOUSEDATA mdOld ;
	static DWORD     dwTimeOld, dwSumTime ;
	static int       iActionNo ;
	PAINTSTRUCT      ps ;
	HDC              hdc ;
	RECT             rect ;
	POINT            point ;
	DWORD            dwTimeNow ;

	switch (uMsg)
	{
	case WM_PAINT:
		hdc = BeginPaint (hWnd, &ps) ;
		SelectFont (hdc) ;

		DispDataTitle (hdc, MARGIN_LEFT * 2, POSY (0) + (CYLINE - 12) / 2) ;
		SetRect (&rect, MARGIN_LEFT, POSY (1) + (CYLINE - 4) / 2,
						        393, POSY (1) + (CYLINE - 4) / 2 + 4) ;
		FrameRect (hdc, &rect, CreateSolidBrush (COLOR_SEPALATE)) ;

		SetRect (&rect, MARGIN_LEFT, POSY (4), 393, POSY (5)) ;
		DispRecordingMsg (hdc, 25, POSY (4) + (CYLINE - 12) / 2, &rect,
						  iActionNo, mds.md->ma[iActionNo - 1].mouse) ;

		SetRect (&rect, MARGIN_LEFT, POSY (8), 393, POSY (9)) ;
		DispDataComment (hdc, MARGIN_LEFT * 2, POSY (8) + (CYLINE - 12) / 2,
						 &rect, mds.md->option.szComment) ;

		DeleteObject (SelectObject (hdc, GetStockObject (SYSTEM_FONT))) ;
		EndPaint (hWnd, &ps) ;
		return 0 ;

	case ID_MOUSE:
		switch (wParam)
		{
		case WM_NCMOUSEMOVE:
		case WM_NCLBUTTONDOWN:
		case WM_NCLBUTTONUP:
		case WM_NCLBUTTONDBLCLK:
		case WM_NCRBUTTONDOWN:
		case WM_NCRBUTTONUP:
		case WM_NCRBUTTONDBLCLK:
		case WM_NCMBUTTONDOWN:
		case WM_NCMBUTTONUP:
		case WM_NCMBUTTONDBLCLK:
			wParam += WM_MOUSEMOVE - WM_NCMOUSEMOVE ;
		case WM_MOUSEMOVE:
		case WM_LBUTTONDOWN:
		case WM_LBUTTONUP:
		case WM_LBUTTONDBLCLK:
		case WM_RBUTTONDOWN:
		case WM_RBUTTONUP:
		case WM_RBUTTONDBLCLK:
		case WM_MBUTTONDOWN:
		case WM_MBUTTONUP:
		case WM_MBUTTONDBLCLK:
			if (iActionNo < 200)
			{
				dwTimeNow = GetTickCount () ;
				DataSetAction (mds.iDataNo, iActionNo,
							   LOWORD (lParam), HIWORD (lParam),
							   dwTimeNow - dwTimeOld, wParam - WM_MOUSEMOVE) ;
				iActionNo++ ;
				dwSumTime += dwTimeNow - dwTimeOld ;
				dwTimeOld = dwTimeNow ;

				hdc = GetDC(hWnd) ;
				SelectFont (hdc) ;

				SetRect (&rect, MARGIN_LEFT, POSY (4), 393, POSY (5)) ;
				DispRecordingMsg (hdc, 25, POSY (4) + (CYLINE - 12) / 2,
								  &rect, iActionNo, wParam - WM_MOUSEMOVE) ;

				DeleteObject (SelectObject (hdc, GetStockObject (SYSTEM_FONT))) ;
				ReleaseDC (hWnd, hdc) ;
				break ;
			}
		}
		break ;

	case WM_HOTKEY:
		switch (wParam)
		{
		case ID_RECORD_CANCEL:
			*mds.md = mdOld ;
		case ID_RECORD_END:
			UnregisterHotKey (hWnd, ID_RECORD_END) ;
			UnregisterHotKey (hWnd, ID_RECORD_CANCEL) ;

			dwTimeNow = GetTickCount () ;
			GetCursorPos (&point) ;
			DataSetAction (mds.iDataNo, iActionNo, point.x, point.y,
						   dwTimeNow - dwTimeOld, 0) ;
			iActionNo++ ;
			dwSumTime += dwTimeNow - dwTimeOld ;

			mds.md->pmaEnd = &mds.md->ma[iActionNo] ;
			mds.md->option.dwSumTime = dwSumTime ;

			*uMode = MF_NORMAL ;
			SetClassLong (hWnd, GCL_HICON, (LONG) LoadIcon (hInst, "IDI_MAIN")) ;
			TaskTrayModifyIcon (hWnd, LoadIcon (hInst, "IDI_MAIN"), IDS_APPNAME) ;

			ResetMouseHook () ;
			InvalidateRect (hWnd, NULL, TRUE) ;
			if (wParam == ID_RECORD_END)
				SendMessage (hWnd, WM_COMMAND, ID_RECORD_END, 0) ;
			return 0 ;
		}
		return 0 ;

	case WM_COMMAND:
		if (wParam == ID_RECORD_START)
		{
			RegisterHotKey (hWnd, ID_RECORD_END, MOD_SHIFT, VK_F1 + mds.iDataNo) ;
			RegisterHotKey (hWnd, ID_RECORD_CANCEL, 0, VK_ESCAPE) ;

			SetMouseHook (hWnd, ID_MOUSE) ;
			mdOld = *mds.md ;

			GetCursorPos (&point) ;
			DataSetAction (mds.iDataNo, 0, point.x, point.y, 0, 0) ;
			iActionNo = 1 ;
			dwTimeOld = GetTickCount () ;
			dwSumTime = 0 ;

			InvalidateRect (hWnd, NULL, TRUE) ;
			UpdateWindow (hWnd) ;
		}
		return 0 ;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam) ;
}

//---- 再生時のウィンドウプロシージャ ------------------------------------
//
// MessagePlay
//
// 引数
//		hWnd	:ウィンドウハンドル
//		uMsg	:ウィンドウメッセージ
//		wParam	:付加情報1
//		lParam	:付加情報2
//		hInst	:インスタンスハンドル
//		uMode	:モード
//
//----------------------------------------------------------------------

LRESULT CALLBACK MessagePlay (HWND hWnd, UINT uMsg, WPARAM wParam,
							  LPARAM lParam, HINSTANCE hInst, UINT *uMode)
{
	static MOUSEACTION *p ;
	static DWORD       dwTime, dwOrgTime ;
	PAINTSTRUCT        ps ;
	HDC                hdc ;
	MSG                msg ;
	RECT               rect ;
	const DWORD        dwMouseEvent[] =
	{
		MOUSEEVENTF_ABSOLUTE,

		MOUSEEVENTF_LEFTDOWN,
		MOUSEEVENTF_LEFTUP,
		MOUSEEVENTF_LEFTDOWN/* WM_LBUTTONDBLCLK */,

		MOUSEEVENTF_RIGHTDOWN,
		MOUSEEVENTF_RIGHTUP,
		MOUSEEVENTF_RIGHTDOWN/* WM_RBUTTONDBLCLK */,

		MOUSEEVENTF_MIDDLEDOWN,
		MOUSEEVENTF_MIDDLEUP,
		MOUSEEVENTF_MIDDLEDOWN/* WM_MBUTTONDBLCLK */
	} ;

	switch (uMsg)
	{
	case WM_PAINT:
		hdc = BeginPaint (hWnd, &ps) ;
		SelectFont (hdc) ;

		DispDataTitle (hdc, MARGIN_LEFT * 2, POSY (0) + (CYLINE - 12) / 2) ;
		SetRect (&rect, MARGIN_LEFT, POSY (1) + (CYLINE - 4) / 2,
						        393, POSY (1) + (CYLINE - 4) / 2 + 4) ;
		FrameRect (hdc, &rect, CreateSolidBrush (COLOR_SEPALATE)) ;

		SetRect (&rect, MARGIN_LEFT, POSY (8), 393, POSY (9)) ;
		DispDataComment (hdc, MARGIN_LEFT * 2, POSY (8) + (CYLINE - 12) / 2,
						 &rect, mds.md->option.szComment) ;

		DeleteObject (SelectObject (hdc, GetStockObject (SYSTEM_FONT))) ;
		EndPaint (hWnd, &ps) ;
		return 0 ;

	case WM_COMMAND:
		if (wParam == ID_PLAY_START)
		{
			RegisterHotKey (hWnd, ID_PLAY_CANCEL, 0, VK_ESCAPE) ;
			p = mds.md->ma ;

			InvalidateRect (hWnd, NULL, TRUE) ;
			UpdateWindow (hWnd) ;

			ProgSetRange (mds.md->option.dwSumTime, FALSE) ;
			ProgSetPos (0, TRUE) ;

			dwOrgTime = GetTickCount () ;
			dwTime = 0 ;

			hdc = GetDC (hWnd) ;
			SelectFont (hdc) ;

			while (p != mds.md->pmaEnd)
			{
				if (PeekMessage (&msg, NULL, 0, 0, PM_REMOVE))
				{
					if (msg.message == WM_HOTKEY && msg.wParam == ID_PLAY_CANCEL)
						break ;

					if (msg.message == WM_PAINT)
					{
						TranslateMessage (&msg) ;
						DispatchMessage (&msg) ;
					}
				}
				if (GetTickCount () - dwOrgTime > dwTime)
				{
					SetCursorPos (p->pos.x, p->pos.y) ;
					mouse_event (dwMouseEvent[p->mouse],
								 p->pos.x, p->pos.y, 0, 0) ;

					p++ ;
					dwTime += p->time ;
				}
				SetRect (&rect, MARGIN_LEFT, POSY (4), 393, POSY (5)) ;
				DispPlayingMsg (hdc, 25, POSY (4) + (CYLINE - 12) / 2, &rect,
								(GetTickCount () - dwOrgTime) * 100 / mds.md->option.dwSumTime,
								p->mouse) ;

				ProgSetPos (GetTickCount () - dwOrgTime, TRUE) ;
			}
			DeleteObject (SelectObject (hdc, GetStockObject (SYSTEM_FONT))) ;
			ReleaseDC (hWnd, hdc) ;

			UnregisterHotKey (hWnd, ID_PLAY_CANCEL) ;

			ProgSetPos (0, TRUE) ;

			*uMode = MF_NORMAL ;
			SetClassLong (hWnd, GCL_HICON, (LONG) LoadIcon (hInst, "IDI_MAIN")) ;
			TaskTrayModifyIcon (hWnd, LoadIcon (hInst, "IDI_MAIN"), IDS_APPNAME) ;

			InvalidateRect (hWnd, NULL, TRUE) ;
			SendMessage (hWnd, WM_COMMAND, ID_PLAY_END, 0) ;
		}
		return 0 ;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam) ;
}

void SelectFont (HDC hdc)
{
	HFONT hFont ;

	hFont = CreateFont (12, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
						SHIFTJIS_CHARSET, OUT_DEFAULT_PRECIS,
						CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
						DEFAULT_PITCH, "ＭＳ ゴシック") ;

	SelectObject (hdc, hFont) ;
}

//---- フォーマットした文字列をメッセージボックスで表示 -------------------
//
//	MessageBoxPrintf
//
//	引数
//		hWnd		:親ウィンドウハンドル
//		uType		:メッセージボックスの内容と動作
//		szFormat	:書式制御文字列
//		...			:オプションの引数
//
//	戻り値
//		メッセージボックスの結果
//
//----------------------------------------------------------------------

int MessageBoxPrintf (HWND hWnd, UINT uType, const char *szFormat, ...)
{
	char    szBuffer[1024] ;
	va_list pArgList ;

	va_start (pArgList, szFormat) ;
	_vsntprintf (szBuffer, sizeof (szBuffer), szFormat, pArgList) ;
	va_end (pArgList) ;

	return MessageBox (hWnd, szBuffer, IDS_APPNAME, uType) ;
}

//---- ファイルを保存するかどうかをたずねる -------------------------------
//
//	AskAboutSave
//
//	引数
//		hWnd		:親ウィンドウハンドル
//		szFileTitle	:対象ファイルのタイトル
//
//	戻り値
//		はい or いいえ:TRUE, キャンセル:FALSE
//
//----------------------------------------------------------------------

BOOL AskAboutSave (HWND hWnd, char *szFileTitle)
{
	const char szFormat[] = "[%s]の中身が変更されています。\n" \
							"保存しますか？" ;
	int        ret ;

	if ((ret = MessageBoxPrintf (hWnd, MB_ASK, szFormat, szFileTitle)) == IDCANCEL)
		return FALSE ;

	if (ret == IDYES)
		SendMessage (hWnd, WM_COMMAND, (WPARAM) IDM_FILE_SAVE, 0) ;

	return TRUE ;
}

int CheckAboutAutoPlay (int iDataNo, time_t time)
{
	int i, iTime ;

	for (i = 0; i < NUMMOUSEDATA; i++)
	{
		if (i != iDataNo && Data[i].option.bAutoPlay)
		{
			iTime = Data[i].option.dwSumTime / 1000 ;

			if (Data[i].option.tmAutoPlay <= time &&
				Data[i].option.tmAutoPlay + iTime >= time)
				return i ;

			iTime = Data[iDataNo].option.dwSumTime / 1000 ;

			if (Data[i].option.tmAutoPlay >= time &&
				Data[i].option.tmAutoPlay <= time + iTime)
				return i ;
		}
	}
	return -1 ;
}

int SetTimerInTime (HWND hWnd, int id, time_t tm, WNDPROC wp)
{
	time_t tmLocal ;
	int    ret ;

	if ((ret = CheckAboutAutoPlay (mds.iDataNo, tm)) == -1)
	{
		time (&tmLocal) ;
		SetTimer (hWnd, id, (tm > tmLocal) ? (tm - tmLocal) * 1000 : 1, wp) ;
	}

	return ret ;
}

void SetNextAutoPlayTime (time_t *tmAutoPlay, UINT uAutoPlayFlag)
{
	int iDelta[] = {0,
					60,					// 一分
					60 * 60,			// 一時間
					60 * 60 * 24,		// 一日
					60 * 60 * 24 * 7} ;	// 一週間

	*tmAutoPlay += iDelta[uAutoPlayFlag - IDC_AUTOPLAY_ONETIME] ;
}

BOOL DoExtraAction (int iExtra)
{
	UINT uExtraFlag[] = {EWX_LOGOFF, EWX_SHUTDOWN, EWX_REBOOT} ;
	int  ret ;

	ret = ExitWindowsEx (uExtraFlag[iExtra - IDC_LOGOFF], 0) ;

	return iExtra == IDC_NOACTION || ret ;
}

BOOL DoBeforeRecord (HWND hWnd, UINT uRecordFlag, UINT uWaitTime)
{
	int ret ;

	if (uRecordFlag == IDC_RECORD_MSGBOX)
		ret = MessageBox (hWnd, "[ OK ]を押したら記録を開始します",
						  IDS_APPNAME, MB_OKCANCEL) == IDOK ;

	if (uRecordFlag == IDC_RECORD_WAIT)
		ret = DialogBoxParam ((HINSTANCE) GetWindowLong (hWnd, GWL_HINSTANCE),
							  "IDD_WAIT", hWnd, WaitDlgProc, (LPARAM)
							  GetTickCount () + uWaitTime * 1000) ;

	return (uRecordFlag == IDC_RECORD_SOON) || ret ;
}

void ResetData (MOUSEDATA *pmd, int iDataNo)
{
	ZeroMemory (pmd, sizeof (MOUSEDATA)) ;
	pmd->pmaEnd           = pmd->ma ;
	pmd->option.iExtra    = IDC_NOACTION ;
	pmd->option.uAutoPlay = IDC_AUTOPLAY_ONETIME ;
	pmd->option.uRecord   = IDC_RECORD_SOON ;
	pmd->szFileTitle[0]   = '\0' ;
}

void PopupMenu (HWND hWnd, char *szMenuName, UINT uFlag)
{
	HMENU hMenu ;
	POINT point ;

	hMenu = GetSubMenu (LoadMenu ((HINSTANCE)
				GetWindowLong (hWnd, GWL_HINSTANCE), szMenuName), 0) ;

	GetCursorPos (&point) ;

	SetForegroundWindow (hWnd) ;
	TrackPopupMenu (hMenu, uFlag, point.x, point.y, 0, hWnd, NULL) ;
	DestroyMenu (hMenu) ;
}

BOOL CALLBACK WaitDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static DWORD dwBegTime ;
	DWORD        dwTime ;
	const char   szFormat[] = "あと%.2f秒後に記録を開始します。" ;
	char         szBuffer[256] ;

	switch (uMsg)
	{
	case WM_INITDIALOG:
		dwBegTime = lParam ;
		SetTimer (hDlg, ID_TIMER_WAITING, 100, NULL) ;
		return TRUE ;

	case WM_TIMER:
		if ((dwTime = GetTickCount()) > dwBegTime)
			EndDialog (hDlg, TRUE) ;

		sprintf (szBuffer, szFormat, (double) (dwBegTime - dwTime) / 1000) ;
		SetDlgItemText (hDlg, IDC_WAITINFO, szBuffer) ;
		SetWindowText (hDlg, szBuffer) ;
		return TRUE ;

	case WM_COMMAND:
		if (LOWORD (wParam) == IDCANCEL)
			EndDialog (hDlg, FALSE) ;
	}
	return FALSE ;
}

void DataSetAction (int iDataNo, int iActionNo,
					int x, int y, DWORD time, int mouse)
{
	if (iActionNo < 200)
	{
		Data[iDataNo].option.dwSumTime -= Data[iDataNo].ma[iActionNo].time ;

		Data[iDataNo].ma[iActionNo].pos.x = x ;
		Data[iDataNo].ma[iActionNo].pos.y = y ;
		Data[iDataNo].ma[iActionNo].time  = time ;
		Data[iDataNo].ma[iActionNo].mouse = mouse ;

		Data[iDataNo].option.dwSumTime += time ;
	}
}

void DataGetAction (int iDataNo, int iActionNo, MOUSEACTION *ma)
{
	if (iActionNo < 200)
	{
		ma->pos.x = Data[iDataNo].ma[iActionNo].pos.x ;
		ma->pos.y = Data[iDataNo].ma[iActionNo].pos.y ;
		ma->time  = Data[iDataNo].ma[iActionNo].time ;
		ma->mouse = Data[iDataNo].ma[iActionNo].mouse ;
	}
}

void DataInsertAction (int iDataNo, int iActionNo, MOUSEACTION *ma)
{
	if (iActionNo < 200)
	{
		Data[iDataNo].option.dwSumTime += ma->time ;

		memmove (&Data[iDataNo].ma[iActionNo] + 1,
				 &Data[iDataNo].ma[iActionNo],
				 (Data[iDataNo].pmaEnd - &Data[iDataNo].ma[iActionNo])
					 * sizeof (MOUSEACTION)) ;

		Data[iDataNo].pmaEnd++ ;
	}
}

void DataDeleteAction (int iDataNo, int iActionNo)
{
	if (iActionNo < 200)
	{
		Data[iDataNo].option.dwSumTime -= Data[iDataNo].ma[iActionNo].time ;

		memmove (&Data[iDataNo].ma[iActionNo] - 1,
				 &Data[iDataNo].ma[iActionNo],
				 (Data[iDataNo].pmaEnd - &Data[iDataNo].ma[iActionNo])
					 * sizeof (MOUSEACTION)) ;

		Data[iDataNo].pmaEnd-- ;
	}
}
