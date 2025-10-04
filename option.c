/*======================================================================

	Itanezumi

	option.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>
#include "general.h"
#include "resource.h"

/* Functions in main.c */

LRESULT CALLBACK WindowProc (HWND, UINT, WPARAM, LPARAM) ;
int  CheckAboutAutoPlay     (int, time_t) ;
BOOL SetTimerInTime         (HWND, int, time_t, WNDPROC) ;

/* Functions in this file */

BOOL CALLBACK OptionDlgProc (HWND, UINT, WPARAM, LPARAM) ;
void CALLBACK TimerProc     (HWND, UINT, UINT, DWORD) ;

//---- 設定ダイアログボックスプロシージャ --------------------------------
//
//	OptionDlgProc
//
//	引数
//		hDlg	:ダイアログボックスハンドル
//		uMsg	:ウィンドウメッセージ
//		wParam	:付加情報1
//		lParam	:付加情報2
//
//----------------------------------------------------------------------

BOOL CALLBACK OptionDlgProc (HWND hDlg, UINT uMsg,
							 WPARAM wParam, LPARAM lParam)
{
	static MOUSEDATA_SELECTED *mds ;
	static BOOL               bAutoPlay ;
	static UINT               uAutoPlayFlag, uRecordFlag ;
	struct tm                 *tm ;
	char                      szDataName[32] ;
	time_t                    ltime ;

	switch (uMsg)
	{
	case WM_INITDIALOG:
		mds = (MOUSEDATA_SELECTED *) lParam ;

			// タイトル

		wsprintf (szDataName, "Data%d - %s", mds->iDataNo + 1,
			*mds->md->szFileTitle ? mds->md->szFileTitle : "Temp file") ;
		SetDlgItemText (hDlg, IDC_DATANAME, szDataName) ;

			// 記録

		uRecordFlag = mds->md->option.uRecord ;
		SendDlgItemMessage (hDlg, uRecordFlag, BM_SETCHECK, TRUE, 0) ;
		SetDlgItemInt (hDlg, IDC_RECORD_WAITTIME, mds->md->option.uWait, FALSE) ;

			// コメント

		SetDlgItemText (hDlg, IDC_COMMENT, mds->md->option.szComment) ;

			// 自動再生

		bAutoPlay = mds->md->option.bAutoPlay ;
		uAutoPlayFlag = mds->md->option.uAutoPlay ;
		SendDlgItemMessage (hDlg, IDC_IFPLAYAUTO, BM_SETCHECK, bAutoPlay, 0) ;
		SendDlgItemMessage (hDlg, uAutoPlayFlag, BM_SETCHECK, TRUE, 0) ;
//		SendMessage (hDlg, WM_COMMAND, IDC_IFPLAYAUTO, 0) ;

		EnableWindow (GetDlgItem (hDlg, IDC_AUTOPLAY_SETTIME_D), bAutoPlay) ;
		EnableWindow (GetDlgItem (hDlg, IDC_AUTOPLAY_SETTIME_H), bAutoPlay) ;
		EnableWindow (GetDlgItem (hDlg, IDC_AUTOPLAY_SETTIME_M), bAutoPlay) ;
		EnableWindow (GetDlgItem (hDlg, IDC_AUTOPLAY_SETTIME_S), bAutoPlay) ;

		if (mds->md->option.tmAutoPlay)
			tm = gmtime (&mds->md->option.tmAutoPlay) ;
		else
		{
			time (&ltime) ;
			tm = gmtime (&ltime) ;
			tm->tm_min = 0 ;
			tm->tm_sec = 0 ;
		}

		tm->tm_hour += 9 ;
		tm->tm_mday += (tm->tm_hour > 23) ? 1 : 0 ;
		tm->tm_hour %= 24 ;

		SetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_D, tm->tm_mday, FALSE) ;
		SetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_H, tm->tm_hour, FALSE) ;
		SetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_M, tm->tm_min,  FALSE) ;
		SetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_S, tm->tm_sec,  FALSE) ;
		return TRUE ;

	case WM_COMMAND:
		switch (LOWORD (wParam))
		{
		case IDC_AUTOPLAY_SETTIME_D:
			if (HIWORD (wParam) == EN_UPDATE)
			{
				if (GetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_D, NULL, FALSE) > 31)
				{
					MessageBox (hDlg, "0 - 31までの数値を入力してください。", IDS_APPNAME, 0) ;
					SetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_D, 30, FALSE) ;
				}
			}
			return TRUE ;

		case IDC_AUTOPLAY_SETTIME_H:
			if (HIWORD (wParam) == EN_UPDATE)
			{
				if (GetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_H, NULL, FALSE) > 23)
				{
					MessageBox (hDlg, "0 - 23までの数値を入力してください。", IDS_APPNAME, 0) ;
					SetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_H, 23, FALSE) ;
				}
			}
			return TRUE ;

		case IDC_AUTOPLAY_SETTIME_M:
			if (HIWORD (wParam) == EN_UPDATE)
			{
				if (GetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_M, NULL, FALSE) > 59)
				{
					MessageBox (hDlg, "0 - 59までの数値を入力してください。", IDS_APPNAME, 0) ;
					SetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_M, 59, FALSE) ;
				}
			}
			return TRUE ;

		case IDC_IFPLAYAUTO:
			bAutoPlay = SendMessage ((HWND) lParam, BM_GETCHECK, 0, 0) ;

			EnableWindow (GetDlgItem (hDlg, IDC_AUTOPLAY_SETTIME_D), bAutoPlay) ;
			EnableWindow (GetDlgItem (hDlg, IDC_AUTOPLAY_SETTIME_H), bAutoPlay) ;
			EnableWindow (GetDlgItem (hDlg, IDC_AUTOPLAY_SETTIME_M), bAutoPlay) ;
			EnableWindow (GetDlgItem (hDlg, IDC_AUTOPLAY_SETTIME_S), bAutoPlay) ;
			return TRUE ;

		case IDC_AUTOPLAY_ONETIME:
		case IDC_AUTOPLAY_EVERYMINUTE:
		case IDC_AUTOPLAY_EVERYHOUR:
		case IDC_AUTOPLAY_EVERYDAY:
		case IDC_AUTOPLAY_EVERYWEEK:
			uAutoPlayFlag = LOWORD (wParam) ;
			return TRUE ;

		case IDC_RECORD_SOON:
		case IDC_RECORD_MSGBOX:
		case IDC_RECORD_WAIT:
			uRecordFlag = LOWORD (wParam) ;
			return TRUE ;

		case IDC_RECORD_WAITTIME:
			if (HIWORD (wParam) == EN_UPDATE)
				mds->md->option.uWait =
					GetDlgItemInt (hDlg, IDC_RECORD_WAITTIME, NULL, FALSE) ;
			return TRUE ;

		case IDOK:
			mds->md->option.bAutoPlay = bAutoPlay ;
			mds->md->option.uAutoPlay = uAutoPlayFlag ;
			mds->md->option.uRecord   = uRecordFlag ;

			GetDlgItemText (hDlg, IDC_COMMENT, mds->md->option.szComment, sizeof (mds->md->option.szComment) - 1) ;

			if (bAutoPlay)
			{
				time (&ltime) ;
				tm = gmtime (&ltime) ;

				tm->tm_mday = GetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_D, NULL, FALSE) ;
				tm->tm_hour = GetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_H, NULL, FALSE) ;
				tm->tm_min  = GetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_M, NULL, FALSE) ;
				tm->tm_sec  = GetDlgItemInt (hDlg, IDC_AUTOPLAY_SETTIME_S, NULL, FALSE) ;

				mds->md->option.tmAutoPlay = mktime (tm) ;
			}
			EndDialog (hDlg, TRUE) ;
			return TRUE ;

		case IDCANCEL:
			EndDialog (hDlg, FALSE) ;
			return TRUE ;
		}
		return FALSE ;
	}
	return FALSE ;
}
