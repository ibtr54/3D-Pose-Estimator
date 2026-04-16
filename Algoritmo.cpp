

#include "pch.h"
//#include "StdAfx.h"
#include ".\algoritmo.h"
#include <atlstr.h>
#include "resource.h"
#include "3DProjectDlg.h"


CAlgoritmo::CAlgoritmo(void)
{
	ix.x = 0.0;
	ix.y = 0.0;
	ic.x = 0.0;
	ic.y = 0.0;
	ic.z = 0.0;
	PictureName = "";
	dimensionImagenx = 0;
	dimensionImageny = 0;
	dimensionFourier = 0;
	dimensionWnx = 0;
	dimensionWny = 0;
}

CAlgoritmo::~CAlgoritmo(void)
{
}

// lee la imagen directamente de la pantalla, esta función falla si en el momento
// de estarse ejecutando el programa está minimizado. Lo mejor sería que al momento
// de abrirse una imagen se leyeran los datos del archivo.
//// Guarda la imagen en la forma sqrt(red*red + green*green + blue*blue)
BOOL CAlgoritmo::ObtieneImagen(CDC* pDC, RECT* rt, CString pictureName)
{
	// puntero a la pantalla para poder dibujar
	SetDlgItemText(NULL,1015, L"Calculando... Obteniendo Imagen");
	
	cdc = pDC;
	int red, green, blue;
	UINT pixel;
	double valorMatImagen;
	int i, x, y;

	//Guarda el nombre de la imagen
	PictureName = pictureName;

	//obtiene dimensiones
	dimensionImagenx = abs(rt->right - rt->left);
	dimensionImageny = abs(rt->bottom - rt->top);

	//las dimensiones de la imagen deben ser mayores que 100 y menores de 1000
	if (dimensionImagenx < 100 || dimensionImageny < 100)
		return false;
	else if (dimensionImagenx > 1000 || dimensionImageny > 1000)
		return false;

	matImagen = new point3d * [dimensionImagenx];
	for (i = 0; i < dimensionImagenx; i++)
		matImagen[i] = new point3d[dimensionImageny];

	for (y = rt->top; y < rt->bottom; y++) {
		for (x = rt->left; x < rt->right; x++) {
			// lee la imagen
			pixel = pDC->GetPixel(x, y);
			red = ((pixel) & 0xff);
			green = (((pixel) >> 8) & 0xff);
			blue = (((pixel) >> 16) & 0xff);

			// y la guarda
			valorMatImagen = red * red + green * green + blue * blue;
			matImagen[x - rt->left][y - rt->top].x = (double)(x - rt->left);
			matImagen[x - rt->left][y - rt->top].y = (double)(y - rt->top);
			matImagen[x - rt->left][y - rt->top].z = sqrt(valorMatImagen);
		}
	}

	return true;
}

void CAlgoritmo::BorraImagen()
{
	int i;
	for (i = 0; i < dimensionImagenx; i++)
		delete[] matImagen[i];
	delete matImagen;
	dimensionImagenx = 0;
	dimensionImageny = 0;
	PictureName = "";
}

void CAlgoritmo::ReinicializaDatosBusquedaIxIyIc()
{
	int i;
	for (i = 0; i < dimensionFourier; i++)
		delete[] matFourier[i];
	delete matFourier;
	dimensionFourier = 0;

	for (i = 0; i < 2; i++)
		delete[] H[i];
	delete H;

	delete[] u;
	delete[] v;
	ix.x = 0.0;
	ix.y = 0.0;
	iy.x = 0.0;
	iy.y = 0.0;

	for (i = 0; i < 2; i++)
		delete[] inversaH[i];
	delete inversaH;

	ic.x = 0.0;
	ic.y = 0.0;
	ic.z = 0.0;

	for (i = 0; i < dimensionWnx; i++)
		delete[] Wn[i];
	delete Wn;
}

int CAlgoritmo::Powerof2(int n)
{
	// encuentra la potencia de dos cercana a un numero

	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... Powerof2");

	int b = 1;

	do {
		if (b < n) {
			b *= 2;
		}
		else
			break;
	} while (1);

	if (b < n)
		return (b * 2);
	else
		return b;
}
/*
   This computes an in-place complex-to-complex FFT
   x and y are the real and imaginary arrays of 2^m points.
   dir =  1 gives forward transform
   dir = -1 gives reverse transform
Formula: forward
				  N-1
				  ---
			  1   \          - j k 2 pi n / N
	  X(n) = ---   >   x(k) e                    = forward transform
			  N   /                                n=0..N-1
				  ---
				  k=0

	  Formula: reverse
				  N-1
				  ---
				  \          j k 2 pi n / N
	  X(n) =       >   x(k) e                    = forward transform
				  /                                n=0..N-1
				  ---
				  k=0
*/
short CAlgoritmo::FFT(short int dir, int dimension, double* x, double* y)
{	
	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando...");

	long n, i, i1, j, k, i2, l, l1, l2;
	double c1, c2, tx, ty, t1, t2, u1, u2, z;
	int m;
	/* calcula m, donde dim=2^m y n=dim*/
	m = 0;
	n = 1;
	while (n < dimension)
	{
		n *= 2;
		m++;

	}

	/* Do the bit reversal */
	i2 = n >> 1;
	j = 0;
	for (i = 0; i < n - 1; i++) {
		if (i < j) {
			tx = x[i];
			ty = y[i];
			x[i] = x[j];
			y[i] = y[j];
			x[j] = tx;
			y[j] = ty;
		}
		k = i2;
		while (k <= j) {
			j -= k;
			k >>= 1;
		}
		j += k;
	}

	/* Compute the FFT */
	c1 = -1.0;
	c2 = 0.0;
	l2 = 1;
	for (l = 0; l < m; l++) {
		l1 = l2;
		l2 <<= 1;
		u1 = 1.0;
		u2 = 0.0;
		for (j = 0; j < l1; j++) {
			for (i = j; i < n; i += l2) {
				i1 = i + l1;
				t1 = u1 * x[i1] - u2 * y[i1];
				t2 = u1 * y[i1] + u2 * x[i1];
				x[i1] = x[i] - t1;
				y[i1] = y[i] - t2;
				x[i] += t1;
				y[i] += t2;
			}
			z = u1 * c1 - u2 * c2;
			u2 = u1 * c2 + u2 * c1;
			u1 = z;
		}
		c2 = sqrt((1.0 - c1) / 2.0);
		if (dir == 1)
			c2 = -c2;
		c1 = sqrt((1.0 + c1) / 2.0);
	}

	/* Scaling for forward transform */
	//if (dir == 1) {
	//   for (i=0;i<n;i++) {
	//      x[i] /= n;
	//      y[i] /= n;
	//   }		  
	//}

	return(TRUE);
}


/*-------------------------------------------------------------------------
   Perform a 2D FFT inplace given a complex 2D array
   The direction dir, 1 for forward, -1 for reverse
   The size of the array (nx,ny)
   Return false if there are memory problems or
	  the dimensions are not powers of 2
*/
/* c es la matriz con los datos de la imagen sin procesar,
   d regresa el resultado
   nx es la dimensión de x
   ny es la dimensión de y
   dir es para hacer la fft o su inversa */
int CAlgoritmo::FFT2D(point3d** c, CComplejo** d, int nx, int ny, int dir)
{

	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando...  FFT2D");
	int i, j;
	//int m,twopm;
	double* real, * imag;

	/* Transform the rows */
	real = new double[nx];
	imag = new double[nx];

	if (real == NULL || imag == NULL)
		return(FALSE);
	/*if (!Powerof2(nx,&m,&twopm) || twopm != nx)
	   return(FALSE);*/
	for (j = 0; j < ny; j++) {
		for (i = 0; i < nx; i++) {
			real[i] = c[i][j].z;
			imag[i] = 0.0;
		}

		FFT(dir, nx, real, imag);

		for (i = 0; i < nx; i++) {
			d[i][j].re = real[i];
			d[i][j].im = imag[i];

		}
	}
	free(real);
	free(imag);

	/* Transform the columns */
	real = new double[ny];
	imag = new double[ny];
	if (real == NULL || imag == NULL)
		return(FALSE);
	/*if (!Powerof2(ny,&m,&twopm) || twopm != ny)
	   return(FALSE);*/
	for (i = 0; i < nx; i++) {
		for (j = 0; j < ny; j++) {
			real[j] = d[i][j].re;
			imag[j] = d[i][j].im;
		}
		FFT(dir, ny, real, imag);

		for (j = 0; j < ny; j++) {
			d[i][j].re = real[j];
			d[i][j].im = imag[j];

		}
	}
	// Y la traslación f(t+a) = exp(-2pijaf) F(f) donde f=1/T
	CComplejo** matTraslacion = new CComplejo * [nx];
	for (i = 0; i < nx; i++)
		matTraslacion[i] = new CComplejo[ny];
	for (i = 0; i < nx; i++) {
		for (j = 0; j < ny; j++) {
			matTraslacion[i][j].re = 0.0;
			matTraslacion[i][j].im = 0.0;
		}
	}
	for (i = 0; i < nx; i++) {
		int nuevaCoordenadax = 0;
		nuevaCoordenadax = i + (nx / 2);
		if (nuevaCoordenadax >= nx)
			nuevaCoordenadax = nuevaCoordenadax - nx;
		for (j = 0; j < ny; j++) {
			int nuevaCoordenaday = 0;
			nuevaCoordenaday = j + (ny / 2);
			if (nuevaCoordenaday >= ny)
				nuevaCoordenaday = nuevaCoordenaday - ny;
			matTraslacion[nuevaCoordenadax][nuevaCoordenaday].re = d[i][j].re;
			matTraslacion[nuevaCoordenadax][nuevaCoordenaday].im = d[i][j].im;
		}
	}

	for (i = 0; i < nx; i++) {
		for (j = 0; j < ny; j++) {
			d[i][j].re = matTraslacion[i][j].re;
			d[i][j].im = matTraslacion[i][j].im;
		}
	}
	for (i = 0; i < nx; i++) {
		delete[] matTraslacion[i];
	}
	delete matTraslacion;

	free(real);
	free(imag);

	return(TRUE);
}

// Entrada: matriz de la imagen y dimensiones, además de la dimensión de la matriz que guarda
//          la transformada de fourier, que debe ser la potencia de dos más próxima y 
//          con dimensión 'x' = dimensión 'y' , y una bandera que indica si el resultado es
//          1     resultado.norma
//          2     resultado.norma * resultado.norma
//          3     log (resultado.norma + 1)
//          4     loh (resultado.norma * resultado.norma    + 1)
// Salida: matriz fourier y su dimensión
void CAlgoritmo::Fourier(int r, int dimImagenx, int dimImageny, int dimFourier, point3d** matrizImagen, point3d** matrizFourier)
{// Ejecuta FFT2d y fft para obtener la transformada de fourier de una imagen
	// la matriz de la imagen debe ser cuadrada y tener una dimension que sea potencia de dos 

	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... Fourier");

	int i, j;
	point3d** imagen = new point3d * [dimFourier];
	for (i = 0; i < dimFourier; i++)
		imagen[i] = new point3d[dimFourier];

	for (j = 0; j < dimFourier; j++) {
		for (i = 0; i < dimFourier; i++) {
			imagen[i][j].x = (double)i;
			imagen[i][j].y = (double)j;
			imagen[i][j].z = 0.0;
		}
	}

	for (j = 0; j < dimImageny; j++) {
		for (i = 0; i < dimImagenx; i++) {
			imagen[i][j].z = matrizImagen[i][j].z;
		}
	}

	CComplejo** resultado = new CComplejo * [dimFourier];
	for (i = 0; i < dimFourier; i++)
		resultado[i] = new CComplejo[dimFourier];

	FFT2D(imagen, resultado, dimFourier, dimFourier, 1);

	// En esta matriz devuelve el resultado
	//matrizFourier = new point3d*[dimFourier];
	//for(i=0; i<dimFourier; i++)
	//	matrizFourier[i] = new point3d[dimFourier];

	for (j = 0; j < dimFourier; j++) {
		for (i = 0; i < dimFourier; i++) {
			matrizFourier[i][j].x = (double)i;
			matrizFourier[i][j].y = (double)j;
			double a = resultado[i][j].norma();
			switch (r) {
			case 1:
				matrizFourier[i][j].z = a;
				break;
			case 2:
				matrizFourier[i][j].z = a * a;
				break;
			case 3:
				matrizFourier[i][j].z = log(1.0 + a);
				break;
			case 4:
				matrizFourier[i][j].z = log(1.0 + (a * a));
			}//switch
		}//i
	}//j	

	for (i = 0; i < dimFourier; i++)
		delete[] imagen[i];
	delete imagen;

	for (i = 0; i < dimFourier; i++)
		delete[] resultado[i];
	delete resultado;
}

/*
   Solve a system of n equations in n unknowns using Gaussian Elimination
   Solve an equation in matrix form Ax = b
   The 2D array a is the matrix A with an additional column b.
   This is often written (A:b)

   A0,0    A1,0    A2,0    ....  An-1,0     b0
   A0,1    A1,1    A2,1    ....  An-1,1     b1
   A0,2    A1,2    A2,2    ....  An-1,2     b2
   :       :       :             :          :
   :       :       :             :          :
   A0,n-1  A1,n-1  A2,n-1  ....  An-1,n-1   bn-1

   The result is returned in x, otherwise the function returns FALSE
   if the system of equations is singular.
*/
int CAlgoritmo::GSolve(double** a, int n, double* x)
{	
	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... GSolve");
	int i, j, k, maxrow;
	double tmp;

	for (i = 0; i < n; i++) {

		/* Find the row with the largest first value */
		maxrow = i;
		for (j = i + 1; j < n; j++) {
			if (ABS(a[i][j]) > ABS(a[i][maxrow]))
				maxrow = j;
		}

		/* Swap the maxrow and ith row */
		for (k = i; k < n + 1; k++) {
			tmp = a[k][i];
			a[k][i] = a[k][maxrow];
			a[k][maxrow] = tmp;
		}

		/* Singular matrix? */
		if (ABS(a[i][i]) < EPS)
			return(FALSE);

		/* Eliminate the ith element of the jth row */
		for (j = i + 1; j < n; j++) {
			for (k = n; k >= i; k--) {
				a[k][j] -= a[k][i] * a[i][j] / a[i][i];
			}
		}
	}

	/* Do the back substitution */
	for (j = n - 1; j >= 0; j--) {
		tmp = 0;
		for (k = j + 1; k < n; k++)
			tmp += a[k][j] * x[k];
		x[j] = (a[n][j] - tmp) / a[j][j];
	}

	return(TRUE);
}


/* encuentra los parámetros a, x, y de la ecuación

   Z = Zm - a[(x-ax)^2 + (y-ay)^2]

   a partir de

   F = [Zm - a[(x-ax)^2 + (y-ay)^2] - Z]^2

   el sistema de ecuaciones es

   | Fxx   Fxy | * |res1| = (-1)*| Fx |
   | Fyx   Fyy |   |res2|        | Fy |


   que están evaluados en los parámetros iniciales
   (a0, ax, ay)

   a0 = Zm - Z / [(x-ax)^2 - (y-ay)^2]

   Zm es el valor del punto máximo propuesto
   ax y ay son las coordenadas 'x' y 'y' de ese máximo
   rt es el área sobre la que se va a aplicar el método de mínimos cuadrados
   double **z es la matriz con la transformada de fourier
   dim es la dimensión de la transformada de fourier
   el resultado lo guarda en res
   */
BOOL CAlgoritmo::MinimosCuadradosParabola(double Zm, double ax, double ay, point3d** z, RECT* rt, int dim, double* res)
{
	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... Minimos Cuadrados");
	int i, j;
	double* x, * y;
	double a;
	double** aux;
	double w = 0.0;
	double r = 0.0;
	int n;

	x = new double[dim];
	y = new double[dim];

	aux = new double* [3];
	for (i = 0; i < 3; i++)
		aux[i] = new double[3];

	for (j = 0; j < 3; j++)
		for (i = 0; i < 3; i++)
			aux[i][j] = 0.0;

	// hace la traslación
	for (i = 0; i < dim; i++) {
		x[i] = (int)i - ax;
		y[i] = (int)i - ay;
	}

	//calcula a
	// la dimensión
	i = rt->top - rt->bottom;
	j = rt->left - rt->right;
	n = i * j;
	for (j = rt->top; j < rt->bottom; j++) {
		for (i = rt->left; i < rt->right; i++) {
			w += x[i] * x[i] + y[j] * y[j];
			r += z[i][j].z;
		}
	}

	a = ((Zm * n) - r) / w;

	for (j = rt->top; j < rt->bottom; j++) {
		for (i = rt->left; i < rt->right; i++) {

			aux[0][0] += 8 * a * a * x[i] * x[i]; // Fxx
			aux[1][0] += 8 * a * a * x[i] * y[j]; // Fxy
			aux[2][0] -= 4 * a * x[i] * (Zm - a * (x[i] * x[i] + y[j] * y[j]) - z[i][j].z); // Fx



			aux[0][1] = aux[1][0]; // Fxy
			aux[1][1] += 8 * a * a * y[j] * y[j]; //Fyy
			aux[2][1] -= 4 * a * y[j] * (Zm - a * (x[i] * x[i] + y[j] * y[j]) - z[i][j].z); // Fy			

		}
	}


	if (!GSolve(aux, 2, res)) {
		res[0] = 0.0; // el sistema de ecuaciones no se puede resolver
		res[1] = 0.0;
		return false;
	}

	for (i = 0; i < 3; i++)
		delete[] aux[i];
	delete aux;

	delete[] x;
	delete[] y;

	return true;
}

// Encuentra los cuatro puntos de energía máximos v(k),k = 1,2,3,4.
// v(1)={-f1,f2}, v(2)={f1,f2}, v(3)={f1,-f2}, v(4)={-f1,-f2}
// La función primero divide la matriz de la transformada de fourier en cuatro regiones, 
/*          ----------------------------------
			|              |                  |
			|   region 1   |  region 2        |
			|              |                  |
			|              |                  |
			|              |                  |
			|______________|__________________|
			|              |                  |
			|              |                  |
			| region 4     |   region 3       |
			|              |                  |
			|              |                  |
			|              |                  |
			----------------------------------                   */

			// Recorre cada una de las regiones buscando el máximo valor mientras
			// evita la franja delimitada por 
			/*               |
							 |
							 |
							 |
				 ------------+-----------
							 |
							 |
							 |
							 |               */
							 // Cuando ha encontrado un punto máximo, delimita una pequeña área
							 // alrededor de él y aplica el método de mínimos cuadrados para encontrar
							 // el punto máximo real.
							 // Entrada: las frecuencias de la imagen f1, f2
							 //          la dimensión de la matriz de fourier dimFourier
							 //          el número de pixeles que deben evitarse alrededor de dimFourier/2 'franja'
							 //			el número de pixeles para delimitar el área para aplicar el método de mínimos cuadrados 
							 /*             +-----+------+ +
											|     |      |
											|     |      | np
											|     +maximo| +
											|     |      | np
											|     |      |
											+-----+------+ +
											+ np  +  np  +                                */
											//          la matriz de fourier a evaluar
											//			bool busquedaIxIy, si se está buscando Ix e Iy o si es la parte de búsqueda de Ic 
											// Salida:  los cuatro puntos máximos point3d *maximos , donde point3d maximos[4]
											// Regresa: -1 si los valores de f1 o f2 salen del rango (1,100)
											//          -2 si franja se sale del rango (0,30)
											//          -4 si np se sale del rango (1,20)
											//			-5 si los máximos se encuentran en los límites de la matriz de Fourier
											//          -6 si no se pudo aplicar el método de mínimos cuadrados.
											//           0 si la función se ejecutó correctamente
int CAlgoritmo::ExtraccionDeMaximos(int f1, int f2, int dimFourier, int franja, int np, point3d** matrizFourier, point3d* maximos, bool busquedaIxIy)
{	
	SetDlgItemText(NULL, IDC_STATIC_T, L"Calculando...Extraccion de maximos");

	// Delimita las regiones
	RECT rt;
	int i, j;

	// valores por omisión de v
	for (i = 0; i < 4; i++)
	{
		maximos[i].x = 0.0;
		maximos[i].y = 0.0;
		maximos[i].z = 0.0;
	}

	// El programa marca un error	
	if (f1 < 1 || f1>100 || f2 < 1 || f2>100)
		return -1;
	if (franja < 0 || franja>30)
		return -2;
	if (np < 1 || np>20)
		return -3;

	// Construye los vectores u calibrados, dependen de la frecuencia de la imagen calibrada
	// v(1)={-f1,f2}, v(2)={f1,f2}, v(3)={f1,-f2}, v(4)={-f1,-f2}
	// Si los signos se ven extraños es porque las coordenadas 'x' y 'y' de una imagen son positivas siempre,
	// mientras que v está en el plano cartesiano con (0,0) en el centro.
	if (busquedaIxIy)
	{
		double numero = dimFourier / 2 - 1; // la matriz va de 0 a dimFourier-1
		// region 1
		u[0].x = numero - (double)f1;
		u[0].y = numero - (double)f2;
		// region 2
		u[1].x = numero + (double)f1;
		u[1].y = numero - (double)f2;
		// region 3
		u[2].x = numero + (double)f1;
		u[2].y = numero + (double)f2;
		// region 4
		u[3].x = numero - (double)f1;
		u[3].y = numero + (double)f2;
	}

	// encuentra los cuatro posibles puntos máximos con un recorrido de la matriz
	// con la transformada de fourier
	// v(1)={-f1,f2}, v(2)={f1,f2}, v(3)={f1,-f2}, v(4)={-f1,-f2}
	// region 1
	rt.left = 0;
	rt.right = dimFourier / 2 - franja;
	rt.top = 0;
	rt.bottom = dimFourier / 2 - franja;

	// encuentra el máximo en la región
	double aux = -10000.0;
	double x = 0.0;
	double y = 0.0;
	for (j = rt.top; j <= rt.bottom; j++) {
		for (i = rt.left; i <= rt.right; i++) {
			if (aux < matrizFourier[i][j].z) {
				x = matrizFourier[i][j].x;
				y = matrizFourier[i][j].y;
				aux = matrizFourier[i][j].z;
			}// if
		}// i
	}// j
	maximos[0].x = x;
	maximos[0].y = y;
	maximos[0].z = aux;

	// v(1)={-f1,f2}, v(2)={f1,f2}, v(3)={f1,-f2}, v(4)={-f1,-f2}
	// region 2
	rt.left = dimFourier / 2 + franja;
	rt.right = dimFourier - 1;
	rt.top = 0;
	rt.bottom = dimFourier / 2 - franja;

	// encuentra el máximo en la región
	aux = -10000.0;
	x = 0.0;
	y = 0.0;
	for (j = rt.top; j <= rt.bottom; j++) {
		for (i = rt.left; i <= rt.right; i++) {
			if (aux < matrizFourier[i][j].z) {
				x = matrizFourier[i][j].x;
				y = matrizFourier[i][j].y;
				aux = matrizFourier[i][j].z;
			}// if
		}// i
	}// j
	maximos[1].x = x;
	maximos[1].y = y;
	maximos[1].z = aux;

	// v(1)={-f1,f2}, v(2)={f1,f2}, v(3)={f1,-f2}, v(4)={-f1,-f2}
	// region 3
	rt.left = dimFourier / 2 + franja;
	rt.right = dimFourier - 1;
	rt.top = dimFourier / 2 + franja;
	rt.bottom = dimFourier - 1;

	// encuentra el máximo en la región
	aux = -10000.0;
	x = 0.0;
	y = 0.0;
	for (j = rt.top; j <= rt.bottom; j++) {
		for (i = rt.left; i <= rt.right; i++) {
			if (aux < matrizFourier[i][j].z) {
				x = matrizFourier[i][j].x;
				y = matrizFourier[i][j].y;
				aux = matrizFourier[i][j].z;
			}// if
		}// i
	}// j
	maximos[2].x = x;
	maximos[2].y = y;
	maximos[2].z = aux;

	// v(1)={-f1,f2}, v(2)={f1,f2}, v(3)={f1,-f2}, v(4)={-f1,-f2}
	// region 4
	rt.left = 0;
	rt.right = dimFourier / 2 - franja;
	rt.top = dimFourier / 2 + franja;
	rt.bottom = dimFourier - 1;

	// encuentra el máximo en la región
	aux = -10000.0;
	x = 0.0;
	y = 0.0;
	for (j = rt.top; j <= rt.bottom; j++) {
		for (i = rt.left; i <= rt.right; i++) {
			if (aux < matrizFourier[i][j].z) {
				x = matrizFourier[i][j].x;
				y = matrizFourier[i][j].y;
				aux = matrizFourier[i][j].z;
			}// if
		}// i
	}// j
	maximos[3].x = x;
	maximos[3].y = y;
	maximos[3].z = aux;

	// se debe cumplir |G(v)| > (3-epsilon)/4 |G(v0)| 
	// Se prueba si la función de fourier evaluada tiene 5 puntos máximos de energía y uno se encuentra en (0,0)

	// Se aplica el método de mínimos cuadrados para obtener una mejor aproximación de los máximos
	double* resultado = new double[2];
	for (i = 0; i < 4; i++)
	{
		// Se delimita el área
		rt.left = (int)maximos[i].x - np;
		rt.right = (int)maximos[i].x + np;
		rt.top = (int)maximos[i].y - np;
		rt.bottom = (int)maximos[i].y + np;

		if ((rt.right > dimFourier || rt.bottom > dimFourier))
			return -5;
		if ((rt.left < 0 || rt.top < 0))
			return -5;

		if (!MinimosCuadradosParabola(maximos[i].z, maximos[i].x, maximos[i].y, matrizFourier, &rt, dimFourier, resultado))
			return -6;
		maximos[i].x += resultado[0];
		maximos[i].y += resultado[1];
	}
	delete[] resultado;

	return 0;
}


//Entrada:vectores u, v
//Salida: Matriz H tal que
//u[k] = v[k] * H, k=1,2,3,4
//construct the system of equations to find the elements of transformation that fit found candidates of allcd
void CAlgoritmo::EstimacionDeMatrizH(/*point3d *v , point2d *u, double **H*/)
{
	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... Estimacion de matriz H");

	double/* count,*/ 	wdist, mxx;
	int i, j;

	H = new double* [2];  // la matriz de transformación
	for (i = 0; i < 2; i++)
		H[i] = new double[2];

	/* el orden de la matriz es
	|H[0][0]  H[0][1]|
	|H[1][0]  H[1][1]|
							*/
							// inicializa H
	H[0][0] = 1.0;     	H[0][1] = 0.0;
	H[1][0] = 0.0;     	H[1][1] = 1.0;
	double sxx = 0.F, syy = 0.F, sxy = 0.F, sxdx = 0.F, sydx = 0.F, sxdy = 0.F, sydy = 0.F, da11, da12, da21, da22,

		a11 = H[0][0], a12 = H[0][1],
		a21 = H[1][0], a22 = H[1][1];

	/*for ( j=0;j<mnodes;j++) */
	for (j = 0; j < 4; j++) {	 //el numero de puntos

		point2d wk, wk2;

		// Los puntos 'u' y 'v' se pasan de las coordenadas de la imagen
		// a coordenadas cartesianas con el origen en (0,0) en el centro
		wk.x = v[j].x - dimensionFourier / 2; 	//x(j)
		wk.y = v[j].y - dimensionFourier / 2; 	//y(j)

		wk2.x = u[j].x - dimensionFourier / 2;    //x'(j)
		wk2.y = u[j].y - dimensionFourier / 2;   //y'(j)
/* In the above notation, beginning from over-determined system with unknown a11, a12, a21, a22
|a11 a12| *|x(j)| = |x'(j)|
|a21 a22|  |y(j)|   |y'(j)|

  To find the unknowns, we make use of least squares method looking for argmin of the functional

...+{a11*x(j) + a12 *y(j)-x'(j)}**2+...+{a21*x(j) + a22 *y(j)-y'(j)}**2+...

  We use wcmap as initial approximation trying to find just corrections da11,da12, etc. that lead to the roots.
  Since derivatives at argmin must be zero, their decomposition in serie of Taylor by the first and
  second derivatives of the functional leads us to the system

  |sxx	sxy	 0	 0	|	|da11|	|sxdx|
 -|syx	syy	 0	 0	|*	|da12|=	|sydx|
  | 0	0	sxx	sxy	|	|da21|	|sxdy|
  | 0	0	syx	syy	|	|da22|	|sydy|

  where the terms are defined in the comments below.
  This system obviously is composed by two independent systems with 2 unknowns each.

*/
		double wx = a11 * wk.x + a12 * wk.y - wk2.x, wy = a21 * wk.x + a22 * wk.y - wk2.y;
		sxx += wk.x * wk.x; //...+ x(j)**2+...
		syy += wk.y * wk.y; //...+ y(j)**2+...
		sxy += wk.x * wk.y; //...+ x(j)y(j)+...; syx=sxy
		sxdx += wk.x * wx; //...+ x(j) {a11*x(j)+a12*y(j)-x'(j)}+...
		sydx += wk.y * wx; //...+ y(j) {a11*x(j)+a12*y(j)-x'(j)}+...
		sxdy += wk.x * wy; //...+ x(j) {a21*x(j)+a22*y(j)-y'(j)}+...
		sydy += wk.y * wy; //...+ y(j) {a21*x(j)+a22*y(j)-y'(j)}+...
	};
	double det = (sxy * sxy - syy * sxx);
	if (det != 0.F) {
		da11 = (syy * sxdx - sxy * sydx) / det; da12 = (sxx * sydx - sxy * sxdx) / det;
		da21 = (syy * sxdy - sxy * sydy) / det; da22 = (sxx * sydy - sxy * sxdy) / det;
		H[0][0] += da11; H[0][1] += da12; H[1][0] += da21; H[1][1] += da22;
	}

	double  wf;
	double nrm = ABS(H[0][0]);

	wf = ABS(H[0][1]);
	if (nrm < wf)nrm = wf;

	wf = ABS(H[1][0]);
	if (nrm < wf)nrm = wf;

	wf = ABS(H[1][1]);
	if (nrm < wf)nrm = wf;

	det = H[0][0] * H[1][1] - H[1][0] * H[0][1];
	if (ABS(det) < 0.1f) return;   //'curtsgoc.mxdst' stays unchangable

	double nrm1 = ABS(H[0][0] / det);

	wf = ABS(H[0][1] / det);
	if (nrm1 < wf)nrm1 = wf;

	wf = ABS(H[1][0] / det);
	if (nrm1 < wf)nrm1 = wf;

	wf = ABS(H[1][1] / det);
	if (nrm1 < wf)nrm1 = wf;

	//return if H is ill-conditioned...
	if (nrm * nrm1 > LIM_OF_COND) return; //'curtsgoc.mxdst' stays unchangable

	double wsum, wx; wdist = 0.F, mxx = 0.f;
	for (j = 0; j < 4; j++) {
		point2d wk, wk2;
		wk.x = v[j].x;  //x(j)
		wk.y = v[j].y;  //y(j)

		wk2.x = u[j].x;  //x'(j)
		wk2.y = u[j].y;  //y'(j)

/*...+{a11*x(j) + a12 *y(j)-x'(j)}**2+...+{a21*x(j) + a22 *y(j)-y'(j)}**2+...*/
		wx = ABS(wk.x);
		if (mxx < wx) mxx = wx;
		wx = ABS(wk.y);
		if (mxx < wx) mxx = wx;

		wsum = ABS(H[0][0] * wk.x + H[0][1] * wk.y - wk2.x);
		if (wdist < wsum) wdist = wsum;
		wsum = ABS(H[1][0] * wk.x + H[1][1] * wk.y - wk2.y);
		if (wdist < wsum) wdist = wsum;
	}
}


// multiplica una matriz de 2x2 por un vector, devuelve el resultado en res
void CAlgoritmo::multiplicacionMatrizVector(double** matriz, double* vector, double* resultado)
{
	resultado[0] = matriz[0][0] * vector[0] + matriz[1][0] * vector[1];
	resultado[1] = matriz[0][1] * vector[0] + matriz[1][1] * vector[1];

}

// Producto cruz de dos vectores de tres dimensiones
/*               |   i    j    k   |
	   u x v =   |  u1   u2    u3  | = i [ (u2*v3) - (u3*v2) ]  -  j [ (u1*v3) - (u3*v1) ]  +  k [ (u1*v2) - (u2*v1) ]
				 |  v1   v2    v3  |                                                                                    */
				 // Entrada = los vectores 'u' y 'v'
				 // Salida = el vector resultado
void CAlgoritmo::productoCruz(point3d* u, point3d* v, point3d* resultado)
{
	resultado->x = (u->y * v->z) - (u->z * v->y);
	resultado->y = (u->x * v->z) - (u->z * v->x);
	resultado->z = (u->x * v->y) - (u->y * v->x);
}

// Calcula el producto punto de dos vectores de 2 dimensiones u(u1,u2) y v(v1,v2)
/*   u·v =   u1 * v1   +  u2 * v2 */
double CAlgoritmo::ProductoPunto(point2d* u, point2d* v)
{
	return (u->x * v->x + u->y * v->y);
}

// Devuelve la norma de un vector de 3 dimensiones
double CAlgoritmo::Norma(point3d* vector)
{
	return sqrt(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);
}

// Devuelve la norma de un vector de 2 dimensiones
double CAlgoritmo::Norma(point2d* vector)
{
	return sqrt(vector->x * vector->x + vector->y * vector->y);
}

// Devuelve el vector unitario de un vector de 2 dimensiones 
void CAlgoritmo::VectorUnitario(point2d* vector, point2d* vectorUnitario)
{
	double norma = Norma(vector);
	if (norma < EPS)
	{
		vectorUnitario->x = 0.0;
		vectorUnitario->y = 0.0;
	}
	else
	{
		vectorUnitario->x = vector->x / norma;
		vectorUnitario->y = vector->y / norma;
	}
}

void CAlgoritmo::EstimacionDeMatrizHIxIy()
{
	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... Estimacion de matriz HIxIy");

	int i, j;
	EstimacionDeMatrizH();

	//ix_imagen = H * ix_calibrada
	double* vector = new double[2];
	double* resultado = new double[2];
	// ix0=(1,0);
	vector[0] = (double)dimensionFourier; // imagen calibrada cuadrada NO FUNCIONA CON UN VALOR FIJO
	vector[1] = 0.0;

	multiplicacionMatrizVector(H, vector, resultado);

	ix.x = resultado[0];
	ix.y = resultado[1];

	//iy_imagen = H * iy_calibrada

	// iy0=(0,1);
	vector[0] = 0.0;
	vector[1] = (double)dimensionFourier; // imagen calibrada cuadrada NO FUNCIONA CON UN VALOR FIJO

	multiplicacionMatrizVector(H, vector, resultado);

	iy.x = resultado[0];
	iy.y = resultado[1];

	point3d** matriz = new point3d * [2];
	for (i = 0; i < 2; i++)
		matriz[i] = new point3d[2];
	for (j = 0; j < 2; j++) {
		for (i = 0; i < 2; i++) {
			matriz[i][j].x = (double)i;
			matriz[i][j].y = (double)j;
			matriz[i][j].z = H[i][j];
		}
	}

	imprimeMatriz(matriz, 2, 2,L"nn", L"matrizH");

	for (i = 0; i < 2; i++)
		delete[] matriz[i];
	delete matriz;
}

// Dados 3 vectores A, B, C, delimita la ventana que contiene al paralelogramo
// formado por los vectores
// A ------------ A+B
// |
// |
// |
// |
// |
// |
// A+C
// El paralelogramo está delimitado por los puntos
// p0 ------------ p1
// |               |
// |               |
// |               |
// |               |
// |               |
// |               |
// p3 ------------ p2
// Entrada: vectorTraslacion (A), vectorB, vectorC
// Salida: la estructura RECT que delimita a la ventana
void CAlgoritmo::DelimitaVentana(point3d vectorTraslacion, point2d vectorB, point2d vectorC, RECT* rt)
{
	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... Delimita Ventana");
	int i;
	// Los puntos del paralelogramo
	point2d puntos[4];

	puntos[0].x = vectorTraslacion.x;
	puntos[0].y = vectorTraslacion.y;
	puntos[1].x = vectorTraslacion.x + vectorB.x;
	puntos[1].y = vectorTraslacion.y + vectorB.y;
	puntos[2].x = puntos[1].x + vectorC.x;
	puntos[2].y = puntos[1].y + vectorC.y;
	puntos[3].x = vectorTraslacion.x + vectorC.x;
	puntos[3].y = vectorTraslacion.y + vectorC.y;

	// Encuentra los valores 'x' y 'y' menores y 'x' y 'y' mayores
	double x_menor, y_menor, x_mayor, y_mayor;
	x_menor = 100000.0;
	y_menor = 100000.0;
	x_mayor = -100000.0;
	y_mayor = -100000.0;
	for (i = 0; i < 4; i++) {
		if (x_menor > puntos[i].x)
			x_menor = puntos[i].x;
		if (y_menor > puntos[i].y)
			y_menor = puntos[i].y;
		if (x_mayor < puntos[i].x)
			x_mayor = puntos[i].x;
		if (y_mayor < puntos[i].y)
			y_mayor = puntos[i].y;
	}

	// guarda los valores en rt
	rt->left = (int)x_menor;
	rt->right = (int)x_mayor;
	rt->top = (int)y_menor;
	rt->bottom = (int)y_mayor;
}

// Devuelve la matriz inversa de una matriz de 2x2
// Considérese la matriz de 2x2
/* A = | a   b |
	   | c   d |

   Si ad - bc != 0, entonces


   A^-1 = [ 1 / ad - bc ] | d  -b |
						  | -c  a |          */
						  // Entrada: la matriz de 2 x 2 
						  // Salida:  la matriz inversa
						  // Devuelve: -1 Si la matriz no es inversible 
						  //            1 Si se encontró la inversa
int CAlgoritmo::MatrizInversa(double** matriz, double** matrizInversa)
{
	/* el orden de la matriz es
	|matriz[0][0]  matriz[0][1]|
	|matriz[1][0]  matriz[1][1]|
								  */
								  // ad - bc
	double determinante = matriz[0][0] * matriz[1][1] - matriz[0][1] * matriz[1][0];
	// la matriz no es inversible
	if (determinante < EPS)
		return -1;

	determinante = 1 / determinante;
	/* A^-1 = [ 1 / ad - bc ] | d  -b |
							  | -c  a |          */
	matrizInversa[0][0] = determinante * matriz[1][1];
	matrizInversa[0][1] = -1.0 * determinante * matriz[0][1];
	matrizInversa[1][0] = -1.0 * determinante * matriz[1][0];
	matrizInversa[1][1] = determinante * matriz[0][0];

	return 1;
}

/* La matriz de transformación H convierte cada punto de la imagen calibrada u0 (para
   distinguirlo de los cuatro puntos u)
   en puntos del paralelogramo contenido en la imagen analizada v0 (para distinguirlo
   de los cuatro puntos de energía máxima v).
   La imagen calibrada tiene dimensiones dimensionFourier x dimensionFourier.

   +------------+      -------->      +------------+
   |            |                     |            | (un paralelogramo)
   |            |                     |            |
   |.u0(x0,y0)  |                     | .v0(x0,y0) |
   |            |                     |            |
   |            |                     |            |
   +------------+                     +------------+
   Para calcular un punto v0 cualquiera se utiliza
			v0 = H*u0 + ic0,

   donde u0 es un punto de la imagen calibrada,
		 v0 es un punto de la imagen analizada,
		 H es la matriz de transformación,
		 ic0 es un vector de traslación del origen a cualquier parte de
		 la imagen analizada.
   Para que un punto v0 pertenezca al paralelogramo delimitado por los
   vectores ix e iy, se debe cumplir la siguiente condición:
		(0,0) <=   H^-1(v0 - ic0) <= (dimensionFourier,dimensionFourier)                         */
		// Entrada: point3d **matFragmentoImagen, un fragmento de matImagen, 
		//		    int dimensionx, dimensiony, las dimensiones 'x' y 'y' del fragmento de la imagen
		//          double **inversaH, la matriz Inversa H
		//			int dimensionFourier, las dimensiones de la imagen calibrada
		//          point2d *ic0, el vector de traslación propuesto.
		// Salida: point3d **matFragmentoImagen, el fragmento de la imagen con el fondo suprimido
void CAlgoritmo::SuprimeFondo(point3d* ic0, int dimensionx, int dimensiony, point3d** matFragmentoImagen)
{
	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... Suprimiendo Fondo");
	int i, j;
	double* vector = new double[2];
	double* resultado = new double[2];
	point3d** matrizAuxiliar = new point3d * [dimensionx];
	for (i = 0; i < dimensionx; i++)
		matrizAuxiliar[i] = new point3d[dimensiony];

	for (j = 0; j < dimensiony; j++) {
		for (i = 0; i < dimensionx; i++) {
			matrizAuxiliar[i][j].x = matFragmentoImagen[i][j].x;
			matrizAuxiliar[i][j].y = matFragmentoImagen[i][j].y;
			// v0 - ic0
			vector[0] = matFragmentoImagen[i][j].x - ic0->x;
			vector[1] = matFragmentoImagen[i][j].y - ic0->y;
			// H^-1(v0 - ic0)
			multiplicacionMatrizVector(inversaH, vector, resultado);
			// si está dentro del rango (0,0),(dimensionFourier, dimensionFourier)
			if (resultado[0] >= 0.0 && resultado[0] <= (double)dimensionFourier) {
				if (resultado[1] >= 0.0 && resultado[1] <= (double)dimensionFourier) {
					matrizAuxiliar[i][j].z = matFragmentoImagen[i][j].z;
				}// if
				else
					matrizAuxiliar[i][j].z = 0.0;
			}// if	
			else
				matrizAuxiliar[i][j].z = 0.0;
		}// i
	}// j

	// y devuelve los resultados a matFragmentoImagen
	for (j = 0; j < dimensiony; j++) {
		for (i = 0; i < dimensionx; i++) {
			matFragmentoImagen[i][j] = matrizAuxiliar[i][j];
		}
	}

	for (i = 0; i < dimensionx; i++)
		delete[] matrizAuxiliar[i];
	delete matrizAuxiliar;
}

// Busca los 4 puntos máximos en un fragmento de la imagen
// Entrada: la matriz que contiene el fragmento de la imagen y sus dimensiones
// Salida: el vector v0 que contiene los cuatro puntos máximos
int CAlgoritmo::BusquedaDeMaximos(int dimensionFragmentox, int dimensionFragmentoy, point3d** matFragmentoImagen, point3d* v0)
{
	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... Busqueda Maximos");

	// Primero calcula la dimensión para reservar memoria para la matriz de fourier
	int i;
	int dimensionFourierFragmento;

	if (dimensionFragmentox > dimensionFragmentoy)
		dimensionFourierFragmento = Powerof2(dimensionFragmentox);
	else
		dimensionFourierFragmento = Powerof2(dimensionFragmentoy);

	point3d** matFourierFragmento = new point3d * [dimensionFourierFragmento];
	for (i = 0; i < dimensionFourierFragmento; i++)
		matFourierFragmento[i] = new point3d[dimensionFourierFragmento];

	// transformada de fourier 
	//          1     resultado.norma
	//          2     resultado.norma * resultado.norma
	//          3     log (resultado.norma + 1)
	//          4     loh (resultado.norma * resultado.norma    + 1)
	Fourier(3, dimensionFragmentox, dimensionFragmentoy, dimensionFourierFragmento, matFragmentoImagen, matFourierFragmento);
	//imprimeMatriz(matFourierFragmento, dimensionFourierFragmento, dimensionFourierFragmento,"nn", "FourierBusquedaIc");

	int q = ExtraccionDeMaximos(25, 25, dimensionFourierFragmento, 10, 5, matFourierFragmento, v0, 0);

	for (i = 0; i < dimensionFourierFragmento; i++)
		delete[] matFourierFragmento[i];
	delete matFourierFragmento;

	return q;
}

// Esta función devuelve los cuatro máximos que haya encontrado en un fragmento de la imagen
// Entrada: el valor de ic ic_prueba
// Salida: el mismo vector con ic_prueba.z = F(W) =  (g(v1))^2 + (g(v2))^2 + (g(v3))^2 +(g(v4))^2;
void CAlgoritmo::FuncionF(point3d& ic_prueba)
{
	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... Funcion F");

	//Delimita con un rectángulo, guarda el fragmento en una matriz. 
	int i, j;
	point3d** matFragmentoImagen;
	RECT rt;

	DelimitaVentana(ic_prueba, ix, iy, &rt);

	// Encuentra las nueva dimensiones del fragmento de la imagen





	int dimensionx, dimensiony;
	dimensionx = ABS(rt.left - rt.right);
	dimensiony = ABS(rt.top - rt.bottom);



	// Crea la nueva matriz con el fragmento de la imagen
	matFragmentoImagen = new point3d * [dimensionx];
	for (i = 0; i < dimensionx; i++)
		matFragmentoImagen[i] = new point3d[dimensiony];

	for (j = rt.top; j < rt.bottom; j++) {
		for (i = rt.left; i < rt.right; i++) {
			// Si 'i' o 'j' se salen de los límites, pinta de negro

			if (i > 600 || j > 600)break;


			if (i < 0 || i >= dimensionImagenx || j < 0 || j >= dimensionImageny) {
				matFragmentoImagen[i - rt.left][j - rt.top].x = (double)i;
				matFragmentoImagen[i - rt.left][j - rt.top].y = (double)j;
				matFragmentoImagen[i - rt.left][j - rt.top].z = 0.0;
			}
			else
				matFragmentoImagen[i - rt.left][j - rt.top] = matImagen[i][j];
		}
	}
	// Muestra el fragmento antes de aplicar SuprimeFondo
	for (j = 0; j < dimensiony; j++) {
		for (i = 0; i < dimensionx; i++) {
			UINT pixel = RGB(matFragmentoImagen[i][j].z,
				matFragmentoImagen[i][j].z,
				matFragmentoImagen[i][j].z);
			if(showIcSearch)cdc->SetPixel((i + dimensionImagenx + 24), (j + 4), pixel); ///despliega los pixeles*/	
		}
	}
	//Suprime el fondo
	SuprimeFondo(&ic_prueba, dimensionx, dimensiony, matFragmentoImagen);
	//Muestra el fragmento en pantalla
	for (j = 0; j < dimensiony; j++) {
		for (i = 0; i < dimensionx; i++) {
			UINT pixel = RGB(matFragmentoImagen[i][j].z,
				matFragmentoImagen[i][j].z,
				matFragmentoImagen[i][j].z);
			if (showIcSearch) cdc->SetPixel((i + dimensionImagenx + 24 + dimensionx + 4), (j + 4), pixel); ///despliega los pixeles*/	
		}
	}

	// Ejecuta la parte del algoritmo de búsqueda de máximos
	// el valor que regresa la función de BusquedaDeMaximos se 
	// guarda en v0
	point3d* v0 = new point3d[4];
	BusquedaDeMaximos(dimensionx, dimensiony, matFragmentoImagen, v0);
	ic_prueba.z = 0.0;
	for (i = 0; i < 4; i++)
		ic_prueba.z += v0[i].z * v0[i].z;

	for (i = 0; i < dimensionx; i++)
		delete[] matFragmentoImagen[i];
	delete matFragmentoImagen;

	delete[] v0;
}


// Esta función encuentra los valores F(Wn)=  (g(v1))^2 + (g(v2))^2 + (g(v3))^2 +(g(v4))^2;
// donde el conjunto Wn son posiciones de prueba de la máscara. Esta función busca un punto
// ic0 de prueba que sirve para estimar ic verdadero.
// Wn.x = ic0x
// Wn.y = ic0y
// Wn.z = F(W)=  (g(v1))^2 + (g(v2))^2 + (g(v3))^2 +(g(v4))^2
// Entrada: la región sobre la que se va a aplicar el método RECT region
//          El tamaño de la rejilla int tamagnoRejilla
// Salida: la matriz Wn con los valores
// Wn.x = ic0x
// Wn.y = ic0y
// Wn.z = F(W)=  (g(v1))^2 + (g(v2))^2 + (g(v3))^2 +(g(v4))^2
// donde ic0 es un vector de traslación
// y el valor F(W) asociado a él
//         las dimensiones de la matriz Wn
/* +(0,0)        +(25,0)        +(50,0)          +(75,0)          +(100,0)



								+(50,25)



								 +(50,50)



								 +(50,75)                                    */
int CAlgoritmo::PruebaMatrizWn(RECT region, int tamagnoRejillax, int tamagnoRejillay)
{
	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... Prueba Matriz Wn");

	point3d ic_prueba;
	int dimensionRegionx, dimensionRegiony;
	int i, j;

	//if(region.left < 0 || region.right >= dimensionImagenx)
	//	return -1;
	//if(region.top <0 || region.bottom >= dimensionImageny)
	//	return -1;

	dimensionRegionx = ABS(region.right - region.left);
	dimensionRegiony = ABS(region.bottom - region.top);

	// dimensionRegionx / tamagnoRejillax debe ser divisible, lo mismo para
	// dimensionRegiony / tamagnoRejillay
	if ((dimensionRegionx % tamagnoRejillax) != 0)
	{
		do {
			region.right++;
			dimensionRegionx = ABS(region.right - region.left);
		} while ((dimensionRegionx % tamagnoRejillax) != 0);
	}
	if ((dimensionRegiony % tamagnoRejillay) != 0)
	{
		do {
			region.bottom++;
			dimensionRegiony = ABS(region.bottom - region.top);
		} while ((dimensionRegiony % tamagnoRejillay) != 0);
	}

	dimensionWnx = dimensionRegionx / tamagnoRejillax;
	dimensionWny = dimensionRegiony / tamagnoRejillay;

	Wn = new point3d * [dimensionWnx];
	for (i = 0; i < dimensionWnx; i++)
		Wn[i] = new point3d[dimensionWny];

	for (j = region.top; j < region.bottom; j += tamagnoRejillay) {
		for (i = region.left; i < region.right; i += tamagnoRejillax) {
			ic_prueba.x = (double)i;
			ic_prueba.y = (double)j;
			ic_prueba.z = 0.0;
			FuncionF(ic_prueba);
			Wn[i - region.left][j - region.top] = ic_prueba;
		}
	}
	return 1;
}


// Esta función encuentra los valores F(Wn)=  (g(v1))^2 + (g(v2))^2 + (g(v3))^2 +(g(v4))^2;
// donde el conjunto Wn son posiciones de prueba de la máscara. Esta función busca un punto
// ic0 de prueba que sirve para estimar ic verdadero.
// Wn.x = ic0x
// Wn.y = ic0y
// Wn.z = F(W)=  (g(v1))^2 + (g(v2))^2 + (g(v3))^2 +(g(v4))^2
// Entrada: la región sobre la que se va a aplicar el método RECT region
//          El tamaño de la rejilla int tamagnoRejilla
// Salida: El punto ic0 que haya dado un valor mayor en las m x n iteraciones
// ic0.x = ic0x
// ic0.y = ic0y
// ic0.z = F(W)=  (g(v1))^2 + (g(v2))^2 + (g(v3))^2 +(g(v4))^2
// donde ic0 es un vector de traslación
// y el valor F(W) asociado a él
//         las dimensiones de la matriz Wn
/* +(0,0)        +(25,0)        +(50,0)          +(75,0)          +(100,0)



								+(50,25)



								 +(50,50)



								 +(50,75)                                    */
int CAlgoritmo::PruebaBusquedaIc(point3d* ic_prueba, RECT region, int tamagnoRejillax, int tamagnoRejillay)
{
	SetDlgItemText(NULL,IDC_STATIC_T, L"Calculando... Prueba busqueda Ic");
	point3d ic_nuevo;
	int i, j;

	ic_nuevo.x = 0.0;
	ic_nuevo.y = 0.0;
	ic_nuevo.z = 0.0;

	for (j = region.top; j < region.bottom; j += tamagnoRejillay) {
		for (i = region.left; i < region.right; i += tamagnoRejillax) {
			ic_nuevo.x = (double)i;
			ic_nuevo.y = (double)j;
			ic_nuevo.z = 0.0;
			FuncionF(ic_nuevo);
			if (ic_nuevo.z > ic_prueba->z) {
				ic_prueba->x = ic_nuevo.x;
				ic_prueba->y = ic_nuevo.y;
				ic_prueba->z = ic_nuevo.z;
			}
		}
	}
	return 1;
}

void CAlgoritmo::BusquedaDeIc()
{
	int i;
	//Encuentra la inversa de H para suprimir el fondo
	inversaH = new double* [2];
	for (i = 0; i < 2; i++)
		inversaH[i] = new double[2];

	MatrizInversa(H, inversaH);
	//// Prueba que matriz*matrizInversa = I
	//double matriz[2][2];
	//matriz[0][0] = H[0][0] * inversaH[0][0] + H[0][1] * inversaH[1][0];
	//matriz[0][1] = H[0][0] * inversaH[0][1] + H[0][1] * inversaH[1][1];
	//matriz[1][0] = H[1][0] * inversaH[0][0] + H[1][1] * inversaH[1][0];
	//matriz[1][1] = H[1][0] * inversaH[0][1] + H[1][1] * inversaH[1][1];		

	RECT region;
	int tamagnoRejillax, tamagnoRejillay;

	/* Prueba matriz Wn */
	//int x = 120;
	//int y = 40;
	//int num = 50;

	//region.left   = x - num;
	//region.right  = x + num + 1;
	//region.top    = y - num;
	//region.bottom = y + num + 1;
	//
 //   tamagnoRejillax = 1;
	//tamagnoRejillay = 1;

	//PruebaMatrizWn(region, tamagnoRejillax, tamagnoRejillay);
	//imprimeMatriz(Wn, dimensionWnx, dimensionWny, "nn", "FuncionF");
	/*  Fin de Prueba matriz Wn */

	//Búsqueda de Ic
	// 1.- Búsqueda inicial en toda la imagen

	int normaIx, normaIy;

	double porcentaje = 0.8;

	region.left = 0;
	region.right = dimensionImagenx;
	region.top = 0;
	region.bottom = dimensionImageny;

	normaIx = (int)Norma(&ix);
	normaIy = (int)Norma(&iy);

	//  Búsqueda rápida	con un espacio casi igual a la norma de los vectores ix e iy entre muestra y muestra
	tamagnoRejillax = (int)(porcentaje * normaIx);
	tamagnoRejillay = (int)(porcentaje * normaIy);

	point3d ic_prueba;
	ic_prueba.x = 0.0;
	ic_prueba.y = 0.0;
	ic_prueba.z = 0.0;

	PruebaBusquedaIc(&ic_prueba, region, tamagnoRejillax, tamagnoRejillay);

	// 2.- Búsqueda en una región que depende del resultado anterior y las normas de ix e iy

	porcentaje = 0.2;

	int numerox = (int)normaIx / 2;
	int numeroy = (int)normaIy / 2;

	region.left = (int)(ic_prueba.x - numerox);
	region.right = (int)(ic_prueba.x + numerox);
	region.top = (int)(ic_prueba.y - numeroy);
	region.bottom = (int)(ic_prueba.y + numeroy);

	//  Búsqueda rápida	con un espacio igual al 20% de la norma de los vectores ix e iy entre muestra y muestra
	tamagnoRejillax = (int)(porcentaje * normaIx);
	tamagnoRejillay = (int)(porcentaje * normaIy);

	PruebaBusquedaIc(&ic_prueba, region, tamagnoRejillax, tamagnoRejillay);

	// Búsqueda rápida con un espacio igual al 5% de la norma de los vectores ix e iy entre muestra y muestra
	porcentaje = 0.05;

	numerox = (int)normaIx / 4;
	numeroy = (int)normaIy / 4;

	region.left = (int)(ic_prueba.x - numerox);
	region.right = (int)(ic_prueba.x + numerox);
	region.top = (int)(ic_prueba.y - numeroy);
	region.bottom = (int)(ic_prueba.y + numeroy);

	tamagnoRejillax = (int)(porcentaje * normaIx);
	tamagnoRejillay = (int)(porcentaje * normaIy);

	PruebaBusquedaIc(&ic_prueba, region, tamagnoRejillax, tamagnoRejillay);

	// Búsqueda del máximo como serpiente
	// ic_prueba tiene el valor antes de entrar en este bloque

	int intervalo = 5;
	point3d ic_primera, ic_segunda, ic_tercera;
	//ic_anterior = ic_prueba;

	tamagnoRejillax = 1;
	tamagnoRejillay = 1;

	do {
		// ic_primera tiene el último resultado (el primero al iniciar el loop)
		ic_primera = ic_prueba;
		ic_segunda = ic_primera;
		ic_tercera = ic_segunda;
		//Búsqueda a lo largo de la coordenada x		

		region.left = (int)(ic_primera.x - intervalo);
		region.right = (int)(ic_primera.x + intervalo);
		region.top = (int)ic_primera.y;
		region.bottom = (int)(ic_primera.y + 1);

		//ic_segunda guarda el nuevo resultado al moverse el programa en la coordenada x
		PruebaBusquedaIc(&ic_prueba, region, tamagnoRejillax, tamagnoRejillay);
		ic_segunda = ic_prueba;

		//Búsqueda a lo largo de la coordenada y

		region.left = (int)ic_segunda.x;
		region.right = (int)(ic_segunda.x + 1);
		region.top = (int)(ic_segunda.y - intervalo);
		region.bottom = (int)(ic_segunda.y + intervalo);

		//ic_tercera guarda el nuevo resultado al moverse el programa en la coordenada y		
		PruebaBusquedaIc(&ic_prueba, region, tamagnoRejillax, tamagnoRejillay);
		ic_tercera = ic_prueba;

	} while (ic_primera.z != ic_tercera.z);

	ic = ic_tercera;
}

void CAlgoritmo::imprimeMatriz(point3d** matriz, int dimensionx, int dimensiony, CString nombreImagen, CString nombreArchivo)
{
	int i, j;
	CString s = nombreArchivo + ".txt";
	
	
	FILE* pf;
	fopen_s(&pf,s + "", "w");
	if (pf != NULL)
	{
		for (j = 0; j < dimensiony; j++) {
			for (i = 0; i < dimensionx; i++) {
				fprintf(pf, "%f\t",
					matriz[i][j].z);
			}
			fprintf(pf, "\n");
		}
		fclose(pf);
	}
}

void CAlgoritmo::imprimeMaximosIxIyIc(point3d* maximos, CString nombre)
{
	int i;
	
	char* s = "Maximos.txt";
	FILE* pf;
	fopen_s(&pf,s, "a+");
	if (pf != NULL)
	{
		fprintf(pf, nombre + "\n");
		for (i = 0; i < 4; i++)
			fprintf(pf, "v[%d].x= %f, v[%d].y= %f, v[%d].z= %f \n", i, maximos[i].x, i, maximos[i].y, i, maximos[i].z);
		fprintf(pf, "ix.x\t%f\tix.y\t%f\tiy.x\t%f\tiy.y\t%f\tic.x\t%f\tic.y\t%f\tic.z\t%f\n",
			ix.x, ix.y, iy.x, iy.y, ic.x, ic.y, ic.z);
		fclose(pf);
	}
}

void CAlgoritmo::BusquedaIxIyIc(CDC* pDC, RECT* rt, CString pictureName)
{
	
	//SetDlgItemText(IDC_STATIC_T, L"Calculando... Busqueda IxIyIc");

	int i;
	// lee la imagen directamente de la pantalla, esta función falla si en el momento
	// de estarse ejecutando el programa está minimizado. 
	ObtieneImagen(pDC, rt, pictureName);

	// Primero calcula la dimensión para reservar memoria para la matriz de fourier

	if (dimensionImagenx > dimensionImageny)
		dimensionFourier = Powerof2(dimensionImagenx);
	else
		dimensionFourier = Powerof2(dimensionImageny);

	matFourier = new point3d * [dimensionFourier];
	for (i = 0; i < dimensionFourier; i++)
		matFourier[i] = new point3d[dimensionFourier];

	// transformada de fourier 
	//          1     resultado.norma
	//          2     resultado.norma * resultado.norma
	//          3     log (resultado.norma + 1)
	//          4     loh (resultado.norma * resultado.norma    + 1)
	Fourier(3, dimensionImagenx, dimensionImageny, dimensionFourier, matImagen, matFourier);

	imprimeMatriz(matFourier, dimensionFourier, dimensionFourier, pictureName, L"FourierImagenCompleta");

	u = new point2d[4];
	v = new point3d[4];

	ExtraccionDeMaximos(25, 25, dimensionFourier, /*30*/10, 5, matFourier, v, true);

	EstimacionDeMatrizHIxIy();

	BusquedaDeIc();

	imprimeMaximosIxIyIc(v, pictureName);
}


