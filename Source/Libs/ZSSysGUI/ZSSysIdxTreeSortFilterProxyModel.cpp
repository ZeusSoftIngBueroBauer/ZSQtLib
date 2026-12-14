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

#include "ZSSysGUI/ZSSysIdxTreeSortFilterProxyModel.h"
#include "ZSSysGUI/ZSSysIdxTreeModelEntry.h"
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
        qmlRegisterType<CSortFilterProxyModelIdxTree>("ZSSysGUI", 1, 0, "SortFilterProxyModelIdxTree");
    }
};

static CInitModuleSysIdxTreeModel s_initModule;


/*******************************************************************************
Type definitions and constants
*******************************************************************************/

/* enum class EIdxTreeSortOrder
==============================================================================*/

static const SEnumEntry s_arEnumStrIdxTreeSortOrders[] = {
    SEnumEntry(static_cast<int>(EIdxTreeSortOrder::ConfigAscending), "ConfigAscending", "ConfAsc", "Ascending as Configured"),
    SEnumEntry(static_cast<int>(EIdxTreeSortOrder::ConfigDescending), "ConfigDescending", "ConfDsc", "Descending as Configured"),
    SEnumEntry(static_cast<int>(EIdxTreeSortOrder::NameAscending), "NameAscending", "NameAsc", "Ascending by Name"),
    SEnumEntry(static_cast<int>(EIdxTreeSortOrder::NameDescending), "NameDescending", "NameDsc", "Descending by Name")
};

//------------------------------------------------------------------------------
QString ZS::System::GUI::idxTreeSortOrder2Str(EIdxTreeSortOrder i_eVal, int i_alias)
//------------------------------------------------------------------------------
{
    return SEnumEntry::enumerator2Str(s_arEnumStrIdxTreeSortOrders, _ZSArrLen(s_arEnumStrIdxTreeSortOrders), static_cast<int>(i_eVal), i_alias);
}

//------------------------------------------------------------------------------
QString ZS::System::GUI::idxTreeSortOrder2Str(int i_iVal, int i_alias)
//------------------------------------------------------------------------------
{
    return SEnumEntry::enumerator2Str(s_arEnumStrIdxTreeSortOrders, _ZSArrLen(s_arEnumStrIdxTreeSortOrders), i_iVal, i_alias);
}

//------------------------------------------------------------------------------
QPixmap ZS::System::GUI::idxTreeSortOrder2Pixmap(EIdxTreeSortOrder i_eVal, const QSize& i_sz)
//------------------------------------------------------------------------------
{
    return idxTreeSortOrder2Pixmap(static_cast<int>(i_eVal), i_sz);
}

//------------------------------------------------------------------------------
QPixmap ZS::System::GUI::idxTreeSortOrder2Pixmap(int i_iVal, const QSize& i_sz)
//------------------------------------------------------------------------------
{
    QString str = idxTreeSortOrder2Str(i_iVal);
    QPixmap pxm = QPixmap(":/ZS/TreeView/TreeViewSortOrder" + str + ".png");
    pxm = pxm.scaled(i_sz);
    return pxm;
}

//------------------------------------------------------------------------------
EIdxTreeSortOrder ZS::System::GUI::str2IdxTreeSortOrder(const QString& i_strVal, int i_alias)
//------------------------------------------------------------------------------
{
    EIdxTreeSortOrder sortOrder = EIdxTreeSortOrder::Undefined;
    int iVal = SEnumEntry::str2Enumerator(s_arEnumStrIdxTreeSortOrders, _ZSArrLen(s_arEnumStrIdxTreeSortOrders), i_strVal, i_alias, Qt::CaseInsensitive);
    if (iVal >= 0 && iVal < static_cast<int>(EIdxTreeSortOrder::Count)) {
        sortOrder = static_cast<EIdxTreeSortOrder>(iVal);
    }
    return sortOrder;
}

/*******************************************************************************
class CSortFilterProxyModelIdxTree : public QAbstractItemModel
*******************************************************************************/

/*==============================================================================
protected: // class members
==============================================================================*/

int CSortFilterProxyModelIdxTree::s_iInstCount = 0;

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CSortFilterProxyModelIdxTree::CSortFilterProxyModelIdxTree(
    CIdxTree* i_pIdxTree, QObject* i_pObjParent) :
//------------------------------------------------------------------------------
    QSortFilterProxyModel(i_pObjParent)
{
    setObjectName( QString(i_pIdxTree == nullptr ? "IdxTree" : i_pIdxTree->objectName()) );

    #ifdef ZS_TRACE_GUI_MODELS
    m_pTrcAdminObj = CTrcServer::GetTraceAdminObj(
        NameSpace(), ClassName());
    m_pTrcAdminObjNoisyMethods = CTrcServer::GetTraceAdminObj(
        NameSpace(), ClassName() +  "::NoisyMethods", objectName());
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

    s_iInstCount++;

#if 0
    if (i_pIdxTree != nullptr) {
        setIdxTree(i_pIdxTree);
    }
#endif
}

//------------------------------------------------------------------------------
CSortFilterProxyModelIdxTree::~CSortFilterProxyModelIdxTree()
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

#if 0
    if (m_pIdxTree != nullptr) {
        QObject::disconnect(
            m_pIdxTree, &CIdxTree::aboutToBeDestroyed,
            this, &CSortFilterProxyModelIdxTree::onIdxTreeAboutToBeDestroyed);
        QObject::disconnect(
            m_pIdxTree, &CIdxTree::treeEntryAdded,
            this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryAdded);
        QObject::disconnect(
            m_pIdxTree, &CIdxTree::treeEntryChanged,
            this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryChanged);
        QObject::disconnect(
            m_pIdxTree, &CIdxTree::treeEntryAboutToBeRemoved,
            this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryAboutToBeRemoved);
        QObject::disconnect(
            m_pIdxTree, &CIdxTree::treeEntryMoved,
            this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryMoved);
        QObject::disconnect(
            m_pIdxTree, &CIdxTree::treeEntryRenamed,
            this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryRenamed);
    }
#endif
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

#if 0
//------------------------------------------------------------------------------
/*! 
    @param i_pIdxTree
        Pointer to index tree to be used by model.
        The argument is of type QObject so that it can also be invoked by QML.
*/
void CSortFilterProxyModelIdxTree::setIdxTree( QObject* i_pIdxTree )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString(i_pIdxTree == nullptr ? "nullptr" : i_pIdxTree->objectName());
        if (m_pIdxTree == nullptr) {
            strMthInArgs += ", Orig: " + QString(m_pIdxTree == nullptr ? "nullptr" : m_pIdxTree->objectName());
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
                this, &CSortFilterProxyModelIdxTree::onIdxTreeAboutToBeDestroyed);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryAdded,
                this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryAdded);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryChanged,
                this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryChanged);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryAboutToBeRemoved,
                this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryAboutToBeRemoved);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryMoved,
                this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryMoved);
            QObject::disconnect(
                m_pIdxTree, &CIdxTree::treeEntryRenamed,
                this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryRenamed);

            _beginRemoveRows(QModelIndex(), 0, 0);
            // The root entry will neither be added to the list nor to the map of tree entries.
            //m_pModelRootEntry->setModel(nullptr);
            //m_pModelRootEntry->setModelIndexInParentBranch(-1);
            clear(m_pModelRootEntry);
            delete m_pModelRootEntry;
            m_pModelRootEntry = nullptr;
            _endRemoveRows();

            m_pIdxTree = nullptr;

            #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
            reset();
            #else
            _beginResetModel();
            _endResetModel();
            #endif
        }

        m_pIdxTree = dynamic_cast<CIdxTree*>(i_pIdxTree);

        if (m_pIdxTree != nullptr) {
            CIdxTreeLocker idxTreeLocker(m_pIdxTree);
            setObjectName(m_pIdxTree->objectName());
            if (m_pIdxTree->root() != nullptr) {
                _beginInsertRows(QModelIndex(), 0, 0);
                m_pModelRootEntry = new CModelIdxTreeEntry(m_pIdxTree->root());
                // The root entry will neither be added to the list nor to the map of tree entries.
                m_pModelRootEntry->setIndexInParentBranch(0);
                _endInsertRows();
                for (int idxEntry = 0; idxEntry < m_pIdxTree->root()->size(); ++idxEntry) {
                    CIdxTreeEntry* pTreeEntry = m_pIdxTree->root()->at(idxEntry);
                    onIdxTreeEntryAdded(pTreeEntry->keyInTree());
                }
            }
            QObject::connect(
                m_pIdxTree, &CIdxTree::aboutToBeDestroyed,
                this, &CSortFilterProxyModelIdxTree::onIdxTreeAboutToBeDestroyed);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryAdded,
                this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryAdded);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryChanged,
                this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryChanged);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryAboutToBeRemoved,
                this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryAboutToBeRemoved);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryMoved,
                this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryMoved);
            QObject::connect(
                m_pIdxTree, &CIdxTree::treeEntryRenamed,
                this, &CSortFilterProxyModelIdxTree::onIdxTreeEntryRenamed);
        }
        emit idxTreeChanged(m_pIdxTree);
    }

    if (strObjNameOrig.compare(strObjNameNew) != 0) {
        setObjectName(strObjNameNew);
        #ifdef ZS_TRACE_GUI_MODELS
        mthTracer.onAdminObjAboutToBeReleased();
        if (m_pTrcAdminObj != nullptr) {
            m_pTrcAdminObj = CTrcServer::RenameTraceAdminObj(m_pTrcAdminObj, strObjNameNew);
        }
        if (m_pTrcAdminObjNoisyMethods != nullptr) {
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
QObject* CSortFilterProxyModelIdxTree::idxTree()
//------------------------------------------------------------------------------
{
    return m_pIdxTree;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
QString CSortFilterProxyModelIdxTree::nodeSeparator() const
//------------------------------------------------------------------------------
{
    CIdxTreeLocker idxTreeLocker(m_pIdxTree);
    QString strNodeSeparator = m_pIdxTree != nullptr ? m_pIdxTree->nodeSeparator() : "/";
    return strNodeSeparator;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::setExcludeLeaves( bool i_bExcludeLeaves )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bExcludeLeaves);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setExcludeLeaves",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (m_bExcludeLeaves != i_bExcludeLeaves) {
        if (m_pModelRootEntry != nullptr) {
            CIdxTreeLocker idxTreeLocker(m_pIdxTree);
            setExcludeLeaves(m_pModelRootEntry, i_bExcludeLeaves, true);
        }
        m_bExcludeLeaves = i_bExcludeLeaves;
        emit_excludeLeavesChanged(m_bExcludeLeaves);
    }
}

//------------------------------------------------------------------------------
bool CSortFilterProxyModelIdxTree::areLeavesExcluded() const
//------------------------------------------------------------------------------
{
    return m_bExcludeLeaves;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::setSortOrder( EIdxTreeSortOrder i_sortOrder )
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
        /* strMethod          */ "setSortOrder",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (m_sortOrder != i_sortOrder) {
        if (m_pModelRootEntry != nullptr) {
            CIdxTreeLocker idxTreeLocker(m_pIdxTree);
            setSortOrder(m_pModelRootEntry, i_sortOrder, true);
        }
        m_sortOrder = i_sortOrder;
        emit_sortOrderChanged(m_sortOrder);
        emit_sortOrderChanged(idxTreeSortOrder2Str(m_sortOrder));
    }
}

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::setSortOrder( const QString& i_strSortOrder )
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
        /* strMethod          */ "setSortOrder",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    EIdxTreeSortOrder sortOrder = str2IdxTreeSortOrder(i_strSortOrder);
    if (sortOrder != EIdxTreeSortOrder::Undefined && m_sortOrder != sortOrder) {
        if (m_pModelRootEntry != nullptr) {
            CIdxTreeLocker idxTreeLocker(m_pIdxTree);
            setSortOrder(m_pModelRootEntry, sortOrder, true);
        }
        m_sortOrder = sortOrder;
        emit_sortOrderChanged(m_sortOrder);
        emit_sortOrderChanged(idxTreeSortOrder2Str(m_sortOrder));
    }
}

//------------------------------------------------------------------------------
EIdxTreeSortOrder CSortFilterProxyModelIdxTree::sortOrder() const
//------------------------------------------------------------------------------
{
    return m_sortOrder;
}

//------------------------------------------------------------------------------
QString CSortFilterProxyModelIdxTree::sortOrderAsString() const
//------------------------------------------------------------------------------
{
    return idxTreeSortOrder2Str(m_sortOrder);
}

/*==============================================================================
protected: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::setExcludeLeaves(
    CModelIdxTreeEntry* i_pModelBranch, bool i_bExcludeLeaves, bool i_bRecursive)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal))
    {
        strMthInArgs = "Branch: " + QString(i_pModelBranch == nullptr ? "nullptr" : i_pModelBranch->keyInTree()) +
            ", ExludeLeaves: " + bool2Str(i_bExcludeLeaves) +
            ", Recursive: " + bool2Str(i_bRecursive);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setExcludeLeaves",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    // Protected method which may only be invoked by public setExcludeLeaves method.
    // The index tree is already locked by the public method.
    //CIdxTreeLocker idxTreeLocker(m_pIdxTree);

    if (i_bRecursive && i_pModelBranch->count() > 0) {
        for (int idxTreeEntryChild = i_pModelBranch->count()-1; idxTreeEntryChild >= 0; --idxTreeEntryChild) {
            CModelIdxTreeEntry* pModelTreeEntryChild = i_pModelBranch->at(idxTreeEntryChild);
            if (pModelTreeEntryChild->isBranch()) {
                setExcludeLeaves(pModelTreeEntryChild, i_bExcludeLeaves, i_bRecursive);
            }
        }
    }

    // Map containing current model entries of the model branch.
    //----------------------------------------------------------

    QMap<QString, CModelIdxTreeEntry*> mappModelTreeEntriesCurr;
    for (int idxTreeEntryChild = 0; idxTreeEntryChild < i_pModelBranch->count(); ++idxTreeEntryChild) {
        CModelIdxTreeEntry* pModelTreeEntryChild = i_pModelBranch->at(idxTreeEntryChild);
        QString strKeyInParentBranch = pModelTreeEntryChild->keyInParentBranch();
        mappModelTreeEntriesCurr.insert(strKeyInParentBranch, pModelTreeEntryChild);
    }

    // Resulting list of branch childs as it should be after applying the filter.
    //---------------------------------------------------------------------------

    CIdxTreeEntry* pBranch = i_pModelBranch->getIdxTreeEntry();

    QMap<QString, CIdxTreeEntry*> mappTreeEntriesNew;
    QVector<CIdxTreeEntry*> arpTreeEntriesNew;

    for (int idxTreeEntryChild = 0; idxTreeEntryChild < pBranch->count(); ++idxTreeEntryChild) {
        CIdxTreeEntry* pTreeEntryChild = pBranch->at(idxTreeEntryChild);
        QString strKeyInParentBranch = pTreeEntryChild->keyInParentBranch();
        if (!i_bExcludeLeaves) {
            arpTreeEntriesNew << pTreeEntryChild;
            mappTreeEntriesNew.insert(strKeyInParentBranch, pTreeEntryChild);
        }
        else if (!pTreeEntryChild->isLeave()) {
            arpTreeEntriesNew << pTreeEntryChild;
            mappTreeEntriesNew.insert(strKeyInParentBranch, pTreeEntryChild);
        }
    }

    // Remove all model entries which should no longer belong to the branch.
    //----------------------------------------------------------------------

    QModelIndex modelIdxParent = _createIndex(i_pModelBranch->indexInParentBranch(), 0, i_pModelBranch);
    if (i_pModelBranch->count() > 0) {
        for (int idxTreeEntryChild = i_pModelBranch->count()-1; idxTreeEntryChild >= 0; --idxTreeEntryChild) {
            CModelIdxTreeEntry* pModelTreeEntryChild = i_pModelBranch->at(idxTreeEntryChild);
            QString strKeyInParentBranch = pModelTreeEntryChild->keyInParentBranch();
            // If the tree entry does no longer belong to the model branch ..
            if (!mappTreeEntriesNew.contains(strKeyInParentBranch)) {
                int idxModelInParentBranch = pModelTreeEntryChild->indexInParentBranch();
                _beginRemoveRows(modelIdxParent, idxModelInParentBranch, idxModelInParentBranch);
                i_pModelBranch->remove(pModelTreeEntryChild);
                mappModelTreeEntriesCurr.remove(strKeyInParentBranch);
                QString strKeyInTree = pModelTreeEntryChild->keyInTree();
                if (!m_mappModelTreeEntries.contains(strKeyInTree)) {
                    throw CException(__FILE__, __LINE__, EResultObjNotInList, strKeyInTree);
                }
                m_mappModelTreeEntries.remove(strKeyInTree);
                delete pModelTreeEntryChild;
                pModelTreeEntryChild = nullptr;
                _endRemoveRows();
            }
        }
    }

    // Create and add model entries which should be newly added.
    //----------------------------------------------------------

    // Please note that "arpTreeEntriesNew" is already filtered and sorted as desired.
    // The model branches "add" method takes the sort order and entry type filter
    // into account and inserts the child at the desired index "idxTreeEntryChild".
    // But for this the used entry type filter got to be set before using "add".

    for (int idxTreeEntryChild = 0; idxTreeEntryChild < arpTreeEntriesNew.size(); ++idxTreeEntryChild) {
        CIdxTreeEntry* pTreeEntryChild = arpTreeEntriesNew[idxTreeEntryChild];
        QString strKeyInParentBranch = pTreeEntryChild->keyInParentBranch();

        // If the tree entry does not yet belong to the model branch ..
        if (!mappModelTreeEntriesCurr.contains(strKeyInParentBranch)) {
            CModelIdxTreeEntry* pModelTreeEntryChild = nullptr;

            if (pTreeEntryChild->isBranch()) {
                pModelTreeEntryChild = new CModelIdxTreeEntry(pTreeEntryChild);
            }
            else if (pTreeEntryChild->isLeave()) {
                pModelTreeEntryChild = new CModelIdxTreeEntry(pTreeEntryChild);
            }
            if (pModelTreeEntryChild != nullptr) {
                _beginInsertRows(modelIdxParent, idxTreeEntryChild, idxTreeEntryChild);
                i_pModelBranch->add(pModelTreeEntryChild);
                QString strKeyInTree = pModelTreeEntryChild->keyInTree();
                m_mappModelTreeEntries.insert(strKeyInTree, pModelTreeEntryChild);
                _endInsertRows();
            }
        }
    }
}

/*==============================================================================
protected: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::setSortOrder(
    CModelIdxTreeEntry* i_pModelBranch,
    EIdxTreeSortOrder i_sortOrder,
    bool i_bRecursive )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Branch: " + QString(i_pModelBranch == nullptr ? "nullptr" : i_pModelBranch->keyInTree()) +
            ", SortOrder: " + idxTreeSortOrder2Str(i_sortOrder) +
            ", Recursive: " + bool2Str(i_bRecursive);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setSortOrder",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    // Protected method which may only be invoked by public setExcludeLeaves method.
    // The index tree is already locked by the public method.
    //CIdxTreeLocker idxTreeLocker(m_pIdxTree);

#if 0
    if (i_pModelBranch->count() == 0) {
        i_pModelBranch->setSortOrder(i_sortOrder);
    }
    else
    {
        if (i_bRecursive) {
            for (int idxTreeEntryChild = i_pModelBranch->count()-1; idxTreeEntryChild >= 0; --idxTreeEntryChild) {
                CModelIdxTreeEntry* pModelTreeEntryChild = i_pModelBranch->at(idxTreeEntryChild);
                if (pModelTreeEntryChild->isBranch()) {
                    setSortOrder(pModelTreeEntryChild, i_sortOrder, i_bRecursive);
                }
            }
        }
        if (i_pModelBranch->count() == 1) {
            i_pModelBranch->setSortOrder(i_sortOrder);
        }
        else {
            QMap<QString, CModelIdxTreeEntry*> mappTreeEntries;
            QModelIndex modelIdxParent = _createIndex(i_pModelBranch->indexInParentBranch(), 0, i_pModelBranch);
            _beginRemoveRows(modelIdxParent, 0, i_pModelBranch->count()-1);
            for (int idxEntryChild = i_pModelBranch->count()-1; idxEntryChild >= 0; --idxEntryChild) {
                CModelIdxTreeEntry* pModelTreeEntryChild = i_pModelBranch->at(idxEntryChild);
                mappTreeEntries.insert(pModelTreeEntryChild->keyInParentBranch(), pModelTreeEntryChild);
                i_pModelBranch->remove(pModelTreeEntryChild);
            }
            _endRemoveRows();

            _beginInsertRows(modelIdxParent, 0, mappTreeEntries.size()-1);
            i_pModelBranch->setSortOrder(i_sortOrder);
            if (i_sortOrder == EIdxTreeSortOrder::NameAscending) {
                for (auto strKeyInParentBranch : mappTreeEntries.keys()) {
                    CModelIdxTreeEntry* pModelTreeEntryChild = mappTreeEntries.value(strKeyInParentBranch);
                    i_pModelBranch->add(pModelTreeEntryChild);
                }
            }
            else if (i_sortOrder == EIdxTreeSortOrder::NameDescending) {
                QMapIterator<QString, CModelIdxTreeEntry*> it(mappTreeEntries);
                it.toBack();
                while (it.hasPrevious()) {
                    it.previous();
                    CModelIdxTreeEntry* pModelTreeEntryChild = mappTreeEntries.value(it.key());
                    i_pModelBranch->add(pModelTreeEntryChild);
                }
            }
            else {
                CIdxTreeEntry* pBranch = i_pModelBranch->getIdxTreeEntry();
                for (int idxEntryChild = 0; idxEntryChild < pBranch->count(); ++idxEntryChild) {
                    CIdxTreeEntry* pTreeEntryChild = pBranch->at(idxEntryChild);
                    if (mappTreeEntries.contains(pTreeEntryChild->keyInParentBranch())) {
                        CModelIdxTreeEntry* pModelTreeEntryChild = mappTreeEntries.value(pTreeEntryChild->keyInParentBranch());
                        i_pModelBranch->add(pModelTreeEntryChild);
                    }
                }
            }
            _endInsertRows();
        }
    }
#endif
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
QString CSortFilterProxyModelIdxTree::getTreeEntryTypeAsString( const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    QString strEntryType = "?";
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid() )
    {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pModelTreeEntry != nullptr )
    {
        strEntryType = pModelTreeEntry->entryType2Str();
    }
    return strEntryType;
}

//------------------------------------------------------------------------------
QString CSortFilterProxyModelIdxTree::getTreeEntryName( const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    QString strEntryName;
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid() )
    {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pModelTreeEntry != nullptr )
    {
        strEntryName = pModelTreeEntry->name();
    }
    return strEntryName;
}

//------------------------------------------------------------------------------
QString CSortFilterProxyModelIdxTree::getTreeEntryPath( const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    QString strEntryPath;
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid() )
    {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pModelTreeEntry != nullptr )
    {
        strEntryPath = pModelTreeEntry->path();
    }
    return strEntryPath;
}

//------------------------------------------------------------------------------
QString CSortFilterProxyModelIdxTree::getTreeEntryAbsoluteNodePath( const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    QString strEntryPath;
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid() )
    {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pModelTreeEntry != nullptr )
    {
        if (pModelTreeEntry->isRoot() )
        {
            strEntryPath = pModelTreeEntry->name();
        }
        else
        {
            strEntryPath = m_pModelRootEntry->name();
            strEntryPath += nodeSeparator();
            if (pModelTreeEntry->parentBranch() != m_pModelRootEntry )
            {
                strEntryPath += pModelTreeEntry->path();
                strEntryPath += nodeSeparator();
            }
            strEntryPath += pModelTreeEntry->name();
        }
    }
    return strEntryPath;
}

//------------------------------------------------------------------------------
QString CSortFilterProxyModelIdxTree::getTreeEntryKeyInTree( const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    QString strEntryKey;
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid() )
    {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pModelTreeEntry != nullptr )
    {
        strEntryKey = pModelTreeEntry->keyInTree();
    }
    return strEntryKey;
}

//------------------------------------------------------------------------------
int CSortFilterProxyModelIdxTree::getTreeEntryIndexInTree( const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    int idx = -1;
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid() )
    {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pModelTreeEntry != nullptr )
    {
        idx = pModelTreeEntry->indexInTree();
    }
    return idx;
}

//------------------------------------------------------------------------------
QString CSortFilterProxyModelIdxTree::getTreeEntryKeyInParentPath( const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    QString strEntryKey;
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid() )
    {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pModelTreeEntry != nullptr )
    {
        strEntryKey = pModelTreeEntry->keyInParentBranch();
    }
    return strEntryKey;
}

//------------------------------------------------------------------------------
int CSortFilterProxyModelIdxTree::getTreeEntryKeyIndexInParentPath( const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    int idx = -1;
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid() )
    {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pModelTreeEntry != nullptr )
    {
        idx = pModelTreeEntry->indexInParentBranch();
    }
    return idx;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::setIsExpanded( CModelIdxTreeEntry* i_pModelBranch, bool i_bIsExpanded )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal))
    {
        strMthInArgs = "Branch: " + QString(i_pModelBranch == nullptr ? "nullptr" : i_pModelBranch->keyInTree()) +
            ", IsExpanded: " + bool2Str(i_bIsExpanded);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setIsExpanded",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (i_pModelBranch == nullptr )
    {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, "i_pModelBranch == nullptr");
    }

    if (i_pModelBranch->isExpanded() != i_bIsExpanded )
    {
        i_pModelBranch->setIsExpanded(i_bIsExpanded);

        QModelIndex modelIdxTL = _createIndex(i_pModelBranch->indexInParentBranch(), 0, i_pModelBranch);
        QModelIndex modelIdxBR = _createIndex(i_pModelBranch->indexInParentBranch(), columnCount()-1, i_pModelBranch);

        emit_dataChanged(modelIdxTL, modelIdxBR);
    }

} // setIsExpanded

//------------------------------------------------------------------------------
bool CSortFilterProxyModelIdxTree::areAllParentBranchesExpanded( CModelIdxTreeEntry* i_pModelBranch ) const
//------------------------------------------------------------------------------
{
    CModelIdxTreeEntry* pModelBranchParent = i_pModelBranch->parentBranch();

    bool bAre = pModelBranchParent == nullptr ? true : pModelBranchParent->isExpanded();

    if (bAre && pModelBranchParent != nullptr )
    {
        pModelBranchParent = pModelBranchParent->parentBranch();

        bAre = pModelBranchParent == nullptr ? true : pModelBranchParent->isExpanded();
    }
    return bAre;

} // areAllParentBranchesExpanded

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::setIsSelected(
    CModelIdxTreeEntry* i_pModelTreeEntry, bool i_bIsSelected, bool i_bRecursive )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TreeEntry: " + QString(i_pModelTreeEntry == nullptr ? "nullptr" : i_pModelTreeEntry->keyInTree()) +
            ", IsSelected: " + bool2Str(i_bIsSelected) +
            ", Recursive: " + bool2Str(i_bRecursive);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setIsSelected",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (i_pModelTreeEntry == nullptr)
    {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, "i_pModelTreeEntry == nullptr");
    }

    if (i_bRecursive)
    {
        if (i_pModelTreeEntry->isRoot() || i_pModelTreeEntry->isBranch() )
        {
            CModelIdxTreeEntry* pModelBranch = i_pModelTreeEntry;

            for( int idxModelTreeEntry = 0; idxModelTreeEntry < pModelBranch->count(); ++idxModelTreeEntry )
            {
                CModelIdxTreeEntry* pModelTreeEntry = pModelBranch->at(idxModelTreeEntry);
                setIsSelected(pModelTreeEntry, i_bIsSelected, i_bRecursive);
            }
        }
    }

    if (i_pModelTreeEntry->isSelected() != i_bIsSelected)
    {
        i_pModelTreeEntry->setIsSelected(i_bIsSelected);

        QModelIndex modelIdxTL = _createIndex(i_pModelTreeEntry->indexInParentBranch(), 0, i_pModelTreeEntry);
        QModelIndex modelIdxBR = _createIndex(i_pModelTreeEntry->indexInParentBranch(), columnCount()-1, i_pModelTreeEntry);

        emit_dataChanged(modelIdxTL, modelIdxBR);
    }

} // setIsSelected

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
CModelIdxTreeEntry* CSortFilterProxyModelIdxTree::findBranch(const QString& i_strPath) const
//------------------------------------------------------------------------------
{
    QString strEntryType = CIdxTreeEntry::entryType2Str(
        CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strPath;
    QString strKeyInTree;
    if (i_strPath.startsWith(strEntryType + ":")) {
        strKeyInTree = i_strPath;
    }
    else {
        strKeyInTree = strEntryType + ":" + i_strPath;
    }
    return findEntry(strKeyInTree);
}

//------------------------------------------------------------------------------
CModelIdxTreeEntry* CSortFilterProxyModelIdxTree::findBranch(
    const QString& i_strParentPath, const QString& i_strBranchName) const
//------------------------------------------------------------------------------
{
    QString strEntryType = CIdxTreeEntry::entryType2Str(
        CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree;
    if (i_strParentPath.isEmpty()) {
        strKeyInTree = strEntryType + ":" + i_strBranchName;
    }
    else if (i_strParentPath.startsWith(strEntryType + ":")) {
        strKeyInTree = i_strParentPath + nodeSeparator() + i_strBranchName;
    }
    else {
        strKeyInTree = strEntryType + ":" + i_strParentPath + nodeSeparator() + i_strBranchName;
    }
    return findEntry(strKeyInTree);
}

//------------------------------------------------------------------------------
CModelIdxTreeEntry* CSortFilterProxyModelIdxTree::findLeave(const QString& i_strPath) const
//------------------------------------------------------------------------------
{
    QString strEntryType = CIdxTreeEntry::entryType2Str(
        CIdxTreeEntry::EEntryType::Leave, EEnumEntryAliasStrSymbol);
    QString strKeyInTree;
    if (i_strPath.startsWith(strEntryType + ":")) {
        strKeyInTree = i_strPath;
    }
    else {
        strKeyInTree = strEntryType + ":" + i_strPath;
    }
    return findEntry(strKeyInTree);
}

//------------------------------------------------------------------------------
CModelIdxTreeEntry* CSortFilterProxyModelIdxTree::findLeave(
    const QString& i_strParentPath, const QString& i_strLeaveName) const
//------------------------------------------------------------------------------
{
    QString strEntryType = CIdxTreeEntry::entryType2Str(
        CIdxTreeEntry::EEntryType::Leave, EEnumEntryAliasStrSymbol);
    QString strKeyInTree;
    if (i_strParentPath.isEmpty()) {
        strKeyInTree = strEntryType + ":" + i_strLeaveName;
    }
    else if (i_strParentPath.startsWith(strEntryType + ":")) {
        strKeyInTree = i_strParentPath + nodeSeparator() + i_strLeaveName;
    }
    else {
        strKeyInTree = strEntryType + ":" + i_strParentPath + nodeSeparator() + i_strLeaveName;
    }
    return findEntry(strKeyInTree);
}

//------------------------------------------------------------------------------
CModelIdxTreeEntry* CSortFilterProxyModelIdxTree::findEntry(const QString& i_strKeyInTree) const
//------------------------------------------------------------------------------
{
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (m_pModelRootEntry != nullptr && m_pModelRootEntry->keyInTree().compare(i_strKeyInTree) == 0 ) {
        pModelTreeEntry = m_pModelRootEntry;
    }
    else {
        pModelTreeEntry = m_mappModelTreeEntries.value(i_strKeyInTree, nullptr);
    }
    return pModelTreeEntry;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
QModelIndex CSortFilterProxyModelIdxTree::index( const QString& i_strKeyInTree, int i_iClm ) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "KeyInTree: " + i_strKeyInTree + ", Clm: " + QString::number(i_iClm);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "index",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CModelIdxTreeEntry* pModelTreeEntry = findEntry(i_strKeyInTree);
    int iRow = -1;
    int iClm = i_iClm >= 0 ? i_iClm : 0;
    if (pModelTreeEntry != nullptr) {
        iRow = pModelTreeEntry->indexInParentBranch();
    }
    QModelIndex modelIdx = _createIndex(iRow, iClm, pModelTreeEntry);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(CIdxTreeModel::modelIdx2Str(modelIdx));
    }
    #endif
    return modelIdx;
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::onIdxTreeAboutToBeDestroyed()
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

    clear(m_pModelRootEntry);

    // The root entry will neither be added to the list nor to the map of tree entries.
    m_pModelRootEntry->setIndexInParentBranch(-1);

    delete m_pModelRootEntry;
    m_pModelRootEntry = nullptr;

    #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
    reset();
    #else
    _beginResetModel();
    _endResetModel();
    #endif
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! 
*/
void CSortFilterProxyModelIdxTree::onIdxTreeEntryAdded( const QString& i_strKeyInTree )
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

    CIdxTreeLocker idxTreeLocker(m_pIdxTree);

    CIdxTreeEntry* pTreeEntry = m_pIdxTree->findEntry(i_strKeyInTree);
    CModelIdxTreeEntry* pModelTreeEntry = findEntry(i_strKeyInTree);

    if (pTreeEntry != nullptr && pModelTreeEntry == nullptr) {
        CIdxTreeEntry* pParentBranch = pTreeEntry->parentBranch();
        CModelIdxTreeEntry* pModelParentBranch = m_pModelRootEntry;
        if (pParentBranch != m_pIdxTree->root()) {
            pModelParentBranch = findEntry(pParentBranch->keyInTree());
            // Must not happen as on adding a node to the index tree all parent
            // branches are created and for each parent branch the treeEntryAdded
            // signal is emitted and this slot is called created the corresponding
            // model branch entry.
            if (pModelParentBranch == nullptr) {
                throw CException(__FILE__, __LINE__, EResultInternalProgramError, "ModelParentBranch == nullptr");
            }
        }
        if (pTreeEntry->isBranch()) {
            pModelTreeEntry = new CModelIdxTreeEntry(pTreeEntry);
            //pModelTreeEntry->setSortOrder(m_sortOrder);
            //pModelTreeEntry->setExcludeLeaves(m_bExcludeLeaves);
        }
        else if (pTreeEntry->isLeave() && !m_bExcludeLeaves) {
            pModelTreeEntry = new CModelIdxTreeEntry(pTreeEntry);
        }
        if (pModelTreeEntry != nullptr) {
            int idxInParentBranch = pModelParentBranch->add(pModelTreeEntry);
            m_mappModelTreeEntries.insert(i_strKeyInTree, pModelTreeEntry);
            QModelIndex modelIdxParent = _createIndex(pModelParentBranch->indexInParentBranch(), 0, pModelParentBranch);
            _beginInsertRows(modelIdxParent, idxInParentBranch, idxInParentBranch);
            _endInsertRows();
            if (pTreeEntry->isBranch()) {
                for (int idxEntry = 0; idxEntry < pTreeEntry->size(); ++idxEntry) {
                    CIdxTreeEntry* pTreeEntryChild = pTreeEntry->at(idxEntry);
                    onIdxTreeEntryAdded(pTreeEntryChild->keyInTree());
                }
            }
        }
    }
}

//------------------------------------------------------------------------------
/*! 
*/
void CSortFilterProxyModelIdxTree::onIdxTreeEntryChanged( const QString& i_strKeyInTree )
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

    CModelIdxTreeEntry* pModelTreeEntry = findEntry(i_strKeyInTree);
    if (pModelTreeEntry != nullptr) {
        QModelIndex modelIdxTL = index(i_strKeyInTree, 0);
        QModelIndex modelIdxBR = index(i_strKeyInTree, columnCount()-1);
        emit_dataChanged(modelIdxTL, modelIdxBR);
    }
}

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::onIdxTreeEntryAboutToBeRemoved(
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

    CModelIdxTreeEntry* pModelTreeEntry = findEntry(i_strKeyInTree);

    // Please note that the model may not contain each index tree entry as a filter
    // may have been applied.
    if (pModelTreeEntry != nullptr) {
        if (pModelTreeEntry->isBranch()) {
            clear(pModelTreeEntry);
        }
        remove(pModelTreeEntry);
        delete pModelTreeEntry;
        pModelTreeEntry = nullptr;
    }
}

//------------------------------------------------------------------------------
/*! 
*/
void CSortFilterProxyModelIdxTree::onIdxTreeEntryMoved(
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
        /* strMethod          */ "onIdxTreeEntryMoved",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    #ifndef NEW_CODE
    CModelIdxTreeEntry* pModelTreeEntry = findEntry(i_strKeyInTreeOld);
    CModelIdxTreeEntry* pModelTargetBranch = findBranch(i_strTargetBranchPath);
    // Please note that the model may not contain each index tree entry as a filter
    // may have been applied.
    if (pModelTreeEntry != nullptr && pModelTargetBranch != nullptr) {
        CModelIdxTreeEntry* pModelParentBranchPrev = pModelTreeEntry->parentBranch();
        QModelIndex modelIdxParentPrev = _createIndex(pModelParentBranchPrev->indexInParentBranch(), 0, pModelParentBranchPrev);
        int idxInParentBranchPrev = pModelTreeEntry->indexInParentBranch();
        _beginRemoveRows(modelIdxParentPrev, idxInParentBranchPrev, idxInParentBranchPrev);
        pModelParentBranchPrev->remove(pModelTreeEntry);
        _endRemoveRows();
        int idxInParentBranch = pModelTargetBranch->add(pModelTreeEntry);
        QModelIndex modelIdxTargetBranch = _createIndex(idxInParentBranch, 0, pModelTargetBranch);
        _beginInsertRows(modelIdxTargetBranch, idxInParentBranch, idxInParentBranch);
        _endInsertRows();
    }
    #else
    CModelIdxTreeEntry* pModelTreeEntry = findEntry(i_strKeyInTreeOld);
    int idxInSourceParentBranch = pModelTreeEntry->indexInParentBranch();
    CModelIdxTreeEntry* pModelTreeEntrySourceParentBranch = pModelTreeEntry->parentBranch();
    QModelIndex modelIdxSourceParentBranch = index(i_strKeyInTreeOld, 0);

    CModelIdxTreeEntry* pModelTreeEntryTargetParentBranch = findEntry(i_strTargetBranchKeyInTree);
    QModelIndex modelIdxTargetParentBranch =
        _createIndex(pModelTreeEntryTargetParentBranch->indexInParentBranch(), 0, pModelTreeEntryTargetParentBranch);

    pModelTreeEntrySourceParentBranch->remove(pModelTreeEntry);
    int idxInTargetParentBranch = pModelTreeEntryTargetParentBranch->add(pModelTreeEntry);

    bool bRowsMoved = false;
    if (pModelTreeEntryTargetParentBranch != pModelTreeEntrySourceParentBranch) {
        bRowsMoved = _beginMoveRows(
            modelIdxSourceParentBranch, idxInSourceParentBranch, idxInSourceParentBranch,
            modelIdxTargetParentBranch, idxInTargetParentBranch);
    }
    else {
        bRowsMoved = _beginMoveRows(
            modelIdxSourceParentBranch, idxInSourceParentBranch, idxInSourceParentBranch,
            modelIdxTargetParentBranch, idxInTargetParentBranch);
    }
    if (!bRowsMoved) {
        QString strAddErrInfo = "Could not move row " + i_strKeyInTreeOld + " to " + i_strKeyInTreeNew;
        throw CException(__FILE__, __LINE__, EResultInvalidMethodCall, strAddErrInfo);
    }
    else {
        _endMoveRows();
    }
    #endif
}

//------------------------------------------------------------------------------
/*! 
*/
void CSortFilterProxyModelIdxTree::onIdxTreeEntryRenamed(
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
        /* strMethod          */ "onIdxTreeEntryRenamed",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CModelIdxTreeEntry* pModelTreeEntry = findEntry(i_strKeyInTreeOld);

    // Please note that the model may not contain each index tree entry as a filter
    // may have been applied.
    if (pModelTreeEntry != nullptr) {
        CModelIdxTreeEntry* pModelParentBranch = pModelTreeEntry->parentBranch();
        if (pModelParentBranch != nullptr) {
            if (m_mappModelTreeEntries.contains(i_strKeyInTreeOld)) {
                throw CException(__FILE__, __LINE__, EResultObjAlreadyInList, i_strKeyInTreeOld);
            }
            QString strBranchPath;
            QString strNameOld;
            m_pIdxTree->splitPathStr(i_strKeyInTreeOld, &strBranchPath, &strNameOld);
            if (strNameOld != i_strNameOld) {
                throw CException(__FILE__, __LINE__, EResultInternalProgramError);
            }

            QString strKeyInTreeNew = m_pIdxTree->buildKeyInTreeStr(
                pModelTreeEntry->entryTypeSymbol(), strBranchPath, i_strNameNew);

            QModelIndex modelIdxParent =
                _createIndex(pModelParentBranch->indexInParentBranch(), 0, pModelParentBranch);
            int idxInParentBranchOld = pModelTreeEntry->indexInParentBranch();
            m_mappModelTreeEntries.remove(i_strKeyInTreeOld);
            pModelTreeEntry->setKeyInTree(strKeyInTreeNew);
            m_mappModelTreeEntries.insert(strKeyInTreeNew, pModelTreeEntry);
            int idxInParentBranchNew = pModelTreeEntry->indexInParentBranch();
            // Moved below its parent node ...
            if (idxInParentBranchOld != idxInParentBranchNew) {
                bool bRowsMoved = _beginMoveRows(
                    modelIdxParent, idxInParentBranchOld, idxInParentBranchOld,
                    modelIdxParent, idxInParentBranchNew);
                    if (!bRowsMoved) {
                        QString strAddErrInfo = "Could not move row " + i_strKeyInTreeOld + " to " + strKeyInTreeNew;
                        throw CException(__FILE__, __LINE__, EResultInvalidMethodCall, strAddErrInfo);
                    }
                    else {
                        _endMoveRows();
                    }
            }
            // Kept position below its parent node ...
            else {
                QModelIndex modelIdxTL = _createIndex(idxInParentBranchOld, 0, pModelTreeEntry);
                QModelIndex modelIdxBR = _createIndex(idxInParentBranchOld, columnCount()-1, pModelTreeEntry);
                emit_dataChanged(modelIdxTL, modelIdxBR);
            }
        }
    }
}

/*==============================================================================
protected: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::clear( CModelIdxTreeEntry* i_pModelBranch, bool i_bDestroyTreeEntries )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Branch: " + QString(i_pModelBranch == nullptr ? "nullptr" : i_pModelBranch->keyInTree()) +
            ", DestroyEntries: " + bool2Str(i_bDestroyTreeEntries);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "clear",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (i_pModelBranch == nullptr) {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, "i_pModelBranch == nullptr");
    }

    // Do not send model signals upon destruction as views are already invalid
    // or are also being destroyed.
    if (m_bIsAboutToBeDestroyed) {
        // RAPID destruction without model signals. Remove all entries from the map.
        QVector<CModelIdxTreeEntry*> entriesToDelete;
        entriesToDelete.reserve(m_mappModelTreeEntries.size());

        // Collect all entries recursively
        collectEntriesRecursive(i_pModelBranch, entriesToDelete);

        // Remove all keys from the map
        for (CModelIdxTreeEntry* pEntry : entriesToDelete) {
            m_mappModelTreeEntries.remove(pEntry->keyInTree());
        }

        // Remove parent references (prevents remove() in destructor)
        for (CModelIdxTreeEntry* pEntry : entriesToDelete) {
            pEntry->setParentBranch(nullptr);
        }

        // Clear array without individual remove() calls
        i_pModelBranch->clearWithoutDelete();

        // Now delete all entries
        if (i_bDestroyTreeEntries) {
            for (CModelIdxTreeEntry* pModelTreeEntry : entriesToDelete) {
                delete pModelTreeEntry;
                pModelTreeEntry = nullptr;
            }
        }
    }
    else if (!i_pModelBranch->empty()) {
        // Normal deletion: Send model signals
        for (int idxEntry = i_pModelBranch->count()-1; idxEntry >= 0; --idxEntry) {
            CModelIdxTreeEntry* pModelTreeEntry = i_pModelBranch->at(idxEntry);
            if (pModelTreeEntry->isBranch()) {
                clear(pModelTreeEntry, i_bDestroyTreeEntries);
            }
            remove(pModelTreeEntry);
            if (i_bDestroyTreeEntries) {
                delete pModelTreeEntry;
                pModelTreeEntry = nullptr;
            }
        }
    }
}

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::collectEntriesRecursive(
    CModelIdxTreeEntry* i_pModelBranch, QVector<CModelIdxTreeEntry*>& io_arEntries)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Branch: " + QString(i_pModelBranch == nullptr ? "nullptr" : i_pModelBranch->keyInTree());
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "collectEntriesRecursive",
        /* strMethodInArgs    */ strMthInArgs );
    #endif
    for (int idxEntry = 0; idxEntry < i_pModelBranch->count(); ++idxEntry) {
        CModelIdxTreeEntry* pEntry = i_pModelBranch->at(idxEntry);
        io_arEntries.append(pEntry);
        if (pEntry->isBranch()) {
            collectEntriesRecursive(pEntry, io_arEntries);
        }
    }
}

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::remove( CModelIdxTreeEntry* i_pModelTreeEntry )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TreeEntry: " + QString(i_pModelTreeEntry == nullptr ? "nullptr" : i_pModelTreeEntry->keyInTree());
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "remove",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    if (i_pModelTreeEntry == nullptr) {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, "i_pModelTreeEntry == nullptr");
    }

    if (i_pModelTreeEntry != m_pModelRootEntry) {
        CModelIdxTreeEntry* pModelParentBranch = i_pModelTreeEntry->parentBranch();
        int idxInParentBranch = i_pModelTreeEntry->indexInParentBranch();
        if ( pModelParentBranch != nullptr && idxInParentBranch >= 0) {
            QModelIndex modelIdxParent = _createIndex(pModelParentBranch->indexInParentBranch(), 0, pModelParentBranch);
            _beginRemoveRows(modelIdxParent, idxInParentBranch, idxInParentBranch);
            QString strKeyInTree = i_pModelTreeEntry->keyInTree();
            if (!m_mappModelTreeEntries.contains(strKeyInTree)) {
                throw CException(__FILE__, __LINE__, EResultObjNotInList, strKeyInTree);
            }
            m_mappModelTreeEntries.remove(strKeyInTree);
            pModelParentBranch->remove(i_pModelTreeEntry);
            _endRemoveRows();
        }
    }
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
int CSortFilterProxyModelIdxTree::columnWidthByColumn(
    int i_iClm, int i_iFontPixelSize, const QModelIndex& i_modelIdxParent)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;

    #ifdef ZS_TRACE_GUI_MODELS
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Clm: " + CIdxTreeModel::column2Str(static_cast<CIdxTreeModel::EColumn>(i_iClm)) +
            ", FontPixelSize: " + QString::number(i_iFontPixelSize) +
            ", ModelIdxParent: " + CIdxTreeModel::modelIdx2Str(i_modelIdxParent);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjNoisyMethods,
        /* eDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "columnWidthByColumn",
        /* strMthInArgs */ strMthInArgs );
    #endif

    int iClmWidth = 1;

    if (i_iClm >= 0 && i_iClm < m_ariClmWidths.count() )
    {
        //iClmWidth = m_ariClmWidths[i_iClm];

        //if (iClmWidth == 0)
        {
            QFont fnt = QGuiApplication::font();
            if (i_iFontPixelSize > 0) {
                fnt.setPixelSize(i_iFontPixelSize);
            }

            QFontMetrics fntMetrics = QFontMetrics(fnt);

            if (!i_modelIdxParent.isValid() )
            {
                QString strClmHeader = headerData(i_iClm, Qt::Horizontal).toString();
                #if QT_VERSION >= QT_VERSION_CHECK(5, 11, 0)
                iClmWidth = fntMetrics.horizontalAdvance(strClmHeader);
                #else
                iClmWidth = fntMetrics.boundingRect(strClmHeader).width();
                #endif
            }

            for( int iRowIdx = 0; iRowIdx < rowCount(i_modelIdxParent); ++iRowIdx )
            {
                QModelIndex modelIdxParent = index(iRowIdx, i_iClm, i_modelIdxParent);
                if (rowCount(modelIdxParent) > 0 )
                {
                    iClmWidth = qMax(iClmWidth, columnWidthByColumn(i_iClm, i_iFontPixelSize, modelIdxParent));
                }

                QString strType = "string";
                QVariant varData = data(
                    index(iRowIdx, i_iClm, i_modelIdxParent),
                    static_cast<int>(CIdxTreeModel::ERole::Type));
                #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                if (varData.canConvert(QVariant::String) )
                #else
                // static_cast to avoid deprecation warning
                if (varData.canConvert(static_cast<QMetaType>(QMetaType::QString)) )
                #endif
                {
                    strType = varData.toString();
                }
                if (strType == "string" || strType == "int" )
                {
                    varData = data(index(iRowIdx, i_iClm, i_modelIdxParent), Qt::DisplayRole);
                    #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                    if (varData.canConvert(QVariant::String) )
                    #else
                    // static_cast to avoid deprecation warning
                    if (varData.canConvert(static_cast<QMetaType>(QMetaType::QString)) )
                    #endif
                    {
                        QString strCellData = varData.toString();
                        #if QT_VERSION >= QT_VERSION_CHECK(5, 11, 0)
                        iClmWidth = qMax(iClmWidth, fntMetrics.horizontalAdvance(strCellData));
                        #else
                        iClmWidth = qMax(iClmWidth, fntMetrics.boundingRect(strCellData).width());
                        #endif
                    }
                }
                else if (strType == "imageUrl" || strType == "icon" )
                {
                    varData = data(index(iRowIdx, i_iClm, i_modelIdxParent), Qt::DisplayRole);
                    #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
                    if (varData.canConvert(QVariant::String) )
                    #else
                    // static_cast to avoid deprecation warning
                    if (varData.canConvert(static_cast<QMetaType>(QMetaType::QString)) )
                    #endif
                    {
                        QString strCellData = varData.toString();
                        QPixmap pixmap(strCellData);
                        iClmWidth = qMax(iClmWidth, pixmap.width());
                    }
                }
            }

            if (!i_modelIdxParent.isValid() )
            {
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

} // columnWidthByColumn

//------------------------------------------------------------------------------
int CSortFilterProxyModelIdxTree::columnWidthByRole(const QByteArray& i_byteArrRole, int i_iFontPixelSize, const QModelIndex& i_modelIdxParent)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Role: " + i_byteArrRole +
            ", FontPixelSize: " + QString::number(i_iFontPixelSize) +
            ", ModelIdxParent: " + CIdxTreeModel::modelIdx2Str(i_modelIdxParent, CIdxTreeModel::byteArr2Role(i_byteArrRole));
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjNoisyMethods,
        /* eDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "columnWidthByRole",
        /* strMthInArgs */ strMthInArgs );
    #endif

    int iClmWidth = 1;
    int iRole = CIdxTreeModel::byteArr2Role(i_byteArrRole);
    CIdxTreeModel::EColumn clm = CIdxTreeModel::role2Column(iRole);
    if (clm != CIdxTreeModel::EColumnUndefined) {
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
int CSortFilterProxyModelIdxTree::rowCount( const QModelIndex& i_modelIdxParent ) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdxParent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxParent, 0) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "rowCount",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    int iRowCount = 1;
    if (m_pModelRootEntry != nullptr) {
        if (i_modelIdxParent.isValid()) {
            CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdxParent.internalPointer());
            if (pModelTreeEntry != nullptr) {
                if (pModelTreeEntry->isRoot() || pModelTreeEntry->isBranch()) {
                    CModelIdxTreeEntry* pModelParentBranch = pModelTreeEntry;
                    iRowCount = pModelParentBranch->size();
                }
                else {
                    iRowCount = 0;
                }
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
int CSortFilterProxyModelIdxTree::columnCount( const QModelIndex& i_modelIdxParent ) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdxParent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "columnCount",
        /* strMethodInArgs    */ strMthInArgs );
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(CIdxTreeModel::EColumnCount);
    }
    #endif
    return CIdxTreeModel::EColumnCount;
}

//------------------------------------------------------------------------------
QModelIndex CSortFilterProxyModelIdxTree::index(int i_iRow, int i_iCol, const QModelIndex& i_modelIdxParent) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Row: " + QString::number(i_iRow) + ", Clm: " + QString::number(i_iCol) +
            ", ModelIdxParent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "index",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QModelIndex modelIdx;
    if (hasIndex(i_iRow, i_iCol, i_modelIdxParent)) {
        CModelIdxTreeEntry* pModelTreeEntry = nullptr;
        if (!i_modelIdxParent.isValid()) {
            pModelTreeEntry = m_pModelRootEntry;
        }
        else {
            CModelIdxTreeEntry* pModelParentTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdxParent.internalPointer());
            if (pModelParentTreeEntry == nullptr) {
                throw CException(__FILE__, __LINE__, EResultInternalProgramError);
            }
            if (!pModelParentTreeEntry->isRoot() && !pModelParentTreeEntry->isBranch()) {
                throw CException(__FILE__, __LINE__, EResultInternalProgramError);
            }
            CModelIdxTreeEntry* pModelParentBranch = pModelParentTreeEntry;
            if (i_iRow >= 0 && i_iRow < pModelParentBranch->size()) {
                pModelTreeEntry = pModelParentBranch->at(i_iRow);
            }
        }
        if (pModelTreeEntry != nullptr) {
            modelIdx = _createIndex(i_iRow, i_iCol, pModelTreeEntry);
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(CIdxTreeModel::modelIdx2Str(modelIdx));
    }
    #endif
    return modelIdx;
}

//------------------------------------------------------------------------------
QModelIndex CSortFilterProxyModelIdxTree::parent( const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CIdxTreeModel::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "parent",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QModelIndex modelIdxParent;
    if (i_modelIdx.isValid()) {
        CModelIdxTreeEntry* pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
        if (pModelTreeEntry == nullptr) {
            throw CException(__FILE__, __LINE__, EResultInternalProgramError);
        }
        CModelIdxTreeEntry* pModelParentBranch = pModelTreeEntry->parentBranch();
        if (pModelParentBranch != nullptr) {
            modelIdxParent = _createIndex( pModelParentBranch->indexInParentBranch(), 0, pModelParentBranch);
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(CIdxTreeModel::modelIdx2Str(modelIdxParent));
    }
    #endif
    return modelIdxParent;
}

/*==============================================================================
public: // overridables of base class QAbstractItemModel
==============================================================================*/

//------------------------------------------------------------------------------
QVariant CSortFilterProxyModelIdxTree::headerData(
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
            case CIdxTreeModel::EColumnTreeEntryName:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Name";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10, 16);
                }
                break;
            }
            case CIdxTreeModel::EColumnTreeEntryNameDecorated:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Decorated Name";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case CIdxTreeModel::EColumnTreeEntryTypeImageUrl:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Type Image Url";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case CIdxTreeModel::EColumnTreeEntryTypeIcon:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Type";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case CIdxTreeModel::EColumnTreeEntryType:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Type";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case CIdxTreeModel::EColumnInternalId:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Internal-Id";
                }
                break;
            }
            case CIdxTreeModel::EColumnIdxInTree:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "IdxInTree";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case CIdxTreeModel::EColumnIdxInParentBranch:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "IdxInParentBranch";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case CIdxTreeModel::EColumnKeyInTree:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "KeyInTree";
                }
                else if (i_iRole == Qt::SizeHintRole) {
                    //varData = QSize(10,16);
                }
                break;
            }
            case CIdxTreeModel::EColumnKeyInParentBranch:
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
Qt::ItemFlags CSortFilterProxyModelIdxTree::flags( const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CIdxTreeModel::modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "flags",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    Qt::ItemFlags uFlags = QAbstractItemModel::flags(i_modelIdx);

    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pModelTreeEntry != nullptr) {
        if (m_supportedDropActions & (Qt::CopyAction | Qt::MoveAction)) {
            if (pModelTreeEntry->isRoot()) {
                uFlags = uFlags | Qt::ItemIsDropEnabled;
            }
            else if (pModelTreeEntry->isBranch()) {
                uFlags = uFlags | Qt::ItemIsDragEnabled | Qt::ItemIsDropEnabled;
            }
            else if (pModelTreeEntry->isLeave()) {
                uFlags = uFlags | Qt::ItemIsDragEnabled;
            }
        }
        if (i_modelIdx.column() == CIdxTreeModel::EColumnTreeEntryName) {
            if (m_bNamesAreEditable) {
                if (pModelTreeEntry != m_pModelRootEntry) {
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
Qt::DropActions CSortFilterProxyModelIdxTree::supportedDropActions() const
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
QVariant CSortFilterProxyModelIdxTree::data( const QModelIndex& i_modelIdx, int i_iRole ) const
//------------------------------------------------------------------------------
{
    CIdxTreeModel::EColumn clm = static_cast<CIdxTreeModel::EColumn>(i_modelIdx.column());
    int iRole = i_iRole;
    if (i_iRole >= static_cast<int>(CIdxTreeModel::ERole::FirstDataColumnRole)) {
        clm = CIdxTreeModel::role2Column(i_iRole);
        iRole = Qt::DisplayRole;
    }

    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs  = "ModelIdx {" + CIdxTreeModel::modelIdx2Str(i_modelIdx, i_iRole) + "}" +
            ", Role: " + QString::number(i_iRole) + " (" + CIdxTreeModel::role2Str(i_iRole) + ")";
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
        static_cast<int>(CIdxTreeModel::ERole::Sort),
        static_cast<int>(CIdxTreeModel::ERole::ImageUrl),
        static_cast<int>(CIdxTreeModel::ERole::Type)
    };

    QVariant varData;
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }

    if (pModelTreeEntry != nullptr && s_rolesHandled.contains(iRole)) {
        switch (clm)
        {
            case CIdxTreeModel::EColumnTreeEntryName:
            {
                if (iRole == static_cast<int>(CIdxTreeModel::ERole::Type)) {
                    varData = QLatin1String("string");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole
                    || iRole == Qt::ToolTipRole || iRole == Qt::ForegroundRole)
                {
                    QString strKeyInTree = pModelTreeEntry->keyInTree();
                    if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                        varData = pModelTreeEntry->name();
                    }
                    else if (iRole == Qt::ToolTipRole) {
                        QString strData;
                        strData = "KeyInTree: " + strKeyInTree +
                            "\nKeyInParentBranch: " + pModelTreeEntry->keyInParentBranch() +
                            "\nIdxInTree: " + QString::number(pModelTreeEntry->indexInTree()) +
                            "\nIdxInParentBranch: " + QString::number(pModelTreeEntry->indexInParentBranch()) +
                            "\nSelected: " + bool2Str(pModelTreeEntry->isSelected());
                        if (pModelTreeEntry->isRoot() || pModelTreeEntry->isBranch()) {
                            strData += "\nExpanded: " + bool2Str(pModelTreeEntry->isExpanded());
                        }
                        varData = strData;
                    }
                }
                else if (iRole == Qt::DecorationRole) {
                    varData = CIdxTreeModel::getIcon(pModelTreeEntry->entryTypeSymbol());
                }
                break;
            }
            case CIdxTreeModel::EColumnTreeEntryNameDecorated:
            {
                if (iRole == static_cast<int>(CIdxTreeModel::ERole::Type)) {
                    varData = QLatin1String("imageUrl");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::DecorationRole) {
                    QString strUrl = CIdxTreeModel::getImageUrl(pModelTreeEntry->entryTypeSymbol());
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
            case CIdxTreeModel::EColumnTreeEntryTypeImageUrl:
            {
                if (iRole == static_cast<int>(CIdxTreeModel::ERole::Type)) {
                    varData = QLatin1String("imageUrl");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::DecorationRole) {
                    QString strUrl = CIdxTreeModel::getImageUrl(pModelTreeEntry->entryTypeSymbol());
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
            case CIdxTreeModel::EColumnTreeEntryTypeIcon:
            {
                if (iRole == static_cast<int>(CIdxTreeModel::ERole::Type)) {
                    varData = QLatin1String("icon");
                }
                else if (iRole == Qt::DisplayRole) {
                }
                else if (i_iRole == Qt::DecorationRole) {
                    varData = CIdxTreeModel::getIcon(pModelTreeEntry->entryTypeSymbol());
                }
                break;
            }
            case CIdxTreeModel::EColumnTreeEntryType:
            {
                if (iRole == static_cast<int>(CIdxTreeModel::ERole::Type)) {
                    varData = QLatin1String("string");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                    varData = pModelTreeEntry->entryType2Str();
                }
                break;
            }
            case CIdxTreeModel::EColumnInternalId:
            {
                if (iRole == static_cast<int>(CIdxTreeModel::ERole::Type)) {
                    varData = QLatin1String("string");
                }
                else if (iRole == Qt::DisplayRole) {
                    varData = QString::number(i_modelIdx.internalId()) + " (" + pointer2Str(i_modelIdx.internalPointer()) + ")";
                }
                break;
            }
            case CIdxTreeModel::EColumnIdxInTree:
            {
                if (iRole == static_cast<int>(CIdxTreeModel::ERole::Type)) {
                    varData = QLatin1String("int");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                    varData = pModelTreeEntry->indexInTree();
                }
                break;
            }
            case CIdxTreeModel::EColumnIdxInParentBranch:
            {
                if (iRole == static_cast<int>(CIdxTreeModel::ERole::Type)) {
                    varData = QLatin1String("int");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                    varData = pModelTreeEntry->indexInParentBranch();
                }
                break;
            }
            case CIdxTreeModel::EColumnKeyInTree:
            {
                if (iRole == static_cast<int>(CIdxTreeModel::ERole::Type)) {
                    varData = QLatin1String("string");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                    varData = pModelTreeEntry->keyInTree();
                }
                break;
            }
            case CIdxTreeModel::EColumnKeyInParentBranch:
            {
                if (iRole == static_cast<int>(CIdxTreeModel::ERole::Type)) {
                    varData = QLatin1String("string");
                }
                else if (iRole == Qt::DisplayRole || iRole == Qt::EditRole) {
                    varData = pModelTreeEntry->keyInParentBranch();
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
bool CSortFilterProxyModelIdxTree::setData(
    const QModelIndex& i_modelIdx, const QVariant& i_varData, int i_iRole )
//------------------------------------------------------------------------------
{
    CIdxTreeModel::EColumn clm = static_cast<CIdxTreeModel::EColumn>(i_modelIdx.column());
    int iRole = i_iRole;
    if (i_iRole >= static_cast<int>(CIdxTreeModel::ERole::FirstDataColumnRole)) {
        clm = CIdxTreeModel::role2Column(i_iRole);
        iRole = Qt::DisplayRole;
    }

    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs  = "ModelIdx {" + CIdxTreeModel::modelIdx2Str(i_modelIdx, i_iRole) + "}" +
            ", Data: " + i_varData.toString() +
            ", Role: " + QString::number(i_iRole) + " (" + CIdxTreeModel::role2Str(i_iRole) + ")";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTree);

    bool bOk = false;

    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pModelTreeEntry != nullptr) {
        switch (clm)
        {
            case CIdxTreeModel::EColumnTreeEntryName:
            {
                if (iRole == Qt::EditRole) {
                    if (pModelTreeEntry != m_pModelRootEntry) {
                        QString strKeyInTree = pModelTreeEntry->keyInTree();
                        QString strNameNew = i_varData.toString();

                        // "canSetData" should have been called before to verify that the name can be changed.
                        if (pModelTreeEntry->name().compare(strNameNew, Qt::CaseInsensitive) != 0) {
                            try {
                                m_pIdxTree->rename(strKeyInTree, strNameNew);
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
                    //setIsSelected(pModelTreeEntry, bIsSelected, true);
                    //bOk = true;
                }
                break;
            }
            case CIdxTreeModel::EColumnTreeEntryNameDecorated:
            case CIdxTreeModel::EColumnTreeEntryTypeImageUrl:
            case CIdxTreeModel::EColumnTreeEntryTypeIcon:
            case CIdxTreeModel::EColumnTreeEntryType:
            case CIdxTreeModel::EColumnInternalId:
            case CIdxTreeModel::EColumnIdxInTree:
            case CIdxTreeModel::EColumnIdxInParentBranch:
            case CIdxTreeModel::EColumnKeyInTree:
            case CIdxTreeModel::EColumnKeyInParentBranch:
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
QStringList CSortFilterProxyModelIdxTree::mimeTypes() const
//------------------------------------------------------------------------------
{
    QStringList strlstTypes;
    strlstTypes << "application/vnd.text.list";
    return strlstTypes;
}

//------------------------------------------------------------------------------
QMimeData* CSortFilterProxyModelIdxTree::mimeData( const QModelIndexList& i_arModelIdxs ) const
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
                    "{" + CIdxTreeModel::modelIdx2Str(i_arModelIdxs[idx]) + "}]";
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

    const CModelIdxTreeEntry* pModelTreeEntry;
    for (const QModelIndex& modelIdx : i_arModelIdxs) {
        if (modelIdx.isValid()) {
            pModelTreeEntry = static_cast<const CModelIdxTreeEntry*>(modelIdx.internalPointer());
            QString strItem = pModelTreeEntry->keyInTree();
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
bool CSortFilterProxyModelIdxTree::canDropMimeData(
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
            ", ModelIdxParent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "canDropMimeData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTree);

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
        CIdxTreeEntry* pBranchParent = nullptr;
        CModelIdxTreeEntry* pModelBranchParent = static_cast<CModelIdxTreeEntry*>(i_modelIdxParent.internalPointer());
        if (pModelBranchParent != nullptr) {
            pBranchParent = pModelBranchParent->getIdxTreeEntry();
        }
        if (pBranchParent != nullptr) {
            SErrResultInfo errResultInfo;
            CIdxTreeEntry* pTreeEntryDropped;
            if (strlstItems.size() > 0) {
                bCanDrop = true;
            }
            for (auto strKeyInTree : strlstItems) {
                pTreeEntryDropped = m_pIdxTree->findEntry(strKeyInTree);
                if (pTreeEntryDropped == nullptr) {
                    bCanDrop = false;
                }
                else {
                    if (i_dropAction & Qt::CopyAction) {
                        errResultInfo = m_pIdxTree->canCopy(pTreeEntryDropped, pBranchParent, i_iRow);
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
                        errResultInfo = m_pIdxTree->canMove(pTreeEntryDropped, pBranchParent, i_iRow);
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
bool CSortFilterProxyModelIdxTree::dropMimeData(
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
            ", ModelIdxParent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "dropMimeData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTree);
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
        CModelIdxTreeEntry* pModelBranchParent = static_cast<CModelIdxTreeEntry*>(i_modelIdxParent.internalPointer());
        CIdxTreeEntry* pBranchParent = pModelBranchParent->getIdxTreeEntry();

        //CModelIdxTreeEntry* pModelTreeEntrySuccessor = nullptr;
        //CIdxTreeEntry* pTreeEntrySuccessor = nullptr;
        //if (pModelBranchParent != nullptr) {
        //    if (i_iRow >= 0 && i_iRow < pModelBranchParent->count()) {
        //        pModelTreeEntrySuccessor = pModelBranchParent->at(i_iRow);
        //        if (pModelTreeEntrySuccessor != nullptr) {
        //            pTreeEntrySuccessor = pModelTreeEntrySuccessor->treeEntry();
        //        }
        //    }
        //}

        CIdxTreeEntry* pTreeEntryDropped;
        for (auto strKeyInTree : strlstItems) {
            pTreeEntryDropped = m_pIdxTree->findEntry(strKeyInTree);
            if (pTreeEntryDropped != nullptr) {
                if (i_dropAction & Qt::CopyAction) {
                    m_pIdxTree->copy(pTreeEntryDropped, pBranchParent, i_iRow);
                }
                else if (i_dropAction & Qt::MoveAction) {
                    m_pIdxTree->move(pTreeEntryDropped, pBranchParent, i_iRow);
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
SErrResultInfo CSortFilterProxyModelIdxTree::canSetData(
    const QModelIndex& i_modelIdx, const QVariant& i_varData, int i_iRole ) const
//------------------------------------------------------------------------------
{
    CIdxTreeModel::EColumn clm = static_cast<CIdxTreeModel::EColumn>(i_modelIdx.column());
    int iRole = i_iRole;
    if (i_iRole >= static_cast<int>(CIdxTreeModel::ERole::FirstDataColumnRole)) {
        clm = CIdxTreeModel::role2Column(i_iRole);
        iRole = Qt::DisplayRole;
    }

    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + CIdxTreeModel::modelIdx2Str(i_modelIdx, i_iRole) + "}" +
            ", Data: " + i_varData.toString() +
            ", Role: " + QString::number(i_iRole) + " (" + CIdxTreeModel::role2Str(i_iRole) + ")";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "canSetData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTree);
    QString strMth = "setData";
    SErrResultInfo errResultInfo = ErrResultInfoError(strMth, EResultInvalidMethodCall, "Value cannot be changed");
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pModelTreeEntry != nullptr) {
        switch (clm)
        {
            case CIdxTreeModel::EColumnTreeEntryName:
            {
                if (iRole == Qt::EditRole) {
                    if (pModelTreeEntry != m_pModelRootEntry) {
                        QString strKeyInTree = pModelTreeEntry->keyInTree();
                        QString strNameNew = i_varData.toString();
                        if (pModelTreeEntry->name().compare(strNameNew, Qt::CaseInsensitive) == 0) {
                            // No problem to set data if name has not been changed.
                            errResultInfo = ErrResultSuccess;
                        }
                        else {
                            errResultInfo = m_pIdxTree->canRename(strKeyInTree, strNameNew);
                        }
                    }
                }
                break;
            }
            case CIdxTreeModel::EColumnTreeEntryNameDecorated:
            case CIdxTreeModel::EColumnTreeEntryTypeImageUrl:
            case CIdxTreeModel::EColumnTreeEntryTypeIcon:
            case CIdxTreeModel::EColumnTreeEntryType:
            case CIdxTreeModel::EColumnInternalId:
            case CIdxTreeModel::EColumnIdxInTree:
            case CIdxTreeModel::EColumnIdxInParentBranch:
            case CIdxTreeModel::EColumnKeyInTree:
            case CIdxTreeModel::EColumnKeyInParentBranch:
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
protected: // to trace emitting signals for debugging purposes
==============================================================================*/

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::emit_dataChanged( const QModelIndex& i_modelIdxTL, const QModelIndex& i_modelIdxBR, const QVector<int>& i_ariRoles )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TL {" + CIdxTreeModel::modelIdx2Str(i_modelIdxTL) + "}" +
            ", BR {" + CIdxTreeModel::modelIdx2Str(i_modelIdxBR) + "}" +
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
void CSortFilterProxyModelIdxTree::emit_headerDataChanged( Qt::Orientation i_orientation, int i_iFirstSection, int i_iLastSection )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal))
    {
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

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::emit_sortOrderChanged(const QString& i_strSortOrder)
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
void CSortFilterProxyModelIdxTree::emit_sortOrderChanged(EIdxTreeSortOrder i_sortOrder)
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

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::emit_excludeLeavesChanged(bool i_bExcludeLeaves)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bExcludeLeaves);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "emit_excludeLeavesChanged",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    emit excludeLeavesChanged(i_bExcludeLeaves);
}

/*==============================================================================
protected: // reimplemented to trace emitting signals for debugging purposes
==============================================================================*/

//------------------------------------------------------------------------------
inline QModelIndex CSortFilterProxyModelIdxTree::_createIndex(int i_iRow, int i_iCol, void* i_pvData) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Row: " + QString::number(i_iRow) + ", Clm: " + QString::number(i_iCol) +
            ", Data: " + QString(i_pvData == nullptr ? "null" : static_cast<CModelIdxTreeEntry*>(i_pvData)->keyInTree());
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
        mthTracer.setMethodReturn("{" + CIdxTreeModel::modelIdx2Str(modelIdx) + "}");
    }
    #endif
    return modelIdx;
}

//------------------------------------------------------------------------------
inline QModelIndex CSortFilterProxyModelIdxTree::_createIndex(int i_iRow, int i_iCol, quintptr i_uId) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    QString strMthRet;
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
        mthTracer.setMethodReturn("{" + CIdxTreeModel::modelIdx2Str(modelIdx) + "}");
    }
    #endif
    return modelIdx;
}

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::_beginInsertRows(const QModelIndex& i_modelIdxParent, int i_iFirstRow, int i_iLastRow)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxParent) + "}" +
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
}

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::_endInsertRows()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "endInsertRows",
        /* strMethodInArgs    */ "" );
    #endif

    QAbstractItemModel::endInsertRows();
}

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::_beginRemoveRows(const QModelIndex &i_modelIdxParent, int i_iFirstRow, int i_iLastRow)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxParent) + "}" +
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
}

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::_endRemoveRows()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "endRemoveRows",
        /* strMethodInArgs    */ "" );
    #endif

    QAbstractItemModel::endRemoveRows();
}

//------------------------------------------------------------------------------
bool CSortFilterProxyModelIdxTree::_beginMoveRows(
    const QModelIndex& i_modelIdxSourceParent, int i_iRowSourceStart, int i_iRowSourceEnd,
    const QModelIndex& i_modelIdxDestParent, int i_iRowDest )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Source {Parent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxSourceParent) + "}" +
            ", RowStart: " + QString::number(i_iRowSourceStart) +
            ", RowEnd: " + QString::number(i_iRowSourceEnd) + "}" +
            ", Dest {Parent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxDestParent) + "}" +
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
void CSortFilterProxyModelIdxTree::_endMoveRows()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "endMoveRows",
        /* strMethodInArgs    */ "" );
    #endif

    QAbstractItemModel::endMoveRows();
}

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::_beginInsertColumns(
    const QModelIndex& i_modelIdxParent, int i_iFirstCol, int i_iLastCol )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs  = "Parent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxParent) + "}" +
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
void CSortFilterProxyModelIdxTree::_endInsertColumns()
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
void CSortFilterProxyModelIdxTree::_beginRemoveColumns(
    const QModelIndex& i_modelIdxParent, int i_iFirstCol, int i_iLastCol )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs  = "Parent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxParent) + "}" +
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
void CSortFilterProxyModelIdxTree::_endRemoveColumns()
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
bool CSortFilterProxyModelIdxTree::_beginMoveColumns(
    const QModelIndex& i_modelIdxSourceParent, int i_iColSourceStart, int i_iColSourceEnd,
    const QModelIndex& i_modelIdxDestParent, int i_iColDest )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Source {Parent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxSourceParent) + "}" +
            ", ClmStart: " + QString::number(i_iColSourceStart) +
            ", ClmEnd: " + QString::number(i_iColSourceEnd) + "}" +
            ", Dest {Parent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxDestParent) + "}" +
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
void CSortFilterProxyModelIdxTree::_endMoveColumns()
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
void CSortFilterProxyModelIdxTree::_beginResetModel()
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
}

//------------------------------------------------------------------------------
void CSortFilterProxyModelIdxTree::_endResetModel()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "endResetModel",
        /* strMethodInArgs    */ "" );
    #endif

    QAbstractItemModel::endResetModel();
}

#endif // #if 0
