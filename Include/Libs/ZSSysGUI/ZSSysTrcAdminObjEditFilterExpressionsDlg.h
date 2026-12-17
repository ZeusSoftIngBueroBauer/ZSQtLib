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

#ifndef ZSSysGUI_TrcAdminObjEditFilterExpressionsDlg_h
#define ZSSysGUI_TrcAdminObjEditFilterExpressionsDlg_h

#include "ZSSysGUI/ZSSysDialog.h"
#include "ZSSys/ZSSysCommon.h"

class QHBoxLayout;
class QVBoxLayout;
class QPushButton;

namespace ZS::System::GUI
{
class CModelIdxTreeTrcAdminObjs;
class CWdgtTrcAdminObjEditFilterExpressions;

//******************************************************************************
class ZSSYSGUIDLL_API CDlgTrcAdminObjEditFilterExpressions : public CDialog
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CDlgTrcAdminObjEditFilterExpressions"; }
public: // class methods
    static CDlgTrcAdminObjEditFilterExpressions* CreateInstance(
        const QString& i_strDlgTitle,
        const QString& i_strObjName,
        CModelIdxTreeTrcAdminObjs* i_pModel,
        QWidget* i_pWdgtParent = nullptr,
        Qt::WindowFlags i_wFlags = Qt::WindowFlags() );
    static CDlgTrcAdminObjEditFilterExpressions* GetInstance( const QString& i_strObjName );
protected: // ctor
    CDlgTrcAdminObjEditFilterExpressions(
        const QString& i_strDlgTitle,
        const QString& i_strObjName,
        CModelIdxTreeTrcAdminObjs* i_pModel,
        QWidget* i_pWdgtParent = nullptr,
        Qt::WindowFlags i_wFlags = Qt::WindowFlags());
public: // dtor
    virtual ~CDlgTrcAdminObjEditFilterExpressions();
public: // instance methods
    void setKeyEntryToEdit(const QString& i_strKeyInTree, EMethodTraceFilterProperty i_filter);
protected slots:
    void onBtnOkClicked( bool i_bChecked );
    void onBtnApplyClicked( bool i_bChecked );
    void onBtnResetClicked( bool i_bChecked );
    void onBtnCancelClicked( bool i_bChecked );
protected slots:
    void onWdgtEditFilterExpressionsContentChanged();
protected: // instance members
    CModelIdxTreeTrcAdminObjs* m_pModel = nullptr;
    QString m_strKeyInTree;
    CEnumMethodTraceFilterProperty m_eFilter = EMethodTraceFilterProperty::Undefined;
    QVBoxLayout* m_pLyt = nullptr;
    CWdgtTrcAdminObjEditFilterExpressions* m_pWdgtEditFilterExpressions = nullptr;
    QHBoxLayout* m_pLytLineBtns = nullptr;
    QPushButton* m_pBtnOk = nullptr;
    QPushButton* m_pBtnApply = nullptr;
    QPushButton* m_pBtnReset = nullptr;
    QPushButton* m_pBtnCancel = nullptr;

}; // class CDlgTrcAdminObjEditFilterExpressions

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_TrcAdminObjEditFilterExpressionsDlg_h
