/*======================================================================

	Itanezumi

	display.c

	(c) Copyright 2002 By sand. All right reserved.

		HomePage	http://sand.com
		E-Mail		sand@mizar.freemail.ne.jp

  ======================================================================*/

#include <windows.h>
#include <stdio.h>
#include <math.h>
#include "general.h"

/* Functions in this file */

static void DispColorText (HDC, int, int, const char *, int, COLORREF) ;
void DispDataTitle        (HDC, int, int) ;
void DispDataInfo         (HDC, int, int, RECT *, int, MOUSEDATA *) ;
void DispDataComment      (HDC, int, int, RECT *, char *) ;
void DispRecordingMsg     (HDC, int, int, RECT *, int, int) ;
void DispPlayingMsg       (HDC, int, int, RECT *, int, int) ;

//---- 色つきのテキストを表示 -------------------------------------------
//
//	DispColorText
//
//	引数
//		hdc		:デバイスコンテキストハンドル
//		x		:描画開始x座標
//		y		:描画開始y座標
//		szText	:描画する文字列
//		len		:描画する文字列の長さ
//		color	:描画する文字列の色
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void DispColorText (HDC hdc, int x, int y,
					const char *szText, int len, COLORREF color)
{
	COLORREF crOld ;

	crOld = SetTextColor (hdc, color) ;
	TextOut (hdc, x, y, szText, (len == -1) ? lstrlen (szText) : len) ;
	SetTextColor (hdc, crOld) ;
}

//---- データタイトルを表示 ---------------------------------------------
//
//	DispDataTitle
//
//	引数
//		hdc		:デバイスコンテキストハンドル
//		x		:描画開始x座標
//		y		:描画開始y座標
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void DispDataTitle (HDC hdc, int x, int y)
{
	const char szTop[] = "            |FILE NAME|           " \
						 "|AUTO PLAY TIME|    |SECONDS|" ;

	DispColorText (hdc, x, y, szTop, -1, COLOR_SEPALATE) ;
}

//---- データ情報を表示 -------------------------------------------------
//
//	DispDataInfo
//
//	引数
//		hdc		:デバイスコンテキストハンドル
//		x		:描画開始x座標
//		y		:描画開始y座標
//		rect	:描画する範囲
//		iDataNo	:データナンバー
//		md		:描画するデータ
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void DispDataInfo (HDC hdc, int x, int y, RECT *rect, int iDataNo, MOUSEDATA *md)
{
	const char szFormat[] = "Data%d   %15s   %24s   %10s" ;
	char       szBuffer[128] ;
	char       szFileTitle[16], szAutoPlayTime[26], szTime[11] ;
	char       *p ;

		// ファイル名

	if (!md->szFileTitle[0])
		wsprintf (md->szFileTitle, "tempfile%d", iDataNo + 1) ;

	if (lstrlen (md->szFileTitle) > 15)
	{
		memcpy (szFileTitle, md->szFileTitle, 12) ;
		strcpy (szFileTitle + 12, "...") ;
	}
	else
		strcpy (szFileTitle, md->szFileTitle) ;

		// 時間

	if (log10 (md->option.dwSumTime) + 1 > 11)
	{
		sprintf (szTime, "%10.2f", (double) md->option.dwSumTime / 1000) ;
		strcpy (szTime + 7, "...") ;
	}
	else
		sprintf (szTime, "%.2f", (double) md->option.dwSumTime / 1000) ;

		// 自動再生時刻を取得

	lstrcpy (szAutoPlayTime, md->option.bAutoPlay ? ctime (&md->option.tmAutoPlay) : "OFF") ;

	if (p = strchr (szAutoPlayTime, '\n'))	// \nを切り落とす
		*p = '\0';

	ExtTextOut (hdc, x, y, ETO_OPAQUE, rect, szBuffer,
				sprintf (szBuffer, szFormat, iDataNo + 1,
						 szFileTitle, szAutoPlayTime, szTime), NULL) ;
}

//---- コメントを表示 ---------------------------------------------------
//
//	DispDataComment
//
//	引数
//		hdc			:デバイスコンテキストハンドル
//		x			:描画開始x座標
//		y			:描画開始y座標
//		rect		:描画する範囲
//		szComment	:描画するコメント
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void DispDataComment (HDC hdc, int x, int y, RECT *rect, char *szComment)
{
	char szBuffer[128] ;

	ExtTextOut (hdc, x, y, ETO_OPAQUE, rect, szBuffer,
				wsprintf (szBuffer, "COMMENT ... %s",
						  szComment[0] ? szComment : "なし"), NULL) ;
}

//---- 記録中の動作情報を表示 -------------------------------------------
//
//	DispRecordingMsg
//
//	引数
//		hdc			:デバイスコンテキストハンドル
//		x			:描画開始x座標
//		y			:描画開始y座標
//		rect		:描画する範囲
//		iActionNo	:
//		mouse		:マウスの動作
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void DispRecordingMsg (HDC hdc, int x, int y, RECT *rect,
					   int iActionNo, int mouse)
{
	const char szFormat[] = "記録中(%d) ... %s" ;
	char       szBuffer[128] ;
	int        len ;

	len = wsprintf (szBuffer, szFormat, iActionNo, szMouseMsg[mouse]) ;
	ExtTextOut (hdc, x, y, ETO_OPAQUE, rect, szBuffer, len, NULL) ;
}

//---- 再生中の動作情報を表示 -------------------------------------------
//
//	DispPlayingMsg
//
//	引数
//		hdc				:デバイスコンテキストハンドル
//		x				:描画開始x座標
//		y				:描画開始y座標
//		rect			:描画する範囲
//		iPercent		:現在の進行度合い
//		iButtonIndex	:現在の動作情報
//
//	戻り値
//		なし
//
//----------------------------------------------------------------------

void DispPlayingMsg (HDC hdc, int x, int y, RECT *rect,
					 int iPercent, int iButtonIndex)
{
	const char szFormat[] = "再生中(%02d%%) ... %s" ;
	char       szBuffer[128] ;
	int        len ;

	len = wsprintf (szBuffer, szFormat, iPercent, szMouseMsg[iButtonIndex]) ;
	ExtTextOut (hdc, x, y, ETO_OPAQUE, rect, szBuffer, len, NULL) ;
}

