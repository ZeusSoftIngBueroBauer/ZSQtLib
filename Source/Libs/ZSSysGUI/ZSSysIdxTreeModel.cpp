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

#include "ZSSysGUI/ZSSysIdxTreeModel.h"
#include "ZSSys/ZSSysAux.h"
#ifdef ZS_TRACE_GUI_MODELS
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"
#endif

#include <QtCore/qmimedata.h>
#include <QtCore/qset.h>
#include <QtGui/qguiapplication.h>
#include <QtGui/qfontmetrics.h>
#include <QtQml/qqmlapplicationengine.h>

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::System;
using namespace ZS::System::GUI;


/******************************************************************************/
class CInitModuleSysIdxTreeModel
/* Please note:
   The class name should be unique for the whole system. Otherwise the compiler
   may be confused and using a CInitModule class from other modules to create
   the static InitModule instance.
*******************************************************************************/
{
public: // ctor
    CInitModuleSysIdxTreeModel()
    {
        qmlRegisterType<CIdxTreeModel>("ZSSysGUI", 1, 0, "IdxTreeModel");
    }
};

static CInitModuleSysIdxTreeModel s_initModule;


/*******************************************************************************
class CIdxTreeModel : public QAbstractItemModel
*******************************************************************************/

/*==============================================================================
protected: // class members
==============================================================================*/

int CIdxTreeModel::s_iInstCount = 0;

bool CIdxTreeModel::s_bIconsCreated = false;

QPixmap* CIdxTreeModel::s_pPxmRoot = nullptr;
QPixmap* CIdxTreeModel::s_pPxmBranch  = nullptr;
QPixmap* CIdxTreeModel::s_pPxmLeave = nullptr;
QIcon* CIdxTreeModel::s_pIconRoot = nullptr;
QIcon* CIdxTreeModel::s_pIconBranch = nullptr;
QIcon* CIdxTreeModel::s_pIconLeave = nullptr;

/*==============================================================================
public: // type definitions and constants
==============================================================================*/

QHash<int, QByteArray> CIdxTreeModel::s_roleNames;
QHash<QByteArray, int> CIdxTreeModel::s_roleValues;

QHash<int, QByteArray> CIdxTreeModel::s_clm2Name {
    /* 0 */ {CIdxTreeModel::EColumnTreeEntryName, "TreeEntryName"},
    /* 1 */ {CIdxTreeModel::EColumnTreeEntryNameDecorated, "TreeEntryNameDecorated"},
    /* 2 */ {CIdxTreeModel::EColumnTreeEntryTypeImageUrl, "TreeEntryTypeImageUrl"},
    /* 3 */ {CIdxTreeModel::EColumnTreeEntryTypeIcon, "TreeEntryTypeIcon"},
    /* 4 */ {CIdxTreeModel::EColumnTreeEntryType, "TreeEntryType"},
    /* 5 */ {CIdxTreeModel::EColumnInternalId, "InternalId"},
    /* 6 */ {CIdxTreeModel::EColumnIdxInTree, "IdxInTree"},
    /* 7 */ {CIdxTreeModel::EColumnIdxInParentBranch, "IdxInParentBranch"},
    /* 8 */ {CIdxTreeModel::EColumnKeyInTree, "KeyInTree"},
    /* 9 */ {CIdxTreeModel::EColumnKeyInParentBranch, "KeyInParentBranch"}
};

//------------------------------------------------------------------------------
QString CIdxTreeModel::column2Str(EColumn i_clm)
//------------------------------------------------------------------------------
{
    return s_clm2Name.value(i_clm, "? (" + QByteArray::number(i_clm) + ")");
}

//------------------------------------------------------------------------------
QByteArray CIdxTreeModel::column2Name(EColumn i_clm)
//------------------------------------------------------------------------------
{
    return s_clm2Name.value(i_clm, "? (" + QByteArray::number(i_clm) + ")");
}

/*==============================================================================
public: // class methods
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTreeModel::EColumn CIdxTreeModel::role2Column(int i_iRole)
//------------------------------------------------------------------------------
{
    if (    (i_iRole >= static_cast<int>(ERole::FirstDataColumnRole))
        &&  (i_iRole < (static_cast<int>(ERole::FirstDataColumnRole) + EColumnCount)))
    {
        return static_cast<EColumn>(i_iRole - static_cast<int>(ERole::FirstDataColumnRole));
    }
    return EColumnUndefined;
}

//------------------------------------------------------------------------------
QString CIdxTreeModel::role2Str(int i_iRole)
//------------------------------------------------------------------------------
{
    return s_roleNames.value(i_iRole, "? (" + QByteArray::number(i_iRole) + ")");
}

//------------------------------------------------------------------------------
int CIdxTreeModel::byteArr2Role(const QByteArray& i_byteArrRole)
//------------------------------------------------------------------------------
{
    return s_roleValues.value(i_byteArrRole, Qt::DisplayRole);
}

//------------------------------------------------------------------------------
int CIdxTreeModel::column2Role(EColumn i_clm)
//------------------------------------------------------------------------------
{
    return static_cast<int>(ERole::FirstDataColumnRole) + i_clm;
}

//------------------------------------------------------------------------------
QString CIdxTreeModel::modelIdx2Str(const QModelIndex& i_modelIdx, int i_iRole, bool i_bIncludeId)
//------------------------------------------------------------------------------
{
    QString str;
    if (!i_modelIdx.isValid() ) {
        str = "Invalid";
    } else {
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
        str = "Row: " + QString::number(i_modelIdx.row()) + ", Clm: " + QString::number(i_modelIdx.column());
        if ((i_modelIdx.column() >= 0) && (i_modelIdx.column() < EColumnCount)) {
            str += " (" + column2Str(static_cast<EColumn>(i_modelIdx.column())) + ")";
        }
        str += ", Entry: " + QString(pTreeEntry == nullptr ? "nullptr" : pTreeEntry->keyInTree());
        if (i_bIncludeId ) {
            str += ", Id: " + QString::number(i_modelIdx.internalId()) + " (" + pointer2Str(i_modelIdx.internalPointer()) + ")";
        }
    }
    return str;
}

/*==============================================================================
public: // class methods
==============================================================================*/

//------------------------------------------------------------------------------
QString CIdxTreeModel::getImageUrl( const QString& i_strEntryType )
//------------------------------------------------------------------------------
{
    return ":/ZS/TreeView/TreeView" + i_strEntryType + "Entry.png";
}

//------------------------------------------------------------------------------
QIcon CIdxTreeModel::getIcon( const QString& i_strEntryType )
//------------------------------------------------------------------------------
{
    QIcon icon;
    if (!s_bIconsCreated) {
        s_pPxmRoot = new QPixmap(":/ZS/TreeView/TreeViewRootEntry.png");
        s_pPxmBranch = new QPixmap(":/ZS/TreeView/TreeViewBranchEntry.png");
        s_pPxmLeave = new QPixmap(":/ZS/TreeView/TreeViewLeaveEntry.png");
        s_pIconRoot = new QIcon();
        s_pIconBranch = new QIcon();
        s_pIconLeave = new QIcon();
        s_pIconRoot->addPixmap(*s_pPxmRoot);
        s_pIconBranch->addPixmap(*s_pPxmBranch);
        s_pIconLeave->addPixmap(*s_pPxmLeave);
        s_bIconsCreated = true;
    }
    if (i_strEntryType.startsWith("R")) {
        if (s_pIconRoot != nullptr) {
            icon = *s_pIconRoot;
        }
    }
    else if (i_strEntryType.startsWith("B")) {
        if (s_pIconBranch != nullptr) {
            icon = *s_pIconBranch;
        }
    }
    else if (i_strEntryType.startsWith("L")) {
        if (s_pIconLeave != nullptr) {
            icon = *s_pIconLeave;
        }
    }
    return icon;
}

/*==============================================================================
protected: // class methods
==============================================================================*/

//------------------------------------------------------------------------------
bool CIdxTreeModel::areIconsCreated()
//------------------------------------------------------------------------------
{
    return s_bIconsCreated;
}

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTreeModel::CIdxTreeModel(
    const QString& i_strName,
    bool i_bNamesAreEditable,
    Qt::DropActions i_supportedDropActions,
    QObject* i_pObjParent,
    const QString& i_strNameSpaceOfDerivedClass,
    const QString& i_strNameOfDerivedClass) :
//------------------------------------------------------------------------------
    QAbstractItemModel(i_pObjParent),
    m_bNamesAreEditable(i_bNamesAreEditable),
    m_supportedDropActions(i_supportedDropActions),
    m_ariClmWidths(QVector<int>(EColumnCount))
{
    fillRoleNames();

    setObjectName(i_strName);

    #ifdef ZS_TRACE_GUI_MODELS
    m_pTrcAdminObj = CTrcServer::GetTraceAdminObj(
        i_strNameSpaceOfDerivedClass.isEmpty() ? NameSpace() : i_strNameSpaceOfDerivedClass,
        i_strNameOfDerivedClass.isEmpty() ? ClassName() : i_strNameOfDerivedClass,
        objectName());
    m_pTrcAdminObjNoisyMethods = CTrcServer::GetTraceAdminObj(
        i_strNameSpaceOfDerivedClass.isEmpty() ? NameSpace() : i_strNameSpaceOfDerivedClass,
        QString(i_strNameOfDerivedClass.isEmpty() ? ClassName() : i_strNameOfDerivedClass) +  "::NoisyMethods",
        objectName());
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Name: " + i_strName +
            ", NamesAreEditable: " + bool2Str(i_bNamesAreEditable) +
            ", DropActions: " + qDropActions2Str(m_supportedDropActions);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "ctor",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    s_iInstCount++;
}

//------------------------------------------------------------------------------
CIdxTreeModel::~CIdxTreeModel()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "dtor",
        /* strMethodInArgs    */ "" );
    #endif

    s_iInstCount--;

    m_bIsAboutToBeDestroyed = true;

    disconnectFromIdxTreeSignals(m_pIdxTreeOrig);

    if (m_pIdxTreeClone != nullptr) {
        // The cloned index tree will be destroyed.
        // If the tree is about to be destroyed, the tree may emit signals.
        // The model already disconnected from the signals of the original tree.
        // Setting the member to nullptr before deleting the clone also ensures
        // that the model will no longer access the cloned tree.
        CIdxTree* pIdxTreeClone = m_pIdxTreeClone;
        m_pIdxTreeClone = nullptr;
        delete pIdxTreeClone;
        pIdxTreeClone = nullptr;
    }

    if (s_iInstCount == 0) {
        delete s_pPxmRoot;
        s_pPxmRoot = nullptr;
        delete s_pPxmBranch;
        s_pPxmBranch = nullptr;
        delete s_pPxmLeave;
        s_pPxmLeave = nullptr;
        delete s_pIconRoot;
        s_pIconRoot = nullptr;
        delete s_pIconBranch;
        s_pIconBranch = nullptr;
        delete s_pIconLeave;
        s_pIconLeave = nullptr;
        s_bIconsCreated = false;
    }

    #ifdef ZS_TRACE_GUI_MODELS
    if (m_pTrcAdminObj != nullptr) {
        mthTracer.onAdminObjAboutToBeReleased();
        CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObj);
    }
    if (m_pTrcAdminObjNoisyMethods != nullptr) {
        CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObjNoisyMethods);
    }
    m_pTrcAdminObj = nullptr;
    m_pTrcAdminObjNoisyMethods = nullptr;
    #endif
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! 
    @param i_pIdxTree
        Pointer to index tree to be used by model.
        The argument is of type QObject so that it can also be invoked by QML.
*/
void CIdxTreeModel::setIdxTree(CIdxTree* i_pIdxTree)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString(i_pIdxTree == nullptr ? "nullptr" : i_pIdxTree->objectName());
        if (i_pIdxTree != nullptr) {
            CIdxTreeLocker idxTreeLocker(i_pIdxTree);
            int iNumberOfEntries = i_pIdxTree->treeEntriesMap().size();
            strMthInArgs += " [" + QString::number(iNumberOfEntries) + "]";
        }
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setIdxTree",
        /* strMethodInArgs    */ strMthInArgs );
    if ((i_pIdxTree != nullptr) && mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsDetailed)) {
        CIdxTreeLocker idxTreeLocker(i_pIdxTree);
        CIdxTree::iterator itIdxTree = i_pIdxTree->begin(CIdxTree::EIteratorTraversalOrder::PreOrder);
        while (itIdxTree != i_pIdxTree->end()) {
            CIdxTreeEntry* pTreeEntry = *itIdxTree;
            if (pTreeEntry == nullptr) {
                strMthInArgs = ". {null}";
            }
            else {
                strMthInArgs = ". {" + pTreeEntry->toString() + "}";
            }
            mthTracer.trace(strMthInArgs, ELogDetailLevel::None, ELogDetailLevel::None);
            ++itIdxTree;
        }
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceInternalStates(mthTracer, EMethodDir::Enter);
    }
    #endif

    if (m_pIdxTreeOrig != i_pIdxTree) {
        _beginResetModel();
        if (m_pIdxTreeOrig != nullptr) {
            CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
            disconnectFromIdxTreeSignals(m_pIdxTreeOrig);
            m_pIdxTreeOrig = nullptr;
            delete m_pIdxTreeClone;
            m_pIdxTreeClone = nullptr;
        }
        m_pIdxTreeOrig = i_pIdxTree;
        if (m_pIdxTreeOrig != nullptr) {
            CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
            // The index tree must be copied (cloned) to the GUI thread if it belongs to a
            // different thread or may be modified in concurrent mode by different threads.
            if (    (m_pIdxTreeOrig->thread() != this->thread())
                ||  (m_pIdxTreeOrig->concurrentAccess() != CIdxTree::EConcurrentAccess::None))
            {
                m_pIdxTreeClone = m_pIdxTreeOrig->clone(m_pIdxTreeOrig->objectName() + "-Clone");
                // The cloned index tree is only accessed by the model:
                m_pIdxTreeClone->setConcurrentAccess(CIdxTree::EConcurrentAccess::None);
            }
            // Add the tree nodes from the original tree to the cloned tree.
            // Start with the root entry and recursively add the nodes.
            for (int idxEntry = 0; idxEntry < m_pIdxTreeOrig->root()->size(); ++idxEntry) {
                CIdxTreeEntry* pTreeEntry = m_pIdxTreeOrig->root()->at(idxEntry);
                #pragma message(__TODO__"is onIdxTreeEntryAboutToBeAdded not necessary??????")
                onIdxTreeEntryAdded(pTreeEntry->keyInTree());
            }
            connectWithIdxTreeSignals(m_pIdxTreeOrig);
        }
        _endResetModel();
        emit_idxTreeChanged(idxTree());
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceInternalStates(mthTracer, EMethodDir::Enter);
    }
    #endif
}

//------------------------------------------------------------------------------
/*! Returns the pointer to the index tree (which might be null).

    @note If you access the index tree and its entries and the index tree is
          modified by different threads you must lock and unlock the index tree.
*/
CIdxTree* CIdxTreeModel::idxTree() const
//------------------------------------------------------------------------------
{
    return m_pIdxTreeClone == nullptr ? m_pIdxTreeOrig : m_pIdxTreeClone;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
QString CIdxTreeModel::nodeSeparator() const
//------------------------------------------------------------------------------
{
    return idxTree() == nullptr ? "/" : idxTree()->nodeSeparator();
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
QString CIdxTreeModel::getTreeEntryTypeAsString(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strEntryType = "?";
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        strEntryType = pTreeEntry->entryType2Str();
    }
    return strEntryType;
}

//------------------------------------------------------------------------------
QString CIdxTreeModel::getTreeEntryName(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strEntryName;
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        strEntryName = pTreeEntry->name();
    }
    return strEntryName;
}

//------------------------------------------------------------------------------
QString CIdxTreeModel::getTreeEntryPath(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strEntryPath;
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        strEntryPath = pTreeEntry->path();
    }
    return strEntryPath;
}

//------------------------------------------------------------------------------
QString CIdxTreeModel::getTreeEntryAbsoluteNodePath(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strEntryPath;
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        if (pTreeEntry->isRoot()) {
            strEntryPath = pTreeEntry->name();
        }
        else {
            strEntryPath = pTreeEntry->name();
            strEntryPath += nodeSeparator();
            if (!pTreeEntry->parentBranch()->isRoot()) {
                strEntryPath += pTreeEntry->path() + nodeSeparator();
            }
            strEntryPath += pTreeEntry->name();
        }
    }
    return strEntryPath;
}

//------------------------------------------------------------------------------
QString CIdxTreeModel::getTreeEntryKeyInTree(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strEntryKey;
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        strEntryKey = pTreeEntry->keyInTree();
    }
    return strEntryKey;
}

//------------------------------------------------------------------------------
int CIdxTreeModel::getTreeEntryIndexInTree(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    int idx = -1;
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        idx = pTreeEntry->indexInTree();
    }
    return idx;
}

//------------------------------------------------------------------------------
QString CIdxTreeModel::getTreeEntryKeyInParentPath(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    QString strEntryKey;
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        strEntryKey = pTreeEntry->keyInParentBranch();
    }
    return strEntryKey;
}

//------------------------------------------------------------------------------
int CIdxTreeModel::getTreeEntryKeyIndexInParentPath(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    int idx = -1;
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        idx = pTreeEntry->indexInParentBranch();
    }
    return idx;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

////------------------------------------------------------------------------------
//void CIdxTreeModel::setIsExpanded( CIdxTreeEntry* i_pBranch, bool i_bIsExpanded )
////------------------------------------------------------------------------------
//{
//    #ifdef ZS_TRACE_GUI_MODELS
//    QString strMthInArgs;
//    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
//        strMthInArgs = "Branch: " + QString(i_pModelBranch == nullptr ? "nullptr" : i_pModelBranch->keyInTree()) +
//            ", IsExpanded: " + bool2Str(i_bIsExpanded);
//    }
//    CMethodTracer mthTracer(
//        /* pTrcAdminObj       */ m_pTrcAdminObj,
//        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
//        /* strMethod          */ "setIsExpanded",
//        /* strMethodInArgs    */ strMthInArgs );
//    #endif
//
//    if (i_pModelBranch == nullptr) {
//        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, "i_pModelBranch == nullptr");
//    }
//    if (i_pModelBranch->isExpanded() != i_bIsExpanded) {
//        i_pModelBranch->setIsExpanded(i_bIsExpanded);
//        QModelIndex modelIdxTL = _createIndex(i_pModelBranch->indexInParentBranch(), 0, i_pModelBranch);
//        QModelIndex modelIdxBR = _createIndex(i_pModelBranch->indexInParentBranch(), columnCount()-1, i_pModelBranch);
//        emit_dataChanged(modelIdxTL, modelIdxBR);
//    }
//}

////------------------------------------------------------------------------------
//bool CIdxTreeModel::areAllParentBranchesExpanded( CIdxTreeEntry* i_pBranch ) const
////------------------------------------------------------------------------------
//{
//    CIdxTreeEntry* pBranchParent = i_pModelBranch->parentBranch();
//    bool bAre = pModelBranchParent == nullptr ? true : pModelBranchParent->isExpanded();
//    if (bAre && pModelBranchParent != nullptr) {
//        pModelBranchParent = pModelBranchParent->parentBranch();
//        bAre = pModelBranchParent == nullptr ? true : pModelBranchParent->isExpanded();
//    }
//    return bAre;
//}

/*==============================================================================
public: // instance methods
==============================================================================*/

////------------------------------------------------------------------------------
//void CIdxTreeModel::setIsSelected(
//    CIdxTreeEntry* i_pTreeEntry, bool i_bIsSelected, bool i_bRecursive )
////------------------------------------------------------------------------------
//{
//    #ifdef ZS_TRACE_GUI_MODELS
//    QString strMthInArgs;
//    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
//        strMthInArgs = "TreeEntry: " + QString(i_pTreeEntry == nullptr ? "nullptr" : i_pTreeEntry->keyInTree()) +
//            ", IsSelected: " + bool2Str(i_bIsSelected) +
//            ", Recursive: " + bool2Str(i_bRecursive);
//    }
//    CMethodTracer mthTracer(
//        /* pTrcAdminObj       */ m_pTrcAdminObj,
//        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
//        /* strMethod          */ "setIsSelected",
//        /* strMethodInArgs    */ strMthInArgs );
//    #endif
//
//    if (i_pTreeEntry == nullptr) {
//        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, "i_pTreeEntry == nullptr");
//    }
//    if (i_bRecursive) {
//        if (i_pTreeEntry->isRoot() || i_pTreeEntry->isBranch()) {
//            CIdxTreeEntry* pBranch = i_pTreeEntry;
//            for (int idxModelTreeEntry = 0; idxModelTreeEntry < pModelBranch->count(); ++idxModelTreeEntry) {
//                CIdxTreeEntry* pTreeEntry = pModelBranch->at(idxTreeEntry);
//                setIsSelected(pTreeEntry, i_bIsSelected, i_bRecursive);
//            }
//        }
//    }
//    if (i_pTreeEntry->isSelected() != i_bIsSelected) {
//        i_pTreeEntry->setIsSelected(i_bIsSelected);
//        QModelIndex modelIdxTL = _createIndex(i_pTreeEntry->indexInParentBranch(), 0, i_pTreeEntry);
//        QModelIndex modelIdxBR = _createIndex(i_pTreeEntry->indexInParentBranch(), columnCount()-1, i_pTreeEntry);
//        emit_dataChanged(modelIdxTL, modelIdxBR);
//    }
//}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTreeEntry* CIdxTreeModel::getRootEntry() const
//------------------------------------------------------------------------------
{
    return idxTree() == nullptr ? nullptr : idxTree()->root();
}

//------------------------------------------------------------------------------
CIdxTreeEntry* CIdxTreeModel::findBranch(const QString& i_strPath) const
//------------------------------------------------------------------------------
{
    return idxTree() == nullptr ? nullptr : idxTree()->findBranch(i_strPath);
}

//------------------------------------------------------------------------------
CIdxTreeEntry* CIdxTreeModel::findBranch(
    const QString& i_strParentPath, const QString& i_strBranchName) const
//------------------------------------------------------------------------------
{
    return idxTree() == nullptr ? nullptr : idxTree()->findBranch(i_strParentPath, i_strBranchName);
}

//------------------------------------------------------------------------------
CIdxTreeEntry* CIdxTreeModel::findLeave(const QString& i_strPath) const
//------------------------------------------------------------------------------
{
    return idxTree() == nullptr ? nullptr : idxTree()->findLeave(i_strPath);
}

//------------------------------------------------------------------------------
CIdxTreeEntry* CIdxTreeModel::findLeave(
    const QString& i_strParentPath, const QString& i_strLeaveName) const
//------------------------------------------------------------------------------
{
    return idxTree() == nullptr ? nullptr : idxTree()->findLeave(i_strParentPath, i_strLeaveName);
}

//------------------------------------------------------------------------------
CIdxTreeEntry* CIdxTreeModel::findEntry(const QString& i_strKeyInTree) const
//------------------------------------------------------------------------------
{
    return idxTree() == nullptr ? nullptr : idxTree()->findEntry(i_strKeyInTree);
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
QModelIndex CIdxTreeModel::index(const QString& i_strKeyInTree, int i_iClm) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "KeyInTree: " + i_strKeyInTree +
            ", Clm: " + column2Str(static_cast<EColumn>(i_iClm));
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "index",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeEntry* pTreeEntry = findEntry(i_strKeyInTree);
    int iRow = -1;
    int iClm = i_iClm >= 0 ? i_iClm : 0;
    if (pTreeEntry != nullptr) {
        iRow = pTreeEntry->isRoot() ? 0 : pTreeEntry->indexInParentBranch();
    }
    QModelIndex modelIdx = _createIndex(iRow, iClm, pTreeEntry);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(modelIdx2Str(modelIdx));
    }
    #endif
    return modelIdx;
}

/*==============================================================================
protected: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
int CIdxTreeModel::columnWidthByColumn(
    int i_iClm, int i_iFontPixelSize, const QModelIndex& i_modelIdxParent)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Clm: " + column2Str(static_cast<EColumn>(i_iClm)) +
            ", FontPixelSize: " + QString::number(i_iFontPixelSize) +
            ", ModelIdxParent: " + modelIdx2Str(i_modelIdxParent);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjNoisyMethods,
        /* eDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "columnWidthByColumn",
        /* strMthInArgs */ strMthInArgs );
    #endif

    int iClmWidth = 1;
    if (i_iClm >= 0 && i_iClm < m_ariClmWidths.count()) {
        //iClmWidth = m_ariClmWidths[i_iClm];
        //if (iClmWidth == 0)
        {
            QFont fnt = QGuiApplication::font();
            if (i_iFontPixelSize > 0) {
                fnt.setPixelSize(i_iFontPixelSize);
            }

            QFontMetrics fntMetrics = QFontMetrics(fnt);
            if (!i_modelIdxParent.isValid()) {
                QString strClmHeader = headerData(i_iClm, Qt::Horizontal).toString();
                iClmWidth = fntMetrics.horizontalAdvance(strClmHeader);
            }

            for (int iRowIdx = 0; iRowIdx < rowCount(i_modelIdxParent); ++iRowIdx) {
                QModelIndex modelIdxParent = index(iRowIdx, i_iClm, i_modelIdxParent);
                if (rowCount(modelIdxParent) > 0) {
                    iClmWidth = qMax(iClmWidth, columnWidthByColumn(i_iClm, i_iFontPixelSize, modelIdxParent));
                }
                QString strType = "string";
                QVariant varData = data(index(iRowIdx, i_iClm, i_modelIdxParent), static_cast<int>(ERole::Type));
                // static_cast to avoid deprecation warning
                if (varData.canConvert(static_cast<QMetaType>(QMetaType::QString)))
                {
                    strType = varData.toString();
                }
                if (strType == "string" || strType == "int") {
                    varData = data(index(iRowIdx, i_iClm, i_modelIdxParent), Qt::DisplayRole);
                    // static_cast to avoid deprecation warning
                    if (varData.canConvert(static_cast<QMetaType>(QMetaType::QString)))
                    {
                        QString strCellData = varData.toString();
                        iClmWidth = qMax(iClmWidth, fntMetrics.horizontalAdvance(strCellData));
                    }
                }
                else if (strType == "imageUrl" || strType == "icon") {
                    varData = data(index(iRowIdx, i_iClm, i_modelIdxParent), Qt::DisplayRole);
                    // static_cast to avoid deprecation warning
                    if (varData.canConvert(static_cast<QMetaType>(QMetaType::QString)))
                    {
                        QString strCellData = varData.toString();
                        QPixmap pixmap(strCellData);
                        iClmWidth = qMax(iClmWidth, pixmap.width());
                    }
                }
            }

            if (!i_modelIdxParent.isValid()) {
                //m_ariClmWidths[i_iClm] = iClmWidth + 2*iClmSpacing;
            }
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(iClmWidth);
    }
    #endif
    return iClmWidth;
}

//------------------------------------------------------------------------------
int CIdxTreeModel::columnWidthByRole(
    const QByteArray& i_byteArrRole, int i_iFontPixelSize, const QModelIndex& i_modelIdxParent)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Role: " + i_byteArrRole +
            ", FontPixelSize: " + QString::number(i_iFontPixelSize) +
            ", ModelIdxParent: " + modelIdx2Str(i_modelIdxParent, byteArr2Role(i_byteArrRole));
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjNoisyMethods,
        /* eDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "columnWidthByRole",
        /* strMthInArgs */ strMthInArgs );
    #endif

    int iClmWidth = 1;
    int iRole = byteArr2Role(i_byteArrRole);
    EColumn clm = role2Column(iRole);
    if (clm != EColumnUndefined) {
        iClmWidth = columnWidthByColumn(static_cast<int>(clm), i_iFontPixelSize, i_modelIdxParent);
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(iClmWidth);
    }
    #endif
    return iClmWidth;
}

/*==============================================================================
public: // overridables of base class QAbstractItemModel
==============================================================================*/

//------------------------------------------------------------------------------
QHash<int, QByteArray> CIdxTreeModel::roleNames() const
//------------------------------------------------------------------------------
{
    return s_roleNames;
}

//------------------------------------------------------------------------------
int CIdxTreeModel::rowCount(const QModelIndex& i_modelIdxParent) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdxParent {" + modelIdx2Str(i_modelIdxParent, 0) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "rowCount",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    int iRowCount = 0;
    if (idxTree() != nullptr) {
        iRowCount = 1;
        if (i_modelIdxParent.isValid()) {
            CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdxParent.internalPointer());
            if (pTreeEntry == nullptr) {
                throw CException(__FILE__, __LINE__, EResultInternalProgramError);
            }
            if (pTreeEntry->isRoot() || pTreeEntry->isBranch()) {
                iRowCount = pTreeEntry->size();
            }
            else {
                iRowCount = 0;
            }
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(iRowCount);
    }
    #endif
    return iRowCount;
}

//------------------------------------------------------------------------------
int CIdxTreeModel::columnCount(const QModelIndex& i_modelIdxParent) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdxParent {" + modelIdx2Str(i_modelIdxParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "columnCount",
        /* strMethodInArgs    */ strMthInArgs );
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(EColumnCount);
    }
    #endif
    return EColumnCount;
}

//------------------------------------------------------------------------------
QModelIndex CIdxTreeModel::index(int i_iRow, int i_iCol, const QModelIndex& i_modelIdxParent) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Row: " + QString::number(i_iRow) + ", Clm: " + QString::number(i_iCol) +
            ", ModelIdxParent {" + modelIdx2Str(i_modelIdxParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "index",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QModelIndex modelIdx;
    if (idxTree() != nullptr) {
        if (hasIndex(i_iRow, i_iCol, i_modelIdxParent)) {
            CIdxTreeEntry* pParentBranch = nullptr;
            if (!i_modelIdxParent.isValid()) {
                modelIdx = _createIndex(i_iRow, i_iCol, idxTree()->root());
            }
            else {
                pParentBranch = static_cast<CIdxTreeEntry*>(i_modelIdxParent.internalPointer());
                if (pParentBranch == nullptr) {
                    throw CException(__FILE__, __LINE__, EResultInternalProgramError);
                }
                if (!pParentBranch->isRoot() && !pParentBranch->isBranch()) {
                    throw CException(__FILE__, __LINE__, EResultInternalProgramError);
                }
                if (i_iRow >= 0 && i_iRow < pParentBranch->size()) {
                    CIdxTreeEntry* pTreeEntry = pParentBranch->at(i_iRow);
                    modelIdx = _createIndex(i_iRow, i_iCol, pTreeEntry);
                }
            }
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(modelIdx2Str(modelIdx));
    }
    #endif
    return modelIdx;
}

//------------------------------------------------------------------------------
QModelIndex CIdxTreeModel::parent(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "parent",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QModelIndex modelIdxParent;
    if (i_modelIdx.isValid()) {
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
        if (pTreeEntry == nullptr) {
            throw CException(__FILE__, __LINE__, EResultInternalProgramError);
        }
        CIdxTreeEntry* pParentBranch = pTreeEntry->parentBranch();
        //if ((pParentBranch != nullptr) && !pParentBranch->isRoot()) {
        if (pParentBranch != nullptr) {
            int indexInParentBranch = pParentBranch->isRoot() ? 0 : pParentBranch->indexInParentBranch();
            modelIdxParent = _createIndex(indexInParentBranch, 0, pParentBranch);
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(modelIdx2Str(modelIdxParent));
    }
    #endif
    return modelIdxParent;
}

/*==============================================================================
public: // overridables of base class QAbstractItemModel
==============================================================================*/

//------------------------------------------------------------------------------
QVariant CIdxTreeModel::headerData(
    int i_iSection, Qt::Orientation i_orientation, int i_iRole) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Section: " + QString::number(i_iSection) +
            ", Orientation: " + qOrientation2Str(i_orientation) +
            ", Role: " + qItemDataRole2Str(i_iRole);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "headerData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QVariant varData;
    if (i_orientation == Qt::Horizontal) {
        switch (i_iSection)
        {
            case EColumnTreeEntryName:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Name";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10, 16);
                }
                break;
            }
            case EColumnTreeEntryNameDecorated:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Decorated Name";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case EColumnTreeEntryTypeImageUrl:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Type Image Url";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case EColumnTreeEntryTypeIcon:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Type";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case EColumnTreeEntryType:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Type";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case EColumnInternalId:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Internal-Id";
                }
                break;
            }
            case EColumnIdxInTree:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "IdxInTree";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case EColumnIdxInParentBranch:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "IdxInParentBranch";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case EColumnKeyInTree:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "KeyInTree";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case EColumnKeyInParentBranch:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "KeyInParentBranch";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            default:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "?";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(varData.toString());
    }
    #endif
    return varData;
}

//------------------------------------------------------------------------------
Qt::ItemFlags CIdxTreeModel::flags(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "flags",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    Qt::ItemFlags uFlags = QAbstractItemModel::flags(i_modelIdx);

    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        if (m_supportedDropActions & (Qt::CopyAction | Qt::MoveAction)) {
            if (pTreeEntry->isRoot()) {
                uFlags = uFlags | Qt::ItemIsDropEnabled;
            }
            else if (pTreeEntry->isBranch()) {
                uFlags = uFlags | Qt::ItemIsDragEnabled | Qt::ItemIsDropEnabled;
            }
            else if (pTreeEntry->isLeave()) {
                uFlags = uFlags | Qt::ItemIsDragEnabled;
            }
        }
        if (i_modelIdx.column() == EColumnTreeEntryName) {
            if (m_bNamesAreEditable) {
                if (!pTreeEntry->isRoot()) {
                    uFlags = uFlags | Qt::ItemIsEditable;
                }
            }
            uFlags = uFlags | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable;
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(qItemFlags2Str(uFlags));
    }
    #endif
    return uFlags;
}

//------------------------------------------------------------------------------
Qt::DropActions CIdxTreeModel::supportedDropActions() const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "supportedDropActions",
        /* strMethodInArgs    */ "" );
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(qDropActions2Str(m_supportedDropActions));
    }
    #endif
    return m_supportedDropActions;
}

//------------------------------------------------------------------------------
QVariant CIdxTreeModel::data(const QModelIndex& i_modelIdx, int i_iRole) const
//------------------------------------------------------------------------------
{
    EColumn clm = static_cast<EColumn>(i_modelIdx.column());
    int iRole = i_iRole;
    if (i_iRole >= static_cast<int>(ERole::FirstDataColumnRole)) {
        clm = role2Column(i_iRole);
        iRole = Qt::DisplayRole;
    }

    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs  = "ModelIdx {" + modelIdx2Str(i_modelIdx, i_iRole) + "}" +
            ", Role: " + QString::number(i_iRole) + " (" + role2Str(i_iRole) + ")";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "data",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    static QSet<int> s_rolesHandled = {
        Qt::DisplayRole,
        Qt::DecorationRole,
        Qt::ToolTipRole,
        static_cast<int>(ERole::Sort),
        static_cast<int>(ERole::ImageUrl),
        static_cast<int>(ERole::Type)
    };

    QVariant varData;
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if ((pTreeEntry != nullptr) && s_rolesHandled.contains(iRole)) {
        switch (clm)
        {
            case EColumnTreeEntryName:
            {
                if (iRole == static_cast<int>(ERole::Type)) {
                    varData = QLatin1String("string");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole
                    || iRole == Qt::ToolTipRole || iRole == Qt::ForegroundRole)
                {
                    QString strKeyInTree = pTreeEntry->keyInTree();
                    if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                        varData = pTreeEntry->name();
                    }
                    else if (iRole == Qt::ToolTipRole) {
                        QString strData = "KeyInTree: " + strKeyInTree +
                            "\nKeyInParentBranch: " + pTreeEntry->keyInParentBranch() +
                            "\nIdxInTree: " + QString::number(pTreeEntry->indexInTree()) +
                            "\nIdxInParentBranch: " + QString::number(pTreeEntry->indexInParentBranch());
                        varData = strData;
                    }
                }
                else if (iRole == Qt::DecorationRole) {
                    varData = getIcon(pTreeEntry->entryTypeSymbol());
                }
                break;
            }
            case EColumnTreeEntryNameDecorated:
            {
                if (iRole == static_cast<int>(ERole::Type)) {
                    varData = QLatin1String("imageUrl");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::DecorationRole) {
                    QString strUrl = getImageUrl(pTreeEntry->entryTypeSymbol());
                    if (strUrl.startsWith(":") ) {
                        strUrl.insert(0, "qrc");
                    }
                    else if (!strUrl.startsWith("qrc:") ) {
                        strUrl.insert(0, "qrc:");
                    }
                    varData = strUrl;
                }
                break;
            }
            case EColumnTreeEntryTypeImageUrl:
            {
                if (iRole == static_cast<int>(ERole::Type)) {
                    varData = QLatin1String("imageUrl");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::DecorationRole) {
                    QString strUrl = getImageUrl(pTreeEntry->entryTypeSymbol());
                    if (strUrl.startsWith(":") ) {
                        strUrl.insert(0, "qrc");
                    }
                    else if (!strUrl.startsWith("qrc:") ) {
                        strUrl.insert(0, "qrc:");
                    }
                    varData = strUrl;
                }
                break;
            }
            case EColumnTreeEntryTypeIcon:
            {
                if (iRole == static_cast<int>(ERole::Type)) {
                    varData = QLatin1String("icon");
                }
                else if (iRole == Qt::DisplayRole) {
                }
                else if (i_iRole == Qt::DecorationRole) {
                    varData = getIcon(pTreeEntry->entryTypeSymbol());
                }
                break;
            }
            case EColumnTreeEntryType:
            {
                if (iRole == static_cast<int>(ERole::Type)) {
                    varData = QLatin1String("string");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                    varData = pTreeEntry->entryType2Str();
                }
                break;
            }
            case EColumnInternalId:
            {
                if (iRole == static_cast<int>(ERole::Type)) {
                    varData = QLatin1String("string");
                }
                else if (iRole == Qt::DisplayRole) {
                    varData = QString::number(i_modelIdx.internalId()) + " (" + pointer2Str(i_modelIdx.internalPointer()) + ")";
                }
                break;
            }
            case EColumnIdxInTree:
            {
                if (iRole == static_cast<int>(ERole::Type)) {
                    varData = QLatin1String("int");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                    varData = pTreeEntry->indexInTree();
                }
                break;
            }
            case EColumnIdxInParentBranch:
            {
                if (iRole == static_cast<int>(ERole::Type)) {
                    varData = QLatin1String("int");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                    varData = pTreeEntry->indexInParentBranch();
                }
                break;
            }
            case EColumnKeyInTree:
            {
                if (iRole == static_cast<int>(ERole::Type)) {
                    varData = QLatin1String("string");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                    varData = pTreeEntry->keyInTree();
                }
                break;
            }
            case EColumnKeyInParentBranch:
            {
                if (iRole == static_cast<int>(ERole::Type)) {
                    varData = QLatin1String("string");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                    varData = pTreeEntry->keyInParentBranch();
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(varData.toString());
    }
    #endif
    return varData;
}

//------------------------------------------------------------------------------
bool CIdxTreeModel::setData(
    const QModelIndex& i_modelIdx, const QVariant& i_varData, int i_iRole)
//------------------------------------------------------------------------------
{
    EColumn clm = static_cast<EColumn>(i_modelIdx.column());
    int iRole = i_iRole;
    if (i_iRole >= static_cast<int>(ERole::FirstDataColumnRole)) {
        clm = role2Column(i_iRole);
        iRole = Qt::DisplayRole;
    }

    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs  = "ModelIdx {" + modelIdx2Str(i_modelIdx, i_iRole) + "}" +
            ", Data: " + i_varData.toString() +
            ", Role: " + QString::number(i_iRole) + " (" + role2Str(i_iRole) + ")";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    bool bOk = false;
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        switch (clm)
        {
            case EColumnTreeEntryName:
            {
                if (iRole == Qt::EditRole) {
                    if (!pTreeEntry->isRoot()) {
                        QString strKeyInTree = pTreeEntry->keyInTree();
                        QString strNameNew = i_varData.toString();

                        // "canSetData" should have been called before to verify that the name can be changed.
                        if (pTreeEntry->name().compare(strNameNew, Qt::CaseInsensitive) != 0) {
                            try {
                                m_pIdxTreeOrig->rename(strKeyInTree, strNameNew);
                                bOk = true;
                            }
                            catch (CException*) {
                            }
                        }
                    }
                }
                else if (iRole == Qt::CheckStateRole) {
                    //Qt::CheckState checkState = static_cast<Qt::CheckState>(i_varData.toInt());
                    //bool bIsSelected = (checkState == Qt::Checked);
                    //setIsSelected(pTreeEntry, bIsSelected, true);
                    //bOk = true;
                }
                break;
            }
            case EColumnTreeEntryNameDecorated:
            {
                break;
            }
            case EColumnTreeEntryTypeImageUrl:
            {
                break;
            }
            case EColumnTreeEntryTypeIcon:
            {
                break;
            }
            case EColumnTreeEntryType:
            {
                break;
            }
            case EColumnInternalId:
            {
                break;
            }
            case EColumnIdxInTree:
            {
                break;
            }
            case EColumnIdxInParentBranch:
            {
                break;
            }
            case EColumnKeyInTree:
            {
                break;
            }
            case EColumnKeyInParentBranch:
            {
                break;
            }
            default:
            {
                break;
            }
        }
    }

    if (bOk) {
        // Please note that if the name has been changed there is no need to emit the
        // dataChanged signal here. The index tree will change the name of the node and
        // will emit the signals in the following order:
        // - treeEntryAboutToBeRenamed
        // - treeEntryKeyInTreeChanged
        // - treeEntryRenamed
        // This model is connected to the "treeEntryKeyInTreeChanged" signal
        // and emits the dataChanged signal for the changed tree node.
        // Please note that the index tree may be changed by anyone else
        // and not just be this model so this is the way it has to be.
        // But emitting the signal in case any other attribute has been changed
        // (e.g. the selection state) the data changed signal must be emitted.
        // So we do it here for all attributes.
        emit_dataChanged(i_modelIdx, i_modelIdx);
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bool2Str(bOk));
    }
    #endif
    return bOk;
}

/*==============================================================================
public: // overridables of base class QAbstractItemModel
==============================================================================*/

//------------------------------------------------------------------------------
QStringList CIdxTreeModel::mimeTypes() const
//------------------------------------------------------------------------------
{
    QStringList strlstTypes;
    strlstTypes << "application/vnd.text.list";
    return strlstTypes;
}

//------------------------------------------------------------------------------
QMimeData* CIdxTreeModel::mimeData( const QModelIndexList& i_arModelIdxs ) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal))
    {
        strMthInArgs = "ModelIdxs [" + QString::number(i_arModelIdxs.count()) + "]";
        if (i_arModelIdxs.count() > 0) {
            strMthInArgs += "(";
            for (int idx = 0; idx < i_arModelIdxs.count(); ++idx) {
                if (idx > 0 ) strMthInArgs += ", ";
                strMthInArgs += "[" + QString::number(idx) + ": " +
                    "{" + modelIdx2Str(i_arModelIdxs[idx]) + "}]";
            }
            strMthInArgs += ")";
        }
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "mimeData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QMimeData* pMimeData = new QMimeData();
    QByteArray byteArr;
    QDataStream stream(&byteArr, QIODevice::WriteOnly);

    for (const QModelIndex& modelIdx : i_arModelIdxs) {
        if (modelIdx.isValid()) {
            const CIdxTreeEntry* pTreeEntry = static_cast<const CIdxTreeEntry*>(modelIdx.internalPointer());
            QString strItem = pTreeEntry->keyInTree();
            stream << strItem;
        }
    }
    pMimeData->setData("application/vnd.text.list", byteArr);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(qMimeData2Str(pMimeData));
    }
    #endif
    return pMimeData;
}

//------------------------------------------------------------------------------
bool CIdxTreeModel::canDropMimeData(
    const QMimeData* i_pMimeData,
    Qt::DropAction i_dropAction,
    int i_iRow,
    int i_iClm,
    const QModelIndex& i_modelIdxParent ) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal))
    {
        strMthInArgs = "MimeData {" + qMimeData2Str(i_pMimeData) + "}" +
            ", DropAction: " + qDropActions2Str(i_dropAction) +
            ", Row: " + QString::number(i_iRow) +
            ", Clm: " + QString::number(i_iClm) +
            ", ModelIdxParent {" + modelIdx2Str(i_modelIdxParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "canDropMimeData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    bool bCanDrop = false;
    if (i_dropAction != Qt::IgnoreAction && i_pMimeData->hasFormat("application/vnd.text.list") && i_modelIdxParent.isValid()) {
        QByteArray byteArr = i_pMimeData->data("application/vnd.text.list");
        QDataStream stream(&byteArr, QIODevice::ReadOnly);
        QStringList strlstItems;
        while (!stream.atEnd()) {
            QString strItem;
            stream >> strItem;
            strlstItems << strItem;
        }

        // When row and column are -1 it means that the dropped data should be considered
        // as dropped directly on parent. Usually this will mean appending the data as
        // child items of parent.
        // If row and column are greater than or equal zero, it means that the drop occurred
        // just before the specified row and column in the specified parent.
        CIdxTreeEntry* pBranchParent = static_cast<CIdxTreeEntry*>(i_modelIdxParent.internalPointer());
        if (pBranchParent != nullptr) {
            SErrResultInfo errResultInfo;
            if (strlstItems.size() > 0) {
                bCanDrop = true;
            }
            for (auto strKeyInTree : strlstItems) {
                CIdxTreeEntry* pTreeEntryDropped = m_pIdxTreeOrig->findEntry(strKeyInTree);
                if (pTreeEntryDropped == nullptr) {
                    bCanDrop = false;
                }
                else {
                    if (i_dropAction & Qt::CopyAction) {
                        errResultInfo = m_pIdxTreeOrig->canCopy(pTreeEntryDropped, pBranchParent, i_iRow);
                        if (errResultInfo.getResult() == EResultObjAlreadyInList) {
                            // If an object with the same name already belongs to the branch the
                            // entry can be copied but must be renamed before.
                            bCanDrop = true;
                        }
                        else {
                            bCanDrop = !errResultInfo.isErrorResult();
                        }
                    }
                    else if (i_dropAction & Qt::MoveAction) {
                        errResultInfo = m_pIdxTreeOrig->canMove(pTreeEntryDropped, pBranchParent, i_iRow);
                        bCanDrop = !errResultInfo.isErrorResult();
                    }
                }
                if (!bCanDrop) {
                    break;
                }
            }
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bool2Str(bCanDrop));
    }
    #endif
    return bCanDrop;
}

//------------------------------------------------------------------------------
bool CIdxTreeModel::dropMimeData(
    const QMimeData* i_pMimeData,
    Qt::DropAction i_dropAction,
    int i_iRow,
    int i_iClm,
    const QModelIndex& i_modelIdxParent )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "MimeData {" + qMimeData2Str(i_pMimeData) + "}" +
            ", DropAction: " + qDropActions2Str(i_dropAction) +
            ", Row: " + QString::number(i_iRow) +
            ", Clm: " + QString::number(i_iClm) +
            ", ModelIdxParent {" + modelIdx2Str(i_modelIdxParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "dropMimeData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    bool bDropped = false;
    bool bCanDrop = canDropMimeData(i_pMimeData, i_dropAction, i_iRow, i_iClm, i_modelIdxParent);
    if (bCanDrop && i_dropAction != Qt::IgnoreAction) {
        QByteArray byteArr = i_pMimeData->data("application/vnd.text.list");
        QDataStream stream(&byteArr, QIODevice::ReadOnly);
        QStringList strlstItems;
        while (!stream.atEnd()) {
            QString strItem;
            stream >> strItem;
            strlstItems << strItem;
        }

        // When row and column are -1 it means that the dropped data should be considered
        // as dropped directly on parent. Usually this will mean appending the data as
        // child items of parent.
        // If row and column are greater than or equal zero, it means that the drop occurred
        // just before the specified row and column in the specified parent.
        CIdxTreeEntry* pBranchParent = static_cast<CIdxTreeEntry*>(i_modelIdxParent.internalPointer());

        //CIdxTreeEntry* pTreeEntrySuccessor = nullptr;
        //if (pBranchParent != nullptr) {
        //    if (i_iRow >= 0 && i_iRow < pBranchParent->count()) {
        //        pTreeEntrySuccessor = pBranchParent->at(i_iRow);
        //    }
        //}

        for (auto strKeyInTree : strlstItems) {
            CIdxTreeEntry* pTreeEntryDropped = m_pIdxTreeOrig->findEntry(strKeyInTree);
            if (pTreeEntryDropped != nullptr) {
                if (i_dropAction & Qt::CopyAction) {
                    m_pIdxTreeOrig->copy(pTreeEntryDropped, pBranchParent, i_iRow);
                }
                else if (i_dropAction & Qt::MoveAction) {
                    m_pIdxTreeOrig->move(pTreeEntryDropped, pBranchParent, i_iRow);
                }
            }
        }
        bDropped = true;
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bool2Str(bDropped));
    }
    #endif
    return bDropped;
}

/*==============================================================================
public: // instance methods for editing data
==============================================================================*/

//------------------------------------------------------------------------------
SErrResultInfo CIdxTreeModel::canSetData(
    const QModelIndex& i_modelIdx, const QVariant& i_varData, int i_iRole ) const
//------------------------------------------------------------------------------
{
    EColumn clm = static_cast<EColumn>(i_modelIdx.column());
    int iRole = i_iRole;
    if (i_iRole >= static_cast<int>(ERole::FirstDataColumnRole)) {
        clm = role2Column(i_iRole);
        iRole = Qt::DisplayRole;
    }

    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + modelIdx2Str(i_modelIdx, i_iRole) + "}" +
            ", Data: " + i_varData.toString() +
            ", Role: " + QString::number(i_iRole) + " (" + role2Str(i_iRole) + ")";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "canSetData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    QString strMth = "setData";
    SErrResultInfo errResultInfo = ErrResultInfoError(strMth, EResultInvalidMethodCall, "Value cannot be changed");
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        switch (clm)
        {
            case EColumnTreeEntryName:
            {
                if (iRole == Qt::EditRole) {
                    if (!pTreeEntry->isRoot()) {
                        QString strKeyInTree = pTreeEntry->keyInTree();
                        QString strNameNew = i_varData.toString();
                        if (pTreeEntry->name().compare(strNameNew, Qt::CaseInsensitive) == 0) {
                            // No problem to set data if name has not been changed.
                            errResultInfo = ErrResultSuccess;
                        }
                        else {
                            errResultInfo = m_pIdxTreeOrig->canRename(strKeyInTree, strNameNew);
                        }
                    }
                }
                break;
            }
            case EColumnTreeEntryNameDecorated:
            {
                break;
            }
            case EColumnTreeEntryTypeImageUrl:
            {
                break;
            }
            case EColumnTreeEntryTypeIcon:
            {
                break;
            }
            case EColumnTreeEntryType:
            {
                break;
            }
            case EColumnInternalId:
            {
                break;
            }
            case EColumnIdxInTree:
            {
                break;
            }
            case EColumnIdxInParentBranch:
            {
                break;
            }
            case EColumnKeyInTree:
            {
                break;
            }
            case EColumnKeyInParentBranch:
            {
                break;
            }
            default:
            {
                break;
            }
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(errResultInfo.toString());
    }
    #endif
    return errResultInfo;
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CIdxTreeModel::onIdxTreeAboutToBeDestroyed()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeAboutToBeDestroyed",
        /* strMethodInArgs    */ "" );
    #endif

    _beginResetModel();
    if (m_pIdxTreeClone != nullptr) {
        delete m_pIdxTreeClone;
        m_pIdxTreeClone = nullptr;
    }
    m_pIdxTreeOrig = nullptr;
    _endResetModel();
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief This slot is called before an entry is added to the original index tree.

    @note Adding an entry to the index tree must be split into two parts to fulfill
          a requirement of Qt's abstract item model.
          When inserting rows, "beginInsertRows" must be called BEFORE inserting data
          into the model's underlying data store as this function emits the
          "rowsAboutToBeInserted" signal which connected views (or proxies) must handle
          before the data is inserted. Otherwise, the views may end up in an invalid state.
          Proxies are calling "rowCount" if "rowsAboutToBeInserted" is emitted expecting
          the OLD number of rows below the given parent's model index. If not so, the view
          will show empty lines because invalid proxy states and the system may crash when
          clicking into the view or further modifying the underlying data store.

    @note If the underlying data (the index tree) may be concurrently modified by different
          threads so that entries may also be removed during runtime, it may theoretically
          happen that the entry already has been deleted again if one of the two slots
          "onIdxTreeEntryAboutToBeAdded" or "onIdxTreeEntryAdded" is executed as those slots
          have been queued. If "beginInserRows" has been called, also "endInsertRows" must
          follow and the model (also the proxies) must be able to provide valid model indexes
          for the added (but maybe already deleted) entry. For this, if entries may be removed
          by different threads, an entry will be added to the cloned index tree on executing
          the "aboutToBeAdded" slot. If the entry has not been deleted by executing the "added"
          slot, the data from the original entry will be assigned to the already added entry
          of the cloned index tree. If the entry is no longer existing, the model is still able
          to provide an index for the temporarily added entry, but the indicated data is wrong.
          But this is not a problem, as the entry will be removed anyway.

    @param [in] i_entryType
        Range [Branch, Leave]
        Type of the new entry.
    @param [in] i_strName
        Name of the new entry.
    @param [in] i_strTargetBranchPath
        Path to the target branch the new entry will be added to.
    @param [in] i_idxInTargetBranch
        Index in the list of childs of the target branch the new entry will be added to.
*/
void CIdxTreeModel::onIdxTreeEntryAboutToBeAdded(
    CIdxTreeEntry::EEntryType i_entryType, const QString& i_strName,
    const QString& i_strTargetBranchPath, int i_idxInTargetBranch)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Name: " + i_strName + ", Type: " + CIdxTreeEntry::entryType2Str(i_entryType) +
            ", TargetBranch {" + i_strTargetBranchPath + ", Idx: " + QString::number(i_idxInTargetBranch) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeEntryAboutToBeAdded",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    // It is not necessary to call beginInsert/endInsertRows if the model is reset.
    if (!m_bEndResetModelPending) {
        CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
        CIdxTreeEntry* pTargetParentBranch = nullptr;
        if (i_strTargetBranchPath.isEmpty()) {
            pTargetParentBranch = getRootEntry();
        }
        else {
            pTargetParentBranch = findBranch(i_strTargetBranchPath);
        }
        if (pTargetParentBranch != nullptr) {
            int indexInParentBranch = i_idxInTargetBranch;
            if ((indexInParentBranch < 0) || (indexInParentBranch > pTargetParentBranch->count())) {
                indexInParentBranch = pTargetParentBranch->count();
            }
            int indexInParentOfTargetParentBranch = pTargetParentBranch->isRoot() ? 0 : pTargetParentBranch->indexInParentBranch();
            QModelIndex modelIdxParent = _createIndex(indexInParentOfTargetParentBranch, 0, pTargetParentBranch);
            _beginInsertRows(modelIdxParent, indexInParentBranch, indexInParentBranch);
            // See note in method description:
            // To support concurrent, multi threaded access to the model where entries may be deleted
            // at any time, an entry will be added to the cloned index tree which can be accessed if
            // "onIdxTreeEntryAdded" is called.
            if (m_pIdxTreeClone != nullptr) {
                CIdxTreeEntry* pTreeEntry = nullptr;
                if (i_entryType == CIdxTreeEntry::EEntryType::Branch) {
                    pTreeEntry = m_pIdxTreeClone->createBranch(i_strName);
                }
                else if (i_entryType == CIdxTreeEntry::EEntryType::Leave) {
                    pTreeEntry = m_pIdxTreeClone->createLeave(i_strName);
                }
                if (pTreeEntry != nullptr) {
                    m_pIdxTreeClone->add(pTreeEntry, pTargetParentBranch);
                }
            }
        }
    }
}

//------------------------------------------------------------------------------
/*! @brief This slot is called after an entry has been added to the original index tree.

    @note See notes at method "onIdxTreeEntryAboutToBeAdded" why adding
          an entry to the original index tree must be split into an
          "aboutToBeAdded" and "added" signal to handle multithreaded and
          concurrent access to the original index tree.
*/
void CIdxTreeModel::onIdxTreeEntryAdded(const QString& i_strKeyInTree)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_strKeyInTree;
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeEntryAdded",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    CIdxTreeEntry* pTreeEntryOrig = nullptr;
    if (m_pIdxTreeOrig != nullptr) {
        pTreeEntryOrig = m_pIdxTreeOrig->findEntry(i_strKeyInTree);
    }
    if (pTreeEntryOrig != nullptr) {
        if (m_pIdxTreeClone != nullptr) {
            // See note in method description:
            // To support concurrent, multi threaded access to the model where entries may be deleted
            // at any time, an entry has already been added to the cloned index tree if "aboutToBeAdded"
            // was executed which can be accessed if "onIdxTreeEntryAdded" is called.
            CIdxTreeEntry* pTreeEntry = m_pIdxTreeClone->findEntry(i_strKeyInTree);
            if (pTreeEntry == nullptr) {
                throw CException(__FILE__, __LINE__, EResultInternalProgramError, i_strKeyInTree);
            }
            pTreeEntry->assign(*pTreeEntryOrig);
        }
        if (m_bEndInsertRowsPending) {
            _endInsertRows();
        }
        if (pTreeEntryOrig->isRoot() || pTreeEntryOrig->isBranch()) {
            for (int idxEntry = 0; idxEntry < pTreeEntryOrig->size(); ++idxEntry) {
                CIdxTreeEntry* pTreeEntryChild = pTreeEntryOrig->at(idxEntry);
                onIdxTreeEntryAboutToBeAdded(
                    pTreeEntryChild->type(), pTreeEntryChild->name(),
                    pTreeEntryOrig->path(), pTreeEntryOrig->count());
                onIdxTreeEntryAdded(pTreeEntryChild->keyInTree());
            }
        }
    }
}

//------------------------------------------------------------------------------
/*! 
*/
void CIdxTreeModel::onIdxTreeEntryChanged(const QString& i_strKeyInTree)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_strKeyInTree;
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeEntryChanged",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    // If the index tree was cloned, the changes of the original tree entry
    // got to be taken over to the cloned tree entry. But here we don't know
    // which property has been changed. To update the cloned entries, this
    // method has to be implemented by derived classes.
    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    CIdxTreeEntry* pTreeEntry = findEntry(i_strKeyInTree);
    if (pTreeEntry != nullptr) {
        if (m_pIdxTreeClone != nullptr) {
            CIdxTreeEntry* pTreeEntryOrig = m_pIdxTreeOrig->findEntry(i_strKeyInTree);
            if (pTreeEntryOrig != nullptr) {
                pTreeEntry->assign(*pTreeEntryOrig);
            }
        }
        QModelIndex modelIdxTL = index(i_strKeyInTree, 0);
        QModelIndex modelIdxBR = index(i_strKeyInTree, columnCount()-1);
        emit_dataChanged(modelIdxTL, modelIdxBR);
    }
}

//------------------------------------------------------------------------------
void CIdxTreeModel::onIdxTreeEntryAboutToBeRemoved(
    const QString& i_strKeyInTree, int i_idxInTree )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Key: " + i_strKeyInTree + ", Idx: " + QString::number(i_idxInTree);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeEntryAboutToBeRemoved",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    CIdxTreeEntry* pTreeEntry = findEntry(i_strKeyInTree);
    // Please note that the model may not contain each index tree entry as a filter
    // may have been applied.
    if (pTreeEntry != nullptr) {
        CIdxTreeEntry* pParentBranch = pTreeEntry->parentBranch();
        QModelIndex modelIdxParent;
        if (pParentBranch != nullptr) {
            // The roots row index is always 0 (see invalid QModelIndex for root) whereas the
            // indexInParentBranch for the root is -1. We need to correct this here for the modelIndex.
            int parentsIndexInParentBranch = pParentBranch->isRoot() ? 0 : pParentBranch->indexInParentBranch();
            modelIdxParent = _createIndex(parentsIndexInParentBranch, 0, pParentBranch);
        }
        int indexInParentBranch = pTreeEntry->isRoot() ? 0 : pTreeEntry->indexInParentBranch();
        _beginRemoveRows(modelIdxParent, indexInParentBranch, indexInParentBranch);
        if (m_pIdxTreeClone != nullptr) {
            if (pTreeEntry->isBranch()) {
                clear(pTreeEntry);
            }
            m_pIdxTreeClone->remove(pTreeEntry);
            delete pTreeEntry;
            pTreeEntry = nullptr;
        }
    }
}

//------------------------------------------------------------------------------
void CIdxTreeModel::onIdxTreeEntryRemoved()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeEntryRemoved",
        /* strMethodInArgs    */ "" );
    #endif

    if (m_bEndRemoveRowsPending) {
        _endRemoveRows();
    }
}

//------------------------------------------------------------------------------
/*! 
*/
void CIdxTreeModel::onIdxTreeEntryAboutToBeMoved(
    const QString& i_strKeyInTreeOld, int i_idxInSourceBranch,
    const QString& i_strTargetBranchPath, int i_idxInTargetBranch)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Source {Key: " + i_strKeyInTreeOld +
                ", IdxInBranch: " + QString::number(i_idxInSourceBranch) + "}" +
            ", Target {BranchPath: " + i_strTargetBranchPath +
                ", IdxInBranch: " + QString::number(i_idxInTargetBranch) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeEntryAboutToBeMoved",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    CIdxTreeEntry* pTreeEntry = findEntry(i_strKeyInTreeOld);
    CIdxTreeEntry* pSourceParentBranch = pTreeEntry->parentBranch();
    CIdxTreeEntry* pTargetParentBranch = findBranch(i_strTargetBranchPath);
    if ((pTreeEntry != nullptr) && (pSourceParentBranch != nullptr) && (pTargetParentBranch != nullptr)) {
        int indexInParentOfSourceParentBranch = pSourceParentBranch->isRoot() ? 0 : pSourceParentBranch->indexInParentBranch();
        QModelIndex modelIdxSourceParentBranch = _createIndex(indexInParentOfSourceParentBranch, 0, pSourceParentBranch);
        int indexInParentOfTargetParentBranch = pTargetParentBranch->isRoot() ? 0 : pTargetParentBranch->indexInParentBranch();
        QModelIndex modelIdxTargetParentBranch = _createIndex(indexInParentOfTargetParentBranch, 0, pTargetParentBranch);
        m_bEndMoveRowsPending = _beginMoveRows(
            modelIdxSourceParentBranch, i_idxInSourceBranch, i_idxInSourceBranch,
            modelIdxTargetParentBranch, i_idxInTargetBranch);
        if (m_pIdxTreeClone != nullptr) {
            m_pIdxTreeClone->move(pTreeEntry, pTargetParentBranch, i_idxInTargetBranch);
        }
        if (!m_bEndMoveRowsPending) {
            QString strAddErrInfo = "Could not move row " + i_strKeyInTreeOld +
                " from index " + QString::number(i_idxInSourceBranch) +
                " to " + i_strTargetBranchPath + " with index " + QString::number(i_idxInTargetBranch);
            throw CException(__FILE__, __LINE__, EResultInvalidMethodCall, strAddErrInfo);
        }
    }
}

//------------------------------------------------------------------------------
/*! 
*/
void CIdxTreeModel::onIdxTreeEntryMoved()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeEntryMoved",
        /* strMethodInArgs    */ "" );
    #endif

    if (m_bEndMoveRowsPending) {
        _endMoveRows();
    }
}

//------------------------------------------------------------------------------
/*! 
*/
void CIdxTreeModel::onIdxTreeEntryAboutToBeRenamed(
    const QString& i_strKeyInTree, const QString& i_strNameOld, const QString& i_strNameNew)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Key: " + i_strKeyInTree +
            "Name {Old: " + i_strNameOld + ", New: " + i_strNameNew + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeEntryAboutToBeRenamed",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    CIdxTreeEntry* pTreeEntry = findEntry(i_strKeyInTree);
    if (pTreeEntry != nullptr) {
        if (m_pIdxTreeClone != nullptr) {
            m_pIdxTreeClone->rename(pTreeEntry, i_strNameNew);
        }
        QModelIndex modelIdxTL = _createIndex(pTreeEntry->indexInParentBranch(), 0, pTreeEntry);
        QModelIndex modelIdxBR = _createIndex(pTreeEntry->indexInParentBranch(), columnCount()-1, pTreeEntry);
        emit_dataChanged(modelIdxTL, modelIdxBR);
        m_bEndRenameRowsPending = true;
    }
}

//------------------------------------------------------------------------------
/*! 
*/
void CIdxTreeModel::onIdxTreeEntryRenamed()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeEntryRenamed",
        /* strMethodInArgs    */ "" );
    #endif

    if (m_bEndRenameRowsPending) {
        m_bEndRenameRowsPending = false;
    }
}

/*==============================================================================
protected: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CIdxTreeModel::clear(CIdxTreeEntry* i_pBranch, bool i_bDestroyTreeEntries)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Branch: " + QString(i_pBranch == nullptr ? "nullptr" : i_pBranch->keyInTree()) +
            ", DestroyEntries: " + bool2Str(i_bDestroyTreeEntries);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "clear",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (i_pBranch == nullptr) {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, "i_pBranch == nullptr");
    }
    if (m_pIdxTreeClone == nullptr) {
        throw CException(__FILE__, __LINE__, EResultInternalProgramError);
    }

    //if (m_bIsAboutToBeDestroyed) {
    //    // Do not send model signals upon destruction as views are already invalid
    //    // or are also being destroyed.
    //    if (m_pIdxTreeClone != nullptr) {
    //        // RAPID destruction without model signals. Remove all entries from the map.
    //        QVector<CIdxTreeEntry*> entriesToDelete;
    //        entriesToDelete.reserve(m_pIdxTreeClone->treeEntriesVec().size());

    //        // Collect all entries recursively
    //        collectEntriesRecursive(i_pBranch, entriesToDelete);

    //        // Remove parent references (prevents remove() in destructor)
    //        for (CIdxTreeEntry* pTreeEntry : entriesToDelete) {
    //            pTreeEntry->setParentBranch(nullptr);
    //        }

    //        // Clear array without individual remove() calls
    //        i_pBranch->clearWithoutDelete();

    //        // Now delete all entries
    //        if (i_bDestroyTreeEntries) {
    //            for (CIdxTreeEntry* pTreeEntry : entriesToDelete) {
    //                delete pTreeEntry;
    //                pTreeEntry = nullptr;
    //            }
    //        }
    //    }
    //}
    //else
    if (!i_pBranch->empty()) {
        // Normal deletion: Send model signals
        for (int idxEntry = i_pBranch->count()-1; idxEntry >= 0; --idxEntry) {
            CIdxTreeEntry* pTreeEntry = i_pBranch->at(idxEntry);
            if (pTreeEntry->isBranch()) {
                clear(pTreeEntry, i_bDestroyTreeEntries);
            }
            remove(pTreeEntry);
            if (i_bDestroyTreeEntries) {
                delete pTreeEntry;
                pTreeEntry = nullptr;
            }
        }
    }
}

//------------------------------------------------------------------------------
#pragma message(__TODO__"Check if this method is really necessary or whether it is sufficient to disconnect the signals")
void CIdxTreeModel::collectEntriesRecursive(
    CIdxTreeEntry* i_pBranch, QVector<CIdxTreeEntry*>& io_arEntries)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Branch: " + QString(i_pBranch == nullptr ? "nullptr" : i_pBranch->keyInTree());
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "collectEntriesRecursive",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (i_pBranch == nullptr) {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, "i_pBranch == nullptr");
    }
    if (m_pIdxTreeClone == nullptr) {
        throw CException(__FILE__, __LINE__, EResultInternalProgramError);
    }

    for (int idxEntry = 0; idxEntry < i_pBranch->count(); ++idxEntry) {
        CIdxTreeEntry* pTreeEntry = i_pBranch->at(idxEntry);
        io_arEntries.append(pTreeEntry);
        if (pTreeEntry->isBranch()) {
            collectEntriesRecursive(pTreeEntry, io_arEntries);
        }
    }
}

//------------------------------------------------------------------------------
void CIdxTreeModel::remove(CIdxTreeEntry* i_pTreeEntry)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TreeEntry: " + QString(i_pTreeEntry == nullptr ? "nullptr" : i_pTreeEntry->keyInTree());
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "remove",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (i_pTreeEntry == nullptr) {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, "i_pTreeEntry == nullptr");
    }
    if (m_pIdxTreeClone == nullptr) {
        throw CException(__FILE__, __LINE__, EResultInternalProgramError);
    }

    if (!i_pTreeEntry->isRoot()) {
        CIdxTreeEntry* pParentBranch = i_pTreeEntry->parentBranch();
        int idxInParentBranch = i_pTreeEntry->indexInParentBranch();
        if ((pParentBranch != nullptr) && (idxInParentBranch >= 0)) {
            int parentsIndexInParentBranch = pParentBranch->isRoot() ? 0 : pParentBranch->indexInParentBranch();
            QModelIndex modelIdxParent = _createIndex(parentsIndexInParentBranch, 0, pParentBranch);
            _beginRemoveRows(modelIdxParent, idxInParentBranch, idxInParentBranch);
            QString strKeyInTree = i_pTreeEntry->keyInTree();
            pParentBranch->removeChild(i_pTreeEntry);
            _endRemoveRows();
        }
    }
}

//------------------------------------------------------------------------------
void CIdxTreeModel::connectWithIdxTreeSignals(CIdxTree* i_pIdxTree)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString(i_pIdxTree == nullptr ? "nullptr" : i_pIdxTree->objectName());
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "connectWithIdxTreeSignals",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (i_pIdxTree != nullptr) {
        QObject::connect(
            i_pIdxTree, &CIdxTree::aboutToBeDestroyed,
            this, &CIdxTreeModel::onIdxTreeAboutToBeDestroyed);
        QObject::connect(
            i_pIdxTree, &CIdxTree::treeEntryAboutToBeAdded,
            this, &CIdxTreeModel::onIdxTreeEntryAboutToBeAdded);
        QObject::connect(
            i_pIdxTree, &CIdxTree::treeEntryAdded,
            this, &CIdxTreeModel::onIdxTreeEntryAdded);
        QObject::connect(
            i_pIdxTree, &CIdxTree::treeEntryChanged,
            this, &CIdxTreeModel::onIdxTreeEntryChanged);
        QObject::connect(
            i_pIdxTree, &CIdxTree::treeEntryAboutToBeRemoved,
            this, &CIdxTreeModel::onIdxTreeEntryAboutToBeRemoved);
        QObject::connect(
            i_pIdxTree, &CIdxTree::treeEntryRemoved,
            this, &CIdxTreeModel::onIdxTreeEntryRemoved);
        QObject::connect(
            i_pIdxTree, &CIdxTree::treeEntryAboutToBeMoved,
            this, &CIdxTreeModel::onIdxTreeEntryAboutToBeMoved);
        QObject::connect(
            i_pIdxTree, &CIdxTree::treeEntryMoved,
            this, &CIdxTreeModel::onIdxTreeEntryMoved);
        QObject::connect(
            i_pIdxTree, &CIdxTree::treeEntryAboutToBeRenamed,
            this, &CIdxTreeModel::onIdxTreeEntryAboutToBeRenamed);
        QObject::connect(
            i_pIdxTree, &CIdxTree::treeEntryRenamed,
            this, &CIdxTreeModel::onIdxTreeEntryRenamed);
    }
}

//------------------------------------------------------------------------------
void CIdxTreeModel::disconnectFromIdxTreeSignals(CIdxTree* i_pIdxTree)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString(i_pIdxTree == nullptr ? "nullptr" : i_pIdxTree->objectName());
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "disconnectFromIdxTreeSignals",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (i_pIdxTree != nullptr) {
        QObject::disconnect(
            i_pIdxTree, &CIdxTree::aboutToBeDestroyed,
            this, &CIdxTreeModel::onIdxTreeAboutToBeDestroyed);
        QObject::connect(
            i_pIdxTree, &CIdxTree::treeEntryAboutToBeAdded,
            this, &CIdxTreeModel::onIdxTreeEntryAboutToBeAdded);
        QObject::disconnect(
            i_pIdxTree, &CIdxTree::treeEntryAdded,
            this, &CIdxTreeModel::onIdxTreeEntryAdded);
        QObject::disconnect(
            i_pIdxTree, &CIdxTree::treeEntryChanged,
            this, &CIdxTreeModel::onIdxTreeEntryChanged);
        QObject::disconnect(
            i_pIdxTree, &CIdxTree::treeEntryAboutToBeRemoved,
            this, &CIdxTreeModel::onIdxTreeEntryAboutToBeRemoved);
        QObject::disconnect(
            i_pIdxTree, &CIdxTree::treeEntryRemoved,
            this, &CIdxTreeModel::onIdxTreeEntryRemoved);
        QObject::disconnect(
            i_pIdxTree, &CIdxTree::treeEntryAboutToBeMoved,
            this, &CIdxTreeModel::onIdxTreeEntryAboutToBeMoved);
        QObject::disconnect(
            i_pIdxTree, &CIdxTree::treeEntryMoved,
            this, &CIdxTreeModel::onIdxTreeEntryMoved);
        QObject::disconnect(
            i_pIdxTree, &CIdxTree::treeEntryAboutToBeRenamed,
            this, &CIdxTreeModel::onIdxTreeEntryAboutToBeRenamed);
        QObject::disconnect(
            i_pIdxTree, &CIdxTree::treeEntryRenamed,
            this, &CIdxTreeModel::onIdxTreeEntryRenamed);
    }
}

/*==============================================================================
protected: // to trace emitting signals for debugging purposes
==============================================================================*/

//------------------------------------------------------------------------------
void CIdxTreeModel::emit_idxTreeChanged(CIdxTree* i_pIdxTree)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString(i_pIdxTree == nullptr ? "null" : i_pIdxTree->objectName());
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "emit_idxTreeChanged",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    emit idxTreeChanged(i_pIdxTree);
}

//------------------------------------------------------------------------------
void CIdxTreeModel::emit_dataChanged(
    const QModelIndex& i_modelIdxTL,
    const QModelIndex& i_modelIdxBR,
    const QVector<int>& i_ariRoles )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TL {" + modelIdx2Str(i_modelIdxTL) + "}" +
            ", BR {" + modelIdx2Str(i_modelIdxBR) + "}" +
            ", Roles [" + QString::number(i_ariRoles.size()) + "]";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "emit_dataChanged",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    emit dataChanged(i_modelIdxTL, i_modelIdxBR, i_ariRoles);
}

//------------------------------------------------------------------------------
void CIdxTreeModel::emit_headerDataChanged(
    Qt::Orientation i_orientation, int i_iFirstSection, int i_iLastSection )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Orientation: " + qOrientation2Str(i_orientation) +
            ", First: " + QString::number(i_iFirstSection) +
            ", Last: " + QString::number(i_iLastSection);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "emit_headerDataChanged",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    emit headerDataChanged(i_orientation, i_iFirstSection, i_iLastSection);
}

/*==============================================================================
protected: // reimplemented to trace emitting signals for debugging purposes
==============================================================================*/

//------------------------------------------------------------------------------
inline QModelIndex CIdxTreeModel::_createIndex(
    int i_iRow, int i_iCol, void* i_pvData) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Row: " + QString::number(i_iRow) + ", Clm: " + QString::number(i_iCol) +
            ", Data: " + QString(i_pvData == nullptr ? "null" : static_cast<CIdxTreeEntry*>(i_pvData)->keyInTree());
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "createIndex",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QModelIndex modelIdx = QAbstractItemModel::createIndex(i_iRow, i_iCol, i_pvData);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn("{" + modelIdx2Str(modelIdx) + "}");
    }
    #endif
    return modelIdx;
}

//------------------------------------------------------------------------------
inline QModelIndex CIdxTreeModel::_createIndex(
    int i_iRow, int i_iCol, quintptr i_uId) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Row: " + QString::number(i_iRow) + ", Clm: " + QString::number(i_iCol) +
            ", Id: " + QString::number(i_uId);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "createIndex",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QModelIndex modelIdx = QAbstractItemModel::createIndex(i_iRow, i_iCol, i_uId);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn("{" + modelIdx2Str(modelIdx) + "}");
    }
    #endif
    return modelIdx;
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_beginInsertRows(
    const QModelIndex& i_modelIdxParent, int i_iFirstRow, int i_iLastRow)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent {" + modelIdx2Str(i_modelIdxParent) + "}" +
            ", FirstRow: " + QString::number(i_iFirstRow) +
            ", LastRow: " + QString::number(i_iLastRow);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "beginInsertRows",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QAbstractItemModel::beginInsertRows(i_modelIdxParent, i_iFirstRow, i_iLastRow);
    m_bEndInsertRowsPending = true;
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_endInsertRows()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "endInsertRows",
        /* strMethodInArgs    */ "" );
    #endif

    m_bEndInsertRowsPending = false;
    QAbstractItemModel::endInsertRows();
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_beginRemoveRows(
    const QModelIndex &i_modelIdxParent, int i_iFirstRow, int i_iLastRow)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent {" + modelIdx2Str(i_modelIdxParent) + "}" +
            ", FirstRow: " + QString::number(i_iFirstRow) +
            ", LastRow: " + QString::number(i_iLastRow);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "beginRemoveRows",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QAbstractItemModel::beginRemoveRows(i_modelIdxParent, i_iFirstRow, i_iLastRow);
    m_bEndRemoveRowsPending = true;
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_endRemoveRows()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "endRemoveRows",
        /* strMethodInArgs    */ "" );
    #endif

    m_bEndRemoveRowsPending = false;
    QAbstractItemModel::endRemoveRows();
}

//------------------------------------------------------------------------------
bool CIdxTreeModel::_beginMoveRows(
    const QModelIndex& i_modelIdxSourceParent, int i_iRowSourceStart, int i_iRowSourceEnd,
    const QModelIndex& i_modelIdxDestParent, int i_iRowDest )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Source {Parent {" + modelIdx2Str(i_modelIdxSourceParent) + "}" +
            ", RowStart: " + QString::number(i_iRowSourceStart) +
            ", RowEnd: " + QString::number(i_iRowSourceEnd) + "}" +
            ", Dest {Parent {" + modelIdx2Str(i_modelIdxDestParent) + "}" +
            ", Row: " + QString::number(i_iRowDest) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "beginMoveRows",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    bool bOk = QAbstractItemModel::beginMoveRows(
        i_modelIdxSourceParent, i_iRowSourceStart, i_iRowSourceEnd,
        i_modelIdxDestParent, i_iRowDest);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bOk);
    }
    #endif
    return bOk;
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_endMoveRows()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "endMoveRows",
        /* strMethodInArgs    */ "" );
    #endif

    m_bEndMoveRowsPending = false;
    QAbstractItemModel::endMoveRows();
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_beginInsertColumns(
    const QModelIndex& i_modelIdxParent, int i_iFirstCol, int i_iLastCol )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs  = "Parent {" + modelIdx2Str(i_modelIdxParent) + "}" +
            ", Cols {First: " + QString::number(i_iFirstCol) +
            ", Last: " + QString::number(i_iLastCol) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "beginInsertColumns",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QAbstractItemModel::beginInsertColumns(i_modelIdxParent, i_iFirstCol, i_iLastCol);
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_endInsertColumns()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "endInsertColumns",
        /* strMethodInArgs    */ "" );
    #endif

    QAbstractItemModel::endInsertColumns();
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_beginRemoveColumns(
    const QModelIndex& i_modelIdxParent, int i_iFirstCol, int i_iLastCol )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs  = "Parent {" + modelIdx2Str(i_modelIdxParent) + "}" +
            ", Cols {First: " + QString::number(i_iFirstCol) +
            ", Last: " + QString::number(i_iLastCol) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "beginRemoveColumns",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QAbstractItemModel::beginRemoveColumns(i_modelIdxParent, i_iFirstCol, i_iLastCol);
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_endRemoveColumns()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "endRemoveColumns",
        /* strMethodInArgs    */ "" );
    #endif

    QAbstractItemModel::endRemoveColumns();
}

//------------------------------------------------------------------------------
bool CIdxTreeModel::_beginMoveColumns(
    const QModelIndex& i_modelIdxSourceParent, int i_iColSourceStart, int i_iColSourceEnd,
    const QModelIndex& i_modelIdxDestParent, int i_iColDest )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Source {Parent {" + modelIdx2Str(i_modelIdxSourceParent) + "}" +
            ", ClmStart: " + QString::number(i_iColSourceStart) +
            ", ClmEnd: " + QString::number(i_iColSourceEnd) + "}" +
            ", Dest {Parent {" + modelIdx2Str(i_modelIdxDestParent) + "}" +
            ", Clm: " + QString::number(i_iColDest) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "beginMoveColumns",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    bool bOk = QAbstractItemModel::beginMoveColumns(
        i_modelIdxSourceParent, i_iColSourceStart, i_iColSourceEnd,
        i_modelIdxDestParent, i_iColDest);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bOk);
    }
    #endif
    return bOk;
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_endMoveColumns()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "endMoveColumns",
        /* strMethodInArgs    */ "" );
    #endif

    QAbstractItemModel::endMoveColumns();
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_beginResetModel()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "beginResetModel",
        /* strMethodInArgs    */ "" );
    #endif

    QAbstractItemModel::beginResetModel();
    m_bEndResetModelPending = true;
}

//------------------------------------------------------------------------------
void CIdxTreeModel::_endResetModel()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "endResetModel",
        /* strMethodInArgs    */ "" );
    #endif

    m_bEndResetModelPending = false;
    QAbstractItemModel::endResetModel();
}

/*==============================================================================
protected: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CIdxTreeModel::fillRoleNames()
//------------------------------------------------------------------------------
{
    if (s_roleNames.isEmpty()) {
        s_roleNames = QAbstractItemModel::roleNames();
        s_roleNames[static_cast<int>(ERole::Sort)] = "sort";
        s_roleNames[static_cast<int>(ERole::ImageUrl)] = "imageUrl";
        s_roleNames[static_cast<int>(ERole::Type)] = "type";
        for (int clm = 0; clm < EColumnCount; ++clm) {
            int role = column2Role(static_cast<EColumn>(clm));
            s_roleNames[role] = s_clm2Name[clm];
        }
        for (int iRole : s_roleNames.keys()) {
            const QByteArray& byteArrRole = s_roleNames.value(iRole);
            s_roleValues[byteArrRole] = iRole;
        }
    }
}

#ifdef ZS_TRACE_GUI_MODELS
//------------------------------------------------------------------------------
void CIdxTreeModel::traceInternalStates(
    CMethodTracer& i_mthTracer, EMethodDir i_mthDir,
    const QString& i_strFilter, ELogDetailLevel i_detailLevel) const
//------------------------------------------------------------------------------
{
    if (m_iTraceInternalStatesBlockedCounter > 0) {
        return;
    }
    QString strRuntimeInfo;
    if (i_strFilter.isEmpty() || i_strFilter.contains("IdxTree")) {
        CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
        if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
        else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
        else strRuntimeInfo = " . ";
        int iNumberOfEntries = m_pIdxTreeOrig == nullptr ? 0 : m_pIdxTreeOrig->treeEntriesMap().size();
        strRuntimeInfo += "IdxTreeOrig";
        if (m_pIdxTreeOrig == nullptr) {
            strRuntimeInfo += ": null";
            i_mthTracer.trace(strRuntimeInfo);
        }
        else {
            strRuntimeInfo += " [" + QString::number(iNumberOfEntries) + "]";
            i_mthTracer.trace(strRuntimeInfo);
            CIdxTree::iterator itIdxTree = m_pIdxTreeOrig->begin(CIdxTree::EIteratorTraversalOrder::PreOrder);
            while (itIdxTree != m_pIdxTreeOrig->end()) {
                if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
                else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
                else strRuntimeInfo = " . ";
                CIdxTreeEntry* pTreeEntry = *itIdxTree;
                if (pTreeEntry == nullptr) {
                    strRuntimeInfo += ". {null}";
                }
                else {
                    strRuntimeInfo += ". {" + pTreeEntry->toString() + "}";
                }
                i_mthTracer.trace(strRuntimeInfo);
                ++itIdxTree;
            }
        }
        if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
        else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
        else strRuntimeInfo = " . ";
        strRuntimeInfo += "}";
        i_mthTracer.trace(strRuntimeInfo);

        if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
        else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
        else strRuntimeInfo = " . ";
        iNumberOfEntries = m_pIdxTreeClone == nullptr ? 0 : m_pIdxTreeClone->treeEntriesMap().size();
        strRuntimeInfo += "IdxTreeClone";
        if (m_pIdxTreeClone == nullptr) {
            strRuntimeInfo += ": null";
            i_mthTracer.trace(strRuntimeInfo);
        }
        else {
            strRuntimeInfo += " [" + QString::number(iNumberOfEntries) + "]";
            i_mthTracer.trace(strRuntimeInfo);
            CIdxTree::iterator itIdxTree = m_pIdxTreeClone->begin(CIdxTree::EIteratorTraversalOrder::PreOrder);
            while (itIdxTree != m_pIdxTreeClone->end()) {
                if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
                else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
                else strRuntimeInfo = " . ";
                CIdxTreeEntry* pTreeEntry = *itIdxTree;
                if (pTreeEntry == nullptr) {
                    strRuntimeInfo += ". {null}";
                }
                else {
                    strRuntimeInfo += ". {" + pTreeEntry->toString() + "}";
                }
                i_mthTracer.trace(strRuntimeInfo);
                ++itIdxTree;
            }
            if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
            else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
            else strRuntimeInfo = " . ";
            strRuntimeInfo += "}";
            i_mthTracer.trace(strRuntimeInfo);
        }
    }
}
#endif
