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

#include "ZSSysGUI/ZSSysIdxTreeModelBranchContent.h"
#include "ZSSysGUI/ZSSysIdxTreeModel.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysMutex.h"
#ifdef ZS_TRACE_GUI_MODELS
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"
#endif

#include <QtCore/qset.h>
#include <QtGui/qguiapplication.h>
#include <QtGui/qfontmetrics.h>
#include <QtQml/qqmlapplicationengine.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;


/******************************************************************************/
class CInitModuleSysIdxTreeModelBranchContent
/* Please note:
   The class name should be unique for the whole system. Otherwise the compiler
   may be confused and using a CInitModule class from other modules to create
   the static InitModule instance.
*******************************************************************************/
{
public: // ctor
    CInitModuleSysIdxTreeModelBranchContent()
    {
        qmlRegisterType<CIdxTreeBranchContentModel>("ZSSysGUI", 1, 0, "ModelIdxTreeBranchContent");
    }
};

static CInitModuleSysIdxTreeModelBranchContent s_initModule;


/*******************************************************************************
class CIdxTreeBranchContentModel : public QAbstractTableModel
*******************************************************************************/

/*==============================================================================
public: // type definitions and constants
==============================================================================*/

QHash<int, QByteArray> CIdxTreeBranchContentModel::s_roleNames;
QHash<QByteArray, int> CIdxTreeBranchContentModel::s_roleValues;

QHash<int, QByteArray> CIdxTreeBranchContentModel::s_clm2Name {
    {CIdxTreeBranchContentModel::EColumnTreeEntryName, "TreeEntryName"},
    {CIdxTreeBranchContentModel::EColumnTreeEntryType, "TreeEntryType"},
    {CIdxTreeBranchContentModel::EColumnInternalId, "InternalId"},
    {CIdxTreeBranchContentModel::EColumnIdxInTree, "IdxInTree"},
    {CIdxTreeBranchContentModel::EColumnIdxInParentBranch, "IdxInParentBranch"},
    {CIdxTreeBranchContentModel::EColumnKeyInTree, "KeyInTree"},
    {CIdxTreeBranchContentModel::EColumnKeyInParentBranch, "KeyInParentBranch"}
};

//------------------------------------------------------------------------------
QString CIdxTreeBranchContentModel::column2Str(EColumn i_clm)
//------------------------------------------------------------------------------
{
    return s_clm2Name.value(i_clm, "? (" + QByteArray::number(i_clm) + ")");
}

/*==============================================================================
public: // class methods
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTreeBranchContentModel::EColumn CIdxTreeBranchContentModel::role2Column(int i_iRole)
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
QString CIdxTreeBranchContentModel::role2Str(int i_iRole)
//------------------------------------------------------------------------------
{
    return s_roleNames.value(i_iRole, "? (" + QByteArray::number(i_iRole) + ")");
}

//------------------------------------------------------------------------------
int CIdxTreeBranchContentModel::byteArr2Role(const QByteArray& i_byteArrRole)
//------------------------------------------------------------------------------
{
    return s_roleValues.value(i_byteArrRole, Qt::DisplayRole);
}

//------------------------------------------------------------------------------
int CIdxTreeBranchContentModel::column2Role(EColumn i_clm)
//------------------------------------------------------------------------------
{
    return static_cast<int>(ERole::FirstDataColumnRole) + i_clm;
}

//------------------------------------------------------------------------------
QString CIdxTreeBranchContentModel::modelIdx2Str(
    const QModelIndex& i_modelIdx, int i_iRole, bool i_bIncludeId )
//------------------------------------------------------------------------------
{
    QString str;
    if (!i_modelIdx.isValid() ) {
        str = "Invalid";
    } else {
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
        str  = "Row: " + QString::number(i_modelIdx.row());
        if (i_iRole >= static_cast<int>(CIdxTreeBranchContentModel::ERole::FirstDataColumnRole) ) {
            str += ", Clm: " + QString::number(i_modelIdx.column());
        } else if ((i_modelIdx.column() >= 0) && (i_modelIdx.column() < EColumnCount)) {
            str += ", Clm: " + column2Str(static_cast<EColumn>(i_modelIdx.column()));
        } else {
            str += ", Clm: " + QString::number(i_modelIdx.column());
        }
        str += ", Entry: " + QString(pTreeEntry == nullptr ? "nullptr" : pTreeEntry->keyInTree());
        if (i_bIncludeId ) {
            str += ", Id: " + QString::number(i_modelIdx.internalId()) + " (" + pointer2Str(i_modelIdx.internalPointer()) + ")";
        }
    }
    return str;
}

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTreeBranchContentModel::CIdxTreeBranchContentModel( QObject* i_pObjParent ) :
//------------------------------------------------------------------------------
    CIdxTreeBranchContentModel(nullptr, i_pObjParent)
{
}

//------------------------------------------------------------------------------
CIdxTreeBranchContentModel::CIdxTreeBranchContentModel(
    CIdxTree* i_pIdxTree,
    QObject* i_pObjParent,
    EMethodTraceDetailLevel i_eTrcDetailLevel,
    EMethodTraceDetailLevel i_eTrcDetailLevelNoisyMethods ) :
//------------------------------------------------------------------------------
    QAbstractTableModel(i_pObjParent),
    m_ariClmWidths(QVector<int>(EColumnCount))
{
    fillRoleNames();

    setObjectName( QString(i_pIdxTree == nullptr ? "IdxTree" : i_pIdxTree->objectName()) );

    #ifdef ZS_TRACE_GUI_MODELS
    // If the tree's parent is the trace server the detail level of trace outputs
    // may not be controlled by trace admin objects as the belong to the index tree
    // of the trace server.
    m_pTrcAdminObj = CTrcServer::GetTraceAdminObj(NameSpace(), ClassName(), objectName());
    m_pTrcAdminObjNoisyMethods = CTrcServer::GetTraceAdminObj(
        NameSpace(), ClassName() + "::NoisyMethods", objectName());
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "IdxTree: " + QString(i_pIdxTree == nullptr ? "nullptr" : i_pIdxTree->objectName());
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "ctor",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (i_pIdxTree != nullptr) {
        setIdxTree(i_pIdxTree);
    }
}

//------------------------------------------------------------------------------
CIdxTreeBranchContentModel::~CIdxTreeBranchContentModel()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "dtor",
        /* strMethodInArgs    */ "" );
    #endif

    #ifdef ZS_TRACE_GUI_MODELS
    if (m_pTrcAdminObj != nullptr ) {
        mthTracer.onAdminObjAboutToBeReleased();
        CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObj);
    }
    if (m_pTrcAdminObjNoisyMethods != nullptr ) {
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
/*! Sets the index tree whose content should be exposed by the model to views.

    @param i_pIdxTree
        Pointer to index tree to be used by model.
        The argument is of type QObject so that it can also be invoked by QML.
*/
void CIdxTreeBranchContentModel::setIdxTree( QObject* i_pIdxTree )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString(i_pIdxTree == nullptr ? "nullptr" : i_pIdxTree->objectName());
        if (m_pIdxTree != nullptr ) {
            strMthInArgs += ", Orig: " + m_pIdxTree->objectName();
        }
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setIdxTree",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QString strObjNameOrig = objectName();
    QString strObjNameNew = QString(i_pIdxTree == nullptr ? "IdxTree" : i_pIdxTree->objectName());

    if (m_pIdxTree != i_pIdxTree) {
        if (m_pIdxTree != nullptr) {
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::aboutToBeDestroyed,
                this, &CIdxTreeBranchContentModel::onIdxTreeAboutToBeDestroyed);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryAdded,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryAdded);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryChanged,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryChanged);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryAboutToBeRemoved,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryAboutToBeRemoved);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryRemoved,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryRemoved);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryAboutToBeMoved,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryAboutToBeMoved);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryMoved,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryMoved);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryAboutToBeRenamed,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryAboutToBeRenamed);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryRenamed,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryRenamed);
        }

        m_pIdxTree = dynamic_cast<CIdxTree*>(i_pIdxTree);

        if (m_pIdxTree == nullptr) {
            setObjectName("IdxTree");
        }
        else {
            setObjectName(m_pIdxTree->objectName());

            QObject::connect(
                m_pIdxTree, &CIdxTree::aboutToBeDestroyed,
                this, &CIdxTreeBranchContentModel::onIdxTreeAboutToBeDestroyed);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryAdded,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryAdded);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryChanged,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryChanged);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryAboutToBeRemoved,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryAboutToBeRemoved);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryRemoved,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryRemoved);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryAboutToBeMoved,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryAboutToBeMoved);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryMoved,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryMoved);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryAboutToBeRenamed,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryAboutToBeRenamed);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryRenamed,
                this, &CIdxTreeBranchContentModel::onIdxTreeEntryRenamed);
        }
        setKeyInTreeOfRootEntry("");
        emit idxTreeChanged(m_pIdxTree);
    }

    if (strObjNameOrig.compare(strObjNameNew) != 0) {
        setObjectName(strObjNameNew);

        #ifdef ZS_TRACE_GUI_MODELS
        mthTracer.onAdminObjAboutToBeReleased();
        if (m_pTrcAdminObj != nullptr ) {
            m_pTrcAdminObj = CTrcServer::RenameTraceAdminObj(m_pTrcAdminObj, strObjNameNew);
        }
        if (m_pTrcAdminObjNoisyMethods != nullptr ) {
            m_pTrcAdminObjNoisyMethods = CTrcServer::RenameTraceAdminObj(m_pTrcAdminObjNoisyMethods, strObjNameNew);
        }
        #endif
    }
}

//------------------------------------------------------------------------------
/*! Returns the pointer to the index tree (which might be null).

    @param Pointer to index tree. The type is of QObject so that it can also
           be accessed by QML.

    @note If you access the index tree and its entries and the index tree is
          modified by different threads you must lock and unlock the index tree.
*/
QObject* CIdxTreeBranchContentModel::idxTree()
//------------------------------------------------------------------------------
{
    return m_pIdxTree;
}

//------------------------------------------------------------------------------
void CIdxTreeBranchContentModel::setKeyInTreeOfRootEntry( const QString& i_strKeyInTree )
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
        /* strMethod          */ "setKeyInTreeOfRootEntry",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (i_strKeyInTree != m_strKeyInTreeOfRootEntry) {
        if (m_pRootEntry != nullptr) {
            int iRowCountPrev = rowCount();
            if (iRowCountPrev > 0) {
                beginRemoveRows(QModelIndex(), 0, iRowCountPrev-1);
            }
            m_pRootEntry = nullptr;
            if (iRowCountPrev > 0) {
                endRemoveRows();
            }
        }

        // The key of the root entry must be set before trying to add entries
        // from the index tree to the model as only those entries will be added
        // whose parent node have this key.
        m_strKeyInTreeOfRootEntry = i_strKeyInTree;
        m_pRootEntry = m_pIdxTree->findEntry(m_strKeyInTreeOfRootEntry);
        emit keyInTreeOfRootEntryChanged(m_strKeyInTreeOfRootEntry);
    }
}

//------------------------------------------------------------------------------
QString CIdxTreeBranchContentModel::getKeyInTreeOfRootEntry() const
//------------------------------------------------------------------------------
{
    return m_strKeyInTreeOfRootEntry;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTreeEntry* CIdxTreeBranchContentModel::findEntry(const QString& i_strKeyInTree) const
//------------------------------------------------------------------------------
{
    return m_pIdxTree->findEntry(i_strKeyInTree);
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
QModelIndex CIdxTreeBranchContentModel::index(const QString& i_strKeyInTree, int i_iClm) const
//------------------------------------------------------------------------------
{
    CIdxTreeEntry* pTreeEntry = findEntry(i_strKeyInTree);
    int iRow = -1;
    int iClm = i_iClm >= 0 ? i_iClm : 0;
    if (pTreeEntry != nullptr) {
        iRow = pTreeEntry->indexInParentBranch();
    }
    return createIndex(iRow, iClm, pTreeEntry);
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CIdxTreeBranchContentModel::onIdxTreeAboutToBeDestroyed()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeAboutToBeDestroyed",
        /* strMethodInArgs    */ "" );
    #endif

    m_pIdxTree = nullptr;
    #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
    reset();
    #else
    beginResetModel();
    endResetModel();
    #endif
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CIdxTreeBranchContentModel::onIdxTreeEntryAdded(const QString& i_strKeyInTree)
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

    CIdxTreeEntry* pTreeEntry = findEntry(i_strKeyInTree);
    if (pTreeEntry != nullptr) {
        QString strKeyInTreeOfParentBranch = pTreeEntry->parentBranchKeyInTree();
        if (m_strKeyInTreeOfRootEntry == strKeyInTreeOfParentBranch) {
            int idxInParentBranch = pTreeEntry->indexInParentBranch();
            beginInsertRows(QModelIndex(), idxInParentBranch, idxInParentBranch);
            endInsertRows();
        }
    }
}

//------------------------------------------------------------------------------
void CIdxTreeBranchContentModel::onIdxTreeEntryChanged(const QString& i_strKeyInTree)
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

    CIdxTreeEntry* pTreeEntry = findEntry(i_strKeyInTree);
    if (pTreeEntry != nullptr) {
        QString strKeyInTreeOfParentBranch = pTreeEntry->parentBranchKeyInTree();
        if (m_strKeyInTreeOfRootEntry == strKeyInTreeOfParentBranch) {
            QModelIndex modelIdxTL = index(i_strKeyInTree, 0);
            QModelIndex modelIdxBR = index(i_strKeyInTree, columnCount()-1);
            emit dataChanged(modelIdxTL, modelIdxBR);
        }
    }
}

//------------------------------------------------------------------------------
void CIdxTreeBranchContentModel::onIdxTreeEntryAboutToBeRemoved(
    const QString& i_strKeyInTree, int i_idxInTree)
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

    // If the root entry is going to be destroyed ...
    if (m_strKeyInTreeOfRootEntry == i_strKeyInTree) {
        setKeyInTreeOfRootEntry("");
    }
    // If it is not the root entry which is going to be destroyed ...
    else {
        CIdxTreeEntry* pTreeEntry = findEntry(i_strKeyInTree);
        if (pTreeEntry != nullptr) {
            QString strKeyInTreeOfParentBranch = pTreeEntry->parentBranchKeyInTree();
            if (m_strKeyInTreeOfRootEntry == strKeyInTreeOfParentBranch) {
                int idxInParentBranch = pTreeEntry->indexInParentBranch();
                beginRemoveRows(QModelIndex(), idxInParentBranch, idxInParentBranch);
                m_bEndRemoveRowsPending = true;
            }
        }
    }
}

//------------------------------------------------------------------------------
void CIdxTreeBranchContentModel::onIdxTreeEntryRemoved()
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
        m_bEndRemoveRowsPending = false;
        endRemoveRows();
    }
}

//------------------------------------------------------------------------------
void CIdxTreeBranchContentModel::onIdxTreeEntryAboutToBeMoved(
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

    #pragma message(__TODO__"onIdxTreeEntryMoved need to be implemented")
    CIdxTreeEntry* pTreeEntry = findEntry(i_strKeyInTreeOld);
    if (pTreeEntry != nullptr) {
        QString strKeyInTreeOfParentBranch = pTreeEntry->parentBranchKeyInTree();
        if (m_strKeyInTreeOfRootEntry == strKeyInTreeOfParentBranch) {
        }
    }

    // If the entry belonged to the branch but has been moved to another branch ..
    if (i_strTargetBranchPath != m_strKeyInTreeOfRootEntry) {
    }
    // If the entry did not belong to the branch but has been moved to this branch ..
    else if (i_strTargetBranchPath == m_strKeyInTreeOfRootEntry) {
    }
    // If the entry belonged to the branch and has been moved within this branch ..
    else if (i_strTargetBranchPath == m_strKeyInTreeOfRootEntry) {
    }
}

//------------------------------------------------------------------------------
/*! 
*/
void CIdxTreeBranchContentModel::onIdxTreeEntryMoved()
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
        m_bEndMoveRowsPending = false;
        endMoveRows();
    }
}

//------------------------------------------------------------------------------
void CIdxTreeBranchContentModel::onIdxTreeEntryAboutToBeRenamed(
    const QString& i_strKeyInTreeOld, const QString& i_strNameOld, const QString& i_strNameNew)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "KeyOld: " + i_strKeyInTreeOld +
            "Name {Old: " + i_strNameOld + ", New: " + i_strNameNew + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeEntryAboutToBeRenamed",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    #pragma message(__TODO__"onIdxTreeEntryAboutToBeRenamed need to be implemented")
}

//------------------------------------------------------------------------------
/*! 
*/
void CIdxTreeBranchContentModel::onIdxTreeEntryRenamed()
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
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
int CIdxTreeBranchContentModel::columnWidthByColumn(int i_iClm, int i_iFontPixelSize)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Clm: " + column2Str(static_cast<EColumn>(i_iClm)) +
            ", FontPixelSize: " + QString::number(i_iFontPixelSize);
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
            QString strClmHeader = headerData(i_iClm, Qt::Horizontal).toString();
            #if QT_VERSION >= QT_VERSION_CHECK(5, 11, 0)
            iClmWidth = fntMetrics.horizontalAdvance(strClmHeader);
            #else
            iClmWidth = fntMetrics.boundingRect(strClmHeader).width();
            #endif

            for (int iRowIdx = 0; iRowIdx < rowCount(); ++iRowIdx) {
                QString strType = "string";
                QVariant varData = data(index(iRowIdx, i_iClm), static_cast<int>(ERole::Type));
                #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                if (varData.canConvert(QVariant::String)) {
                #else
                // static_cast to avoid deprecation warning
                if (varData.canConvert(static_cast<QMetaType>(QMetaType::QString))) {
                #endif
                    strType = varData.toString();
                }
                if (strType == "string" || strType == "int") {
                    varData = data(index(iRowIdx, i_iClm), Qt::DisplayRole);
                    #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                    if (varData.canConvert(QVariant::String)) {
                    #else
                    // static_cast to avoid deprecation warning
                    if (varData.canConvert(static_cast<QMetaType>(QMetaType::QString))) {
                    #endif
                        QString strCellData = varData.toString();
                        #if QT_VERSION >= QT_VERSION_CHECK(5, 11, 0)
                        iClmWidth = qMax(iClmWidth, fntMetrics.horizontalAdvance(strCellData));
                        #else
                        iClmWidth = qMax(iClmWidth, fntMetrics.boundingRect(strCellData).width());
                        #endif
                    }
                }
                else if (strType == "imageUrl" || strType == "icon") {
                    varData = data(index(iRowIdx, i_iClm), Qt::DisplayRole);
                    #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                    if (varData.canConvert(QVariant::String)) {
                    #else
                    // static_cast to avoid deprecation warning
                    if (varData.canConvert(static_cast<QMetaType>(QMetaType::QString))) {
                    #endif
                        QString strCellData = varData.toString();
                        QPixmap pixmap(strCellData);
                        iClmWidth = qMax(iClmWidth, pixmap.width());
                    }
                }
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
int CIdxTreeBranchContentModel::columnWidthByRole(const QByteArray& i_byteArrRole, int i_iFontPixelSize)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Role: " + i_byteArrRole +
            ", FontPixelSize: " + QString::number(i_iFontPixelSize);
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
        iClmWidth = columnWidthByColumn(static_cast<int>(clm), i_iFontPixelSize);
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
QHash<int, QByteArray> CIdxTreeBranchContentModel::roleNames() const
//------------------------------------------------------------------------------
{
    return s_roleNames;
}

//------------------------------------------------------------------------------
int CIdxTreeBranchContentModel::rowCount(const QModelIndex& i_modelIdxParent) const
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
        /* strMethod          */ "rowCount",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    int iRowCount = 0;
    CIdxTreeEntry* pTreeEntry = m_pIdxTree->findBranch(m_strKeyInTreeOfRootEntry);
    if (pTreeEntry != nullptr) {
        iRowCount = pTreeEntry->count();
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(QString::number(iRowCount));
    }
    #endif
    return iRowCount;
}

//------------------------------------------------------------------------------
int CIdxTreeBranchContentModel::columnCount(const QModelIndex& i_modelIdxParent) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal) ) {
        strMthInArgs = "ModelIdxParent {" + modelIdx2Str(i_modelIdxParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "columnCount",
        /* strMethodInArgs    */ strMthInArgs );
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(QString::number(EColumnCount));
    }
    #endif
    return EColumnCount;
}

//------------------------------------------------------------------------------
QModelIndex CIdxTreeBranchContentModel::index(
    int i_iRow, int i_iCol, const QModelIndex& i_modelIdxParent) const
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

    QModelIndex modelIdx = QAbstractTableModel::index(i_iRow, i_iCol, i_modelIdxParent);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(modelIdx2Str(modelIdx));
    }
    #endif
    return modelIdx;
}

/*==============================================================================
public: // overridables of base class QAbstractItemModel
==============================================================================*/

//------------------------------------------------------------------------------
QVariant CIdxTreeBranchContentModel::headerData(
    int i_iSection, Qt::Orientation i_orientation, int i_iRole ) const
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
Qt::ItemFlags CIdxTreeBranchContentModel::flags(const QModelIndex& i_modelIdx) const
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
    if (i_modelIdx.isValid() && (m_pRootEntry != nullptr)) {
        if (i_modelIdx.row() >= 0 && i_modelIdx.row() < m_pRootEntry->count()) {
            pTreeEntry = m_pRootEntry->at(i_modelIdx.row());
        }
    }
    if (pTreeEntry != nullptr) {
        if (pTreeEntry->isRoot()) {
            uFlags = uFlags | Qt::ItemIsDropEnabled;
        }
        else if (pTreeEntry->isBranch()) {
            uFlags = uFlags | Qt::ItemIsDragEnabled | Qt::ItemIsDropEnabled;
        }
        else if (pTreeEntry->isLeave()) {
            uFlags = uFlags | Qt::ItemIsDragEnabled;
        }
        switch (i_modelIdx.column())
        {
            case EColumnTreeEntryName:
            {
                if (pTreeEntry != m_pRootEntry) {
                    uFlags = uFlags | Qt::ItemIsEditable;
                }
                uFlags = uFlags | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable;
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
        } // switch( i_modelIdx.column() )
    } // if (pModelTreeEntry != nullptr )

    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(qItemFlags2Str(uFlags));
    }
    #endif

    return uFlags;
}

//------------------------------------------------------------------------------
Qt::DropActions CIdxTreeBranchContentModel::supportedDropActions() const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "supportedDropActions",
        /* strMethodInArgs    */ "" );
    #endif

    Qt::DropActions dropActions = Qt::CopyAction | Qt::MoveAction;

    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(qDropActions2Str(dropActions));
    }
    #endif

    return dropActions;
}

//------------------------------------------------------------------------------
QVariant CIdxTreeBranchContentModel::data( const QModelIndex& i_modelIdx, int i_iRole ) const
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
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal) ) {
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
    if (i_modelIdx.isValid() && (m_pRootEntry != nullptr)) {
        if ((i_modelIdx.row() >= 0) && (i_modelIdx.row() < m_pRootEntry->count())) {
            pTreeEntry = m_pRootEntry->at(i_modelIdx.row());
        }
    }
    if (pTreeEntry != nullptr && s_rolesHandled.contains(iRole)) {
        switch (clm)
        {
            case EColumnTreeEntryName:
            {
                if (iRole == static_cast<int>(ERole::Type)) {
                    varData = QLatin1String("string");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole || iRole == Qt::ToolTipRole || iRole == Qt::ForegroundRole) {
                    QString strKeyInTree = pTreeEntry->keyInTree();
                    if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                        varData = pTreeEntry->name();
                    }
                    else if (iRole == Qt::ToolTipRole) {
                        QString strData;
                        strData  = "KeyInTree: " + strKeyInTree +
                             "\nKeyInParentBranch: " + pTreeEntry->keyInParentBranch() +
                             "\nIdxInTree: " + QString::number(pTreeEntry->indexInTree()) +
                             "\nIdxInParentBranch: " + QString::number(pTreeEntry->indexInParentBranch());
                        varData = strData;
                    }
                }
                else if (iRole == Qt::DecorationRole) {
                    varData = CIdxTreeModel::getIcon(pTreeEntry->entryTypeSymbol());
                }
                else if (iRole == Qt::CheckStateRole) {
                    bool bIsSelected = false; //pTreeEntry->isSelected();
                    Qt::CheckState checkState = bIsSelected ? Qt::Checked : Qt::Unchecked;
                    varData = checkState;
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
bool CIdxTreeBranchContentModel::setData(
    const QModelIndex& i_modelIdx, const QVariant& i_varData, int i_iRole )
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
        strMthInArgs  = "ModelIdx {" + modelIdx2Str(i_modelIdx) + "}" +
             ", Data: " + i_varData.toString() +
             ", Role: " + role2Str(i_iRole);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    bool bOk = false;
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid() && (m_pRootEntry != nullptr)) {
        if ((i_modelIdx.row()) >= 0 && (i_modelIdx.row() < m_pRootEntry->count())) {
            pTreeEntry = m_pRootEntry->at(i_modelIdx.row());
        }
    }
    if (pTreeEntry != nullptr) {
        switch (clm)
        {
            case EColumnTreeEntryName:
            {
                if (iRole == Qt::EditRole) {
                    QString strKeyInTree = pTreeEntry->keyInTree();
                    QString strNameNew = i_varData.toString();

                    // "canSetData" should have been called before to verify the the
                    // name can be changed.
                    if (pTreeEntry->name().compare(strNameNew, Qt::CaseInsensitive) != 0) {
                        try {
                            m_pIdxTree->rename(strKeyInTree, strNameNew);
                            bOk = true;
                        }
                        catch ( CException* ) {
                        }
                    }
                }
                else if (iRole == Qt::CheckStateRole) {
                    //Qt::CheckState checkState = static_cast<Qt::CheckState>(i_varData.toInt());
                    //bool bIsSelected = (checkState == Qt::Checked);
                    //setIsSelected(pModelTreeEntry, bIsSelected, true);
                    //bOk = true;
                }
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
        } // switch( clm )
    } // if (pModelTreeEntry != nullptr )

    if (bOk )
    {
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
        emit dataChanged(i_modelIdx, i_modelIdx);
    }

    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bool2Str(bOk));
    }
    #endif

    return bOk;
}

/*==============================================================================
public: // instance methods for editing data
==============================================================================*/

//------------------------------------------------------------------------------
SErrResultInfo CIdxTreeBranchContentModel::canSetData(
    const QModelIndex& i_modelIdx,
    const QVariant& i_varData,
    int i_iRole ) const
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
        strMthInArgs  = "ModelIdx {" + modelIdx2Str(i_modelIdx) + "}" +
            ", Data: " + i_varData.toString() + ", Role: " + role2Str(i_iRole);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "canSetData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QString strMth = "setData";
    SErrResultInfo errResultInfo = ErrResultInfoError(strMth, EResultInvalidMethodCall, "Value cannot be changed");

    CIdxTreeEntry* pTreeEntry = nullptr;
    if (i_modelIdx.isValid() && (m_pRootEntry != nullptr)) {
        if ((i_modelIdx.row()) >= 0 && (i_modelIdx.row() < m_pRootEntry->count())) {
            pTreeEntry = m_pRootEntry->at(i_modelIdx.row());
        }
    }
    if (pTreeEntry != nullptr) {
        switch (clm)
        {
            case EColumnTreeEntryName:
            {
                if (iRole == Qt::EditRole) {
                    QString strKeyInTree = pTreeEntry->keyInTree();
                    QString strNameNew = i_varData.toString();
                    if (pTreeEntry->name().compare(strNameNew, Qt::CaseInsensitive) == 0) {
                        // No problem to set data if name has not been changed.
                        errResultInfo = ErrResultSuccess;
                    }
                    else {
                        errResultInfo = m_pIdxTree->canRename(strKeyInTree, strNameNew);
                    }
                }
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
        } // switch( clm )
    } // if (pModelTreeEntry != nullptr )

    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(errResultInfo.toString());
    }
    #endif

    return errResultInfo;
}

/*==============================================================================
protected: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CIdxTreeBranchContentModel::fillRoleNames()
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
