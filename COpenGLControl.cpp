#include "pch.h"
#include "COpenGLControl.h"

GLfloat colors[][3] = { { .3,.30,0.30 },{ 1.0,0.0,0.0 },
{ 1.0,1.0,0.0 },{ 0.0,1.0,0.0 },{ 0.0,0.0,1.0 },
{ 1.0,0.0,1.0 },{ 1.0,1.0,1.0 },{ 0.0,1.0,1.0 } };

COpenGLControl::COpenGLControl()
{   
    
    _fPosX = 0.0f;
    _fPosY = 0.0f;
    _fZoom = 10.0f;
    _fRotX = 0.0f;
    _fRotY = 0.0f;
    _isMaximized = false;
    ex = 0.0f;
    ey = 50.0f;
    ez = -120.0f;
    delta = 0.01f;
    deltaR = 0.01f;
    bCull = glIsEnabled(GL_CULL_FACE);
    bDepth = glIsEnabled(GL_DEPTH_TEST);
    bOutline = (GLboolean)true;
    xRot = 0.45f;
    yRot = 0.35f;
    datos_luz[0] = 15.;
    datos_luz[1] = 55.;
    datos_luz[2] = 0.;
    datos_luz[4] = 1.;
    
    datos_piso[0] = 0.0;
    datos_piso[1] = 1.0;
    datos_piso[2] = 0.0;
    datos_piso[3] = 50.;
    

    obsX = -2.0f;
    obsY = -4.0f;
    obsZ = -2.0f;

    ALFA = 0.3;



}


void COpenGLControl::oglCreate(CRect rect, CWnd* parent)
{
    CString className = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC, NULL, (HBRUSH)GetStockObject(BLACK_BRUSH), NULL);

    CreateEx(0, className, _T("OpenGL"), WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, rect, parent, 0);

    // Set initial variables' values
    m_oldWindow = rect;
    m_originalRect = rect;

    hWnd = parent;
}


COpenGLControl::~COpenGLControl()
{
    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(hrc);
    ::ReleaseDC(*hWnd, hdc);
}


BEGIN_MESSAGE_MAP(COpenGLControl, CWnd)
    ON_WM_PAINT()
    ON_WM_CREATE()
    ON_WM_TIMER()
    ON_WM_SIZE()
//ON_COMMAND(ID_ACCELERATOR32782, &COpenGLControl::OnAccelerator32782)
END_MESSAGE_MAP()

const char* const COpenGLControl::_ErrorStrings[] = {
    {"No Error"},                     // 0
    {"Unable to get a DC"},           // 1
    {"ChoosePixelFormat failed"},     // 2
    {"SelectPixelFormat failed"},     // 3
    {"wglCreateContext failed"},      // 4
    {"wglMakeCurrent failed"},        // 5
    {"wglDeleteContext failed"},      // 6
    {"SwapBuffers failed"},           // 7
};

void COpenGLControl::OnPaint()
{
    //CPaintDC dc(this); // device context for painting
                       // TODO: Add your message handler code here
                       // Do not call CWnd::OnPaint() for painting messages
    ValidateRect(NULL);

}



int COpenGLControl::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;

    // TODO:  Add your specialized creation code here
    oglInitialize();
    return 0;
}

void COpenGLControl::oglInitialize(void)
{
    // Initial Setup:
    //
    static PIXELFORMATDESCRIPTOR pfd =
    {
        /*pfd.nSize*/sizeof(PIXELFORMATDESCRIPTOR),
        /*pfd.nversion*/1,
        /*pfd.dwflags*/PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL/* | PFD_DOUBLEBUFFER*//*PFD_SUPPORT_GDI*/,
        PFD_TYPE_RGBA,
        32,	//bit depth
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        16,	// z-buffer depth
        0, 0, 0, 0, 0, 0, 0
    };

    hdc = GetDC()->m_hDC;

    //Pixel Format
    m_nPixelFormat = ChoosePixelFormat(hdc, &pfd);

    if (pfd.dwFlags & PFD_DOUBLEBUFFER) {
        isDoubleBuffered = true;
    }
    else {
        isDoubleBuffered = false;
    }

    SetPixelFormat(hdc, m_nPixelFormat, &pfd);

    //Create the OpenGL Rendering Context
    hrc = wglCreateContext(hdc);
    wglMakeCurrent(hdc, hrc);

   
    SetupRC();

    //Send translate request
    OnDraw(NULL);
}

void COpenGLControl::SetupRC() {
    	// Black background
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

        // Set color shading model to flat
        glShadeModel(shademode);

        // Clockwise-wound polygons are front facing; this is reversed
        // because we are using triangle fans
        glFrontFace(GL_CW);

        makeCheckImages();
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);


        ////////////
        //LoadBMPImage("marca25.bmp");
        LoadBMPImage("marca25.bmp");
        ////////////
        glGenTextures(2, texName);
        glBindTexture(GL_TEXTURE_2D, texName[0]);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);


        gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, tWidth, tWidth, GL_RGB, GL_UNSIGNED_BYTE, textureData);

        
    
}

void COpenGLControl::makeCheckImages() {
    int i, j, c;

    for (i = 0; i < checkImageHeight; i++) {
        for (j = 0; j < checkImageWidth; j++) {
            c = ((((i & 0x8) == 0) ^ ((j & 0x8)) == 0)) * 255;
            checkImage[i][j][0] = (GLubyte)c;   checkImage[i][j][1] = (GLubyte)c;
            checkImage[i][j][2] = (GLubyte)c;   checkImage[i][j][3] = (GLubyte)255;

            c = ((((i & 0x10) == 0) ^ ((j & 0x10)) == 0)) * 255;
            otherImage[i][j][0] = (GLubyte)0;   otherImage[i][j][1] = (GLubyte)0;
            otherImage[i][j][2] = (GLubyte)c;   otherImage[i][j][3] = (GLubyte)255;
        }
    }
    for (i = 0; i < subImageHeight; i++) {
        for (j = 0; j < subImageWidth; j++) {
            c = ((((i & 0x4) == 0) ^ ((j & 0x4)) == 0)) * 255;
            subImage[i][j][0] = (GLubyte)c;	subImage[i][j][1] = (GLubyte)0;
            subImage[i][j][2] = (GLubyte)0;	subImage[i][j][3] = (GLubyte)255;
        }
    }
}

void COpenGLControl::Stencil_Config()
{
    // turning off writing to the color buffer and depth buffer so we only 
    // write to stencil buffer
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDepthMask(GL_FALSE);

    //// enable stencil buffer
    //glEnable(GL_STENCIL_TEST);

    // write a one to the stencil buffer everywhere we are about to draw
    glStencilFunc(GL_ALWAYS, 1, 0xFFFFFFFF);

    // this is to always pass a one to the stencil buffer where we draw
    glStencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE);

    // render the plane which the shadow will be on
    // color and depth buffer are disabled, only the stencil buffer
    // will be modified
    piso();//DrawFloor(0,0,0);

           // turn the color and depth buffers back on
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_TRUE);

    // until stencil test is diabled, only write to areas where the
    // stencil buffer has a one. This is to draw the shadow only on
    // the floor.
    glStencilFunc(GL_EQUAL, 1, 0xFFFFFFFF);

    // don't modify the contents of the stencil buffer
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
}

void COpenGLControl::piso()
{
    glPushMatrix();
    glTranslatef(0., -datos_piso[3] /*-50.*/, 0.);
    glRotatef(-90., 1., 0, 0);
    glScalef(50., 50., 50.);
    glColor4f(0.7, 0.7, 0.7, ALFA);
    cuadrado_unitario();
    lineas();
    glPopMatrix();
}

void COpenGLControl::cuadrado_unitario()
{
    glBegin(GL_POLYGON);
    glVertex3f(-1., -1., 0);
    glVertex3f(-1., 1., 0);
    glVertex3f(1., 1., 0);
    glVertex3f(1., -1., 0);
    glEnd();
}

void COpenGLControl::lineas()
{
    glColor3f(1., 1., 1.);
    glBegin(GL_LINES);
    for (int i = 0; i < NUMLIN; i++)
    {
        glVertex3f(-1. + i * 2. / (NUMLIN - 1.), -1., 0);
        glVertex3f(-1. + i * 2. / (NUMLIN - 1.), 1., 0);

        glVertex3f(-1., 1. - i * 2. / (NUMLIN - 1.), 0);
        glVertex3f(1., 1. - i * 2. / (NUMLIN - 1.), 0);
    }
    glEnd();
}

void COpenGLControl::foquito()
{
    glColor3f(1., 1., 0);
    glPushMatrix();
    glTranslatef(datos_luz[0], datos_luz[1], datos_luz[2] /*15., 55., 0.*/);
    glScalef(0.2f, 0.2f, 0.2f);
    //glutSolidSphere(1.5, 20, 20);
    colorcube2();
    glPopMatrix();
    glFlush;
}

void COpenGLControl::colorcube2()
{
    /* map vertices to faces */
    glPushMatrix();
    glScalef(10., 10., 10.);
    glRotatef(180.0, 0, 1.0, 0);
    //cara1
    glColor3fv(colors[0]);
    glPushMatrix();
    glTranslatef(0., 0, 1.);
    cuadrado_con_textura();
    //cuadrado_unitario();
    glPopMatrix();
    //cara2
    glColor3fv(colors[1]);
    glPushMatrix();
    glRotatef(90., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();
    //cara3
    glColor3fv(colors[2]);
    glPushMatrix();
    glRotatef(180., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    //cara4
    glColor3fv(colors[3]);
    glPushMatrix();
    glRotatef(270., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    //cara5
    glColor3fv(colors[4]);
    glPushMatrix();
    glRotatef(90., 0., 0., 1.);
    glRotatef(270., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    //cara6
    glColor3fv(colors[5]);
    glPushMatrix();
    glRotatef(-90., 0., 0., 1.);
    glRotatef(270., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    glPopMatrix();
}

void COpenGLControl::cuadrado_con_textura()
{
    glEnable(GL_TEXTURE_2D);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);

    glBindTexture(GL_TEXTURE_2D, texName[0]);
    glBegin(GL_POLYGON);
    glTexCoord2f(0.0, 0.0); glVertex3f(-1., -1., 0);
    glTexCoord2f(0.0, 1.0); glVertex3f(-1., 1., 0);
    glTexCoord2f(1.0, 1.0);   glVertex3f(1., 1., 0);
    glTexCoord2f(1.0, 0.0); glVertex3f(1., -1., 0);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

void COpenGLControl::SombradeMiMundo(GLfloat datosdeLuz[], GLfloat datosdePlano[])
{
    glColor4f(0.4, 0.4, 0.4, ALFA);
    glPushMatrix();
    //void gltMakeShadowMatrix(GLfloat vPlaneEquation[],
    //                      GLfloat vLightPos[], GLfloat destMat[])
    gltMakeShadowMatrix(datosdePlano, datosdeLuz, MatrizSombra);
    glMultMatrixf(MatrizSombra);
    colorcube_sincolor();/*Objetos_de_MiMundo();*/

    glPopMatrix();
}


void COpenGLControl::obstaculo() {
    /* map vertices to faces */
    glPushMatrix();
    glScalef(10., 10., 10.);
    glTranslatef(obsX, obsY, obsZ);
    glScalef(1.0f, 1.0f, 0.0f);
    //cara1
    glColor3fv(colors[2]);
    glPushMatrix();
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();
    //cara2
    glColor3fv(colors[2]);
    glPushMatrix();
    glRotatef(90., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();
    //cara3
    glColor3fv(colors[2]);
    glPushMatrix();
    glRotatef(180., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    //cara4
    glColor3fv(colors[2]);
    glPushMatrix();
    glRotatef(270., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    //cara5
    glColor3fv(colors[2]);
    glPushMatrix();
    glRotatef(90., 0., 0., 1.);
    glRotatef(270., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    //cara6
    glColor3fv(colors[2]);
    glPushMatrix();
    glRotatef(-90., 0., 0., 1.);
    glRotatef(270., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    glPopMatrix();
}

void COpenGLControl::gltMakeShadowMatrix(GLfloat vPlaneEquation[], GLfloat vLightPos[], GLfloat destMat[])
{
    GLfloat dot;

    // Dot product of plane and light position
    dot = vPlaneEquation[0] * vLightPos[0] + vPlaneEquation[1] * vLightPos[1] +
        vPlaneEquation[2] * vLightPos[2] + vPlaneEquation[3] * vLightPos[3];

    // Now do the projection
    // First column
    destMat[0] = dot - vLightPos[0] * vPlaneEquation[0];
    destMat[4] = 0.0f - vLightPos[0] * vPlaneEquation[1];
    destMat[8] = 0.0f - vLightPos[0] * vPlaneEquation[2];
    destMat[12] = 0.0f - vLightPos[0] * vPlaneEquation[3];

    // Second column
    destMat[1] = 0.0f - vLightPos[1] * vPlaneEquation[0];
    destMat[5] = dot - vLightPos[1] * vPlaneEquation[1];
    destMat[9] = 0.0f - vLightPos[1] * vPlaneEquation[2];
    destMat[13] = 0.0f - vLightPos[1] * vPlaneEquation[3];

    // Third Column
    destMat[2] = 0.0f - vLightPos[2] * vPlaneEquation[0];
    destMat[6] = 0.0f - vLightPos[2] * vPlaneEquation[1];
    destMat[10] = dot - vLightPos[2] * vPlaneEquation[2];
    destMat[14] = 0.0f - vLightPos[2] * vPlaneEquation[3];

    // Fourth Column
    destMat[3] = 0.0f - vLightPos[3] * vPlaneEquation[0];
    destMat[7] = 0.0f - vLightPos[3] * vPlaneEquation[1];
    destMat[11] = 0.0f - vLightPos[3] * vPlaneEquation[2];
    destMat[15] = dot - vLightPos[3] * vPlaneEquation[3];
}

void COpenGLControl::colorcube_sincolor()
{
    /* map vertices to faces */
    glPushMatrix();
    glScalef(10., 10., 10.);
    //cara1
    //glColor3fv(colors[0]);
    glPushMatrix();
    glTranslatef(0., 0, 1.);
    cuadrado_con_textura();	//cuadrado_unitario();
    glPopMatrix();
    //cara2
    //glColor3fv(colors[1]);
    glPushMatrix();
    glRotatef(90., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();
    //cara3
    //glColor3fv(colors[2]);
    glPushMatrix();
    glRotatef(180., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    //cara4
    //glColor3fv(colors[3]);
    glPushMatrix();
    glRotatef(270., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    //cara5
    //glColor3fv(colors[4]);
    glPushMatrix();
    glRotatef(90., 0., 0., 1.);
    glRotatef(270., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    //cara6
    //glColor3fv(colors[5]);
    glPushMatrix();
    glRotatef(-90., 0., 0., 1.);
    glRotatef(270., 0., 1., 0.);
    glTranslatef(0., 0, 1.);
    cuadrado_unitario();
    glPopMatrix();

    glPopMatrix();
}

void COpenGLControl::SpecialKeys(int key)
{
    GLfloat dx, dz;

    if (key == GLUT_KEY_UP)
    {//increase distance from camera to origin
        ex *= (1.0f + deltaR);  ey *= (1.0f + deltaR); ez *= (1.0f + deltaR);
    }

    if (key == GLUT_KEY_DOWN)
    {//reduce distance from camera to origin (close up)
        ex *= (1.0f - deltaR); ey *= (1.0f - deltaR); ez *= (1.0f - deltaR);
    }

    if (key == GLUT_KEY_LEFT)
        //Rotate camera around origin in Oxz plane
    {
        dx = -ez;     dz = ex;
        GLfloat s = sqrtf(ex * ex + ey * ey + ez * ez);
        ex += delta * dx;       ez += delta * dz;
        GLfloat s1 = sqrtf(ex * ex + ey * ey + ez * ez) / s;
        ex /= s1; ey /= s1; ey /= s1;
    }

    if (key == GLUT_KEY_RIGHT)
        //Rotate camera around origin in Oxz plane
    {
        dx = -ez;     dz = ex;
        GLfloat s = sqrtf(ex * ex + ey * ey + ez * ez);
        ex -= delta * dx;      ez -= delta * dz;
        GLfloat s1 = sqrtf(ex * ex + ey * ey + ez * ez) / s;
        ex /= s1; ey /= s1; ey /= s1;
    }

    if (key == GLUT_KEY_F5)datos_luz[1] *= (1.0f + deltaR);
    if (key == GLUT_KEY_F6)datos_luz[1] *= (1.0f - deltaR);
    if (key == GLUT_KEY_F1) bCull = !bCull;
    if (key == GLUT_KEY_F2)bDepth = !bDepth;
    if (key == GLUT_KEY_F3)bOutline = !bOutline;
    if (key == GLUT_KEY_F4)
    {
        if (shademode == GL_FLAT) { shademode = GL_SMOOTH; }
        else { if (shademode == GL_SMOOTH) { shademode = GL_FLAT; } };
        glShadeModel(shademode);
    }
   
}

void COpenGLControl::SaveScreenAsBMP(const char* fileName)
{
    unsigned long imageSize;

    BITMAPFILEHEADER _BitMapFileHeader_;
    BITMAPINFOHEADER _BitMapInfoHeader_;
    GLubyte* pixeldata = NULL;
    GLint parameters[4];
    GLenum lastBuffer;


    _BitMapFileHeader_.bfType = 19778;
    _BitMapFileHeader_.bfOffBits = 54;
    glGetIntegerv(GL_VIEWPORT, parameters);



    imageSize = ((parameters[2] + ((4 - (parameters[2] % 4)) % 4)) * parameters[3] * 3) + 2;
    _BitMapFileHeader_.bfSize = imageSize + sizeof(_BitMapFileHeader_) + sizeof(_BitMapInfoHeader_);
    pixeldata = (GLubyte*)malloc(imageSize);

    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    glPixelStorei(GL_PACK_SWAP_BYTES, 1);
    glGetIntegerv(GL_READ_BUFFER, (GLint*)&lastBuffer);
    glReadBuffer(GL_FRONT);
    glReadPixels(0, 0, parameters[2], parameters[3], GL_BGR_EXT, GL_UNSIGNED_BYTE, pixeldata);

    pixeldata[imageSize - 1] = 0;	pixeldata[imageSize - 2] = 0;
    glReadBuffer(lastBuffer);

    //////////////////////////////
    //Guardar archivo bmp

    FILE* file;
    fopen_s(&file, fileName, "wb");

    if (!file) return;

    _BitMapInfoHeader_.biWidth = parameters[2];
    _BitMapInfoHeader_.biHeight = parameters[3];
    _BitMapInfoHeader_.biSize = 40;
    _BitMapInfoHeader_.biPlanes = 1;
    _BitMapInfoHeader_.biBitCount = 24;
    _BitMapInfoHeader_.biCompression = 0;
    _BitMapInfoHeader_.biSizeImage = imageSize;
    _BitMapInfoHeader_.biXPelsPerMeter = 45089;
    _BitMapInfoHeader_.biYPelsPerMeter = 45089;
    _BitMapInfoHeader_.biClrUsed = 0;
    _BitMapInfoHeader_.biClrImportant = 0;

    fwrite(&_BitMapFileHeader_, sizeof(_BitMapFileHeader_), 1, file);
    fwrite(&_BitMapInfoHeader_, sizeof(_BitMapInfoHeader_), 1, file);
    fwrite(pixeldata, imageSize, 1, file);
    free(pixeldata);
    fclose(file);
}

void COpenGLControl::Keys(unsigned char key)
{
    if (key == 'c') {
        SaveScreenAsBMP("figura.bmp");

    }
    if (key == 'w') {
        obsY += 0.5f;
    }

    if (key == 's') {
        obsY -= 0.5f;
    }

    if (key == 'a') {
        obsX += 0.5f;
    }

    if (key == 'd') {
        obsX -= 0.5f;
    }

    if (key == 'q') {
        obsZ += 0.5f;
    }

    if (key == 'e') {
        obsZ -= 0.5f;
    }
}

void COpenGLControl::LoadBMPImage(const char* Tpath) {
    FILE* file = NULL;
    fopen_s(&file, Tpath, "rb");
    if (!file) /*Failed to read file*/ return;
    fread(&_bitMapFileHeader, sizeof(BITMAPFILEHEADER), 1, file);
    if (_bitMapFileHeader.bfType != 0x4D42)/*BMP image must be 24-bit bitmap*/ return;

    fread(&_bitMapInfoHeader, sizeof(BITMAPINFOHEADER), 1, file);
    if (_bitMapInfoHeader.biSizeImage == 0) _bitMapInfoHeader.biSizeImage = _bitMapInfoHeader.biHeight * _bitMapInfoHeader.biWidth;
    textureData = new unsigned char[_bitMapInfoHeader.biSizeImage];

    fseek(file, _bitMapFileHeader.bfOffBits, SEEK_SET);
    fread(textureData, 1, _bitMapInfoHeader.biSizeImage, file);

    unsigned char t;

    int i;
    for (i = 0; i < _bitMapInfoHeader.biSizeImage; i += 3) {
        t = textureData[i];  textureData[i] = textureData[i + 2]; textureData[i + 2] = t;
    }
    tWidth = _bitMapInfoHeader.biWidth;
    tHeigth = _bitMapInfoHeader.biHeight;
    fclose(file);
}

void COpenGLControl::SetError(int e)
{
    // if there was no previous error,
    // then save this one
    if (_ErrorStrings[0] == m_ErrorString)
    {
        m_ErrorString = _ErrorStrings[e];
    }
}

void COpenGLControl::OnDraw(CDC* pDC)
{
    // TODO: Camera controls.
    glLoadIdentity();
    gluLookAt(ex, ey, ez, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    GLfloat x, y, angle;         // Storage for coordinates and angles
    int iPivot = 1;            // Used to flag alternating colors

                               // Clear the window and the depth buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    // Turn culling on if flag is set
    if (bCull)   glEnable(GL_CULL_FACE);
    else        glDisable(GL_CULL_FACE);

    // Enable depth testing if flag is set
    if (bDepth)  glEnable(GL_DEPTH_TEST);
    else        glDisable(GL_DEPTH_TEST);

    // Draw the back side as a wireframe only, if flag is set
    if (bOutline)glPolygonMode(GL_BACK, GL_LINE);
    else        glPolygonMode(GL_BACK, GL_FILL);

    // Save matrix state and do the rotation
    glPushMatrix();
    glRotatef(xRot, 1.0f, 0.0f, 0.0f);
    glRotatef(yRot, 0.0f, 1.0f, 0.0f);
    /*inicia reflejo*/
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


    glFrontFace(GL_CCW);
    glPushMatrix();
    glTranslatef(0.0f,/*+ o - ?*/-datos_piso[3], 0.0f);
    glScalef(1.0f, -1.0f, 1.0f);
    glTranslatef(0.0f, datos_piso[3], 0.0f);

    /*stencil para reflejo*/
    glEnable(GL_STENCIL_TEST);
    Stencil_Config();
    foquito();
    colorcube2();
    obstaculo();
    glDisable(GL_STENCIL_TEST);
    glPopMatrix();
    glFrontFace(GL_CW);
    /*fin reflejo*/

    /*objetos del mundo normal*/
    foquito();
    piso();
    colorcube2();
    obstaculo();
    glDisable(GL_BLEND);
    /*fin objetos del mundo normal*/

    /*stencil para sombra*/
    glEnable(GL_STENCIL_TEST);
    Stencil_Config();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDisable(GL_DEPTH_TEST);
    SombradeMiMundo(datos_luz, datos_piso);
    if (bDepth)  glEnable(GL_DEPTH_TEST);

    glDisable(GL_STENCIL_TEST);
    glDisable(GL_BLEND);
    glPopMatrix();

    // Flush drawing commands
    if (isDoubleBuffered) {
        SwapBuffers(hdc);
    }
    else {
        glFlush();
    }
    /*glFlush();*/ 
    // //glutSwapBuffers();
    //SwapBuffers(hdc);
}

void COpenGLControl::OnTimer(UINT_PTR nIDEvent)
{
    // TODO: Add your message handler code here and/or call default
    switch (nIDEvent)
    {
    case 1:
    {
        

        OnDraw(NULL);
                //Swap buffer
        //SwapBuffers(hdc);

        break;
    }

    default:
        break;
    }
    CWnd::OnTimer(nIDEvent);
    }
    



void COpenGLControl::OnSize(UINT nType, int cx, int cy)
{
    CWnd::OnSize(nType, cx, cy);
    if (0 >= cx || 0 >= cy || nType == SIZE_MINIMIZED) return;

    // Map the OpenGL coordinates.
    glViewport(0, 0, cx, cy);

    // Projection view
    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    // Set our current view perspective
    gluPerspective(35.0f, (float)cx / (float)cy, 0.01f, 2000.0f);

    // Model view
    glMatrixMode(GL_MODELVIEW);
    // TODO: Add your message handler code here

    switch (nType)
    {
    case SIZE_MAXIMIZED:
    {
        MoveWindow(0, 0, cx, cy);
        GetWindowRect(m_rect);
        m_oldWindow = m_rect;

        break;
    }

    case SIZE_RESTORED:
    {
        if (_isMaximized)
        {
            MoveWindow(0, 0, cx, cy);	//execute 9 times (reason unknown)
            GetWindowRect(m_rect);
            m_oldWindow = m_rect;
        }

        break;
    }

    case SIZE_RESIZE:
    {
        MoveWindow(0, 0, cx, cy);
        GetWindowRect(m_rect);
        m_oldWindow = m_rect;
    }

    default:
        break;
    }

}

