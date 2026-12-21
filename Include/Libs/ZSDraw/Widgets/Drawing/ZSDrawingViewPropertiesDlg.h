/*******************************************************************************

Copyright 2004 - 2023 by ZeusSoft, Ing. Buero Bauer
                         Gewerbepark 28
                         D-83670 Bad Heilbrunn
                         Tel: 0049 8046 9488
                         www.zeussoft.de
                         E-Mail: mailbox@zeussoft.de

--------------------------------------------------------------------------------

Content: This file is part of the ZSQtLib.

This file may be used with no license restrictions for your needs. But it is not
allowed to resell any modules of the ZSQtLib veiling the original developer of
the modules. Therefore the copyright link to ZeusSoft, Ing. Buero Bauer must not
be removed from the header of the source code modules.

ZeusSoft, Ing. Buero Bauer provides the source code as is without any guarantee
that the code is written without faults.

ZeusSoft, Ing. Buero Bauer does not assume any liability for any damages which
may result in using the software modules.

*******************************************************************************/

#ifndef ZSDraw_DrawingViewPropertiesDlg_h
#define ZSDraw_DrawingViewPropertiesDlg_h

#include "ZSDraw/Common/ZSDrawDllMain.h"
#include "ZSSysGUI/ZSSysDialog.h"

class QPushButton;
class QHBoxLayout;
class QVBoxLayout;

namespace ZS::Draw
{
class CDrawGridSettings;
class CDrawingSize;
class CDrawingView;
class CWdgtDrawingViewProperties;

//******************************************************************************
class ZSDRAWDLL_API CDlgDrawingViewProperties : public ZS::System::GUI::CDialog
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::Draw"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CDlgDrawingViewProperties"; }
public: // class methods
    static CDlgDrawingViewProperties* CreateInstance(
        const QString&  i_strDlgTitle,
        CDrawingView*   i_pDrawingView,
        QWidget*        i_pWdgtParent = nullptr,
        Qt::WindowFlags i_wflags = Qt::WindowFlags());
    static CDlgDrawingViewProperties* GetInstance( CDrawingView* i_pDrawingView );
protected: // ctor
    CDlgDrawingViewProperties(
        const QString&  i_strDlgTitle,
        CDrawingView*   i_pDrawingView,
        QWidget*        i_pWdgtParent = nullptr,
        Qt::WindowFlags i_wFlags = Qt::WindowFlags());
public: // dtor
    virtual ~CDlgDrawingViewProperties();
protected slots: // instance methods
    void onBtnOkClicked(bool i_bChecked = false);
    void onBtnApplyClicked(bool i_bChecked = false);
    void onBtnResetClicked(bool i_bChecked = false);
    void onBtnCancelClicked(bool i_bChecked = false);
protected slots:
    void onWdgtDrawingViewPropertiesContentChanged();
private: // instance members
    CDrawingView* m_pDrawingView = nullptr;
    QVBoxLayout* m_pLyt = nullptr;
    CWdgtDrawingViewProperties* m_pWdgtDrawingViewProperties = nullptr;
    QHBoxLayout* m_pLytLineBtns = nullptr;
    QPushButton* m_pBtnOk = nullptr;
    QPushButton* m_pBtnApply = nullptr;
    QPushButton* m_pBtnReset = nullptr;
    QPushButton* m_pBtnCancel = nullptr;

}; // CDlgDrawingViewProperties

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_DrawingViewPropertiesDlg_h
