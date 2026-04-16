#include "pch.h"
#include "Complejo.h"
#include <math.h>
#include <stdlib.h>

CComplejo::CComplejo(void)
{
}

CComplejo CComplejo::operator*(CComplejo f)
{
	CComplejo r;

	r.re = re * f.re - im * f.im;
	r.im = re * f.im + im * f.re;
	return r;
}
CComplejo CComplejo::operator*(int c)
{
	CComplejo r;

	r.re = re * c;
	r.im = im * c;
	return r;
}
CComplejo CComplejo::operator/(int p_n)
{
	CComplejo r;

	r.re = re / p_n;
	r.im = im / p_n;
	return r;
}
CComplejo CComplejo::operator+=(CComplejo f)
{
	CComplejo r;

	re += f.re;
	im += f.im;
	return *this;
}
double CComplejo::norma()
{
	double r;
	r = sqrt(re * re + im * im);
	return r;
}

CComplejo::~CComplejo(void)
{
}