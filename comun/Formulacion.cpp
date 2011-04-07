#include "StdAfx.h"
#include "Formulacion.h"

// #define SHOW_FORMULAS

class CCeldaForm {
	
public:
	bool		m_bCalcular;
protected:
	CUIntArray  m_uaFilas;
	CUIntArray  m_uaColumnas;
	CString		m_szFormula;
public:
	CCeldaForm(const CString &formula) {
	
		m_bCalcular=false;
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

#ifdef SHOW_FORMULAS
		return m_szFormula;
#endif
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
	bool InsertItem(int nueva) {

		CString valorareemplazar, valornuevo;

		for(int i=0; i<m_uaFilas.GetCount(); i++) {
			if(m_uaFilas[i]>=nueva) { // es superior sumar 1
				
				valorareemplazar.Format("cell(%d,%d)", m_uaFilas[i], m_uaColumnas[i]);
				valornuevo.Format("cell(%d,%d)", m_uaFilas[i]+1, m_uaColumnas[i]);
				m_uaFilas[i]= m_uaFilas[i]+1;
				m_szFormula.Replace(valorareemplazar, valornuevo);
			}
		}
		return m_bCalcular;
	}
	bool EliminarFila(int eliminar) {

		m_bCalcular=false;
		CString valorareemplazar, valornuevo;

		for(int i=0; i<m_uaFilas.GetCount(); i++) {
			if(m_uaFilas[i]==eliminar) {
				
				m_bCalcular=true;
				valorareemplazar.Format("cell(%d,%d)", m_uaFilas[i], m_uaColumnas[i]);
				m_szFormula.Replace(valorareemplazar, "");
				m_uaFilas.RemoveAt(i);
				m_uaColumnas.RemoveAt(i);
				i--;
			} else if(m_uaFilas[i]>eliminar) { // es superior restar 1
				
				valorareemplazar.Format("cell(%d,%d)", m_uaFilas[i], m_uaColumnas[i]);
				valornuevo.Format("cell(%d,%d)", m_uaFilas[i]-1, m_uaColumnas[i]);
				m_uaFilas[i]= m_uaFilas[i]-1;
				m_szFormula.Replace(valorareemplazar, valornuevo);
			}
		}
		return m_bCalcular;
	}
};

CFormulacion::CFormulacion(CListCtrlXP *lista)
{
	m_pLista= lista;
}

CFormulacion::~CFormulacion(void)
{
	Clean();
}

void CFormulacion::Clean() {

	POSITION pos;
	DWORD_PTR key;
	CCeldaForm *valor;

	for (pos = m_pFormulas.GetStartPosition(); pos != NULL;)
	{
		m_pFormulas.GetNextAssoc(pos, (void *&)key, (void *&)valor);
		delete valor;
	}
	m_pFormulas.RemoveAll();
}

void CFormulacion::AddRegla(int row, int col, const CString &valor, bool calcular/*=true*/) {

	CCeldaForm *info=(CCeldaForm *)m_pFormulas.GetValueAt((void *)MAKELPARAM(row, col));
	if(info) {
		delete info;
		m_pFormulas.RemoveKey((void *)MAKELPARAM(row, col));
	}
	if(valor.IsEmpty()) 
		return;

	info=new CCeldaForm(valor);
	m_pFormulas[(void *)MAKELPARAM(row, col)]= info;
	if(calcular) {
		m_pLista->SetItemText(row, col, info->Calcular(m_pLista, &m_pParser));
		Calcular(row, col);
	}
}

CString CFormulacion::GetFormula(int row, int col) {

	CCeldaForm *form= (CCeldaForm *)m_pFormulas.GetValueAt((void *)MAKELPARAM(row, col));
	return form ? form->GetFormula() : NULL;
}

void CFormulacion::EliminarFila(int row, int col, int eliminar) {

	DWORD_PTR key= MAKELPARAM(row, col);
	CCeldaForm *valor=(CCeldaForm *)m_pFormulas.GetValueAt((void *)key);
	if(valor==NULL)
		return;

	if(row==eliminar) { // eliminamos las columnas con este valor

		delete valor;
		m_pFormulas.RemoveKey((void *)key);
		return; // no hacemos nada mas
	}
	
	if(row>eliminar) { // queda por debajo toca subirlo un nivel

		m_pFormulas.RemoveKey((void *)key); // dejamos libre el puesto
		valor->EliminarFila(eliminar);

		// verificamos si esta vacio
		key= MAKELPARAM(row-1, col);

		ASSERT(m_pFormulas[(void *)key]==NULL);
		m_pFormulas[(void *)key]= valor;
	} else {
		valor->EliminarFila(eliminar);
	}
}

void CFormulacion::EliminarFila(int row) {
	
	POSITION pos;
	DWORD_PTR key;
	CCeldaForm *valor;
	CWaitCursor wait;

	for (pos = m_pFormulas.GetStartPosition(); pos != NULL;) { // marcamos todos los elementos del mapa

		m_pFormulas.GetNextAssoc(pos, (void *&)key, (void *&)valor);
		valor->m_bCalcular=false;
	}

	for(int i=0; i<m_pLista->GetItemCount(); i++) {
		for(int j=0; j<m_pLista->GetColumnCount(); j++) {

			valor= (CCeldaForm *)m_pFormulas.GetValueAt((void *)MAKELPARAM(i, j));
			if(valor) {
				EliminarFila(i, j, row);
			}
		}
	}

	for (pos = m_pFormulas.GetStartPosition(); pos != NULL;) { // marcamos todos los elementos del mapa

		m_pFormulas.GetNextAssoc(pos, (void *&)key, (void *&)valor);
		if(valor->m_bCalcular) {
			Calcular(LOWORD(key), HIWORD(key));
		}
	}
}

void CFormulacion::InsertItem(int row, int col, int nueva) {

	DWORD_PTR key= MAKELPARAM(row, col);
	CCeldaForm *valor=(CCeldaForm *)m_pFormulas.GetValueAt((void *)key);
	if(valor==NULL)
		return;

	if(row>=nueva) { // queda por debajo toca subirlo un nivel

		m_pFormulas.RemoveKey((void *)key); // dejamos libre el puesto
		valor->InsertItem(nueva);

		// verificamos si esta vacio
		key= MAKELPARAM(row+1, col);

		ASSERT(m_pFormulas[(void *)key]==NULL);
		m_pFormulas[(void *)key]= valor;
	} else {
		valor->InsertItem(nueva);
	}
}

void CFormulacion::InsertItem(int row) {

	POSITION pos;
	DWORD_PTR key;
	CCeldaForm *valor;

	for(int i=m_pLista->GetItemCount()-1; i>=0; i--) {
		for(int j=0; j<m_pLista->GetColumnCount(); j++) {

			valor= (CCeldaForm *)m_pFormulas.GetValueAt((void *)MAKELPARAM(i, j));
			if(valor) {
				// TRACE("%d,%d\n", i, j);
				InsertItem(i, j, row);
			}
		}
	}
}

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
	}
}
