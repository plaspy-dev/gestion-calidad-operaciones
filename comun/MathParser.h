#pragma once

class __declspec(dllexport) CMathParser
{
	class COperadores {
	public:
		CString m_szOperador;
		int m_nPrioridad;
		double (*m_pf)(double, double);
		COperadores(const CString operador, int prioridad, double (*CMathParser::f)(double, double)) {

			m_szOperador= operador;
			m_nPrioridad= prioridad;
			m_pf=f;
		}
	};
protected:
	CPtrArray m_pFunciones;
	int find_last_op(char *str,double p);
	double is_nb(char *str);
	double eval_expr(char *str,double p=0.0);
public:
	double eval(const CString &formula);
	CMathParser(void);
	~CMathParser(void);
};
