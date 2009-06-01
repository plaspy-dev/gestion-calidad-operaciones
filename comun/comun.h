// comun.h : main header file for the comun DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols
# include <Conector/Conector.h>
# include "FiltroDlg.h"
# include "ArchivosID.h"
#include "FichaTecnicaDocumentoDlg.h"

__declspec(dllexport) CFiltroDlg *GetDlgFiltro(CConector *conector, const CString &query, const CString &titulo);
__declspec(dllexport) CFichaTecnicaDocumentoDlg *GetDlgDocumento(CConector *conector,const CArchivosID *archivo=NULL, bool fichatecnica=true);
// CcomunApp
// See comun.cpp for the implementation of this class
//

class CcomunApp : public CWinApp
{
public:
	CcomunApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
