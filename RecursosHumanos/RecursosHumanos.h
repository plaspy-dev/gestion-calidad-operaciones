// RecursosHumanos.h : main header file for the RecursosHumanos DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols
# include <conector/Conector.h>
# include <JPrint/JPrint.h>

// CRecursosHumanosApp
// See RecursosHumanos.cpp for the implementation of this class
//

class CRecursosHumanosApp : public CWinApp
{
public:
	CRecursosHumanosApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
