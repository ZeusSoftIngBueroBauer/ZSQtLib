/*******************************************************************************

Copyright 2004 - 2022 by ZeusSoft, Ing. Buero Bauer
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

#include "ZSDraw/Widgets/TreeView/ZSDrawGraphObjsTreeView.h"
#include "ZSDraw/Widgets/TreeView/ZSDrawGraphObjsTreeModel.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSDraw/Widgets/GraphObjFormat/ZSDrawDlgFormatGraphObjs.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjSelectionPoint.h"
#include "ZSSysGUI/ZSSysGUIAux.h"
#include "ZSSysGUI/ZSSysErrDlg.h"
#include "ZSSysGUI/ZSSysIdxTreeModelEntry.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysRefCountGuard.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtCore/qglobal.h>
#include <QtGui/qevent.h>
#include <QtGui/qdrag.h>

#if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
#include <QtGui/qlineedit.h>
#include <QtGui/qmenu.h>
#include <QtGui/qmessagebox.h>
#else
#include <QtWidgets/qlineedit.h>
#include <QtWidgets/qmenu.h>
#include <QtWidgets/qmessagebox.h>
#endif

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;
using namespace ZS::Draw;


/*******************************************************************************
class CDelegateGraphObjsTreeView : public QStyledItemDelegate
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Constructs the item delegate used to edit the name column of
           graphical objects in CTreeViewGraphObjs.

    @param i_pObjParent [in]
        Parent object (may be nullptr). If given, its object name is used as
        the object name for this delegate and for building the trace admin
        object's path, otherwise "Drawing" is used.
*/
CDelegateGraphObjsTreeView::CDelegateGraphObjsTreeView(QObject* i_pObjParent) :
//------------------------------------------------------------------------------
    QStyledItemDelegate(i_pObjParent)
{
    setObjectName(QString(i_pObjParent == nullptr ? "Drawing" : i_pObjParent->objectName()));

    m_pTrcAdminObj = CTrcServer::GetTraceAdminObj(
        NameSpace() + "::Widgets::TreeView", ClassName(), objectName());

    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pObjParent == nullptr ? "nullptr" : i_pObjParent->objectName());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "ctor",
        /* strMthInArgs */ strMthInArgs);
}

//------------------------------------------------------------------------------
/*! @brief Destroys the delegate and releases the trace admin object. */
CDelegateGraphObjsTreeView::~CDelegateGraphObjsTreeView()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "ctor",
        /* strMthInArgs */ "");

    mthTracer.onAdminObjAboutToBeReleased();
    CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObj);
    m_pTrcAdminObj = nullptr;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns the line edit widget currently used to edit the name
           column of a graphical object.

    @return Pointer to the current name column editor or nullptr if no name
            is currently being edited.
*/
QLineEdit* CDelegateGraphObjsTreeView::nameColumnEditor()
//------------------------------------------------------------------------------
{
    return m_pEdtName;
}

/*==============================================================================
public: // overridables of base class QStyledItemDelegate
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Creates the editor widget for the given model index.

    For the name column a QLineEdit is created (via the base class) and
    stored in m_pEdtName so it can be accessed via nameColumnEditor(). The
    destroyed() signal of the line edit is connected (once) to
    onEdtNameDestroyed() so that m_pEdtName is reset once the editor is
    destroyed. For all other columns the base class implementation is used
    unchanged.

    @param i_pWdgtParent [in]
        Parent widget the editor is created for.
    @param i_option [in]
        Style options used to create the editor.
    @param i_modelIdx [in]
        Model index the editor is created for.

    @return Pointer to the newly created editor widget.
*/
QWidget* CDelegateGraphObjsTreeView::createEditor(
    QWidget* i_pWdgtParent,
    const QStyleOptionViewItem& i_option,
    const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CModelIdxTree::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createEditor",
        /* strMthInArgs */ strMthInArgs);

    QWidget* pWdgtEditor = nullptr;
    CDelegateGraphObjsTreeView* pVThis = const_cast<CDelegateGraphObjsTreeView*>(this);
    if (i_modelIdx.column() == CModelIdxTree::EColumnTreeEntryName) {
        pWdgtEditor = QStyledItemDelegate::createEditor(i_pWdgtParent, i_option, i_modelIdx);
        //pWdgtEditor = new CLineEditIdxTreeClmName(m_pTrcMthFile, m_mthTrcDetailLevel, i_pWdgtParent);
        pVThis->m_pEdtName = dynamic_cast<QLineEdit*>(pWdgtEditor);
        if (!m_bEdtNameDestroyedSignalConnected && pVThis->m_pEdtName != nullptr) {
            //pVThis->m_pEdtName->installEventFilter(pVThis);
            QObject::connect(
                m_pEdtName, &QLineEdit::destroyed,
                this, &CDelegateGraphObjsTreeView::onEdtNameDestroyed);
            pVThis->m_bEdtNameDestroyedSignalConnected = true;
        }
    }
    else {
        pWdgtEditor = QStyledItemDelegate::createEditor(i_pWdgtParent, i_option, i_modelIdx);
    }
    return pWdgtEditor;
}

//------------------------------------------------------------------------------
/*! @brief Sets the editor's data from the model for the given model index.

    Delegates to the base class implementation.

    @param i_pWdgtEditor [in]
        Editor widget whose data is to be set.
    @param i_modelIdx [in]
        Model index the editor's data is taken from.
*/
void CDelegateGraphObjsTreeView::setEditorData(
    QWidget* i_pWdgtEditor, const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CModelIdxTree::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "setEditorData",
        /* strMthInArgs */ strMthInArgs);

    return QStyledItemDelegate::setEditorData(i_pWdgtEditor, i_modelIdx);
}

//------------------------------------------------------------------------------
/*! @brief Applies the data entered in the editor to the model.

    For the name column the entered text is validated via the model's
    canSetData() method. If validation fails an error dialog is shown,
    otherwise the new name is applied to the model via setData().

    @param i_pWdgtEditor [in]
        Editor widget the data is taken from.
    @param i_pModel [in]
        Model the data is applied to. Must not be nullptr.
    @param i_modelIdx [in]
        Model index the data is applied to.
*/
void CDelegateGraphObjsTreeView::setModelData(
    QWidget* i_pWdgtEditor,
    QAbstractItemModel* i_pModel,
    const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Model: " + QString(i_pModel == nullptr ? "nullptr" : i_pModel->objectName()) +
            ", ModelIdx {" + CModelIdxTree::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "setModelData",
        /* strMthInArgs */ strMthInArgs);

    if (i_pModel == nullptr) {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, "i_pModel == nullptr");
    }
    if (i_modelIdx.column() == CModelIdxTree::EColumnTreeEntryName) {
        CDelegateGraphObjsTreeView* pVThis = const_cast<CDelegateGraphObjsTreeView*>(this);
        pVThis->m_pEdtName = dynamic_cast<QLineEdit*>(i_pWdgtEditor);
        if (pVThis->m_pEdtName != nullptr) {
            QString strName = pVThis->m_pEdtName->text();
            CModelIdxTree* pModelIdxTree = dynamic_cast<CModelIdxTree*>(i_pModel);
            SErrResultInfo errResultInfo = pModelIdxTree->canSetData(i_modelIdx, strName, Qt::EditRole);
            if (errResultInfo.isErrorResult()) {
                CDlgErr* pDlgErr = new CDlgErr("Error");
                pDlgErr->setErrResultInfo(errResultInfo);
                pDlgErr->show();
            }
            else {
                pModelIdxTree->setData(i_modelIdx, strName, Qt::EditRole);
            }
        }
    }
}

//------------------------------------------------------------------------------
/*! @brief Updates the editor widget's geometry.

    Delegates to the base class implementation.

    @param i_pWdgtEditor [in]
        Editor widget whose geometry is to be updated.
    @param i_option [in]
        Style options used to compute the editor's geometry.
    @param i_modelIdx [in]
        Model index the editor belongs to.
*/
void CDelegateGraphObjsTreeView::updateEditorGeometry(
    QWidget* i_pWdgtEditor,
    const QStyleOptionViewItem& i_option,
    const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CModelIdxTree::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateEditorGeometry",
        /* strMthInArgs */ strMthInArgs);

    return QStyledItemDelegate::updateEditorGeometry(i_pWdgtEditor, i_option, i_modelIdx);
}

/*==============================================================================
protected: // slots
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the name column editor widget has been destroyed.

    Resets m_pEdtName to nullptr and the connected flag so that a new
    connection is established the next time an editor is created.

    @param i_pWdgtEditor [in]
        Editor object that has been destroyed (unused).
*/
void CDelegateGraphObjsTreeView::onEdtNameDestroyed(QObject* /*i_pWdgtEditor*/)
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onEdtNameDestroyed",
        /* strMthInArgs */ "");

    m_bEdtNameDestroyedSignalConnected = false;
    m_pEdtName = nullptr;
}


/*******************************************************************************
class CTreeViewGraphObjs : public QTreeView
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Constructs the tree view showing the graphical objects of the
           given drawing scene.

    Sets up the index tree model (CModelIdxTreeGraphObjs), hides all columns
    except the name column, builds the context menu with actions to expand,
    collapse and delete graphical objects, and connects to the tree view's own
    collapsed()/expanded() signals as well as to the drawing scene's
    selectionChanged() signal to keep selection states synchronized.

    @param i_pDrawingScene [in]
        Drawing scene whose graphical objects are shown in the tree view.
    @param i_pWdgtParent [in]
        Parent widget (may be nullptr).
*/
CTreeViewGraphObjs::CTreeViewGraphObjs(
    CDrawingScene* i_pDrawingScene, QWidget* i_pWdgtParent) :
//------------------------------------------------------------------------------
    QTreeView(i_pWdgtParent),
    m_pDrawingScene(i_pDrawingScene)
{
    setObjectName(QString(i_pDrawingScene == nullptr ? "Drawing" : i_pDrawingScene->objectName()));

    m_pTrcAdminObj = CTrcServer::GetTraceAdminObj(
        NameSpace() + "::Widgets::TreeView", ClassName(), objectName());
    m_pTrcAdminObjEvent = CTrcServer::GetTraceAdminObj(
        NameSpace() + "::Widgets::TreeView", ClassName() + "::Event", objectName());

    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString(i_pDrawingScene == nullptr ? "nullptr" : i_pDrawingScene->objectName());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "ctor",
        /* strMethodInArgs    */ strMthInArgs);

    m_pModelIdxTreeGraphObjs = new CModelIdxTreeGraphObjs(m_pDrawingScene);
    setModel(m_pModelIdxTreeGraphObjs);

    //m_pDelegate = new CDelegateGraphObjsTreeView(this);

    //setItemDelegate(m_pDelegate);

    //setSelectionBehavior(QAbstractItemView::SelectItems);
    //setSelectionMode(QAbstractItemView::SingleSelection);
    //setAlternatingRowColors(true);
    setAllColumnsShowFocus(true);

    for (int idxClm = 0; idxClm < CModelIdxTreeGraphObjs::EColumnCount; ++idxClm) {
        if (idxClm != CModelIdxTreeGraphObjs::EColumnTreeEntryName) {
            hideColumn(idxClm);
        }
    }

    // Context Popup Menu of Branches
    //-------------------------------

    m_pMenuGraphObjContext = new QMenu("Object", this);

    m_pActionGraphObjTitle = new QAction("Object:", this);

    QFont fntActionTitle = m_pActionGraphObjTitle->font();
    fntActionTitle.setBold(true);
    m_pActionGraphObjTitle->setFont(fntActionTitle);
    m_pMenuGraphObjContext->addAction(m_pActionGraphObjTitle);

    m_pMenuGraphObjContext->addSeparator();

    QPixmap pxmExpandAll(":/ZS/TreeView/TreeViewExpandAll.png");
    //pxmExpandAll = pxmExpandAll.scaled(16,16);
    m_pActionGraphObjExpand = new QAction(pxmExpandAll, "Expand", this);
    m_pMenuGraphObjContext->addAction(m_pActionGraphObjExpand);

    QObject::connect(
        m_pActionGraphObjExpand, &QAction::triggered,
        this, &CTreeViewGraphObjs::onActionGraphObjExpandTriggered);

    QPixmap pxmCollapseAll(":/ZS/TreeView/TreeViewCollapseAll.png");
    m_pActionGraphObjCollapse = new QAction(pxmCollapseAll, "Collapse", this);
    m_pMenuGraphObjContext->addAction(m_pActionGraphObjCollapse);

    QObject::connect(
        m_pActionGraphObjCollapse, &QAction::triggered,
        this, &CTreeViewGraphObjs::onActionGraphObjCollapseTriggered);

    m_pMenuGraphObjContext->addSeparator();

    m_pActionGraphObjDelete = new QAction("Delete", this);
    m_pMenuGraphObjContext->addAction(m_pActionGraphObjDelete);

    QObject::connect(
        m_pActionGraphObjDelete, &QAction::triggered,
        this, &CTreeViewGraphObjs::onActionGraphObjDeleteTriggered);

    m_pMenuGraphObjContext->addSeparator();

    // Connect to signals of the tree view
    //------------------------------------

    QObject::connect(
        this, &CTreeViewGraphObjs::collapsed,
        this, &CTreeViewGraphObjs::onCollapsed);
    QObject::connect(
        this, &CTreeViewGraphObjs::expanded,
        this, &CTreeViewGraphObjs::onExpanded);
    //QObject::connect(
    //    selectionModel(), currentChanged,
    //    this, &CTreeViewGraphObjs::onCurrentChanged );

    // Connect to signals of the drawing scene
    //----------------------------------------

    QObject::connect(
        m_pDrawingScene, &CDrawingScene::selectionChanged,
        this, &CTreeViewGraphObjs::onDrawingSceneSelectionChanged);
}

//------------------------------------------------------------------------------
/*! @brief Destroys the tree view.

    Disconnects from the drawing scene's selectionChanged() signal, deletes
    the index tree model and releases the trace admin objects.
*/
CTreeViewGraphObjs::~CTreeViewGraphObjs()
//------------------------------------------------------------------------------
{
    QString strMthInArgs;

    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "dtor",
        /* strMthInArgs */ strMthInArgs);

    mthTracer.onAdminObjAboutToBeReleased();

    QObject::disconnect(
        m_pDrawingScene, &CDrawingScene::selectionChanged,
        this, &CTreeViewGraphObjs::onDrawingSceneSelectionChanged);

    try {
        delete m_pModelIdxTreeGraphObjs;
    }
    catch (...) {
    }
    m_pModelIdxTreeGraphObjs = nullptr;

    CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObj);
    m_pTrcAdminObj = nullptr;
    CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObjEvent);
    m_pTrcAdminObjEvent = nullptr;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Sets the sort order of the tree view's index tree model.

    Before changing the sort order the currently expanded branches are
    recorded (taking into account that all parent branches must also be
    expanded) so that, after the model has been re-sorted (which collapses
    all nodes), the previously expanded branches can be expanded again.

    @param i_sortOrder [in]
        New sort order to be applied to the model.

    @throws CException
        If i_sortOrder is out of the valid range of EIdxTreeSortOrder.
*/
void CTreeViewGraphObjs::setSortOrder(EIdxTreeSortOrder i_sortOrder)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "SortOrder: " + idxTreeSortOrder2Str(i_sortOrder);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "setSortOrder",
        /* strMthInArgs */ strMthInArgs);

    if (static_cast<int>(i_sortOrder) < 0 || i_sortOrder >= EIdxTreeSortOrder::Count) {
        QString strAddErrInfo = "SortOrder: " + idxTreeSortOrder2Str(i_sortOrder);
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, strAddErrInfo);
    }

    CModelIdxTreeGraphObjs* pModel = dynamic_cast<CModelIdxTreeGraphObjs*>(model());

    // On changing the sort order the model will be changed.
    // The childs of the branches will be removed and inserted again
    // wherupon the tree view nodes will be collapsed.
    // After sorting the model formerly expanded tree nodes may be collapsed.
    // This is not what I want. To restore the tree view concerning the
    // expanded states of the nodes the exanded state of the model nodes
    // is saved. After the model has been sorted the expanded states are recalled.

    QMap<QString, CModelIdxTreeEntry*> mappTreeEntries = pModel->treeEntriesMap();
    QStringList strlstKeysOfExpandedModelEntries;
    CModelIdxTreeEntry* pModelBranch;

    for (auto pModelTreeEntry : mappTreeEntries) {
        if (pModelTreeEntry->isRoot() || pModelTreeEntry->isBranch()) {
            pModelBranch = pModelTreeEntry;
            if (pModelBranch->isExpanded() && pModel->areAllParentBranchesExpanded(pModelBranch)) {
                strlstKeysOfExpandedModelEntries << pModelTreeEntry->keyInTree();
            }
        }
    }
    pModel->setSortOrder(i_sortOrder);

    QModelIndex modelIdx;
    for (auto strKey : strlstKeysOfExpandedModelEntries) {
        modelIdx = pModel->index(strKey, 0);
        expand(modelIdx);
    }
}

//------------------------------------------------------------------------------
/*! @brief Returns the current sort order of the tree view's index tree model.

    @return Current sort order.
*/
EIdxTreeSortOrder CTreeViewGraphObjs::sortOrder() const
//------------------------------------------------------------------------------
{
    CModelIdxTree* pModel = dynamic_cast<CModelIdxTree*>(model());
    return pModel->sortOrder();
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Sets whether delete requests triggered by the user (context menu
           action or Delete key) are executed without a confirmation dialog.

    @param i_bExecuteSilently [in]
        If true, delete requests are executed without showing a confirmation
        dialog beforehand.
*/
void CTreeViewGraphObjs::setSilentlyExecuteDeleteRequests(bool i_bExecuteSilently)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ExecuteSilently: " + bool2Str(i_bExecuteSilently);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "setSilentlyExecuteDeleteRequests",
        /* strMthInArgs */ strMthInArgs);
    m_bSilentlyExecuteDeleteRequests = i_bExecuteSilently;
}

/*==============================================================================
public: // overridable slots of base class QTreeView
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Expands all branches of the tree view.

    Calls the base class implementation and additionally expands all
    branches recursively starting at the root, since the base class
    implementation alone does not reliably expand all nested branches.
*/
void CTreeViewGraphObjs::expandAll()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "expandAll",
        /* strMthInArgs */ "");
    QTreeView::expandAll();
    QModelIndex modelIdxRoot = model()->index(0, 0, QModelIndex());
    //expand(modelIdxRoot);
    expandRecursive(modelIdxRoot);
}

//------------------------------------------------------------------------------
/*! @brief Collapses all branches of the tree view.

    Calls the base class implementation and additionally collapses all
    branches recursively starting at the root.
*/
void CTreeViewGraphObjs::collapseAll()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "collapseAll",
        /* strMthInArgs */ "");
    QTreeView::collapseAll();
    QModelIndex modelIdxRoot = model()->index(0, 0, QModelIndex());
    collapseRecursive(modelIdxRoot);
}

/*==============================================================================
public: // overridables
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Recursively expands the given model index and all of its branch
           descendants.

    @param i_modelIdx [in]
        Model index of the root or branch to be expanded recursively.
*/
void CTreeViewGraphObjs::expandRecursive(const QModelIndex& i_modelIdx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CModelIdxTree::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "expandRecursive",
        /* strMthInArgs */ strMthInArgs);

    CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    if (pModelTreeEntry != nullptr) {
        if (pModelTreeEntry->isRoot() || pModelTreeEntry->isBranch()) {
            expand(i_modelIdx);
            CModelIdxTreeEntry* pModelBranch = pModelTreeEntry;
            CModelIdxTreeEntry* pModelTreeEntryChild;
            QModelIndex modelIdxChild;
            for (int idxEntry = 0; idxEntry < pModelBranch->count(); ++idxEntry) {
                pModelTreeEntryChild = pModelBranch->at(idxEntry);
                if (pModelTreeEntryChild->isRoot() || pModelTreeEntryChild->isBranch()) {
                    modelIdxChild = model()->index(idxEntry, 0, i_modelIdx);
                    expandRecursive(modelIdxChild);
                }
            }
        }
    }
}

//------------------------------------------------------------------------------
/*! @brief Recursively collapses the given model index and all of its branch
           descendants.

    @param i_modelIdx [in]
        Model index of the root or branch to be collapsed recursively.
*/
void CTreeViewGraphObjs::collapseRecursive(const QModelIndex& i_modelIdx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CModelIdxTree::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "collapseRecursive",
        /* strMthInArgs */ strMthInArgs);

    CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    if (pModelTreeEntry != nullptr) {
        if (pModelTreeEntry->isRoot() || pModelTreeEntry->isBranch()) {
            CModelIdxTreeEntry* pModelBranch = pModelTreeEntry;
            QModelIndex modelIdx;
            for (int idxEntry = 0; idxEntry < pModelBranch->count(); ++idxEntry) {
                pModelTreeEntry = pModelBranch->at(idxEntry);
                if (pModelTreeEntry->isRoot() || pModelTreeEntry->isBranch()) {
                    modelIdx = model()->index(idxEntry, 0, i_modelIdx);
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
/*! @brief Expands the given model index.

    In addition to calling the base class implementation, onExpanded() is
    invoked explicitly for the given index. This is a workaround because,
    when calling expandAll(), the expanded() signal is not emitted for all
    nodes of the tree view; invoking onExpanded() here ensures the "expanded"
    state of the corresponding model tree node is stored correctly so that it
    can be restored after the sort order of the model has been changed.

    @param i_modelIdx [in]
        Model index to be expanded.
*/
void CTreeViewGraphObjs::expand(const QModelIndex& i_modelIdx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CModelIdxTree::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "expand",
        /* strMthInArgs */ strMthInArgs);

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
/*! @brief Collapses the given model index.

    In addition to calling the base class implementation, onCollapsed() is
    invoked explicitly for the given index. This is a workaround because,
    when calling collapseAll(), the collapsed() signal is not emitted for
    all nodes of the tree view; invoking onCollapsed() here ensures the
    "expanded" state of the corresponding model tree node is stored correctly
    so that it can be restored after the sort order of the model has been
    changed.

    @param i_modelIdx [in]
        Model index to be collapsed.
*/
void CTreeViewGraphObjs::collapse(const QModelIndex& i_modelIdx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CModelIdxTree::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "collapse",
        /* strMthInArgs */ strMthInArgs);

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
/*! @brief Slot invoked when a branch of the tree view has been collapsed.

    Marks the corresponding model tree entry as not expanded via
    CModelIdxTree::setIsExpanded(), so that the expanded/collapsed state of
    the model can be restored after re-sorting the tree view.

    @param i_modelIdx [in]
        Model index of the branch that has been collapsed.
*/
void CTreeViewGraphObjs::onCollapsed(const QModelIndex& i_modelIdx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CModelIdxTree::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCollapsed",
        /* strMthInArgs */ strMthInArgs);

    if (i_modelIdx.isValid()) {
        CModelIdxTree* pModelIdxTree = dynamic_cast<CModelIdxTree*>(model());
        CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
        if (pModelTreeEntry->isRoot() || pModelTreeEntry->isBranch()) {
            CModelIdxTreeEntry* pModelBranch = pModelTreeEntry;
            pModelIdxTree->setIsExpanded(pModelBranch, false);
        }
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked when a branch of the tree view has been expanded.

    Marks the corresponding model tree entry as expanded via
    CModelIdxTree::setIsExpanded(), so that the expanded/collapsed state of
    the model can be restored after re-sorting the tree view.

    @param i_modelIdx [in]
        Model index of the branch that has been expanded.
*/
void CTreeViewGraphObjs::onExpanded(const QModelIndex& i_modelIdx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CModelIdxTree::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onExpanded",
        /* strMthInArgs */ strMthInArgs);

    if (i_modelIdx.isValid()) {
#if QT_VERSION >= 0x040000 && QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
        //resizeColumnToContents(i_modelIdx.column());
#elif QT_VERSION >= QT_VERSION_CHECK(5, 0, 0) && QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        // Cannot invoke resizeColumnToContents as this leads to an exception.
#endif

        CModelIdxTree* pModelIdxTree = dynamic_cast<CModelIdxTree*>(model());
        CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
        if (pModelTreeEntry->isRoot() || pModelTreeEntry->isBranch()) {
            CModelIdxTreeEntry* pModelBranch = pModelTreeEntry;
            pModelIdxTree->setIsExpanded(pModelBranch, true);
        }
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief This slot method is called if the selection state of graphic items
           is changed on the drawing scene.

    The method selects the corresponding item in the tree view and set the
    focus on this item.

    To avoid that selecting the tree view item again triggers selection of
    graphic items on the scene, a reference counter guard is used.
*/
void CTreeViewGraphObjs::onDrawingSceneSelectionChanged()
//------------------------------------------------------------------------------
{
    if (m_iSelectionChangedBlockedCounter > 0) {
        return;
    }

    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        QList<QGraphicsItem*> arpSelectedItems = m_pDrawingScene->selectedItems();
        strMthInArgs = "SelectedItems [" + QString::number(arpSelectedItems.size()) + "]";
        if (arpSelectedItems.size() > 0) {
            strMthInArgs += "(";
            for (auto& pGraphicsItem : arpSelectedItems) {
                CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pGraphicsItem);
                if (!strMthInArgs.endsWith("(")) strMthInArgs += ", ";
                strMthInArgs += pGraphObj->path();
            }
            strMthInArgs += ")";
        }
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onDrawingSceneSelectionChanged",
        /* strAddInfo   */ strMthInArgs);

    CRefCountGuard refCountGuardSelectionChanged(&m_iSelectionChangedBlockedCounter);

    QGraphicsItem* pGraphicsItemDeselected = nullptr;
    CGraphObj* pGraphObjDeselected = nullptr;
    QItemSelectionModel* pSelModel = selectionModel();
    QModelIndex modelIdxSelected = pSelModel->currentIndex();
    if (modelIdxSelected.isValid()) {
        CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(modelIdxSelected.internalPointer());
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + CModelIdxTree::modelIdx2Str(modelIdxSelected) + "}";
            mthTracer.trace(strMthInArgs);
        }
        if (pModelTreeEntry != nullptr) {
            CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pModelTreeEntry->getIdxTreeEntry());
            if (pGraphObj != nullptr && !pGraphObj->isRoot()) {
                if (!pGraphObj->isSelectionPoint() && !pGraphObj->isLabel()) {
                    pGraphObjDeselected = pGraphObj;
                    pGraphicsItemDeselected = dynamic_cast<QGraphicsItem*>(pGraphObjDeselected);
                }
            }
        }
    }
    if (pGraphObjDeselected != nullptr) {
        pGraphObjDeselected->setIsHighlighted(false);
    }

    QGraphicsItem* pGraphicsItemSelected = nullptr;
    CGraphObj* pGraphObjSelected = nullptr;
    QList<QGraphicsItem*> arpSelectedItems = m_pDrawingScene->selectedItems();
    if (arpSelectedItems.size() > 0) {
        pGraphicsItemSelected = arpSelectedItems.last();
        pGraphObjSelected = dynamic_cast<CGraphObj*>(pGraphicsItemSelected);
    }

    if (pGraphObjSelected != nullptr) {
        QModelIndex modelIdx =
            dynamic_cast<CModelIdxTreeGraphObjs*>(model())->index(pGraphObjSelected->keyInTree(), 0);
        if (modelIdx.isValid()) {
            setCurrentIndex(modelIdx);
            scrollTo(modelIdx);
            pGraphObjSelected->setIsHighlighted(true);
        }
    }
}

/*==============================================================================
protected: // overridables of base class QObject
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Overridden event handler of the base class QObject, used only for
           tracing purposes.

    @param i_pEv [in]
        Event to be processed.

    @return Result of the base class implementation.
*/
bool CTreeViewGraphObjs::event(QEvent* i_pEv)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjEvent, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Event {" + qEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjEvent,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "event",
        /* strMthInArgs */ strMthInArgs);

    return QTreeView::event(i_pEv);
}

/*==============================================================================
protected: // overridables of base class QTreeView
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Handles key press events of the tree view.

    Handles the Delete key to delete the currently selected graphical object
    (showing a confirmation dialog unless silent deletion is enabled via
    setSilentlyExecuteDeleteRequests()). Selection points and labels cannot
    be deleted directly by the user. The F2 (rename) and Escape keys are
    explicitly passed on to the base class / handled elsewhere. All other
    keys are forwarded to the base class implementation.

    @param i_pEv [in]
        Key event to be processed.
*/
void CTreeViewGraphObjs::keyPressEvent(QKeyEvent* i_pEv)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Event {" + qKeyEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "keyPressEvent",
        /* strMthInArgs */ strMthInArgs);

    bool bEventHandled = false;

    QItemSelectionModel* pSelModel = selectionModel();
    QModelIndex modelIdxSelected = pSelModel->currentIndex();
    if (modelIdxSelected.isValid()) {
        CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(modelIdxSelected.internalPointer());
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + CModelIdxTree::modelIdx2Str(modelIdxSelected) + "}";
            mthTracer.trace(strMthInArgs);
        }

        if (pModelTreeEntry != nullptr) {
            switch (i_pEv->key()) {
            case Qt::Key_F2: { // Rename
                // Handled by delegate.
                break;
            }
            case Qt::Key_Escape: { // Undo selection
                // Not handled by TreeView but BranchContentView.
                break;
            }
            case Qt::Key_Delete: {
                CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pModelTreeEntry->getIdxTreeEntry());
                if (pGraphObj != nullptr && !pGraphObj->isRoot()) {
                    // Selection points and labels cannot be deleted by the user
                    // but will be implicitly deleted if the item is deselected.
                    if (!pGraphObj->isSelectionPoint() && !pGraphObj->isLabel()) {
                        int iRet = QMessageBox::Yes;
                        if (!m_bSilentlyExecuteDeleteRequests) {
                            QString strMsg = "Do you really want to delete \"" + pModelTreeEntry->keyInTree() + "\"?";
                            iRet = QMessageBox::question(
                                /* pWdgtParent     */ this,
                                /* strTitle        */ ZS::System::GUI::getMainWindowTitle(),
                                /* strText         */ strMsg,
                                /* standardButtons */ QMessageBox::Yes | QMessageBox::No,
                                /* defaultButton   */ QMessageBox::No);
                        }
                        if (iRet == QMessageBox::Yes) {
                            delete pGraphObj;
                            pGraphObj = nullptr;
                            pModelTreeEntry = nullptr;
                        }
                    }
                }
                bEventHandled = true;
                break;
            }
            default: {
                break;
            }
            }
        }
    }
    if (!bEventHandled) {
        if (i_pEv->key() != Qt::Key_F2) {
            QTreeView::keyPressEvent(i_pEv);
        }
        else {
            QTreeView::keyPressEvent(i_pEv);
        }
    }
} // keyPressEvent

/*==============================================================================
protected: // overridables of base class QTreeView
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Handles mouse press events of the tree view.

    Stores the model index at the mouse press position in
    m_modelIdxSelectedOnMousePressEvent. On a right mouse button press on a
    graphical object (that is not the root, a selection point or a label),
    the context menu (m_pMenuGraphObjContext) is shown at the click position,
    with the title action updated to show the clicked object's name.

    @param i_pEv [in]
        Mouse event to be processed.
*/
void CTreeViewGraphObjs::mousePressEvent(QMouseEvent* i_pEv)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Event {" + qMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "mousePressEvent",
        /* strMthInArgs */ strMthInArgs);

    bool bEventHandled = false;

    m_modelIdxSelectedOnMousePressEvent = indexAt(i_pEv->pos());

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            QString strMthInArgs = "ModelIdxPressed {" + CModelIdxTree::modelIdx2Str(m_modelIdxSelectedOnMousePressEvent) + "}";
            mthTracer.trace(strMthInArgs);
        }
        CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(m_modelIdxSelectedOnMousePressEvent.internalPointer());
        if (pModelTreeEntry != nullptr) {
            CGraphObj* pGraphObjClicked = dynamic_cast<CGraphObj*>(pModelTreeEntry->getIdxTreeEntry());
            if (pGraphObjClicked != nullptr && !pGraphObjClicked->isRoot()) {
                QGraphicsItem* pGraphicsItemClicked = dynamic_cast<QGraphicsItem*>(pGraphObjClicked);
                CGraphObj* pGraphObj = pGraphObjClicked;
                QGraphicsItem* pGraphicsItem = pGraphicsItemClicked;

                // Ensure that only the clicked graphic item is selected taking into accout that selection points
                // and labels cannot be selected but instead select their parents (if not already selected).
                if (pGraphObjClicked->isSelectionPoint() || pGraphObjClicked->isLabel()) {
                    // Selection points and labels don't have graphics item as a parent.
                    // Instead we must use the parent graph object in the index tree.
                    //pGraphObj = dynamic_cast<CGraphObj*>(pGraphicsItem);
                }
                if (pGraphicsItem != nullptr) {
                    if (i_pEv->buttons() & Qt::LeftButton) {
                    }
                    else if (i_pEv->buttons() & Qt::RightButton) {
                        if (m_pMenuGraphObjContext != nullptr) {
                            m_pActionGraphObjTitle->setText("Object: " + pGraphObj->name());
                            m_pMenuGraphObjContext->popup(QWidget::mapToGlobal(i_pEv->pos()));
                        }
                        bEventHandled = true;
                    }
                }
            }
        }
    }
    if (!bEventHandled) {
        QTreeView::mousePressEvent(i_pEv);
    }
} // mousePressEvent

//------------------------------------------------------------------------------
/*! @brief Handles mouse release events of the tree view.

    Stores the model index at the mouse release position in
    m_modelIdxSelectedOnMouseReleaseEvent and forwards the event to the base
    class implementation.

    @param i_pEv [in]
        Mouse event to be processed.
*/
void CTreeViewGraphObjs::mouseReleaseEvent(QMouseEvent* i_pEv)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Event {" + qMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "mouseReleaseEvent",
        /* strMthInArgs */ strMthInArgs);

    bool bEventHandled = false;

    m_modelIdxSelectedOnMouseReleaseEvent = indexAt(i_pEv->pos());

    if (m_modelIdxSelectedOnMouseReleaseEvent.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            QString strMthInArgs = "ModelIdxReleased {" + CModelIdxTree::modelIdx2Str(m_modelIdxSelectedOnMouseReleaseEvent) + "}";
            mthTracer.trace(strMthInArgs);
        }
    }
    if (!bEventHandled) {
        QTreeView::mouseReleaseEvent(i_pEv);
    }
} // mouseReleaseEvent

//------------------------------------------------------------------------------
/*! @brief Handles mouse double click events of the tree view.

    On a right mouse button double click on a graphical object (that is not
    the root), the context menu (m_pMenuGraphObjContext) is shown at the
    click position, with the title action updated to show the clicked
    object's name.

    @param i_pEv [in]
        Mouse event to be processed.
*/
void CTreeViewGraphObjs::mouseDoubleClickEvent(QMouseEvent* i_pEv)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Event {" + qMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "mouseDoubleClickEvent",
        /* strMthInArgs */ strMthInArgs);

    bool bEventHandled = false;

    QModelIndex modelIdx = indexAt(i_pEv->pos());

    if (modelIdx.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            QString strMthInArgs = "ModelIdxClicked {" + CModelIdxTree::modelIdx2Str(modelIdx) + "}";
            mthTracer.trace(strMthInArgs);
        }
        CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(modelIdx.internalPointer());
        if (pModelTreeEntry != nullptr) {
            CGraphObj* pGraphObjClicked = dynamic_cast<CGraphObj*>(pModelTreeEntry->getIdxTreeEntry());
            if (pGraphObjClicked != nullptr && !pGraphObjClicked->isRoot()) {
                QGraphicsItem* pGraphicsItemClicked = dynamic_cast<QGraphicsItem*>(pGraphObjClicked);
                if (pGraphicsItemClicked != nullptr) {
                    if (i_pEv->buttons() & Qt::LeftButton) {
                    }
                    else if (i_pEv->buttons() & Qt::RightButton) {
                        if (m_pMenuGraphObjContext != nullptr) {
                            m_pActionGraphObjTitle->setText("Object: " + pModelTreeEntry->name());
                            m_pMenuGraphObjContext->popup(QWidget::mapToGlobal(i_pEv->pos()));
                        }
                        bEventHandled = true;
                    }
                }
            }
        }
    }
    if (!bEventHandled) {
        QTreeView::mouseDoubleClickEvent(i_pEv);
    }
}

//------------------------------------------------------------------------------
/*! @brief Handles mouse move events of the tree view.

    Currently simply forwards the event to the base class implementation.

    @param i_pEv [in]
        Mouse event to be processed.
*/
void CTreeViewGraphObjs::mouseMoveEvent(QMouseEvent* i_pEv)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Event {" + qMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "mouseMoveEvent",
        /* strMthInArgs */ strMthInArgs);

    bool bEventHandled = false;
    if (!bEventHandled) {
        QTreeView::mouseMoveEvent(i_pEv);
    }
}

/*==============================================================================
protected: // overridables of base class QTreeView
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief This method is called if the selection state of a tree view item is changed.

    The method highlights the corresponding item on the graphics scene.

    Any other graphics item which was selected will be unselected.

    To avoid that selecting the graphics item again triggers selection of
    the tree view item, a reference counter guard is used.

    The item selections contain each cell (each column).
    We are only interested in the rows and duplicate entries will be removed.
*/
void CTreeViewGraphObjs::selectionChanged(
    const QItemSelection& i_selected,
    const QItemSelection& i_deselected)
//------------------------------------------------------------------------------
{
    if (m_iSelectionChangedBlockedCounter > 0) {
        return;
    }

    QHash<QString, CGraphObj*> hshpGraphObjsSelected;
    for (const auto& modelIdx : i_selected.indexes()) {
        CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(modelIdx.internalPointer());
        if (pModelTreeEntry != nullptr && !pModelTreeEntry->getIdxTreeEntry()->isAboutToBeDestroyed()) {
            CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pModelTreeEntry->getIdxTreeEntry());
            if (pGraphObj != nullptr && !pGraphObj->isRoot()) {
                // Selection points and labels cannot be selected but instead select their parents (if not already selected).
                if (pGraphObj->isSelectionPoint() || pGraphObj->isLabel()) {
                    // Selection points and labels don't have graphics item as a parent.
                    // Instead we must use the parent graph object in the index tree.
                    //pGraphObj = pGraphObj->parentItem();
                }
                if (pGraphObj != nullptr) {
                    if (!hshpGraphObjsSelected.contains(pGraphObj->keyInTree())) {
                        hshpGraphObjsSelected.insert(pGraphObj->keyInTree(), pGraphObj);
                    }
                }
            }
        }
    }

    QHash<QString, CGraphObj*> hshpGraphObjsDeselected;
    for (const auto& modelIdx : i_deselected.indexes()) {
        CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(modelIdx.internalPointer());
        if (pModelTreeEntry != nullptr && !pModelTreeEntry->getIdxTreeEntry()->isAboutToBeDestroyed()) {
            CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pModelTreeEntry->getIdxTreeEntry());
            if (pGraphObj != nullptr && !pGraphObj->isRoot()) {
                // Selection points and labels can neither be selected nor deselected.
                if (pGraphObj->isSelectionPoint() || pGraphObj->isLabel()) {
                    // Selection points and labels don't have graphics item as a parent.
                    // Instead we must use the parent graph object in the index tree.
                    //pGraphObj = pGraphObj->parentGroup();
                }
                if (pGraphObj != nullptr) {
                    // If the tree view entry for a selection point or label is deselected it might be that
                    // the parent is still selected or has been selected by selecting one of its child
                    // selection points or labels. So we add the parent object only to the hash of items
                    // to be deselected if the item has not inserted into the hash of selected items.
                    if (!hshpGraphObjsSelected.contains(pGraphObj->keyInTree())
                        && !hshpGraphObjsDeselected.contains(pGraphObj->keyInTree())) {
                        hshpGraphObjsDeselected.insert(pGraphObj->keyInTree(), pGraphObj);
                    }
                }
            }
        }
    }

    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Selected [" + QString::number(hshpGraphObjsSelected.size()) + "]";
        if (hshpGraphObjsSelected.size() > 0) {
            strMthInArgs += "(";
            for (CGraphObj* pGraphObj : hshpGraphObjsSelected) {
                if (!strMthInArgs.endsWith("(")) strMthInArgs += ", ";
                strMthInArgs += pGraphObj->path();
            }
            strMthInArgs += ")";
        }
        strMthInArgs += ", Deselected [" + QString::number(hshpGraphObjsDeselected.size()) + "]";
        if (hshpGraphObjsDeselected.size() > 0) {
            strMthInArgs += "(";
            for (CGraphObj* pGraphObj : hshpGraphObjsDeselected) {
                if (!strMthInArgs.endsWith("(")) strMthInArgs += ", ";
                strMthInArgs += pGraphObj->path();
            }
            strMthInArgs += ")";
        }
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "selectionChanged",
        /* strMthInArgs */ strMthInArgs);

    QList<QGraphicsItem*> arpSelectedItems = m_pDrawingScene->selectedItems();
    if (arpSelectedItems.size() > 0) {
        for (QGraphicsItem* pGraphicsItem : arpSelectedItems) {
            if (pGraphicsItem != nullptr) {
                pGraphicsItem->setSelected(false);
            }
        }
    }
    for (CGraphObj* pGraphObj : hshpGraphObjsDeselected) {
        pGraphObj->setIsHighlighted(false);
    }
    for (CGraphObj* pGraphObj : hshpGraphObjsSelected) {
        pGraphObj->setIsHighlighted(true);
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the "Expand" context menu action has been
           triggered.

    Recursively expands the branch that was selected (clicked) when the
    context menu was opened (m_modelIdxSelectedOnMousePressEvent) and
    resizes all columns to their contents afterwards.

    @param i_bChecked [in]
        Checked state of the action (unused, action is not checkable).
*/
void CTreeViewGraphObjs::onActionGraphObjExpandTriggered(bool i_bChecked)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Checked: " + bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onActionGraphObjExpandTriggered",
        /* strMthInArgs */ strMthInArgs);

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        expandRecursive(m_modelIdxSelectedOnMousePressEvent);
        for (int idxClm = 0; idxClm < CModelIdxTree::EColumnCount; idxClm++) {
            resizeColumnToContents(idxClm);
        }
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the "Collapse" context menu action has been
           triggered.

    Recursively collapses the branch that was selected (clicked) when the
    context menu was opened (m_modelIdxSelectedOnMousePressEvent).

    @param i_bChecked [in]
        Checked state of the action (unused, action is not checkable).
*/
void CTreeViewGraphObjs::onActionGraphObjCollapseTriggered(bool i_bChecked)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Checked: " + bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onActionGraphObjCollapseTriggered",
        /* strMthInArgs */ strMthInArgs);

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        collapseRecursive(m_modelIdxSelectedOnMousePressEvent);
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the "Delete" context menu action has been
           triggered.

    Deletes the graphical object that was selected (clicked) when the
    context menu was opened (m_modelIdxSelectedOnMousePressEvent), unless it
    is the root object, a selection point or a label (which cannot be deleted
    directly by the user). Unless silent deletion is enabled via
    setSilentlyExecuteDeleteRequests(), a confirmation dialog is shown before
    deleting the object.

    @param i_bChecked [in]
        Checked state of the action (unused, action is not checkable).
*/
void CTreeViewGraphObjs::onActionGraphObjDeleteTriggered(bool i_bChecked)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Checked: " + bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onActionGraphObjDeleteTriggered",
        /* strMthInArgs */ strMthInArgs);

    if (m_modelIdxSelectedOnMousePressEvent.isValid()) {
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            strMthInArgs = "ModelIdxSelected {" + CModelIdxTree::modelIdx2Str(m_modelIdxSelectedOnMousePressEvent) + "}";
            mthTracer.trace(strMthInArgs);
        }

        CModelIdxTreeEntry* pModelTreeEntry =
            static_cast<CModelIdxTreeEntry*>(m_modelIdxSelectedOnMousePressEvent.internalPointer());
        if (pModelTreeEntry != nullptr) {
            CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pModelTreeEntry->getIdxTreeEntry());
            if (pGraphObj != nullptr && !pGraphObj->isRoot()) {
                // Selection points and labels cannot be deleted by the user
                // but will be implicitly deleted if the item is deselected.
                if (!pGraphObj->isSelectionPoint() && !pGraphObj->isLabel()) {
                    int iRet = QMessageBox::Yes;
                    if (!m_bSilentlyExecuteDeleteRequests) {
                        QString strMsg = "Do you really want to delete \"" + pModelTreeEntry->keyInTree() + "\"?";
                        iRet = QMessageBox::question(
                            /* pWdgtParent     */ this,
                            /* strTitle        */ ZS::System::GUI::getMainWindowTitle(),
                            /* strText         */ strMsg,
                            /* standardButtons */ QMessageBox::Yes | QMessageBox::No,
                            /* defaultButton   */ QMessageBox::No);
                    }
                    if (iRet == QMessageBox::Yes) {
                        delete pGraphObj;
                        pGraphObj = nullptr;
                        pModelTreeEntry = nullptr;
                    }
                }
            }
        }
    }
}
