#include "StdAfx.h"
#include "Formulacion.h"

class CCeldaForm {
	
protected:
	CUIntArray  m_uaFilas;
	CUIntArray  m_uaColumnas;
	CString		m_szFormula;
public:
	CCeldaForm(const CString &formula) {
	
		m_szFormula= formula;

		int p=0;
		while((p=formula.Find("cell(", p))!=-1) {

			CString temp= formula.Mid(p+5);
			p++;
			int fila= atoi(GetLeftString(temp, ",")); // fila
			temp= GetRightString(temp, ",");
			int columna= atoi(GetLeftString(temp, ")")); // col
			m_uaFilas.Add(fila);
			m_uaColumnas.Add(columna);
		}
	}
	CString GetFormula() const {
		return m_szFormula;
	}
	bool Depend(int row, int col) {
		
		for(int i=0; i<m_uaFilas.GetCount(); i++) {
			if(m_uaFilas[i]==row && m_uaColumnas[i]==col) {
				return true;
			}
		}
		return false;
	}
	CString Calcular(CListCtrlXP *pLista, CMathParser *pParser) const {

		CString temp;
		CString formulafinal= m_szFormula;
		int col, row;
		
		for(int i=0; i<m_uaFilas.GetCount(); i++) {
			
			row= m_uaFilas[i];
			col=m_uaColumnas[i];
			temp.Format("cell(%d,%d)", row, col);
			formulafinal.Replace(temp, CEditFloat::GetNormal(pLista->GetItemText(row, col)));
		}
		double resultado= pParser->eval(formulafinal);
		return CEditFloat::GetFormatNumber(resultado);
	}
};

CFormulacion::CFormulacion(CListCtrlXP *lista)
{
	m_pLista= lista;
}

CFormulacion::~CFormulacion(void)
{
	POSITION pos;
	DWORD_PTR key;
	CCeldaForm *valor;

	for (pos = m_pFormulas.GetStartPosition(); pos != NULL;)
	{
		m_pFormulas.GetNextAssoc(pos, (void *&)key, (void *&)valor);
		delete valor;
	}
}

void CFormulacion::AddRegla(int row, int col, const CString &valor) {

	CCeldaForm *info=new CCeldaForm(valor);
	m_pFormulas[(void *)MAKELPARAM(row, col)]= info;
	m_pLista->SetItemText(row, col, info->Calcular(m_pLista, &m_pParser));
	Calcular(row, col);
}

CString CFormulacion::GetFormula(int row, int col) {

	CCeldaForm *form= (CCeldaForm *)m_pFormulas[(void *)MAKELPARAM(row, col)];
	return form ? form->GetFormula() : NULL;
}
//
//CString CFormulacion::Calcular(const CString &formula) {
//
//	CString formulafinal= formula;
//	int p=0;
//	while((p=formula.Find("cell(", p))!=-1) {
//
//		CString temp= formula.Mid(p+5);
//		p++;
//		int fila= atoi(GetLeftString(temp, ",")); // fila
//		temp= GetRightString(temp, ",");
//		int columna= atoi(GetLeftString(temp, ")")); // col
//		temp.Format("cell(%d,%d)", fila, columna);
//		formulafinal.Replace(temp, CEditFloat::GetNormal(m_pLista->GetItemText(fila, columna)));
//	}
//	double resultado= m_pParser.eval(formulafinal);
//	return CEditFloat::GetFormatNumber(resultado);
//}

void CFormulacion::Calcular(int row, int col) {

	POSITION pos;
	DWORD_PTR key;
	CCeldaForm *valor;

	for (pos = m_pFormulas.GetStartPosition(); pos != NULL;)
	{
		m_pFormulas.GetNextAssoc(pos, (void *&)key, (void *&)valor);
		if(valor->Depend(row, col)) {
			
			int fila= LOWORD(key);
			int columna= HIWORD(key);

			m_pLista->SetItemText(fila, columna, valor->Calcular(m_pLista, &m_pParser));
			Calcular(fila, columna);
		}

		//
		//int p=0;
		//
		//while((p=valor->Find("cell(", p))!=-1) {
		//	
		//	CString temp= valor->Mid(p+5);
		//	p++;
		//	int fila= atoi(GetLeftString(temp, ",")); // fila
		//	temp= GetRightString(temp, ",");
		//	int columna= atoi(GetLeftString(temp, ")")); // col
		//	if(fila==row && col==columna) { // hace referencia a este 
		//		
		//		fila= LOWORD(key);
		//		columna= HIWORD(key);
		//		m_pLista->SetItemText(fila, columna, Calcular(*valor));
		//		Calcular(fila, columna);
		//		break;
		//	}
		//}
	}
}
