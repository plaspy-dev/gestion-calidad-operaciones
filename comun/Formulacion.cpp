#include "StdAfx.h"
#include "Formulacion.h"

CFormulacion::CFormulacion(CListCtrlXP *lista)
{
	m_pLista= lista;
}

CFormulacion::~CFormulacion(void)
{
	POSITION pos;
	DWORD_PTR key;
	CString *valor;

	for (pos = m_pFormulas.GetStartPosition(); pos != NULL;)
	{
		m_pFormulas.GetNextAssoc(pos, (void *&)key, (void *&)valor);
		delete valor;
	}
}

void CFormulacion::AddRegla(int row, int col, const CString &valor) {

	m_pFormulas[(void *)MAKELPARAM(row, col)]= new CString(valor);
	m_pLista->SetItemText(row, col, Calcular(valor));
	Calcular(row, col);
}

CString CFormulacion::GetFormula(int row, int col) {

	return *(CString *)m_pFormulas[(void *)MAKELPARAM(row, col)];
}

CString CFormulacion::Calcular(const CString &formula) {

	CString formulafinal= formula;
	int p=0;
	while((p=formula.Find("cell(", p))!=-1) {

		CString temp= formula.Mid(p+5);
		p++;
		int fila= atoi(GetLeftString(temp, ",")); // fila
		temp= GetRightString(temp, ",");
		int columna= atoi(GetLeftString(temp, ")")); // col
		temp.Format("cell(%d,%d)", fila, columna);
		formulafinal.Replace(temp, CEditFloat::GetNormal(m_pLista->GetItemText(fila, columna)));
	}
	double resultado= m_pParser.eval(formulafinal);
	return CEditFloat::GetFormatNumber(resultado);
}

void CFormulacion::Calcular(int row, int col) {

	POSITION pos;
	DWORD_PTR key;
	CString *valor;

	for (pos = m_pFormulas.GetStartPosition(); pos != NULL;)
	{
		m_pFormulas.GetNextAssoc(pos, (void *&)key, (void *&)valor);
		
		int p=0;
		
		while((p=valor->Find("cell(", p))!=-1) {
			
			CString temp= valor->Mid(p+5);
			p++;
			int fila= atoi(GetLeftString(temp, ",")); // fila
			temp= GetRightString(temp, ",");
			int columna= atoi(GetLeftString(temp, ")")); // col
			if(fila==row && col==columna) { // hace referencia a este 
				
				fila= LOWORD(key);
				columna= HIWORD(key);
				m_pLista->SetItemText(fila, columna, Calcular(*valor));
				Calcular(fila, columna);
				break;
			}
		}
	}
}
