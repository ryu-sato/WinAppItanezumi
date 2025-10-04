/*======================================================================

	Itanezumi

	edit_data.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>
#include "resource.h"
#include "general.h"

/* Functions in main.c */

void DataSetAction            (int, int, int, int, DWORD, int) ;
void DataGetAction            (int, int, MOUSEACTION *) ;
void DataInsertAction         (int, int, MOUSEACTION *) ;
void DataDeleteAction         (int, int) ;

/* Functions in listbox.c */

void ListBoxSetText           (HWND, int, char *) ;
void ListBoxReplace           (HWND, int, int) ;

/* Functinos in this file */

BOOL CALLBACK EditDataDlgProc (HWND, UINT, WPARAM, LPARAM) ;
LRESULT CALLBACK ListBoxProc  (HWND, UINT, WPARAM, LPARAM) ;

/* Static variables */

static MOUSEDATA_SELECTED *mds ;
static WNDPROC            OldList ;

BOOL CALLBACK EditDataDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static MOUSEDATA md ;
	static int       iExtraAction, iIndex = -1, cyListBox ;
	MOUSEACTION      *pma ;
	DRAWITEMSTRUCT   *di ;
	RECT             rect ;
	char             szBuffer[256] ;
	int              i ;

	switch (uMsg)
	{
	case WM_INITDIALOG:
		mds = (MOUSEDATA_SELECTED *) lParam ;
		md = *mds->md ;

			// データリスト

		SendDlgItemMessage (hDlg, IDC_DATALIST, WM_SETREDRAW, FALSE, 0) ;
		for (pma = mds->md->ma; pma != mds->md->pmaEnd; pma++)
		{
			wsprintf (szBuffer, "%s [%4d,%4d] %d", szMouseMsg[pma->mouse],
					  pma->pos.x, pma->pos.y, pma->time) ;

			SendDlgItemMessage (hDlg, IDC_DATALIST, LB_INSERTSTRING,
								(WPARAM) -1, (LPARAM) szBuffer) ;
			SendDlgItemMessage (hDlg, IDC_DATALIST, LB_SETITEMHEIGHT,
								pma - mds->md->pmaEnd, MAKELPARAM (12, 0)) ;
		}
		SendDlgItemMessage (hDlg, IDC_DATALIST, WM_SETREDRAW, TRUE, 0) ;

		GetWindowRect (GetDlgItem (hDlg, IDC_DATALIST), &rect) ;
		cyListBox = rect.bottom - rect.top ;

		for (i = 0; i < NUMMOUSEMSG; i++)
			SendDlgItemMessage (hDlg, IDC_ACTION, CB_ADDSTRING,
								0, (LPARAM) szMouseMsg[i]) ;

		iExtraAction = mds->md->option.iExtra ;
		SendDlgItemMessage (hDlg, iExtraAction, BM_SETCHECK, TRUE, 0) ;

		OldList = (WNDPROC) SetWindowLong (GetDlgItem (hDlg, IDC_DATALIST),
										   GWL_WNDPROC, (LONG) ListBoxProc) ;
		return TRUE ;

	case WM_DRAWITEM:
		di = (LPDRAWITEMSTRUCT) lParam ;

		if (di->itemAction == ODA_FOCUS)
			DrawFocusRect (di->hDC, &di->rcItem) ;
		else
		{
			if (di->itemState == ODS_SELECTED)
			{
				SetTextColor (di->hDC, GetSysColor (COLOR_HIGHLIGHTTEXT)) ;
				SetBkColor   (di->hDC, GetSysColor (COLOR_HIGHLIGHT)) ;
			}
			else
			{
				switch (mds->md->ma[di->itemID].mouse)
				{
				case 1: case 2: case 4: case 5: case 7: case 8:
					SetTextColor (di->hDC, RGB (0, 0, 255)) ;
					break ;

				case 3: case 6: case 9:
					SetTextColor (di->hDC, RGB (255, 0, 0)) ;
					break ;

				default :
					SetTextColor (di->hDC, RGB (0, 0, 0)) ;
					break ;
				}
				SetBkColor (di->hDC, RGB (255, 255, 255)) ;
			}

			SendMessage (di->hwndItem, LB_GETTEXT, di->itemID, (LPARAM) szBuffer) ;
			ExtTextOut (di->hDC, 2, di->rcItem.top, ETO_OPAQUE, &di->rcItem,
						szBuffer, lstrlen (szBuffer), NULL) ;
		}
		return TRUE ;

	case WM_COMMAND:
	switch (LOWORD (wParam))
	{
	case IDC_DATALIST:
		if (HIWORD (wParam) == LBN_SELCHANGE)
		{
			iIndex = SendMessage ((HWND) lParam, LB_GETCURSEL, 0, 0) ;

			pma = &mds->md->ma[iIndex] ;
			SetDlgItemInt (hDlg, IDC_POSX, pma->pos.x, FALSE) ;
			SetDlgItemInt (hDlg, IDC_POSY, pma->pos.y, FALSE) ;
			SendDlgItemMessage (hDlg, IDC_ACTION, CB_SETCURSEL, pma->mouse, 0) ;
			SetDlgItemInt (hDlg, IDC_WAITTIME, pma->time, FALSE) ;
		}
		return FALSE ;

	case IDC_CHANGE:
		if (iIndex != LB_ERR)
		{
			DataSetAction (mds->iDataNo, iIndex,
						   GetDlgItemInt (hDlg, IDC_POSX, FALSE, FALSE),
						   GetDlgItemInt (hDlg, IDC_POSY, FALSE, FALSE),
						   GetDlgItemInt (hDlg, IDC_WAITTIME, FALSE, FALSE),
						   SendDlgItemMessage (hDlg, IDC_ACTION,
											   CB_GETCURSEL, 0, 0)) ;

			wsprintf (szBuffer, "%s [%4d,%4d] %d",
					  szMouseMsg[mds->md->ma[iIndex].mouse],
					  mds->md->ma[iIndex].pos.x,
					  mds->md->ma[iIndex].pos.y,
					  mds->md->ma[iIndex].time) ;

			ListBoxSetText (GetDlgItem (hDlg, IDC_DATALIST), iIndex, szBuffer) ;
			SendDlgItemMessage (hDlg, IDC_DATALIST, LB_SETCURSEL, iIndex, 0) ;
		}
		return TRUE ;

	case IDC_ADD:
		iIndex = SendDlgItemMessage (hDlg, IDC_DATALIST, LB_GETCOUNT, 0, 0) ;

		DataSetAction (mds->iDataNo, iIndex,
					   GetDlgItemInt (hDlg, IDC_POSX, FALSE, FALSE),
					   GetDlgItemInt (hDlg, IDC_POSY, FALSE, FALSE),
					   GetDlgItemInt (hDlg, IDC_WAITTIME, FALSE, FALSE),
					   SendDlgItemMessage (hDlg, IDC_ACTION,
										   CB_GETCURSEL, 0, 0)) ;

		wsprintf (szBuffer, "%s [%4d,%4d] %d",
				  szMouseMsg[mds->md->ma[iIndex].mouse],
				  mds->md->ma[iIndex].pos.x, mds->md->ma[iIndex].pos.y,
				  mds->md->ma[iIndex].time) ;
		SendDlgItemMessage (hDlg, IDC_DATALIST, LB_ADDSTRING,
							0, (LPARAM) szBuffer) ;
		SendDlgItemMessage (hDlg, IDC_DATALIST, LB_SETCURSEL, iIndex, 0) ;
		return TRUE ;

	case IDC_NOACTION:
	case IDC_SHUTDOWN:
	case IDC_LOGOFF:
	case IDC_REBOOT:
		iExtraAction = LOWORD (wParam) ;
		return TRUE ;

	case IDOK:
		iIndex = -1 ;
		mds->md->option.iExtra = iExtraAction ;
		mds->md->pmaEnd = &mds->md->ma[
			SendDlgItemMessage (hDlg, IDC_DATALIST, LB_GETCOUNT, 0, 0)] ;
		EndDialog (hDlg, TRUE) ;
		return TRUE ;

	case IDCANCEL:
		*mds->md = md ;
		EndDialog (hDlg, FALSE) ;
		return TRUE ;
	}
	return FALSE ;
	}
	return FALSE ;
}

LRESULT CALLBACK ListBoxProc (HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	int iIndex ;

	if (uMsg == WM_KEYDOWN && wParam == VK_DELETE)
	{
		if ((iIndex = SendMessage (hWnd, LB_GETCURSEL, 0, 0)) != LB_ERR)
		{
			SendMessage (hWnd, LB_DELETESTRING, iIndex, 0) ;
			DataDeleteAction (mds->iDataNo, iIndex) ;
			iIndex = LB_ERR ;
		}
	}

	return CallWindowProc (OldList, hWnd, uMsg, wParam, lParam) ;
}
