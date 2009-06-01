// Calidad.h : main header file for the Calidad DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols
# include <Conector/Conector.h>
# include <JPrint/JPrint.h>

// CCalidadApp
// See Calidad.cpp for the implementation of this class
//

class CCalidadApp : public CWinApp
{
public:
	CCalidadApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
