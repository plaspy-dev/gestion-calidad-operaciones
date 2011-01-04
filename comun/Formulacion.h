#pragma once
# include "MathParser.h"
# include <Componentes/Componentes.h>

class __declspec(dllexport) CFormulacion
{
protected:
	CListCtrlXP	*m_pLista;
	CMathParser m_pParser;
	CMapPtrToPtr m_pFormulas;
	void EliminarFila(int row, int col, int eliminar);
	void InsertItem(int row, int col, int nueva);
	// CString Calcular(const CString &formula);
public:
	CFormulacion(CListCtrlXP *lista);
	~CFormulacion(void);
	void AddRegla(int row, int col, const CString &valor, bool calcular=true);
	void Calcular(int row, int col);
	CString GetFormula(int row, int col);
	void Clean();
	void EliminarFila(int row);
	void InsertItem(int row);
};
