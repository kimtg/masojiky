//==========================================================================
//
// WormFrm.h : interface of the CWormHoleFrame class
//
//
class CWormHoleFrame : public CFrameWnd
{
protected: // create from serialization only
	CWormHoleFrame();
	DECLARE_DYNCREATE(CWormHoleFrame)

// Attributes
protected: // create from serialization only
	LPDIRECTDRAWPALETTE lpDDPal;
	LPDIRECTDRAWSURFACE lpDDSOne;
	LPDIRECTDRAWSURFACE lpDDSPrimary;
	LPDIRECTDRAW lpDD;
	PALETTEENTRY pe[256];
	BOOL bInit;

// Operations
protected:
	int  InitDDraw(void);
	int  InitFail(void);
	void FiniObjects(void);
	BOOL ReadBMPIntoSurfaces(void);
	void UpdateFrame(void);
	BOOL RestoreAll(void);
	void CyclePalette(void);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWormHoleFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL bActive;
	virtual ~CWormHoleFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CWormHoleFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnStartGame();
	afx_msg void OnUpdateStartGame(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
