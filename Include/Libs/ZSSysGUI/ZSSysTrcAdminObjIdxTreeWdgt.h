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

#ifndef ZSSysGUI_TrcAdminObjIdxTreeWdgt_h
#define ZSSysGUI_TrcAdminObjIdxTreeWdgt_h

#include "ZSSysGUI/ZSSysGUIDllMain.h"
#include "ZSSys/ZSSysAux.h"

#include <QtWidgets/qwidget.h>

class QModelIndex;
class QPushButton;
class QHBoxLayout;
class QVBoxLayout;

namespace ZS::System
{
class CIdxTreeTrcAdminObjs;
class CTrcAdminObj;
}

namespace ZS::System::GUI
{
class CModelIdxTreeTrcAdminObjs;
class CTreeViewIdxTreeTrcAdminObjs;

//******************************************************************************
class ZSSYSGUIDLL_API CWdgtIdxTreeTrcAdminObjs : public QWidget
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CWdgtIdxTreeTrcAdminObjs"; }
public: // ctors and dtor
    CWdgtIdxTreeTrcAdminObjs(
        CIdxTreeTrcAdminObjs* i_pIdxTree,
        QWidget* i_pWdgtParent = nullptr );
    virtual ~CWdgtIdxTreeTrcAdminObjs();
protected slots:
    void onTreeViewExpanded( const QModelIndex& i_modelIdx );
protected slots:
    void onBtnTreeViewResizeRowsAndColumnsToContentsClicked( bool i_bChecked );
    void onBtnTreeViewExpandAllClicked( bool i_bChecked );
    void onBtnTreeViewCollapseAllClicked( bool i_bChecked );
protected: // instance members
    QSize m_szBtns;
    QVBoxLayout* m_pLytMain = nullptr;
    QHBoxLayout* m_pLytHeadLine = nullptr;
    QPushButton* m_pBtnTreeViewResizeRowsAndColumnsToContents = nullptr;
    QPushButton* m_pBtnTreeViewExpandAll = nullptr;
    QPushButton* m_pBtnTreeViewCollapseAll = nullptr;
    CIdxTreeTrcAdminObjs* m_pIdxTree = nullptr;
    CModelIdxTreeTrcAdminObjs* m_pModel = nullptr;
    CTreeViewIdxTreeTrcAdminObjs* m_pTreeView = nullptr;
    /*!< Trace admin object to control trace outputs of the class. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CWdgtIdxTreeTrcAdminObjs

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_TrcAdminObjIdxTreeWdgt_h
