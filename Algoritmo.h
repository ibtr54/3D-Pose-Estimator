#pragma once

#include <math.h>
#include "Complejo.h"
#define ABS(x) (x < 0 ? -(x) : (x))
#define EPS 0.00001
#define LIM_OF_COND 2.f

class CAlgoritmo
{
	// variables
public:
	struct point2d
	{
		double x;
		double y;
	};
	struct point3d
	{
		double x;
		double y;
		double z;
	};
	// nombre de la imagen, sirve para graficar
	CString PictureName;
	// dimensiones 'x' y 'y' de la imagen sin procesar
	int dimensionImagenx;
	int dimensionImageny;
	// dimensión de 'x' y 'y' de la fft de la imagen
	int dimensionFourier;
	// matriz que contiene los pixeles de la imagen: sqrt(red*red + green*green + blue*blue)
	point3d** matImagen;
	// matriz que contiene la transformada de fourier de la imagen: log(fft + 1)
	point3d** matFourier;
	// los cuatro vectores 'u' de los máximos puntos de energía de la imagen calibrada
	// u(0)={f1, f2}, u(1)={-f1, f2}, u(2)={f1, -f2}, u(3)={-f1, -f2}, en este caso son positivos porque
	// las coordenadas de los pixeles siempre son positivas. La magnitud (coordenada z) no importa.
	point2d* u;
	// los cuatro vectores 'v' de los máximos puntos de energía de la imagen a analizar,
	// en este caso son positivos porque las coordenadas de los pixeles siempre son positivas.
	point3d* v;
	// la matriz H para estimar 'ix' e 'iy'
	double** H;
	// la matriz inversa de H
	double** inversaH;
	// los vectores estimados 'ix' e 'iy'
	point2d ix;
	point2d iy;
	// el vector 'ic' y el valor F(W)=  (g(v1))^2 + (g(v2))^2 + (g(v3))^2 +(g(v4))^2
	point3d ic;
	// apuntador al objeto que se encarga de dibujar en el documento, sirve para desplegar la parte
	// de la imagen que está siendo procesada por la parte de búsqueda de Ic.
	CDC* cdc;
	// las dimensiones de la matriz Wn
	int dimensionWnx;
	int dimensionWny;
	//Matriz Wn que guarda. los valores F(Wn)=  (g(v1))^2 + (g(v2))^2 + (g(v3))^2 +(g(v4))^2;
	// y representa las  posiciones de prueba de la máscara. 
	// Wn.x = ic0x, coordenada x de un punto ic propuesto
	// Wn.y = ic0y, coordenada y de un punto ic propuesto
	// Wn.z = F(W)=  (g(v1))^2 + (g(v2))^2 + (g(v3))^2 +(g(v4))^2
	point3d** Wn;

	// funciones
public:
	CAlgoritmo(void);
	~CAlgoritmo(void);
	// obtiene la imagen y sus dimensiones
	BOOL ObtieneImagen(CDC* pDC, RECT* rt, CString pictureName);
	void BorraImagen();
	void ReinicializaDatosBusquedaIxIyIc();
	void BusquedaIxIyIc(CDC* pDC, RECT* rt, CString pictureName);
	bool showIcSearch;
	CWnd* tA;

protected:
	int Powerof2(int n);
	short FFT(short int dir, int dimension, double* x, double* y);
	int FFT2D(point3d** c, CComplejo** d, int nx, int ny, int dir);
	void Fourier(int r, int dimImagenx, int dimImageny, int dimFourier, point3d** matrizImagen, point3d** matrizFourier);
	int GSolve(double** a, int n, double* x);
	BOOL MinimosCuadradosParabola(double Zm, double ax, double ay, point3d** z, RECT* rt, int dim, double* res);
	int ExtraccionDeMaximos(int f1, int f2, int dimFourier, int franja, int np, point3d** matrizFourier, point3d* maximos, bool busquedaIxIy);
	void EstimacionDeMatrizH(/*point3d *v , point2d *u, double **H*/);
	void EstimacionDeMatrizHIxIy();
	void DelimitaVentana(point3d vectorTraslacion, point2d vectorB, point2d vectorC, RECT* rt);
	int MatrizInversa(double** matriz, double** matrizInversa);
	void SuprimeFondo(point3d* ic0, int dimensionx, int dimensiony, point3d** matFragmentoImagen);
	int BusquedaDeMaximos(int dimensionFragmentox, int dimensionFragmentoy, point3d** matFragmentoImagen, point3d* v0);
	void FuncionF(point3d& ic_prueba);
	void multiplicacionMatrizVector(double** matriz, double* vector, double* resultado);
	void productoCruz(point3d* u, point3d* v, point3d* resultado);
	double ProductoPunto(point2d* u, point2d* v);
	double Norma(point3d* vector);
	double Norma(point2d* vector);
	void VectorUnitario(point2d* vector, point2d* vectorUnitario);
	int PruebaMatrizWn(RECT region, int tamagnoRejillax, int tamagnoRejillay);
	int PruebaBusquedaIc(point3d* ic_prueba, RECT region, int tamagnoRejillax, int tamagnoRejillay);
	void BusquedaDeIc();
	void imprimeMatriz(point3d** matriz, int dimensionx, int dimensiony, CString nombreImagen, CString nombreArchivo);
	void imprimeMaximosIxIyIc(point3d* maximos, CString nombre);
};
