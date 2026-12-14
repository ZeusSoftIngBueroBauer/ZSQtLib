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

#ifndef ZSSysGUI_IdxTreeTableViewBranchContentWdgt_h
#define ZSSysGUI_IdxTreeTableViewBranchContentWdgt_h

#include "ZSSysGUI/ZSSysIdxTreeSortFilterProxyModel.h"
#include "ZSSys/ZSSysCommon.h"
#include <QtWidgets/qwidget.h>

class QModelIndex;
class QPushButton;
class QHBoxLayout;
class QVBoxLayout;

namespace ZS::System
{
class CIdxTree;
class CTrcAdminObj;
}

namespace ZS::System::GUI
{
class CTableViewIdxTreeBranchContent;

//******************************************************************************
class ZSSYSGUIDLL_API CWdgtIdxTreeTableViewBranchContent : public QWidget
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CWdgtIdxTreeTableViewBranchContent"; }
public: // ctors and dtor
    CWdgtIdxTreeTableViewBranchContent(
        CIdxTree* i_pIdxTree,
        QWidget* i_pWdgtParent = nullptr,
        Qt::WindowFlags i_wflags = Qt::WindowFlags() );
    virtual ~CWdgtIdxTreeTableViewBranchContent();
public: // instance methods
    CTableViewIdxTreeBranchContent* tableView() { return m_pTableViewBranchContent; }
public: // instance methods
    void setIdxTree(CIdxTree* i_pIdxTree);
    CIdxTree* idxTree() { return m_pIdxTree; }
public: // overridables
    virtual void setKeyInTreeOfRootEntry( const QString& i_strKeyInTree );
    QString getKeyInTreeOfRootEntry() const;
protected slots:
    void onBtnTreeViewResizeRowsAndColumnsToContentsClicked( bool i_bChecked );
    void onBtnSortOrderClicked( bool i_bChecked );
protected slots:
    void onTableViewSortOrderChanged(EIdxTreeSortOrder i_sortOrder);
protected slots:
    void onIdxTreeAboutToBeDestroyed();
protected: // instance members
    CIdxTree* m_pIdxTree = nullptr;
    QSize m_szBtns;
    QVBoxLayout* m_pLytMain = nullptr;
    QHBoxLayout* m_pLytHeadLine = nullptr;
    QPushButton* m_pBtnTreeViewResizeRowsAndColumnsToContents = nullptr;
    QPushButton* m_pBtnSortOrder = nullptr;
    CTableViewIdxTreeBranchContent* m_pTableViewBranchContent = nullptr;
    /*!< Trace admin object to control trace outputs of the class. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CWdgtIdxTreeTableViewBranchContent

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_IdxTreeTableViewBranchContentWdgt_h
