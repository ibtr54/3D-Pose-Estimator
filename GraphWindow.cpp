// GraphWindow.cpp : implementation file
//

#include "pch.h"
#include "3DProject.h"
#include "GraphWindow.h"
#include "afxdialogex.h"


// GraphWindow dialog

IMPLEMENT_DYNAMIC(GraphWindow, CDialogEx)

GraphWindow::GraphWindow(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_GRAPH, pParent)
{
	canDraw = false;
}

GraphWindow::~GraphWindow()
{
}

void GraphWindow::setValue(Grafica::point2dRGB** _matProyeccionDeMatrizFourier, int dimX, int dimY, int offX, int offY)
{
	matProyeccionDeMatrizFourier = _matProyeccionDeMatrizFourier;
	dimensiony = dimY;
	dimensionx = dimX;
	offsetx = offX;
	offsety = offY;
}




void GraphWindow::dibuja(/*Grafica::point2dRGB** matProyeccionDeMatrizFourier, int dimX, int dimY, int offX, int offY*/)
{
	CDC* hDC;

	hDC = GetDC();
	//AfxMessageBox(L"Dibujando perro");
	int i, j;
	if (!offsetx)
		offsetx = 0;
	if (!offsety)
		offsety = 0;

	//CPen *pPluma = new CPen, *pPlumaAnterior = NULL;
	Grafica:: point2dRGB punto1/*, punto2, punto3*/;
	UINT pixel;

	for (j = 0; j < dimensiony; j++) {
		for (i = 0; i < dimensionx; i++)
		{
			punto1 = matProyeccionDeMatrizFourier[i][j];
			/*punto2 = matProyeccionDeMatrizFourier[i+1][j];
			punto3 = matProyeccionDeMatrizFourier[i][j+1];*/
			pixel = RGB(punto1.Red, punto1.Green, punto1.Blue);
			hDC->SetPixel(punto1.x + offsetx, punto1.y + offsety, pixel);
			/*pPluma->CreatePen(PS_SOLID, 1, RGB(punto1.Red,punto1.Green,punto1.Blue));
			pPlumaAnterior = dc->SelectObject(pPluma);
			dc->MoveTo(punto1.x + offsetx, punto1.y + offsety);
			dc->LineTo(punto2.x + offsetx, punto2.y + offsety);
			dc->LineTo(punto3.x + offsetx, punto3.y + offsety);
			if(pPlumaAnterior)
				dc->SelectObject(pPlumaAnterior);*/
		}
	}

	/*if(pPlumaAnterior)
		dc->SelectObject(pPlumaAnterior);
	pPluma->DeleteObject();
	delete pPluma;	*/
} 

void GraphWindow::dibujafourier()
{
	
}



void GraphWindow::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(GraphWindow, CDialogEx)
	ON_WM_PAINT()
END_MESSAGE_MAP()


// GraphWindow message handlers


void GraphWindow::OnPaint()
{

	CPaintDC dc(this); // device context for painting
					   // TODO: Add your message handler code here
	
	//if(canDraw)dibujafourier();
	dibuja();
	
					   // Do not call CDialogEx::OnPaint() for painting messages
}
