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

#ifndef ZSSysGUI_IdxTreeTableViewBranchContent_h
#define ZSSysGUI_IdxTreeTableViewBranchContent_h

#include "ZSSysGUI/ZSSysIdxTreeSortFilterProxyModel.h"
#include <QtWidgets/qtableview.h>

namespace ZS::System
{
class CIdxTree;
class CTrcAdminObj;
}

namespace ZS::System::GUI
{
class CModelIdxTreeBranchContent;

//******************************************************************************
class ZSSYSGUIDLL_API CTableViewIdxTreeBranchContent : public QTableView
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CTableViewIdxTreeBranchContent"; }
public: // ctors and dtor
    CTableViewIdxTreeBranchContent(const QString& i_strName, QWidget* i_pWdgtParent = nullptr );
    virtual ~CTableViewIdxTreeBranchContent();
signals:
    void sortOrderChanged(const QString& i_strSortOrder);
    void sortOrderChanged(EIdxTreeSortOrder i_sortOrder);
public: // instance methods
    void setIdxTree(CIdxTree* i_pIdxTree);
    CIdxTree* idxTree() { return m_pIdxTree; }
public: // overridables
    virtual void setKeyInTreeOfRootEntry( const QString& i_strKeyInTree );
    QString getKeyInTreeOfRootEntry() const;
public: // instance methods
    void setSortOrder( EIdxTreeSortOrder i_sortOrder );
    EIdxTreeSortOrder sortOrder() const;
protected slots:
    void onModelSortOrderChanged(EIdxTreeSortOrder i_sortOrder);
protected: // overridables of base class QTreeView
    virtual void keyPressEvent( QKeyEvent* i_pEv );
    virtual void mousePressEvent( QMouseEvent* i_pEv );
    virtual void mouseReleaseEvent( QMouseEvent* i_pEv );
protected slots:
    void onActionBranchCreateNewBranchTriggered( bool i_bChecked );
    void onActionBranchCreateNewLeaveTriggered( bool i_bChecked );
    void onActionBranchDeleteTriggered( bool i_bChecked );
    void onActionBranchCutTriggered( bool i_bChecked );
    void onActionBranchCopyTriggered( bool i_bChecked );
    void onActionBranchPasteTriggered( bool i_bChecked );
protected slots:
    void onActionLeaveDeleteTriggered( bool i_bChecked );
    void onActionLeaveCutTriggered( bool i_bChecked );
    void onActionLeaveCopyTriggered( bool i_bChecked );
    void onActionLeavePasteTriggered( bool i_bChecked );
protected slots:
    void onIdxTreeAboutToBeDestroyed();
protected: // instance members
    CIdxTree* m_pIdxTree = nullptr;
    CModelIdxTreeBranchContent* m_pModel = nullptr;
    QMenu* m_pMenuBranchContext = nullptr;
    QAction* m_pActionBranchTitle = nullptr;
    QAction* m_pActionBranchCreateNewBranch = nullptr;
    QAction* m_pActionBranchCreateNewLeave = nullptr;
    QAction* m_pActionBranchDelete = nullptr;
    QAction* m_pActionBranchCut = nullptr;
    QAction* m_pActionBranchCopy = nullptr;
    QAction* m_pActionBranchPaste = nullptr;
    QMenu* m_pMenuLeaveContext = nullptr;
    QAction* m_pActionLeaveTitle = nullptr;
    QAction* m_pActionLeaveDelete = nullptr;
    QAction* m_pActionLeaveCut = nullptr;
    QAction* m_pActionLeaveCopy = nullptr;
    QAction* m_pActionLeavePaste = nullptr;
    QModelIndex m_modelIdxSelectedOnMousePressEvent;
    QModelIndex m_modelIdxSelectedOnMouseReleaseEvent;
    /*!< Trace admin object to control trace outputs of the class. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CTableViewIdxTreeBranchContent

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_IdxTreeTableViewBranchContent_h
