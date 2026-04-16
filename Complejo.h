#pragma once
class CComplejo
{
public:
	CComplejo(void);
	double re;
	double im;
	//Complejo() {};
	CComplejo(double p_re, double p_im) { re = p_re; im = p_im; }
	CComplejo operator*(CComplejo f);
	CComplejo operator*(int c);
	CComplejo operator/(int p_n);
	CComplejo operator+=(CComplejo f);
	double norma();
	~CComplejo(void);
};
