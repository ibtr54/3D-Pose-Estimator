
// 3DProjectDlg.cpp : implementation file
//
#include "stdafx.h"
#include "pch.h"
#include "framework.h"
#include <iostream>
#include <random>
#include <math.h>
#include "3DProject.h"
#include "3DProjectDlg.h"
#include "GraphWindow.h"
#include "afxdialogex.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif



// CAboutDlg dialog used for App About
CImage m_imgFile;
int w;
int h;
CString path;

class CAboutDlg : public CDialogEx
{
	
public:
	CAboutDlg();
	
// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnArchivoNuevo();
	afx_msg void OnAyudaAcercade();
	afx_msg void OnBnClickedButtonbDepth();
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
	ON_COMMAND(ID_ARCHIVO_NUEVO, &CAboutDlg::OnArchivoNuevo)
	ON_COMMAND(ID_AYUDA_ACERCADE, &CAboutDlg::OnAyudaAcercade)
	
END_MESSAGE_MAP()


// CMy3DProjectDlg dialog



CMy3DProjectDlg::CMy3DProjectDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MY3DPROJECT_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMy3DProjectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PICTURE_BOX, picturebmp);
}

BEGIN_MESSAGE_MAP(CMy3DProjectDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDOK, &CMy3DProjectDlg::OnBnClickedOk)
	ON_COMMAND(ID_ARCHIVO_ABRIR, &CMy3DProjectDlg::OnArchivoAbrir)
	ON_BN_CLICKED(IDC_BUTTON1, &CMy3DProjectDlg::OnBnClickedButtonbCull)
	ON_BN_CLICKED(IDC_BUTTON2, &CMy3DProjectDlg::OnBnClickedButtonbDepth)
	ON_BN_CLICKED(IDC_BUTTON3, &CMy3DProjectDlg::OnBnClickedButtonbOutline)
	ON_BN_CLICKED(IDC_BUTTON4, &CMy3DProjectDlg::OnBnClickedButtonLightPlus)
	ON_BN_CLICKED(IDC_BUTTON5, &CMy3DProjectDlg::OnBnClickedButtonLightMinus)
	ON_COMMAND(ID_VER_GRAFICAFOURIER, &CMy3DProjectDlg::OnVerGraficafourier)
	ON_WM_MOUSEMOVE()
	ON_COMMAND(ID_EDITAR_A32789, &CMy3DProjectDlg::OnEditarA32789)
END_MESSAGE_MAP()


// CMy3DProjectDlg message handlers

BOOL CMy3DProjectDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here
	buttonCalClicked = false;
	p_Grafica = new Grafica();
	win = new GraphWindow();
	noiseD = new NoiseDlg();
	canGraph = false;
	label = " ";
	m_haccel = LoadAccelerators(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_ACCELERATOR3));
	CRect rect;
	pLabel = (CStatic*)GetDlgItem(IDC_STATIC_T);
	SetDlgItemText(IDC_STATIC_T, label);
	canCalculate = false;
	GetDlgItem(/*IDC_OPENGL*/ /*IDC_PICTURE_BOX*/IDC_OPENGL)->GetWindowRect(rect);

	// Convert screen coordinates to client coordinates
	ScreenToClient(rect);

	// Create OpenGL Control
	m_oglWindow.oglCreate(rect, this);

	m_oglWindow.m_unpTimer = m_oglWindow.SetTimer(1, 1, 0);
	//// Get size and position of the picture control
	
	
	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	
	//Extra initialization ends
	SetTimer(0, 0.1, NULL);
	UpdateData(FALSE);
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CMy3DProjectDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CMy3DProjectDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		//// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2; 

		//// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else {
		CDialogEx::OnPaint();

		if (canCalculate) {

			CDC* pDC;
			pDC = GetDC();
			refreshImage(path);
			int ix_x = (int)p_Algoritmo->ix.x;
			int ix_y = (int)p_Algoritmo->ix.y;

			int iy_x = (int)p_Algoritmo->iy.x;
			int iy_y = (int)p_Algoritmo->iy.y;

			int ic_x = (int)p_Algoritmo->ic.x;
			int ic_y = (int)p_Algoritmo->ic.y;
			int ic_z = (int)p_Algoritmo->ic.z;
			p_Grafica->DibujaVectores(pDC, ix_x, ix_y, iy_x, iy_y, ic_x, ic_y, ic_z);

		}

	}
	
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CMy3DProjectDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


//Teclado
BOOL CMy3DProjectDlg::PreTranslateMessage(MSG* pMsg)
{
	if (noiseD->isOKclicked == true) {
		Noise();
		noiseD->isOKclicked = false;
	}

	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_UP) {
			//m_oglWindow.ex *= (1.0f + m_oglWindow.deltaR); m_oglWindow.ey *= (1.0f + m_oglWindow.deltaR); m_oglWindow.ez *= (1.0f + m_oglWindow.deltaR);
				//ex *= (1.0f + deltaR);  ey *= (1.0f + deltaR); ez *= (1.0f + deltaR);
			m_oglWindow.SpecialKeys(GLUT_KEY_UP);
			SetDlgItemText(IDC_STATIC_ARROW, L"Tecla arriba presionada");
			//glutPostRedisplay();
			glFlush();
		}
		if (pMsg->wParam == VK_DOWN) {
			m_oglWindow.SpecialKeys(GLUT_KEY_DOWN);
			SetDlgItemText(IDC_STATIC_ARROW, L"Tecla abajo presionada");
		}
		if (pMsg->wParam == VK_LEFT) {
			m_oglWindow.SpecialKeys(GLUT_KEY_LEFT);
			SetDlgItemText(IDC_STATIC_ARROW, L"Tecla izquierda presionada");
		}
		if (pMsg->wParam == VK_RIGHT) {
			m_oglWindow.SpecialKeys(GLUT_KEY_RIGHT);
			SetDlgItemText(IDC_STATIC_ARROW, L"Tecla derecha presionada");
		}
		if (pMsg->wParam == /*VK_SPACE*/'C') {
			m_oglWindow.Keys('c');
			AbrirCapturaOpenGL();
		}
		if (pMsg->wParam == 'W') {
			m_oglWindow.Keys('w');
			
		}
		if (pMsg->wParam == 'A') {
			m_oglWindow.Keys('a');
			
		}
		if (pMsg->wParam == 'S') {
			m_oglWindow.Keys('s');

		}
		if (pMsg->wParam == 'D') {
			m_oglWindow.Keys('d');

		}
		


			
	}

	if (pMsg->message == WM_KEYUP) {
		if (pMsg->wParam == VK_UP) {
			//m_oglWindow.ex *= (1.0f + m_oglWindow.deltaR); m_oglWindow.ey *= (1.0f + m_oglWindow.deltaR); m_oglWindow.ez *= (1.0f + m_oglWindow.deltaR);
				//ex *= (1.0f + deltaR);  ey *= (1.0f + deltaR); ez *= (1.0f + deltaR);
			
			SetDlgItemText(IDC_STATIC_ARROW, L" ");
			//glutPostRedisplay();
			
		}
		if (pMsg->wParam == VK_DOWN) {
			
			SetDlgItemText(IDC_STATIC_ARROW, L" ");
		}
		if (pMsg->wParam == VK_LEFT) {
			
			SetDlgItemText(IDC_STATIC_ARROW, L" ");
		}
		if (pMsg->wParam == VK_RIGHT) {
			
			SetDlgItemText(IDC_STATIC_ARROW, L" ");
		}
		
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CMy3DProjectDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	/*CDialogEx::OnOK();*/
	//C3dPoseDoc* pDoc = GetDocument();

	if (canCalculate) {
		SetDlgItemText(IDC_STATIC_T, L"Calculando...");
		buttonCalClicked = true;
		RECT   rt;
		CDC* pDC;

		CButton* checkbox = (CButton*)GetDlgItem(IDC_CHECK1);


		p_Algoritmo = new CAlgoritmo();

		p_Algoritmo->showIcSearch = (checkbox->GetCheck() == 1) ? true : false;

		rt.left = 12;
		rt.right = w;
		rt.top = 25;
		rt.bottom = h;

		pDC = GetDC();

		

		p_Algoritmo->BusquedaIxIyIc(pDC, &rt, path/*pDoc->PictureName*/);

		//Obtiene los datos
		//p_Grafica->ObtieneDatos(p_Algoritmo->ix, p_Algoritmo->iy, p_Algoritmo->ic, p_Algoritmo->matFourier, p_Algoritmo->dimensionFourier, p_Algoritmo->dimensionFourier, 0, 0);

		int ix_x = (int)p_Algoritmo->ix.x;
		int ix_y = (int)p_Algoritmo->ix.y;

		int iy_x = (int)p_Algoritmo->iy.x;
		int iy_y = (int)p_Algoritmo->iy.y;

		int ic_x = (int)p_Algoritmo->ic.x;
		int ic_y = (int)p_Algoritmo->ic.y;
		int ic_z = (int)p_Algoritmo->ic.z;


		p_Grafica->ObtieneDatos(ix_x, ix_y, iy_x, iy_y, ic_x, ic_y, ic_z, p_Algoritmo->matFourier, p_Algoritmo->dimensionFourier, p_Algoritmo->dimensionFourier, 0, 0);

		//Grafica los vectores
		p_Grafica->DibujaVectores(pDC, ix_x, ix_y, iy_x, iy_y, ic_x, ic_y, ic_z);



		//Dibuja la gráfica
		/*offsety = pDoc->m_dib.m_bitmap.bmHeight + 200;*/
		/*offsety = h + 200;
		offsetx = 300;*/
		//p_Grafica->Graficar(pDC, offsetx, offsety);

		SetFocus();

		SetDlgItemText(IDC_STATIC_T, L"      Listo");
		PlaySound(L"XP.wav", NULL, SND_FILENAME | SND_ASYNC);
		canGraph = true;
	}
	else {
		AfxMessageBox(L"Capture la ventana OpenGL o abra una imagen antes de calcular", MB_OK | MB_ICONERROR);
	}
	
	
}


void CAboutDlg::OnArchivoNuevo()
{
	// TODO: Add your command handler code here
	
}


void CAboutDlg::OnAyudaAcercade()
{
	// TODO: Add your command handler code here
	CAboutDlg* aboutDlg;
	aboutDlg = new CAboutDlg();
	aboutDlg->DoModal();

}


void CMy3DProjectDlg::OnArchivoAbrir()
{
	
	buttonCalClicked = false;
	char strFilter[] = "Bitmap image (*.bmp)|*.bmp| All Files(*.*)|*.*|"; 
	CFileDialog FileDlg(TRUE, CString(".bmp"), NULL, 0, CString(strFilter));
	if (FileDlg.DoModal() == IDOK) {
		path = FileDlg.GetPathName();
		HRESULT hr = m_imgFile.Load(FileDlg.GetPathName());

		if (SUCCEEDED(hr)) {
			
			CStatic* staticsize = (CStatic*)GetDlgItem(IDC_PICTURE_BOX);
			CClientDC dc(staticsize);

			CRect rect;
			staticsize->GetClientRect(rect);

			if (m_imgFile != NULL) {

				w = m_imgFile.GetWidth();
				h = m_imgFile.GetHeight();

				if (w <= LIMITWIDTH && h <= LIMITHEIGHT) {
					m_imgFile.BitBlt(dc.m_hDC, 0, 0, w, h, 0, 0);
					canCalculate = true;
				}
				else {
					AfxMessageBox(L"No se permite imágenes de más de 600x600 de resolución", MB_OK | MB_ICONERROR);
				}

				
			}
			
		}
	}
	m_imgFile.Destroy();
}

void CMy3DProjectDlg::AbrirCapturaOpenGL()
{
	path = "figura.bmp";
	HRESULT hr = m_imgFile.Load(path);

	if (SUCCEEDED(hr)) {

		CStatic* staticsize = (CStatic*)GetDlgItem(IDC_PICTURE_BOX);
		CClientDC dc(staticsize);

		CRect rect;
		staticsize->GetClientRect(rect);

		if (m_imgFile != NULL) {

			w = m_imgFile.GetWidth();
			h = m_imgFile.GetHeight();

			m_imgFile.BitBlt(dc.m_hDC, 0, 0, w, h, 0, 0);
			canCalculate = true;
		}

	}
	m_imgFile.Destroy();
}

void CMy3DProjectDlg::Noise()
{
	
	int pixel_out;
	CDC* hDC;

	hDC = GetDC();
	COLORREF temp;
	RGBTRIPLE rgb;
	int index = 0;
	int _offsetX = 11;
	int _offsetY = 24;

	int img_width = w + _offsetX;
	int img_height = h + _offsetY;
	
	for (int row = _offsetX; row < img_width; row++) {
				
		

		for (int col = _offsetY; col < img_height; col++) {
			
			temp = hDC->GetPixel(row, col);
			rgb.rgbtRed = GetRValue(temp);
			rgb.rgbtGreen = GetGValue(temp);
			rgb.rgbtBlue = GetBValue(temp);
						//ADD noise

			//rgb.rgbtRed = Clamp_RGB(PoissonNoise(rgb.rgbtRed));
			rgb.rgbtRed = Clamp_RGB(PoissonNoise(Remap(rgb.rgbtRed, 0, 255, 15, 240)));


			//rgb.rgbtGreen = Clamp_RGB(PoissonNoise(rgb.rgbtGreen));
			rgb.rgbtGreen = Clamp_RGB(PoissonNoise(Remap(rgb.rgbtGreen, 0, 255, 15, 240)));

			//rgb.rgbtBlue = Clamp_RGB(PoissonNoise(rgb.rgbtBlue));
			rgb.rgbtBlue = Clamp_RGB(PoissonNoise(Remap(rgb.rgbtBlue, 0, 255, 15, 240)));
			

			pixel_out = RGB(rgb.rgbtRed, rgb.rgbtGreen, rgb.rgbtBlue);

			hDC->SetPixel(row, col, pixel_out);
			
			
		}
		
	}

	

}

int CMy3DProjectDlg::PoissonNoise(int pixel)
{
	
	
	std::random_device ran;
	std::mt19937 gen(ran());

	std::poisson_distribution<int> distribution(pixel);

	int q = noiseD->noise_level*3;


	int value = distribution(gen) + q * Clamp_0_to_1((double)rand() / RAND_MAX);
	return value;


}

int CMy3DProjectDlg::Clamp_RGB(int value)
{
	
	return value > 255 ? 255 : (value < 0 ? 0 : value);
	
}

int CMy3DProjectDlg::Remap(int value, int old_min, int old_max, int new_min, int new_max)
{
	return (int)(value-old_min) * (new_max-new_min) / (old_max-old_min)+new_min;
}

double CMy3DProjectDlg::Clamp_0_to_1(double value)
{
	return value >= 1 ? 0.99 : (value < 0 ? 0 : value);
}



void CMy3DProjectDlg::refreshImage(CString tPath)
{
	HRESULT hr = m_imgFile.Load(tPath);

	if (SUCCEEDED(hr)) {

		CStatic* staticsize = (CStatic*)GetDlgItem(IDC_PICTURE_BOX);
		CClientDC dc(staticsize);

		CRect rect;
		staticsize->GetClientRect(rect);

		if (m_imgFile != NULL) {

			w = m_imgFile.GetWidth();
			h = m_imgFile.GetHeight();

			m_imgFile.BitBlt(dc.m_hDC, 0, 0, w, h, 0, 0);
			canCalculate = true;
		}

	}
	m_imgFile.Destroy();

}


void CMy3DProjectDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here

	//switch (nType)
	//{
	//case SIZE_RESTORED:
	//{
	//	if (m_oglWindow.m_bIsMaximized)
	//	{
	//		m_oglWindow.OnSize(nType, cx, cy);
	//		m_oglWindow.m_bIsMaximized = false;
	//	}

	//	break;
	//}

	//case SIZE_MAXIMIZED:
	//{
	//	m_oglWindow.OnSize(nType, cx, cy);
	//	m_oglWindow.m_bIsMaximized = true;

	//	break;
	//}
	//}
}




void CMy3DProjectDlg::OnBnClickedButtonbCull()
{
	// TODO: Add your control notification handler code here
	m_oglWindow.SpecialKeys(GLUT_KEY_F1);
}

void CMy3DProjectDlg::OnBnClickedButtonbDepth()
{
	// TODO: Add your control notification handler code her
	m_oglWindow.SpecialKeys(GLUT_KEY_F2);
}

void CMy3DProjectDlg::OnBnClickedButtonbOutline()
{
	// TODO: Add your control notification handler code here
	m_oglWindow.SpecialKeys(GLUT_KEY_F3);
}

void CMy3DProjectDlg::OnBnClickedButtonLightPlus()
{
	// TODO: Add your control notification handler code here
	m_oglWindow.SpecialKeys(GLUT_KEY_F5);
}


void CMy3DProjectDlg::OnBnClickedButtonLightMinus()
{
	// TODO: Add your control notification handler code here
	m_oglWindow.SpecialKeys(GLUT_KEY_F6);
}


void CMy3DProjectDlg::OnVerGraficafourier()
{
	// TODO: Add your command handler code here
	
	if (canGraph) {
		
		win->setValue(p_Grafica->matProyeccionDeMatrizFourier, p_Grafica->dimensionx, p_Grafica->dimensiony, 15, 15);
		win->DoModal();
		
				
	}
	else {
		AfxMessageBox(L"No hay algo que mostrar");
	}
	


	
}


void CMy3DProjectDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	CClientDC dc(this);

	CString mousePosition;

	mousePosition.Format(_T("x: %d, y: %d"), point.x, point.y);

	SetDlgItemText(IDC_STATIC_POS, mousePosition);



	CDialogEx::OnMouseMove(nFlags, point);
}


void CMy3DProjectDlg::OnEditarA32789()
{
	// TODO: Add your command handler code here
	if (canCalculate) {
		noiseD->DoModal();
	}
	else {
		AfxMessageBox(_T("No hay imagen para aplicar el ruido"));
	}
	
}
