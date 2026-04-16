#pragma once

#include "Grafica.h"
//#include "Grafica.h"

// GraphWindow dialog

class GraphWindow : public CDialogEx
{
	DECLARE_DYNAMIC(GraphWindow)

public:
	GraphWindow(CWnd* pParent = nullptr);   // standard constructor
	virtual ~GraphWindow();

private:
	int dimensionx;
	int dimensiony;
	int offsetx;
	int offsety;
public:
	void setValue(Grafica::point2dRGB** _matProyeccionDeMatrizFourier, int dimX, int dimY,int offX,int offY);

	
	//void CloneGraficaObject(Grafica* crl);
	Grafica::point2dRGB** matProyeccionDeMatrizFourier;
	

	// una escala de colores
	// las dimensiones de la matriz 
	bool canDraw;
	/*void dibuja(Grafica::point2dRGB** matProDeMatrizFourier, int dimX, int dimY, int offX, int offY);*/
	//Grafica::point2dRGB** matProyeccionDeMatrizFourier;
	void dibuja(/*Grafica::point2dRGB** matProDeMatrizFourier, int dimX, int dimY, int offX, int offY*/);
	void dibujafourier();
// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_GRAPH };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
};
