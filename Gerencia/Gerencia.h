// Gerencia.h : main header file for the Gerencia DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols

# include <Conector/Conector.h>
# include <JPrint/JPrint.h>
// CGerenciaApp
// See Gerencia.cpp for the implementation of this class
//

class CGerenciaApp : public CWinApp
{
public:
	CGerenciaApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
