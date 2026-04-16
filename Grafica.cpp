#include "pch.h"
#include "Grafica.h"
#include "StdAfx.h"
//#include ".\grafica.h"



// la matriz que guarda los datos de la matriz de fourier de CAlgoritmo como una proyección
// cada valor tiene un color asignado


Grafica::Grafica(void)
{	
	//ix = new point2d;

	
	ix.x = 0;
	ix.y = 0;
	iy.x = 0;
	iy.y = 0;
	ic.x = 0;
	ix.y = 0;
	ic.z = 0;
}

Grafica::~Grafica(void)
{
}

void Grafica::ReiniciaIxIyIc()
{
	ix.x = 0;
	ix.y = 0;
	iy.x = 0;
	iy.y = 0;
	ic.x = 0;
	ix.y = 0;
	ic.z = 0;
	dimensionx = 0;
	dimensiony = 0;
}

void Grafica::ReiniciaMatrizDeProyeccion()
{
	int i;
	for (i = 0; i < dimensionx; i++)
		delete[] matProyeccionDeMatrizFourier[i];
	delete matProyeccionDeMatrizFourier;
	dimensionx = 0;
	dimensiony = 0;
}

void Grafica::ObtieneDatos(int _ix_x, int _ix_y, int _iy_x, int _iy_y, int _ic_x, int _ic_y, int _ic_z, CAlgoritmo::point3d** matFourier, int dimensionFourierx, int dimensionFouriery, int offsetx, int offsety)
{

	/*ix.x = ixAlgoritmo.x;
	ix.y = ixAlgoritmo.y;*/
	//AfxMessageBox(ixAlgoritmo.x);
	
	ix.x = _ix_x;
	ix.y = _ix_y;
	iy.x = _iy_x;
	iy.y = _iy_y;
	ic.x = _ic_x;
	ic.y = _ic_y;
	ic.z = _ic_z;

	offset.x = offsetx;
	offset.y = offsety;

	//offset.x = 0;
	//offset.y = 0;

	double a, b, c;
	a = 80; //10.0;
	b = 40; //6.0;
	c = 40; //2.0;
	CrearProyeccion(matFourier, dimensionFourierx, dimensionFouriery, a, b, c);
}

//Dibuja los vectores ix, iy e ic en la imagen
void Grafica::DibujaVectores(CDC* dc, int _ix_x, int _ix_y, int _iy_x, int _iy_y, int _ic_x, int _ic_y, int _ic_z)
{
	CPen* pPluma = new CPen, * pPlumaAnterior = NULL;
	pPluma->CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
	pPlumaAnterior = dc->SelectObject(pPluma);

	// vector ix
	dc->MoveTo(_ic_x + 12, _ic_y + 25);
	dc->LineTo(_ix_x + _ic_x + 12, _ix_y + _ic_y + 25);
	// vector iy
	dc->MoveTo(_ic_x + 12, _ic_y + 25);
	dc->LineTo(_iy_x + _ic_x +12, _iy_y + _ic_y + 25);

	if (pPlumaAnterior)
		dc->SelectObject(pPlumaAnterior);
	pPluma->DeleteObject();
	delete pPluma;
}

// Dado un mapa de colores, asigna un valor RGB a cada punto de la matriz proyección
// El mapa de colores programado es de la siguiente forma
/*
				+---------------------------------------------------------------+
				|                                                               |
				+---------------------------------------------------------------+
				|         |              |              |             |         |
   Proporción   0        0.1            0.35           0.75          0.9       1.0

   Red          0         0              0             255           255       128
   Green        0         0             255            255            0         0
   Blue        143       255            255             0             0         0

*/
void Grafica::AsignaValorRGB(double proporcion, int& Red, int& Green, int& Blue)
{
	// la relación entre la gradación del color y la proporción está expresada como una gráfica de la forma
	//                      y = m (x-x0) + y0	
	// donde 'x' son las proporciones y 'y' es un valor R,G o B
	double m1, m2; //valores de las pendientes	
	// El mapa de colores
	if (proporcion >= 0.0 && proporcion <= 0.1)
	{
		// p1(0,143), p2(0.1,255)
		// m = y2 - y1 / x2 - x1
		m1 = (255.0 - 143.0) / 0.1; // para que me acuerde		
		Red = 0;
		Green = 0;
		// y = m (x-x0) + y0	
		Blue = (int)(m1 * proporcion + 143.0);
	}
	else if (proporcion > 0.1 && proporcion <= 0.35)
	{
		// p1(0.1,0), p2(0.35,255)
		// m = y2 - y1 / x2 - x1
		m1 = 255.0 / (0.35 - 0.1); // para que me acuerde
		Red = 0;
		// y = m (x-x0) + y0	
		Green = (int)(m1 * (proporcion - 0.1));
		Blue = 255;
	}
	else if (proporcion > 0.35 && proporcion <= 0.75)
	{
		// Color Rojo
		// p1(0.35, 0), p2(0.75,255)
		// m = y2 - y1 / x2 - x1
		m1 = 255.0 / (0.75 - 0.35); // para que me acuerde
		// Color Azul
		// p1(0.35, 255), p2(0.75,0)
		// m = y2 - y1 / x2 - x1
		m2 = -255.0 / (0.75 - 0.35); // para que me acuerde
		// y = m (x-x0) + y0	
		Red = (int)(m1 * (proporcion - 0.35));
		Green = 255;
		// y = m (x-x0) + y0	
		Blue = (int)(m2 * (proporcion - 0.75));
	}
	else if (proporcion > 0.75 && proporcion <= 0.9)
	{
		// p1(0.75, 255), p2(0.9,0)
		// m = y2 - y1 / x2 - x1
		m1 = -255.0 / (0.9 - 0.75); // para que me acuerde
		Red = 255;
		// y = m (x-x0) + y0	
		Green = (int)(m1 * (proporcion - 0.9));
		Blue = 0;
	}
	else if (proporcion > 0.9 && proporcion <= 1.0)
	{
		// p1(0.75, 255), p2(0.9,0)
		// m = y2 - y1 / x2 - x1
		m1 = (255 - 128) / (0.9 - 1.0); // para que me acuerde
		// y = m (x-x0) + y0	
		Red = (int)(m1 * (proporcion - 1.0) + 128.0);
		Green = 0;
		Blue = 0;
	}
	else
	{
		Red = 255;
		Green = 255;
		Blue = 255;
	}
}


// Crea la matriz matProyeccionDeMatrizFourier, la cual es una gráfica ortogonal con un valor
// RGB de la matriz de fourier de la clase CAlgoritmo 
void Grafica::CrearProyeccion(CAlgoritmo::point3d** matFourier, int dimensionFourierx, int dimensionFouriery, double a, double b, double c)
{
	int i, j;
	//1.- Crea la proyección
	dimensionx = dimensionFourierx;
	dimensiony = dimensionFouriery;
	matProyeccionDeMatrizFourier = new point2dRGB * [dimensionFourierx];
	for (i = 0; i < dimensionFourierx; i++)
		matProyeccionDeMatrizFourier[i] = new point2dRGB[dimensionFouriery];

	// Para crear la proyección se calculan las rectas que intersectan con el plano yz (plano del monitor
	// a partir de la fórmula
	//                         (x,y-y0,z-z0) = (t*a,t*b,t*c)
	// donde el vector dirección de las rectas es v=(a,b,c) 
	double t; // el parámetro t	

	for (j = 0; j < dimensionFouriery; j++) {
		for (i = 0; i < dimensionFourierx; i++) {
			// la intersección de la recta con el plano yz (x = 0)
			t = (double)i / a;
			// calcula los puntos en base a la ecuación de la recta
			// que tiene al vector [a,b,c] como su
			// vector dirección. yz es el plano al que pertenece el monitor
			matProyeccionDeMatrizFourier[i][j].x = (int)(t * b) + j;  // x es y
			matProyeccionDeMatrizFourier[i][j].y = (int)((t * c) + matFourier[i][j].z);  // y es z				
		}
	}
	//2.- Asigna un valor RGB
	double proporcion, valorMaximo;
	// Busca el mínimo y el máximo de la matriz de fourier	
	double z_menor, z_mayor;
	z_menor = 1000000000.0;
	z_mayor = -1000000000.0;

	for (j = 0; j < dimensionFouriery; j++) {
		for (i = 0; i < dimensionFourierx; i++) {
			if (z_menor > matFourier[i][j].z)
				z_menor = matFourier[i][j].z;
			if (z_mayor < matFourier[i][j].z)
				z_mayor = matFourier[i][j].z;
		}
	}

	// Encuentra la proporción en base a los valores mínimo y máximo que haya encontrado
	// y calcula el valor RGB que le corresponde
	valorMaximo = z_mayor - z_menor;
	int Red, Green, Blue;

	for (j = 0; j < dimensionFouriery; j++) {
		for (i = 0; i < dimensionFourierx; i++) {
			proporcion = (matFourier[i][j].z - z_menor) / valorMaximo;
			AsignaValorRGB(proporcion, Red, Green, Blue);
			matProyeccionDeMatrizFourier[i][j].Red = Red;
			matProyeccionDeMatrizFourier[i][j].Green = Green;
			matProyeccionDeMatrizFourier[i][j].Blue = Blue;
		}
	}
}

