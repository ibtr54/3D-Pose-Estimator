#pragma once
#include <afxwin.h>
#include "glut.h"

#define SIZE_RESIZE 5
#define BMP_header_length 54
#define checkImageHeight 256
#define checkImageWidth 256
#define subImageHeight 64
#define subImageWidth 64
#define NUMLIN 10

class COpenGLControl :
    public CWnd
{
public:
    COpenGLControl();
    virtual ~COpenGLControl();
    int m_timer = 0;
    int m_count = 0;
    int time = 0;
    int q1 = 0;
    int q2 = 0;
    int q3 = 0;
    int dem = 0;
    float x = 0, y = 0, z = 0;
    UINT_PTR m_unpTimer;
    float _fLastX;
    float _fLastY;
    float _fRotX;
    float _fRotY;
    float _fZoom;
    float _fPosX;
    float _fPosY;
    bool _isMaximized;
    void oglCreate(CRect rect, CWnd* parent);
    void oglInitialize(void);
    void SpecialKeys(int key);
    void SaveScreenAsBMP(const char* fileName);
    void Keys(unsigned char key);

private:
    CWnd* hWnd;
    HDC     hdc;
    HGLRC   hrc;
    int     m_nPixelFormat;
    GLenum shademode = GL_FLAT;
    int tWidth;
    int tHeigth;
    unsigned char* textureData;
    BITMAPFILEHEADER _bitMapFileHeader;
    BITMAPINFOHEADER _bitMapInfoHeader;
     GLubyte checkImage[checkImageHeight][checkImageWidth][4];
     GLubyte otherImage[checkImageHeight][checkImageWidth][4];
     GLubyte subImage[subImageHeight][subImageWidth][4];
     GLuint texName[2];
    CRect   m_rect;
    CRect   m_oldWindow;
    CRect   m_originalRect;
    GLfloat ex;
    GLfloat ey;
    GLfloat ez;
    GLfloat delta;
    GLfloat deltaR;
    GLboolean bCull;
    GLboolean bDepth;
    GLboolean bOutline;
    GLfloat xRot;
    GLfloat yRot;
    GLfloat datos_luz[5];
    GLfloat datos_piso[4];
    GLfloat ALFA;
    GLfloat MatrizSombra[16];
    bool isDoubleBuffered;
    GLfloat obsX;
    GLfloat obsY;
    GLfloat obsZ;



private:
    void SetError(int e);
    static const char* const _ErrorStrings[];
    const char* m_ErrorString;
    void SetupRC();
    void LoadBMPImage(const char* Tpath);
    void makeCheckImages(void);
    void Stencil_Config();
    void piso();
    void cuadrado_unitario();
    void lineas();
    void foquito(void);
    void colorcube2();
    void cuadrado_con_textura();
    void SombradeMiMundo(GLfloat datosdeLuz[], GLfloat datosdePlano[]);
    void obstaculo();
    
    void gltMakeShadowMatrix(GLfloat vPlaneEquation[], GLfloat vLightPos[], GLfloat destMat[]);
    void colorcube_sincolor();
    

public:
    DECLARE_MESSAGE_MAP()
    afx_msg void OnPaint();
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnDraw(CDC* pDC);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
   
    afx_msg void OnAccelerator32782();
};

