#include "StdAfx.h"
#include "MathParser.h"
# include <math.h>

double op_plus(double a,double b)
{
	return (a+b);
}

double op_moins(double a,double b)
{
	return (a-b);
}

double op_div(double a,double b)
{
	// ASSERT(b);
	return b ? (a/b) : 0;
}

double op_mul(double a,double b)
{
	return (a*b);
}

double op_mod(double a,double b)
{
	return (double)((int) a%(int) b);
}

double op_sin(double a,double b)
{
	return sin( b*3.1415926535/180);
}

double op_cos(double a,double b)
{
	return cos(b*3.1415926535/180);
}

double op_tan(double a,double b)
{
	return tan(b*3.1415926535/180);
}

double op_raiz(double a,double b)
{
	return sqrt(b);
}

CMathParser::CMathParser(void)
{
	m_pFunciones.Add(new COperadores("+", 1, op_plus));
	m_pFunciones.Add(new COperadores("-", 1, op_moins));
	m_pFunciones.Add(new COperadores("/", 2, op_div));
	m_pFunciones.Add(new COperadores("*", 2, op_mul));
	m_pFunciones.Add(new COperadores("%", 2, op_mod));
	m_pFunciones.Add(new COperadores("s", 3, op_sin));
	m_pFunciones.Add(new COperadores("c", 3, op_cos));
	m_pFunciones.Add(new COperadores("t", 3, op_tan));
	m_pFunciones.Add(new COperadores("r", 3, op_raiz));
}

CMathParser::~CMathParser(void)
{
	for(int i=0; i<m_pFunciones.GetCount(); i++) {
		COperadores *oper= (COperadores *)m_pFunciones[i];
		delete oper;
	}
}

int CMathParser::find_last_op(char *str,double p)
{
	int	pos;
	int	i;
	int	ret;
	int	par;

	ret = -2;
	par = 0;
	pos = strlen(str)-1;
	while (pos>=0)
	{
		if (str[pos] == ')')
			par ++;
		if (str[pos] == '(')
			par --;
		i = 0;
		while (!par && m_pFunciones.GetCount()>i)
		{
			if (strncmp(((COperadores *)m_pFunciones[i])->m_szOperador, (const char *)&str[pos], ((COperadores *)m_pFunciones[i])->m_szOperador.GetLength())==0)
			{
				ret = -1;
				if (((COperadores *)m_pFunciones[i])->m_nPrioridad==p)
					return (pos);
			}
			i ++;
		}
		pos --;
	}
	return (ret);
}

double CMathParser::is_nb(char *str)
{
	if (*str=='(')
	{
		str[strlen(str)-1] = 0;
		return (eval_expr(str+1,0));
	}
	return (atof(str));
}

double CMathParser::eval_expr(char *str,double p/*=0.0*/)
{
	int	pos;
	CString save;
	double	nb2;

	if ((pos = find_last_op(str,p))==-1)
		return (eval_expr(str,p+1));
	if (pos==-2)
		return (is_nb(str));
	nb2 = eval_expr(str+pos+1,p+1);
	save = &str[pos];
	str[pos] = 0;
	pos = 0;
	while (m_pFunciones.GetCount()>pos)
	{
		if (strncmp( ((COperadores *)m_pFunciones[pos])->m_szOperador, save, ((COperadores *)m_pFunciones[pos])->m_szOperador.GetLength())==0)
			return (((COperadores *)m_pFunciones[pos])->m_pf(eval_expr(str,p),nb2));
		pos ++;
	}
	return 0;
}

double CMathParser::eval(const CString &formula) {

	char *szFormula= new char[formula.GetLength()+1];
	DWORD_PTR direccion= (DWORD_PTR)szFormula;
	strcpy(szFormula, formula);
	double resultado= eval_expr(szFormula);
	szFormula= (char *) direccion;
	delete szFormula;
	return resultado;
}

