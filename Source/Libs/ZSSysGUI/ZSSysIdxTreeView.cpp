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

#include "ZSSysGUI/ZSSysIdxTreeView.h"
#include "ZSSysGUI/ZSSysIdxTreeModel.h"
#include "ZSSysGUI/ZSSysIdxTreeViewDelegate.h"
#include "ZSSysGUI/ZSSysGUIAux.h"
#include "ZSSysGUI/ZSSysErrDlg.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtGui/qdrag.h>

#include <QtWidgets/qmenu.h>
#include <QtWidgets/qmessagebox.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;


/*******************************************************************************
class CTreeViewIdxTree : public QTreeView
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CTreeViewIdxTree::CTreeViewIdxTree(CIdxTreeModel* i_pModel, QWidget* i_pWdgtParent) :
//------------------------------------------------------------------------------
    QTreeView(i_pWdgtParent),
    m_pModel(i_pModel)
{
    setObjectName(i_pModel == nullptr ? "TestSteps" : i_pModel->objectName());

    m_pTrcAdminObj = CTrcServer::GetTraceAdminObj(NameSpace(), ClassName(), objectName());
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Model: " + QString(i_pModel == nullptr ? "null" : i_pModel->objectName());
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "ctor",
        /* strMethodInArgs    */ strMthInArgs );

#if 1
    m_pProxyModel = new CSortFilterProxyIdxTreeModel(objectName());
    //m_pProxyModel = new QSortFilterProxyModel();
    m_pProxyModel->setSourceModel(m_pModel);
    setModel(m_pProxyModel);

    //QObject::connect(
    //    m_pProxyModel, static_cast<void (CSortFilterProxyIdxTreeModel::*)(EIdxTreeSortOrder)>(&CSortFilterProxyIdxTreeModel::sortOrderChanged),
    //    this, &CTreeViewIdxTree::onModelSortOrderChanged );
#else
    setModel(m_pModel);
#endif
    m_pDelegate = new CDelegateIdxTree(this);
    setItemDelegate(m_pDelegate);

    //setSelectionBehavior(QAbstractItemView::SelectItems);
    //setSelectionMode(QAbstractItemView::SingleSelection);
    setAlternatingRowColors(true);
    setAllColumnsShowFocus(true);

    setDragEnabled(true);
    setAcceptDrops(true);
    setDropIndicatorShown(true);
    setDragDropMode(QAbstractItemView::DragDrop);

    // Context Popup Menu of Branches
    //-------------------------------

    m_pMenuBranchContext = new QMenu("Branch", this);

    m_pActionBranchTitle = new QAction("Branch:", this);

    QFont fntActionTitle = m_pActionBranchTitle->font();
    fntActionTitle.setBold(true);
    m_pActionBranchTitle->setFont(fntActionTitle);
    m_pMenuBranchContext->addAction(m_pActionBranchTitle);

    m_pMenuBranchContext->addSeparator();

    QPixmap pxmExpandAll(":/ZS/TreeView/TreeViewExpandAll.png");
    m_pActionBranchExpand = new QAction(pxmExpandAll, "Expand", this);
    m_pMenuBranchContext->addAction(m_pActionBranchExpand);

    QObject::connect(
        m_pActionBranchExpand, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionBranchExpandTriggered );

    QPixmap pxmCollapseAll(":/ZS/TreeView/TreeViewCollapseAll.png");
    m_pActionBranchCollapse = new QAction(pxmCollapseAll, "Collapse", this);
    m_pMenuBranchContext->addAction(m_pActionBranchCollapse);

    QObject::connect(
        m_pActionBranchCollapse, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionBranchCollapseTriggered );

    m_pMenuBranchContext->addSeparator();

    m_pActionBranchCreateNewBranch = new QAction("Create New Branch", this);
    m_pMenuBranchContext->addAction(m_pActionBranchCreateNewBranch);

    QObject::connect(
        m_pActionBranchCreateNewBranch, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionBranchCreateNewBranchTriggered );

    m_pActionBranchCreateNewLeave = new QAction("Create New Leave", this);
    m_pMenuBranchContext->addAction(m_pActionBranchCreateNewLeave);

    QObject::connect(
        m_pActionBranchCreateNewLeave, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionBranchCreateNewLeaveTriggered );

    m_pActionBranchDelete = new QAction("Delete", this);
    m_pMenuBranchContext->addAction(m_pActionBranchDelete);

    QObject::connect(
        m_pActionBranchDelete, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionBranchDeleteTriggered );

    m_pMenuBranchContext->addSeparator();

    m_pActionBranchCut = new QAction("Cut", this);
    m_pMenuBranchContext->addAction(m_pActionBranchCut);

    QObject::connect(
        m_pActionBranchCut, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionBranchCutTriggered );

    m_pActionBranchCopy = new QAction("Copy", this);
    m_pMenuBranchContext->addAction(m_pActionBranchCopy);

    QObject::connect(
        m_pActionBranchCopy, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionBranchCopyTriggered );

    m_pActionBranchPaste = new QAction("Paste", this);
    m_pMenuBranchContext->addAction(m_pActionBranchPaste);

    QObject::connect(
        m_pActionBranchPaste, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionBranchPasteTriggered );

    // Context Popup Menu of Leaves
    //-------------------------------

    m_pMenuLeaveContext = new QMenu("Leave", this);

    m_pActionLeaveTitle = new QAction("Leave:", this);

    m_pActionLeaveTitle->setFont(fntActionTitle);
    m_pMenuLeaveContext->addAction(m_pActionLeaveTitle);

    m_pMenuLeaveContext->addSeparator();

    m_pActionLeaveDelete = new QAction("Delete", this);
    m_pMenuLeaveContext->addAction(m_pActionLeaveDelete);

    QObject::connect(
        m_pActionLeaveDelete, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionLeaveDeleteTriggered );

    m_pMenuLeaveContext->addSeparator();

    m_pActionLeaveCut = new QAction("Cut", this);
    m_pMenuLeaveContext->addAction(m_pActionLeaveCut);

    QObject::connect(
        m_pActionLeaveCut, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionLeaveCutTriggered );

    m_pActionLeaveCopy = new QAction("Copy", this);
    m_pMenuLeaveContext->addAction(m_pActionLeaveCopy);

    QObject::connect(
        m_pActionLeaveCopy, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionLeaveCopyTriggered );

    m_pActionLeavePaste = new QAction("Paste", this);
    m_pMenuLeaveContext->addAction(m_pActionLeavePaste);

    QObject::connect(
        m_pActionLeavePaste, &QAction::triggered,
        this, &CTreeViewIdxTree::onActionLeavePasteTriggered );

    // Connect to signals of the tree view
    //------------------------------------

    QObject::connect(
        this, &CTreeViewIdxTree::collapsed,
        this, &CTreeViewIdxTree::onCollapsed );
    QObject::connect(
        this, &CTreeViewIdxTree::expanded,
        this, &CTreeViewIdxTree::onExpanded );
}

//------------------------------------------------------------------------------
CTreeViewIdxTree::~CTreeViewIdxTree()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "dtor",
        /* strMethodInArgs    */ "" );

    try {
        delete m_pProxyModel;
    }
    catch (...) {
    }
    m_pProxyModel = nullptr;

    try {
        delete m_pModel;
    }
    catch (...) {
    }
    m_pModel = nullptr;

    if (m_pTrcAdminObj != nullptr) {
        mthTracer.onAdminObjAboutToBeReleased();
        CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObj);
    }
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::setIdxTree(CIdxTree* i_pIdxTree)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString(i_pIdxTree == nullptr ? "null" : i_pIdxTree->objectName());
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setIdxTree",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_pModel != nullptr) {
        m_pModel->setIdxTree(i_pIdxTree);
    }
}

//------------------------------------------------------------------------------
CIdxTree* CTreeViewIdxTree::idxTree()
//------------------------------------------------------------------------------
{
    return m_pModel == nullptr ? nullptr : m_pModel->idxTree();
}

//------------------------------------------------------------------------------
CIdxTreeModel* CTreeViewIdxTree::idxTreeModel()
//------------------------------------------------------------------------------
{
    return m_pModel;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! Returns a list of all source model indexes of the tree view's model
    (recursively collecting also indexes of child items).

    @note As the tree view uses a sort filter proxy model to sort and filter
          the entries of the underlying index tree model, only those model
          indexes are returned which are not filtered out by the proxy model.
          If you need access to all entries of the index tree regardless of
          any filtering use the iterator of the index tree itself
          (see ZS::System::CIdxTree::iterator).

    @param i_modelIdxParent [in] (default: invalid QModelIndex)
        Parent model index to start iterating from. Passing an invalid
        model index (the default) will start iterating from the root
        of the tree view's model.

    @return List of all model indexes found below (and including) i_modelIdxParent.
*/
QModelIndexList CTreeViewIdxTree::collectAllModelIndexes(const QModelIndex& i_modelIdxParent) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdxParent {" + m_pModel->modelIdx2Str(i_modelIdxParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "collectAllModelIndexes",
        /* strMethodInArgs    */ strMthInArgs );

    QModelIndexList arSourceModelIdxs;
    QSortFilterProxyModel* pProxyModel = dynamic_cast<QSortFilterProxyModel*>(model());
    if (pProxyModel != nullptr) {
        int iRowCount = pProxyModel->rowCount(i_modelIdxParent);
        for (int iRow = 0; iRow < iRowCount; ++iRow) {
            QModelIndex modelIdx = pProxyModel->index(iRow, 0, i_modelIdxParent);
            if (modelIdx.isValid()) {
                QModelIndex modelIdxSource = pProxyModel->mapToSource(modelIdx);
                arSourceModelIdxs.append(modelIdxSource);
            }
            // Recurse into children using column 0 of the current row.
            if (pProxyModel->hasChildren(modelIdx)) {
                arSourceModelIdxs.append(collectAllModelIndexes(modelIdx));
            }
        }
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn("ModelIdxs [" + QString::number(arSourceModelIdxs.size()) + "]");
    }
    return arSourceModelIdxs;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::setExcludeLeaves( bool i_bExcludeLeaves )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bExcludeLeaves);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setExcludeLeaves",
        /* strMethodInArgs    */ strMthInArgs );

    //m_pModel->setExcludeLeaves(i_bExcludeLeaves);
}

//------------------------------------------------------------------------------
bool CTreeViewIdxTree::areLeavesExcluded() const
//------------------------------------------------------------------------------
{
    return false; //m_pModel->areLeavesExcluded();
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::setSortOrder( EIdxTreeSortOrder i_sortOrder )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = idxTreeSortOrder2Str(i_sortOrder);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setSortOrder",
        /* strMethodInArgs    */ strMthInArgs );

    if (static_cast<int>(i_sortOrder) < 0 || i_sortOrder >= EIdxTreeSortOrder::Count) {
        QString strAddErrInfo = "SortOrder: " + idxTreeSortOrder2Str(i_sortOrder);
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, strAddErrInfo);
    }

    //m_pProxyModel->setSortOrder(i_sortOrder);

    // On changing the sort order the model will be changed.
    // The childs of the branches will be removed and inserted again
    // wherupon the tree view nodes will be collapsed.
    // After sorting the model formerly expanded tree nodes may be collapsed.
    // This is not what I want. To restore the tree view concerning the
    // expanded states of the nodes the exanded state of the model nodes
    // is saved. After the model has been sorted the expanded states are recalled.

    //QMap<QString, CModelIdxTreeEntry*> mappTreeEntries = m_pModel->treeEntriesMap();
    //QStringList strlstKeysOfExpandedModelEntries;
    //for (auto pModelTreeEntry : mappTreeEntries) {
    //    if (pModelTreeEntry->isRoot() || pModelTreeEntry->isBranch()) {
    //        if (pModelTreeEntry->isExpanded() && m_pModel->areAllParentBranchesExpanded(pModelTreeEntry)) {
    //            strlstKeysOfExpandedModelEntries << pModelTreeEntry->keyInTree();
    //        }
    //    }
    //}
    ////m_pModel->setSortOrder(i_sortOrder);

    //QModelIndex modelIdx;
    //for (auto strKey : strlstKeysOfExpandedModelEntries) {
    //    modelIdx = m_pModel->index(strKey, 0);
    //    expand(modelIdx);
    //}
}

//------------------------------------------------------------------------------
EIdxTreeSortOrder CTreeViewIdxTree::sortOrder() const
//------------------------------------------------------------------------------
{
    return EIdxTreeSortOrder::ConfigAscending; //m_pProxyModel->sortOrder();
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::setSilentlyExecuteDeleteRequests( bool i_bExecuteSilently )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bExecuteSilently);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setSilentlyExecuteDeleteRequests",
        /* strMethodInArgs    */ strMthInArgs );

    m_bSilentlyExecuteDeleteRequests = i_bExecuteSilently;
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::setSilentlyIgnoreInvalidCopyRequests( bool i_bExecuteSilently )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bExecuteSilently);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setSilentlyIgnoreInvalidCopyRequests",
        /* strMethodInArgs    */ strMthInArgs );

    m_bSilentlyIgnoreInvalidCopyRequests = i_bExecuteSilently;
}

/*==============================================================================
public: // overridable slots of base class QTreeView
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::expandAll()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "expandAll",
        /* strMethodInArgs    */ "" );

    QTreeView::expandAll();
    QModelIndex modelIdxRoot = m_pModel->index(0, 0, QModelIndex());
    expandRecursive(modelIdxRoot);
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::collapseAll()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "collapseAll",
        /* strMethodInArgs    */ "" );

    QTreeView::collapseAll();
    QModelIndex modelIdxRoot = m_pModel->index(0, 0, QModelIndex());
    collapseRecursive(modelIdxRoot);
}

/*==============================================================================
public: // overridables
==============================================================================*/

//------------------------------------------------------------------------------
/*! Resizes all columns of the the tree view.
*/
void CTreeViewIdxTree::resizeColumnsToContents()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "resizeColumnsToContents",
        /* strMethodInArgs    */ "" );

    if (model() != nullptr) {
        for (int idxClm = 0; idxClm < model()->columnCount(); idxClm++) {
            QTreeView::resizeColumnToContents(idxClm);
        }
    }
}

//------------------------------------------------------------------------------
/*! Replaces the method "expand" of class QTreeView.
*/
void CTreeViewIdxTree::expandRecursive(const QModelIndex& i_modelIdx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + m_pModel->modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "expandRecursive",
        /* strMethodInArgs    */ strMthInArgs );

    CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    if (pTreeEntry != nullptr) {
        if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
            expand(i_modelIdx);
            for (int idxEntry = 0; idxEntry < pTreeEntry->count(); ++idxEntry) {
                CIdxTreeEntry* pTreeEntryChild = pTreeEntry->at(idxEntry);
                if (pTreeEntryChild->isBranch()) {
                    QModelIndex modelIdxChild = m_pModel->index(idxEntry, 0, i_modelIdx);
                    expandRecursive(modelIdxChild);
                }
            }
        }
    }
}

//------------------------------------------------------------------------------
/*! Replaces the method "collapse" of class QTreeView.
*/
void CTreeViewIdxTree::collapseRecursive( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + m_pModel->modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "collapseRecursive",
        /* strMethodInArgs    */ strMthInArgs );

    CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    if (pTreeEntry != nullptr) {
        if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
            QModelIndex modelIdx;
            for (int idxEntry = 0; idxEntry < pTreeEntry->count(); ++idxEntry) {
                CIdxTreeEntry* pTreeEntryChild = pTreeEntry->at(idxEntry);
                if (pTreeEntryChild->isBranch()) {
                    QModelIndex modelIdx = m_pModel->index(idxEntry, 0, i_modelIdx);
                    collapseRecursive(modelIdx);
                }
            }
            collapse(i_modelIdx);
        }
    }
}

/*==============================================================================
public: // slots (hiding not overridable slots with same name in QTreeView)
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::expand( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + m_pModel->modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "expand",
        /* strMethodInArgs    */ strMthInArgs );

    // If calling "expandAll" the signal "expanded" is not invoked for all
    // nodes of the tree view. This is a workaround to store the "expanded"
    // state of the model tree node in order to restore this state on changing
    // the sort order of the model.
    QTreeView::expand(i_modelIdx);
    if (i_modelIdx.isValid()) {
        onExpanded(i_modelIdx);
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::collapse( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + m_pModel->modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "collapse",
        /* strMethodInArgs    */ strMthInArgs );

    // If calling "collapseAll" the signal "collapsed" is not invoked for all
    // nodes of the tree view. This is a workaround to store the "expanded"
    // state of the model tree node in order to restore this state on changing
    // the sort order of the model.
    QTreeView::collapse(i_modelIdx);
    if (i_modelIdx.isValid()) {
        onCollapsed(i_modelIdx);
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onCollapsed( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + m_pModel->modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onCollapsed",
        /* strMethodInArgs    */ strMthInArgs );

    //if (i_modelIdx.isValid()) {
    //    CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    //    if (pModelTreeEntry->isRoot() || pModelTreeEntry->isBranch()) {
    //        CModelIdxTreeEntry* pModelBranch = pModelTreeEntry;
    //        m_pModel->setIsExpanded(pModelBranch, false);
    //    }
    //}
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onExpanded( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + m_pModel->modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onExpanded",
        /* strMethodInArgs    */ strMthInArgs );

    //if (i_modelIdx.isValid()) {
    //    // Cannot invoke resizeColumnToContents as this leads to an exception.
    //    CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    //    if (pModelTreeEntry->isRoot() || pModelTreeEntry->isBranch()) {
    //        CModelIdxTreeEntry* pModelBranch = pModelTreeEntry;
    //        m_pModel->setIsExpanded(pModelBranch, true);
    //    }
    //}
}

/*==============================================================================
protected: // overridables of base class QObject
==============================================================================*/

//------------------------------------------------------------------------------
bool CTreeViewIdxTree::event( QEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "{" + qEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "event",
        /* strMethodInArgs    */ strMthInArgs );
    return QTreeView::event(i_pEv);
}

/*==============================================================================
protected: // overridables of base class QTreeView
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::keyPressEvent( QKeyEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "{" + qKeyEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "keyPressEvent",
        /* strMethodInArgs    */ strMthInArgs );

    bool bEventHandled = false;

    QItemSelectionModel* pSelModel = selectionModel();

    QModelIndex modelIdxSelected = pSelModel->currentIndex();

    if (modelIdxSelected.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + m_pModel->modelIdx2Str(modelIdxSelected) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }

        CIdxTreeEntry* pTreeEntrySelected = static_cast<CIdxTreeEntry*>(modelIdxSelected.internalPointer());
        if (pTreeEntrySelected != nullptr) {
            switch (i_pEv->key())
            {
                case Qt::Key_Enter:
                {
                    break;
                }
                case Qt::Key_F2: // Rename
                {
                    // Handled by delegate.
                    break;
                }
                case Qt::Key_Escape: // Undo selection
                {
                    // Not handled by TreeView but BranchContentView.
                    break;
                }
                case Qt::Key_Delete:
                {
                    int iRet = QMessageBox::Yes;
                    if (!m_bSilentlyExecuteDeleteRequests) {
                        QString strMsg = "Do you really want to delete \"" + pTreeEntrySelected->keyInTree() + "\"?";
                        iRet = QMessageBox::question(
                            /* pWdgtParent     */ this,
                            /* strTitle        */ ZS::System::GUI::getMainWindowTitle(),
                            /* strText         */ strMsg,
                            /* standardButtons */ QMessageBox::Yes | QMessageBox::No,
                            /* defaultButton   */ QMessageBox::No );
                    }
                    if (iRet == QMessageBox::Yes) {
                        CIdxTreeEntry* pTreeEntry = pTreeEntrySelected;
                        // If the tree entry is a branch the dtor also destroys all childs.
                        // The dtor will also remove the tree entry from the index tree emitting
                        // the "aboutToBeDestroyed" signal wherupon the model destroys the model entry.
                        delete pTreeEntry;
                        pTreeEntry = nullptr;
                        pTreeEntrySelected = nullptr;
                    }
                    bEventHandled = true;
                    break;
                }
                case Qt::Key_C: // Copy
                {
                    if (i_pEv->modifiers() & Qt::ControlModifier) {
                        m_modelIdxSelectedForPaste = modelIdxSelected;
                        m_pasteMode = EPasteMode::Copy;
                        bEventHandled = true;
                    }
                    break;
                }
                case Qt::Key_X: // Cut
                {
                    if (i_pEv->modifiers() & Qt::ControlModifier) {
                        m_modelIdxSelectedForPaste = modelIdxSelected;
                        m_pasteMode = EPasteMode::Cut;
                        bEventHandled = true;
                    }
                    break;
                }
                case Qt::Key_V: // Paste
                {
                    if (i_pEv->modifiers() & Qt::ControlModifier) {
                        if (m_modelIdxSelectedForPaste.isValid()) {
                            CIdxTreeEntry* pBranchTrg = nullptr;
                            if (pTreeEntrySelected->isLeave()) {
                                pBranchTrg = pTreeEntrySelected->parentBranch();
                            }
                            else {
                                pBranchTrg = pTreeEntrySelected;
                            }
                            if (pBranchTrg != nullptr) {
                                CIdxTreeLocker idxTreeLocker(idxTree());
                                CIdxTreeEntry* pTreeEntrySrc = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedForPaste.internalPointer());
                                int idxInTargetBranch = m_modelIdxSelectedForPaste.row();
                                //if (!m_pModel->sortOrder() == EIdxTreeSortOrder::Config) {
                                    idxInTargetBranch = pTreeEntrySrc->indexInParentBranch();
                                //}
                                if (m_pasteMode == EPasteMode::Copy) {
                                    SErrResultInfo errResultInfo =
                                        idxTree()->canCopy(pTreeEntrySrc, pBranchTrg, idxInTargetBranch);
                                    if (errResultInfo.isErrorResult()) {
                                        if (!m_bSilentlyIgnoreInvalidCopyRequests) {
                                            CDlgErr* pDlgErr = new CDlgErr("Error");
                                            pDlgErr->setErrResultInfo(errResultInfo);
                                            pDlgErr->show();
                                        }
                                    }
                                    else {
                                        idxTree()->copy(pTreeEntrySrc, pBranchTrg, idxInTargetBranch);
                                    }
                                }
                                else if (m_pasteMode == EPasteMode::Cut) {
                                    SErrResultInfo errResultInfo =
                                        idxTree()->canMove(pTreeEntrySrc, pBranchTrg, idxInTargetBranch);
                                    if (errResultInfo.isErrorResult()) {
                                        if (!m_bSilentlyIgnoreInvalidCopyRequests) {
                                            CDlgErr* pDlgErr = new CDlgErr("Error");
                                            pDlgErr->setErrResultInfo(errResultInfo);
                                            pDlgErr->show();
                                        }
                                    }
                                    else {
                                        idxTree()->move(pTreeEntrySrc, pBranchTrg);
                                    }
                                }
                            }
                            m_modelIdxSelectedForPaste = QModelIndex();
                            m_pasteMode = EPasteMode::Undefined;
                        }
                        bEventHandled = true;
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }
    if (!bEventHandled) {
        QTreeView::keyPressEvent(i_pEv);
    }
}

/*==============================================================================
public: // overridables of base class QTreeView (public to pass mouse events from test steps)
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::mousePressEvent( QMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "{" + qMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "mousePressEvent",
        /* strMethodInArgs    */ strMthInArgs );

    bool bEventHandled = false;

    m_modelIdxSelectedOnMousePressEvent = indexAt(i_pEv->pos());

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        CIdxTreeEntry* pTreeEntry =
            static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMousePressEvent.internalPointer());
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxPressed {" + m_pModel->modelIdx2Str(m_modelIdxSelectedOnMousePressEvent) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }
        if (pTreeEntry != nullptr) {
            if (i_pEv->buttons() & Qt::RightButton) {
                if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
                    if (m_pMenuBranchContext != nullptr) {
                        m_pActionBranchTitle->setText("Branch: " + pTreeEntry->name());
                        if (m_modelIdxSelectedForPaste.isValid()) {
                            m_pActionBranchPaste->setEnabled(true);
                        }
                        else {
                            m_pActionBranchPaste->setEnabled(false);
                        }
                        m_pMenuBranchContext->popup(QWidget::mapToGlobal(i_pEv->pos()));
                    }
                    bEventHandled = true;
                }
                else if (pTreeEntry->isLeave()) {
                    if (m_pMenuLeaveContext != nullptr) {
                        m_pActionLeaveTitle->setText("Leave: " + pTreeEntry->name());
                        if (m_modelIdxSelectedForPaste.isValid()) {
                            m_pActionLeavePaste->setEnabled(true);
                        }
                        else {
                            m_pActionLeavePaste->setEnabled(false);
                        }
                        m_pMenuLeaveContext->popup(QWidget::mapToGlobal(i_pEv->pos()));
                    }
                    bEventHandled = true;
                }
            }
        }
    }
    if (!bEventHandled) {
        QTreeView::mousePressEvent(i_pEv);
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::mouseReleaseEvent( QMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "{" + qMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "mouseReleaseEvent",
        /* strMethodInArgs    */ strMthInArgs );

    bool bEventHandled = false;
    m_modelIdxSelectedOnMouseReleaseEvent = indexAt(i_pEv->pos());
    if (m_modelIdxSelectedOnMouseReleaseEvent.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxReleased {" + m_pModel->modelIdx2Str(m_modelIdxSelectedOnMouseReleaseEvent) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }
    }
    if (!bEventHandled) {
        QTreeView::mouseReleaseEvent(i_pEv);
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::mouseDoubleClickEvent( QMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "{" + qMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "mouseDoubleClickEvent",
        /* strMethodInArgs    */ strMthInArgs );
    bool bEventHandled = false;
    if (!bEventHandled) {
        QTreeView::mouseDoubleClickEvent(i_pEv);
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::mouseMoveEvent( QMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "{" + qMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "mouseMoveEvent",
        /* strMethodInArgs    */ strMthInArgs );
    bool bEventHandled = false;
    if (!bEventHandled) {
        QTreeView::mouseMoveEvent(i_pEv);
    }
}

/*==============================================================================
protected: // overridables of base class QTreeView
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::startDrag( Qt::DropActions i_supportedActions )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;

    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal))
    {
        strMthInArgs = "SupportedActions: " + qDropActions2Str(i_supportedActions);
    }

    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "startDrag",
        /* strMethodInArgs    */ strMthInArgs );

    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    // See Qt Centre
    // QUESTION: Where can I fix the QTreeView's default drop action?
    // Is there some kind of compatibility switch at Application level?
    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

    QModelIndexList indexes = selectedIndexes();
    QList<QPersistentModelIndex> persistentIndexes;
 
    if( indexes.count() > 0 )
    {
        QMimeData* data = m_pModel->mimeData(indexes);

        if( data == nullptr )
        {
            return;
        }

        for( int i = 0; i < indexes.count(); i++ )
        {
            QModelIndex idx = indexes.at(i);
            //qDebug() << "\tDragged item to delete" << i << " is: \"" << idx.data(NODE_TITLE).toString() << "\"";
            //qDebug() << "Row is: " << idx.row();
            persistentIndexes.append(QPersistentModelIndex(idx));
        }
 
        QPixmap pixmap = indexes.first().data(Qt::DecorationRole).value<QPixmap>();

        QDrag* drag = new QDrag(this);

        drag->setPixmap(pixmap);
        drag->setMimeData(data);
        drag->setHotSpot(QPoint(pixmap.width()/2, pixmap.height()/2));
 
        Qt::DropAction defaultDropAction = Qt::IgnoreAction;
        if( i_supportedActions & Qt::MoveAction && dragDropMode() != QAbstractItemView::InternalMove )
        {
            defaultDropAction = Qt::MoveAction; //was Qt::CopyAction THIS WAS THE CULPRIT!
        }

        if( mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsVerbose) )
        {
            strMthInArgs = "SupportedActions: " + qDropActions2Str(i_supportedActions);
            strMthInArgs += ", DefaultAction: " + qDropAction2Str(defaultDropAction);
            mthTracer.trace("-> drag.exec(" + strMthInArgs + ")");
        }

        Qt::DropAction dropActionDragExec = drag->exec(i_supportedActions, defaultDropAction);

        if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug) )
        {
            strMthInArgs = qDropAction2Str(dropActionDragExec);
            mthTracer.trace("<- drag.exec(" + strMthInArgs + ")", ELogDetailLevel::Debug);
        }

        if( dropActionDragExec == Qt::MoveAction )
        {
            //when we get here any copying done in dropMimeData has messed up our selected indexes
            //that's why we use persistent indexes
            for( int i = 0; i < indexes.count(); i++ )
            {
                QPersistentModelIndex idx = persistentIndexes.at(i);
                //qDebug() << "\tDragged item to delete" << i << " is: " << idx.data(NODE_TITLE).toString();
                //qDebug() << "Row is: " << idx.row();
                if (idx.isValid()) //the item is not top level
                {
                    m_pModel->removeRow(idx.row(), idx.parent());
                }
                else
                {
                    m_pModel->removeRow(idx.row(), QModelIndex());
                }
            } // for( int i = 0; i < indexes.count(); i++ )
        } // if( drag->exec(i_supportedActions, defaultDropAction) == Qt::MoveAction )
    } // if( indexes.count() > 0 )

} // startDrag

//------------------------------------------------------------------------------
void CTreeViewIdxTree::dragEnterEvent( QDragEnterEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "{" + qDragEnterEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "dragEnterEvent",
        /* strMethodInArgs    */ strMthInArgs );

    QTreeView::dragEnterEvent(i_pEv);
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::dragLeaveEvent( QDragLeaveEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "{" + qDragLeaveEvent2Str(i_pEv)  + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "dragLeaveEvent",
        /* strMethodInArgs    */ strMthInArgs );

    QTreeView::dragLeaveEvent(i_pEv);
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::dragMoveEvent( QDragMoveEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "{" + qDragMoveEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "dragMoveEvent",
        /* strMethodInArgs    */ strMthInArgs );

    QTreeView::dragMoveEvent(i_pEv);
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::dropEvent( QDropEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "{" + qDropEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "dropEvent",
        /* strMethodInArgs    */ strMthInArgs );

    QTreeView::dropEvent(i_pEv);
}

/*==============================================================================
protected: // slots
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onModelSortOrderChanged(EIdxTreeSortOrder i_sortOrder)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = idxTreeSortOrder2Str(i_sortOrder);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onModelSortOrderChanged",
        /* strMethodInArgs    */ strMthInArgs );

    emit_sortOrderChanged(i_sortOrder);
    emit_sortOrderChanged(idxTreeSortOrder2Str(i_sortOrder));
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionBranchExpandTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionBranchExpandTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        expandRecursive(m_modelIdxSelectedOnMousePressEvent);
        for (int idxClm = 0; idxClm < m_pModel->columnCount(); idxClm++) {
            resizeColumnToContents(idxClm);
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionBranchCollapseTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionBranchCollapseTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        collapseRecursive(m_modelIdxSelectedOnMousePressEvent);
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionBranchCreateNewBranchTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionBranchCreateNewBranchTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + m_pModel->modelIdx2Str(m_modelIdxSelectedOnMousePressEvent) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMousePressEvent.internalPointer());
        if ((idxTree() != nullptr) && (pTreeEntry != nullptr)) {
            if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
                CIdxTreeLocker idxTreeLocker(idxTree());
                QString strName = "New Branch";
                QString strUniqueName = strName;
                int iCopies = 1;
                QString strEntryTypeSymbol =
                    CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
                while (pTreeEntry->indexOf(strEntryTypeSymbol, strUniqueName) >= 0) {
                    strUniqueName = strName + QString::number(++iCopies);
                }
                strName = strUniqueName;
                #pragma message(__TODO__ "Query orig tree")
                CIdxTreeEntry* pBranchNew = idxTree()->createBranch(strName);
                idxTree()->add(pBranchNew, pTreeEntry);
            }
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionBranchCreateNewLeaveTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Checked: " + bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionBranchCreateNewLeaveTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + m_pModel->modelIdx2Str(m_modelIdxSelectedOnMousePressEvent) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMousePressEvent.internalPointer());
        if ((idxTree() != nullptr) && (pTreeEntry != nullptr)) {
            if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
                CIdxTreeLocker idxTreeLocker(idxTree());
                QString strName = "New Leave";
                QString strUniqueName = strName;
                int iCopies = 1;
                QString strEntryTypeSymbol =
                    CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Leave, EEnumEntryAliasStrSymbol);
                while (pTreeEntry->indexOf(strEntryTypeSymbol, strUniqueName) >= 0) {
                    strUniqueName = strName + QString::number(++iCopies);
                }
                strName = strUniqueName;
                #pragma message(__TODO__ "Query orig tree")
                CIdxTreeEntry* pLeaveNew = idxTree()->createLeave(strName);
                idxTree()->add(pLeaveNew, pTreeEntry);
            }
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionBranchDeleteTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionBranchDeleteTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + m_pModel->modelIdx2Str(m_modelIdxSelectedOnMousePressEvent) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMousePressEvent.internalPointer());
        if ((idxTree() != nullptr) && (pTreeEntry != nullptr)) {
            if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
                CIdxTreeLocker idxTreeLocker(idxTree());
                #pragma message(__TODO__ "Query orig tree")
                delete pTreeEntry;
                pTreeEntry = nullptr;
            }
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionBranchCutTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionBranchCutTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        m_modelIdxSelectedForPaste = m_modelIdxSelectedOnMousePressEvent;
        m_pasteMode = EPasteMode::Cut;
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + m_pModel->modelIdx2Str(m_modelIdxSelectedForPaste) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionBranchCopyTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionBranchCopyTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        m_modelIdxSelectedForPaste = m_modelIdxSelectedOnMousePressEvent;
        m_pasteMode = EPasteMode::Copy;
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + m_pModel->modelIdx2Str(m_modelIdxSelectedForPaste) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionBranchPasteTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionBranchPasteTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid() && m_modelIdxSelectedForPaste.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSrc {" + m_pModel->modelIdx2Str(m_modelIdxSelectedForPaste) + "}" +
                ", ModelIdxTrg {" + m_pModel->modelIdx2Str(m_modelIdxSelectedOnMousePressEvent) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }
        CIdxTreeEntry* pTreeEntrySrc = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedForPaste.internalPointer());
        CIdxTreeEntry* pTreeEntryTrg = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMousePressEvent.internalPointer());
        CIdxTreeEntry* pBranchTrg = nullptr;
        if (!pTreeEntryTrg->isRoot() && !pTreeEntryTrg->isBranch()) {
            pBranchTrg = pTreeEntryTrg->parentBranch();
        }
        else {
            pBranchTrg = pTreeEntryTrg;
        }
        if (pBranchTrg != nullptr) {
            CIdxTreeLocker idxTreeLocker(idxTree());
            if (m_pasteMode == EPasteMode::Copy) {
                idxTree()->copy(pTreeEntrySrc, pBranchTrg);
            }
            else if (m_pasteMode == EPasteMode::Cut) {
                #pragma message(__TODO__ "Query orig tree")
                idxTree()->move(pTreeEntrySrc, pBranchTrg);
                m_modelIdxSelectedForPaste = QModelIndex();
                m_pasteMode = EPasteMode::Undefined;
            }
        }
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionLeaveDeleteTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionLeaveDeleteTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + m_pModel->modelIdx2Str(m_modelIdxSelectedOnMousePressEvent) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMousePressEvent.internalPointer());
        if ((idxTree() != nullptr) && (pTreeEntry != nullptr)) {
            if (pTreeEntry->isLeave()) {
                #pragma message(__TODO__ "Query orig tree")
                CIdxTreeLocker idxTreeLocker(idxTree());
                delete pTreeEntry;
                pTreeEntry = nullptr;
            }
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionLeaveCutTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionLeaveCutTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        m_modelIdxSelectedForPaste = m_modelIdxSelectedOnMousePressEvent;
        m_pasteMode = EPasteMode::Cut;
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + m_pModel->modelIdx2Str(m_modelIdxSelectedForPaste) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionLeaveCopyTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionLeaveCopyTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        m_modelIdxSelectedForPaste = m_modelIdxSelectedOnMousePressEvent;
        m_pasteMode = EPasteMode::Copy;
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + m_pModel->modelIdx2Str(m_modelIdxSelectedForPaste) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }
    }
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::onActionLeavePasteTriggered( bool i_bChecked )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onActionLeavePasteTriggered",
        /* strMethodInArgs    */ strMthInArgs );

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSrc {" + m_pModel->modelIdx2Str(m_modelIdxSelectedForPaste) + "}" +
                ", ModelIdxTrg {" + m_pModel->modelIdx2Str(m_modelIdxSelectedOnMousePressEvent) + "}";
            mthTracer.trace(strMthInArgs, ELogDetailLevel::Debug);
        }

        CIdxTreeEntry* pTreeEntrySrc = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedForPaste.internalPointer());
        CIdxTreeEntry* pTreeEntryTrg = static_cast<CIdxTreeEntry*>(m_modelIdxSelectedOnMousePressEvent.internalPointer());
        CIdxTreeEntry* pBranchTrg = nullptr;
        if (!pTreeEntryTrg->isRoot() && !pTreeEntryTrg->isBranch()) {
            pBranchTrg = pTreeEntryTrg->parentBranch();
        }
        else {
            pBranchTrg = pTreeEntryTrg;
        }
        if (pBranchTrg != nullptr) {
            CIdxTreeLocker idxTreeLocker(idxTree());
            if (m_pasteMode == EPasteMode::Copy) {
                idxTree()->copy(pTreeEntrySrc, pBranchTrg);
            }
            else if (m_pasteMode == EPasteMode::Cut) {
                #pragma message(__TODO__ "Query orig tree")
                idxTree()->move(pTreeEntrySrc, pBranchTrg);
                m_modelIdxSelectedForPaste = QModelIndex();
                m_pasteMode = EPasteMode::Undefined;
            }
        }
    }
}

/*==============================================================================
protected: // to trace emitting signals for debugging purposes
==============================================================================*/

//------------------------------------------------------------------------------
void CTreeViewIdxTree::emit_sortOrderChanged(const QString& i_strSortOrder)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_strSortOrder;
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "emit_sortOrderChanged",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    emit sortOrderChanged(i_strSortOrder);
}

//------------------------------------------------------------------------------
void CTreeViewIdxTree::emit_sortOrderChanged(EIdxTreeSortOrder i_sortOrder)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = idxTreeSortOrder2Str(i_sortOrder);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "emit_sortOrderChanged",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    emit sortOrderChanged(i_sortOrder);
}
