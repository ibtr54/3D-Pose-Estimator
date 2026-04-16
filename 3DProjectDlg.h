
// 3DProjectDlg.h : header file
//

#pragma once

#include "Algoritmo.h"
#include "Grafica.h"
#include "COpenGLControl.h"
#include "GraphWindow.h"
#include <mmsystem.h>
#include "NoiseDlg.h"

//#include "3DProjectDlg.cpp"

#define LIMITWIDTH 600
#define LIMITHEIGHT 600

// CMy3DProjectDlg dialog
class CMy3DProjectDlg : public CDialogEx
{
public:
	
// Construction
public:
	CMy3DProjectDlg(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MY3DPROJECT_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;
	COpenGLControl m_oglWindow;
	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg
		
		BOOL PreTranslateMessage(MSG* pMsg);

	void OnBnClickedOk();
	afx_msg void OnArchivoAbrir();

private:
	enum DocumentType {None, Text, Line};

	DocumentType m_documentType{ DocumentType::None };
	CString m_text;
	CString label;
	CStatic* pLabel;
	bool canCalculate;
	bool canGraph;
	void AbrirCapturaOpenGL();
	//void Noise();
	int PoissonNoise(int pixel);
	int Clamp_RGB(int value);
	int Remap(int value, int old_min, int old_max, int new_min, int new_max);
	double Clamp_0_to_1(double value);
	void refreshImage(CString tPath);
	bool buttonCalClicked;

public:
	CStatic picturebmp;
	
	CImage m_img_File;
	int x_inicial, y_inicial;
	int m_xactual, m_yactual;
	HACCEL m_haccel;
	int nWidth, nHeight;
	int x_pos, y_pos;
	CAlgoritmo* p_Algoritmo;
	Grafica* p_Grafica;
	GraphWindow* win;
	void Noise();
	NoiseDlg* noiseD;
	CStatusBarCtrl* m_StatusBarControl;
	//CAboutDlg* m_pMainFrame;
	CMy3DProjectDlg* m_pMainFrame;
	int offsetx, offsety;
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBnClickedButtonbCull();
	afx_msg void OnBnClickedButtonbDepth();
	afx_msg void OnBnClickedButtonbOutline();
	afx_msg void OnBnClickedButtonLightPlus();
	afx_msg void OnBnClickedButtonLightMinus();
	afx_msg void OnVerGraficafourier();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnEditarA32789();
};
