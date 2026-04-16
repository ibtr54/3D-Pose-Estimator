// NoiseDlg.cpp : implementation file
//

#include "pch.h"
#include "3DProject.h"
#include "NoiseDlg.h"
#include "afxdialogex.h"
#include "3DProjectDlg.h"




// NoiseDlg dialog

IMPLEMENT_DYNAMIC(NoiseDlg, CDialogEx)

NoiseDlg::NoiseDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG1, pParent)
{

}

void NoiseDlg::SetIsOKcliked(bool OKState)
{
	isOKclicked = OKState;
}



NoiseDlg::~NoiseDlg()
{
}

void NoiseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SLIDER1, slider_noise_level);
}


BEGIN_MESSAGE_MAP(NoiseDlg, CDialogEx)
	ON_WM_HSCROLL()
	ON_WM_INITMENU()
	ON_BN_CLICKED(IDOK, &NoiseDlg::OnNoiseClickedOk)
END_MESSAGE_MAP()


// NoiseDlg message handlers


void NoiseDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default

	noise_level = slider_noise_level.GetPos();
	noise_level_String.Format(_T("%d"), noise_level);
	SetDlgItemText(IDC_STATIC_SLIDER, noise_level_String);


	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}


BOOL NoiseDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	slider_noise_level.SetRange(0, 100);
	noise_level = slider_noise_level.GetPos();
	isOKclicked = false;

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void NoiseDlg::OnNoiseClickedOk()
{
	// TODO: Add your control notification handler code here
	

	isOKclicked = true;

	CDialogEx::OnOK();
}
