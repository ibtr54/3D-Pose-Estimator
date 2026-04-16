#pragma once


// NoiseDlg dialog

class NoiseDlg : public CDialogEx
{
	DECLARE_DYNAMIC(NoiseDlg)

public:
	NoiseDlg(CWnd* pParent = nullptr);   // standard constructor
	int noise_level;
	void SetIsOKcliked(bool OKState);
	bool isOKclicked;
	CString noise_level_String;

	virtual ~NoiseDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG1 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CSliderCtrl slider_noise_level;
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	
	virtual BOOL OnInitDialog();
	afx_msg void OnNoiseClickedOk();

private:
	
};
