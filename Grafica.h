#pragma once

#include "algoritmo.h"
#include <math.h>
#include "Complejo.h"
//#include "Dib.h"

class Grafica : CAlgoritmo
{
public:
	struct point2d
	{
		int x;
		int y;
	};
	struct point3d
	{
		int x;
		int y;
		double z;
	};
	// estructura que se compone de un punto (x,y) y un valor de color
	struct point2dRGB
	{
		int x;
		int y;
		int Red;
		int Green;
		int Blue;
	};
	
	// una escala de colores
	// las dimensiones de la matriz 
	point2d offset;
	point2d ix;
	point2d iy;
	point3d ic;
	int dimensionx;
	int dimensiony;
	point2dRGB** matProyeccionDeMatrizFourier;
	// Asigna un valor RGB a un punto de la proyección
	void AsignaValorRGB(double proporcion, int& Red, int& Green, int& Blue);
	// Transforma los datos de una matriz de fourier para que puedan ser mostrados como una gráfica
	void CrearProyeccion(CAlgoritmo::point3d** matFourier, int dimensionFourierx, int dimensionFouriery, double a, double b, double c);

public:
	Grafica(void);
	~Grafica(void);
	void ReiniciaIxIyIc();
	void ReiniciaMatrizDeProyeccion();
	void ObtieneDatos(int _ix_x, int _ix_y, int _iy_x, int _iy_y, int _ic_x, int _ic_y, int _ic_z, CAlgoritmo::point3d** matFourier, int dimensionFourierx, int dimensionFouriery, int offsetx, int offsety);
	void DibujaVectores(CDC* dc, int _ix_x, int _ix_y, int _iy_x, int _iy_y, int _ic_x, int _ic_y, int _ic_z);
	//void Graficar(CDC* dc, int offsetx, int offsety);
};
