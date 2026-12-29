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
#include "ZSSysGUI/ZSSysIdxTreeModel.h"
#include "ZSSys/ZSSysIdxTree.h"
#include "ZSSys/ZSSysIdxTreeEntry.h"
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
        qmlRegisterType<CSortFilterProxyIdxTreeModel>("ZSSysGUI", 1, 0, "SortFilterProxyModelIdxTree");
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

/* enum class EIdxTreeFilterEntryTypes
==============================================================================*/

static const SEnumEntry s_arEnumStrIdxTreeFilterEntryTypes[] = {
    SEnumEntry(static_cast<int>(EIdxTreeFilterEntryTypes::BranchesAndLeaves), "BranchesAndLeaves", "B+L", "Branches and Leaves"),
    SEnumEntry(static_cast<int>(EIdxTreeFilterEntryTypes::BranchesOnly), "BranchesOnly", "B", "Branches only"),
    SEnumEntry(static_cast<int>(EIdxTreeFilterEntryTypes::LeavesOnly), "LeavesOnly", "L", "Leaves only")
};

//------------------------------------------------------------------------------
QString ZS::System::GUI::idxTreeFilterEntryTypes2Str(EIdxTreeFilterEntryTypes i_eVal, int i_alias)
//------------------------------------------------------------------------------
{
    return SEnumEntry::enumerator2Str(s_arEnumStrIdxTreeFilterEntryTypes, _ZSArrLen(s_arEnumStrIdxTreeFilterEntryTypes), static_cast<int>(i_eVal), i_alias);
}

//------------------------------------------------------------------------------
QString ZS::System::GUI::idxTreeFilterEntryTypes2Str(int i_iVal, int i_alias)
//------------------------------------------------------------------------------
{
    return SEnumEntry::enumerator2Str(s_arEnumStrIdxTreeFilterEntryTypes, _ZSArrLen(s_arEnumStrIdxTreeFilterEntryTypes), i_iVal, i_alias);
}

//------------------------------------------------------------------------------
EIdxTreeFilterEntryTypes ZS::System::GUI::str2IdxTreeFilterEntryTypes(const QString& i_strVal, int i_alias)
//------------------------------------------------------------------------------
{
    EIdxTreeFilterEntryTypes filterEntryTypes = EIdxTreeFilterEntryTypes::Undefined;
    int iVal = SEnumEntry::str2Enumerator(s_arEnumStrIdxTreeFilterEntryTypes, _ZSArrLen(s_arEnumStrIdxTreeFilterEntryTypes), i_strVal, i_alias, Qt::CaseInsensitive);
    if (iVal >= 0 && iVal < static_cast<int>(EIdxTreeFilterEntryTypes::Count)) {
        filterEntryTypes = static_cast<EIdxTreeFilterEntryTypes>(iVal);
    }
    return filterEntryTypes;
}

/*******************************************************************************
class CSortFilterProxyIdxTreeModel : public QAbstractItemModel
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CSortFilterProxyIdxTreeModel::CSortFilterProxyIdxTreeModel(
    const QString& i_strName, QObject* i_pObjParent) :
//------------------------------------------------------------------------------
    QSortFilterProxyModel(i_pObjParent)
{
    setObjectName(i_strName);

    #ifdef ZS_TRACE_GUI_MODELS
    m_pTrcAdminObj = CTrcServer::GetTraceAdminObj(
        NameSpace(), ClassName(), objectName());
    m_pTrcAdminObjNoisyMethods = CTrcServer::GetTraceAdminObj(
        NameSpace(), ClassName() +  "::NoisyMethods", objectName());
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Name: " + i_strName;
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "ctor",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    // The index tree model maintains its own sorting order ("config order")
    // so the proxy model must not re-sort the rows unless an alphabetical
    // sort order (by name) has explicitly been requested.
    //setDynamicSortFilter(true);
    //setSortRole(Qt::DisplayRole);
    //setFilterRole(Qt::DisplayRole);
}

//------------------------------------------------------------------------------
CSortFilterProxyIdxTreeModel::~CSortFilterProxyIdxTreeModel()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "dtor",
        /* strMethodInArgs    */ "" );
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
public: // instance methods (sorting)
==============================================================================*/

//------------------------------------------------------------------------------
/*! Sets the sort order to be applied by the proxy model.

    @param i_sortOrder [in] New sort order to be applied.
*/
//void CSortFilterProxyIdxTreeModel::setSortOrder(EIdxTreeSortOrder i_sortOrder)
////------------------------------------------------------------------------------
//{
//    #ifdef ZS_TRACE_GUI_MODELS
//    QString strMthInArgs;
//    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
//        strMthInArgs = "SortOrder: " + idxTreeSortOrder2Str(i_sortOrder);
//    }
//    CMethodTracer mthTracer(
//        /* pTrcAdminObj       */ m_pTrcAdminObj,
//        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
//        /* strMethod          */ "setSortOrder",
//        /* strMethodInArgs    */ strMthInArgs );
//    #endif
//
//    //if (m_sortOrder != i_sortOrder) {
//    //    m_sortOrder = i_sortOrder;
//    //    sort(0);
//    //    invalidate();
//    //    emit_sortOrderChanged(idxTreeSortOrder2Str(m_sortOrder));
//    //    emit_sortOrderChanged(m_sortOrder);
//    //}
//}

/*==============================================================================
public: // instance methods (filtering by entry type)
==============================================================================*/

//------------------------------------------------------------------------------
/*! Sets the filter for entry types (branches and/or leaves) to be applied by
    the proxy model.

    @param i_filterEntryTypes [in] New filter for entry types to be applied.
*/
//void CSortFilterProxyIdxTreeModel::setFilterEntryTypes(EIdxTreeFilterEntryTypes i_filterEntryTypes)
////------------------------------------------------------------------------------
//{
//    #ifdef ZS_TRACE_GUI_MODELS
//    QString strMthInArgs;
//    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
//        strMthInArgs = "FilterEntryTypes: " + idxTreeFilterEntryTypes2Str(i_filterEntryTypes);
//    }
//    CMethodTracer mthTracer(
//        /* pTrcAdminObj       */ m_pTrcAdminObj,
//        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
//        /* strMethod          */ "setFilterEntryTypes",
//        /* strMethodInArgs    */ strMthInArgs );
//    #endif
//
//    //if (m_filterEntryTypes != i_filterEntryTypes) {
//    //    beginFilterChange();
//    //    m_filterEntryTypes = i_filterEntryTypes;
//    //    endFilterChange(QSortFilterProxyModel::Direction::Rows);
//    //    emit_filterEntryTypesChanged(m_filterEntryTypes);
//    //}
//}

//------------------------------------------------------------------------------
/*! Convenience method to exclude (or re-include) leave entries.
    @param i_bExcludeLeaves [in] true to show only branches, false to also show leaves. */
//void CSortFilterProxyIdxTreeModel::setExcludeLeaves(bool i_bExcludeLeaves)
////------------------------------------------------------------------------------
//{
//    //if (i_bExcludeLeaves) {
//    //    setFilterEntryTypes(EIdxTreeFilterEntryTypes::BranchesOnly);
//    //}
//    //else if (m_filterEntryTypes == EIdxTreeFilterEntryTypes::BranchesOnly) {
//    //    setFilterEntryTypes(EIdxTreeFilterEntryTypes::BranchesAndLeaves);
//    //}
//}

//------------------------------------------------------------------------------
/*! Convenience method to exclude (or re-include) branch entries.
    @param i_bExcludeBranches [in] true to show only leaves, false to also show branches. */
//void CSortFilterProxyIdxTreeModel::setExcludeBranches(bool i_bExcludeBranches)
////------------------------------------------------------------------------------
//{
//    //if (i_bExcludeBranches) {
//    //    setFilterEntryTypes(EIdxTreeFilterEntryTypes::LeavesOnly);
//    //}
//    //else if (m_filterEntryTypes == EIdxTreeFilterEntryTypes::LeavesOnly) {
//    //    setFilterEntryTypes(EIdxTreeFilterEntryTypes::BranchesAndLeaves);
//    //}
//}

/*==============================================================================
public: // instance methods (filtering by key in tree)
==============================================================================*/

//------------------------------------------------------------------------------
/*! Restricts the model to show only the entry with the given key in tree
    (and, depending on i_iRecursionDepth, its descendants if the entry is
    a branch or the root entry).

    @param i_strKeyInTree [in] Key in tree of the entry to filter for.
           If empty the filter is disabled and all entries pass the filter
           (as long as they are not excluded by the entry type filter).
    @param i_iRecursionDepth [in] (default: c_iRecursionDepthUnlimited)
           Defines how many levels of descendants of the filtered entry
           should also pass the filter if the filtered entry is a branch
           or the root entry.
            - c_iRecursionDepthUnlimited (-1): all descendants pass the filter.
            - c_iRecursionDepthEntryOnly (0): only the entry itself passes
                the filter (no descendants at all).
            - >0: only descendants up to the given recursion depth pass
                the filter (1 .. only direct children, 2 .. children and
                grandchildren, ...).
            This parameter is ignored if the filtered entry is a leave.
*/
//void CSortFilterProxyIdxTreeModel::setFilterKeyInTree(
//    const QString& i_strKeyInTree, int i_iRecursionDepth)
////------------------------------------------------------------------------------
//{
//    #ifdef ZS_TRACE_GUI_MODELS
//    QString strMthInArgs;
//    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
//        strMthInArgs = "KeyInTree: " + i_strKeyInTree +
//            ", RecursionDepth: " + QString::number(i_iRecursionDepth);
//    }
//    CMethodTracer mthTracer(
//        /* pTrcAdminObj       */ m_pTrcAdminObj,
//        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
//        /* strMethod          */ "setFilterKeyInTree",
//        /* strMethodInArgs    */ strMthInArgs );
//    #endif
//
//    //if (m_strFilterKeyInTree != i_strKeyInTree || m_iFilterKeyInTreeRecursionDepth != i_iRecursionDepth) {
//    //    beginFilterChange();
//    //    m_strFilterKeyInTree = i_strKeyInTree;
//    //    m_iFilterKeyInTreeRecursionDepth = i_iRecursionDepth;
//    //    endFilterChange(QSortFilterProxyModel::Direction::Rows);
//    //    emit_filterKeyInTreeChanged(m_strFilterKeyInTree);
//    //}
//}

//------------------------------------------------------------------------------
/*! Resets (disables) the filter for a specific key in tree. */
//void CSortFilterProxyIdxTreeModel::resetFilterKeyInTree()
////------------------------------------------------------------------------------
//{
//    //setFilterKeyInTree(QString(), c_iRecursionDepthUnlimited);
//}

/*==============================================================================
public: // overridables of base class QAbstractItemModel
==============================================================================*/

//------------------------------------------------------------------------------
int CSortFilterProxyIdxTreeModel::rowCount(const QModelIndex& i_modelIdxParent) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        QModelIndex modelIdxParentSource = mapToSource(i_modelIdxParent);
        strMthInArgs = "ModelIdxParent {Proxy {" + qModelIndex2Str(i_modelIdxParent) + "}" +
            ", Source {" + CIdxTreeModel::modelIdx2Str(modelIdxParentSource) + "}}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "rowCount",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    int iRowCount = QSortFilterProxyModel::rowCount(i_modelIdxParent);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(iRowCount);
    }
    #endif
    return iRowCount;
}

//------------------------------------------------------------------------------
int CSortFilterProxyIdxTreeModel::columnCount(const QModelIndex& i_modelIdxParent) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        QModelIndex modelIdxParentSource = mapToSource(i_modelIdxParent);
        strMthInArgs = "ModelIdxParent {Proxy {" + qModelIndex2Str(i_modelIdxParent) + "}" +
            ", Source {" + CIdxTreeModel::modelIdx2Str(modelIdxParentSource) + "}}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "columnCount",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    int iColumnCount = QSortFilterProxyModel::columnCount(i_modelIdxParent);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(iColumnCount);
    }
    #endif
    return iColumnCount;
}

//------------------------------------------------------------------------------
QModelIndex CSortFilterProxyIdxTreeModel::index(int i_iRow, int i_iCol, const QModelIndex& i_modelIdxParent) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        QModelIndex modelIdxParentSource = mapToSource(i_modelIdxParent);
        strMthInArgs = "Row: " + QString::number(i_iRow) + ", Clm: " + QString::number(i_iCol) +
            ", ModelIdxParent {Proxy {" + qModelIndex2Str(i_modelIdxParent) + "}" +
            ", Source {" + CIdxTreeModel::modelIdx2Str(modelIdxParentSource) + "}}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "index",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QModelIndex modelIdx = QSortFilterProxyModel::index(i_iRow, i_iCol, i_modelIdxParent);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        QModelIndex modelIdxSource = mapToSource(modelIdx);
        QString strMthRet = "ModelIdx {Proxy {" + qModelIndex2Str(modelIdx) + "}" +
            ", Source {" + CIdxTreeModel::modelIdx2Str(modelIdxSource) + "}}";
        mthTracer.setMethodReturn(strMthRet);
    }
    #endif
    return modelIdx;
}

//------------------------------------------------------------------------------
QModelIndex CSortFilterProxyIdxTreeModel::parent(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        QModelIndex modelIdxSource = mapToSource(i_modelIdx);
        strMthInArgs = "ModelIdx {Proxy {" + qModelIndex2Str(i_modelIdx) + "}" +
            ", Source {" + CIdxTreeModel::modelIdx2Str(modelIdxSource) + "}}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "parent",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QModelIndex modelIdxParent = QSortFilterProxyModel::parent(i_modelIdx);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        QModelIndex modelIdxParentSource = mapToSource(modelIdxParent);
        QString strMthRet = "ModelIdx {Proxy {" + qModelIndex2Str(modelIdxParent) + "}" +
            ", Source {" + CIdxTreeModel::modelIdx2Str(modelIdxParentSource) + "}}";
        mthTracer.setMethodReturn(strMthRet);
    }
    #endif
    return modelIdxParent;
}

/*==============================================================================
public: // overridables of base class QAbstractItemModel
==============================================================================*/

//------------------------------------------------------------------------------
QVariant CSortFilterProxyIdxTreeModel::headerData(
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

    QVariant varData = QSortFilterProxyModel::headerData(i_iSection, i_orientation, i_iRole);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(varData.toString());
    }
    #endif
    return varData;
}

//------------------------------------------------------------------------------
Qt::ItemFlags CSortFilterProxyIdxTreeModel::flags(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        QModelIndex modelIdxSource = mapToSource(i_modelIdx);
        strMthInArgs = "ModelIdx {Proxy {" + qModelIndex2Str(i_modelIdx) + "}" +
            ", Source {" + CIdxTreeModel::modelIdx2Str(modelIdxSource) + "}}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "flags",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    Qt::ItemFlags uFlags = QAbstractItemModel::flags(i_modelIdx);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(qItemFlags2Str(uFlags));
    }
    #endif
    return uFlags;
}

//------------------------------------------------------------------------------
QVariant CSortFilterProxyIdxTreeModel::data(const QModelIndex& i_modelIdx, int i_iRole) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        QModelIndex modelIdxSource = mapToSource(i_modelIdx);
        strMthInArgs  = "ModelIdx {Proxy {" + qModelIndex2Str(i_modelIdx) + "}" +
            ", Source {" + CIdxTreeModel::modelIdx2Str(modelIdxSource) + "}}" +
            ", Role: " + QString::number(i_iRole);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "data",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QVariant varData = QSortFilterProxyModel::data(i_modelIdx, i_iRole);
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(varData.toString());
    }
    #endif
    return varData;
}

/*==============================================================================
protected: // overridables of base class QSortFilterProxyModel
==============================================================================*/

//------------------------------------------------------------------------------
/*! Returns whether the given source row (and its parent hierarchy) passes the
    currently applied filters (entry type filter and key-in-tree filter).

    @param i_iSourceRow [in] Row in the source model to be checked.
    @param i_modelIdxSourceParent [in] Parent model index (in the source model)
           of the row to be checked.

    @return true if the row passes the filter - false otherwise.
*/
bool CSortFilterProxyIdxTreeModel::filterAcceptsRow(
    int i_iSourceRow, const QModelIndex& i_modelIdxSourceParent) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs =  "SourceRow: " + QString::number(i_iSourceRow) +
            ", ModelIdxSourceParent {" + CIdxTreeModel::modelIdx2Str(i_modelIdxSourceParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "filterAcceptsRow",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

#if 0
    bool bFilterAcceptsRow = false;
    QAbstractItemModel* pModelSrc = sourceModel();
    if (pModelSrc != nullptr) {
        QModelIndex modelIdxSource = pModelSrc->index(i_iSourceRow, 0, i_modelIdxSourceParent);
        if (modelIdxSource.isValid()) {
            // Entry type filter (branches/leaves). The root entry itself is always
            // accepted (it is usually not shown by the view anyway but must not be
            // filtered out as otherwise none of its children would be reachable).
            if (entryTypeOfSourceRowPassesFilter(modelIdxSource)) {
                // Key-in-tree filter (restricting the model to a specific entry and,
                // depending on the recursion depth, some of its descendants).
                if (keyInTreePassesFilter(modelIdxSource)) {
                    bFilterAcceptsRow = true;
                }
            }
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bFilterAcceptsRow);
    }
    #endif
    return bFilterAcceptsRow;
#else
    //QAbstractItemModel* pModelSrc = sourceModel();
    //if (pModelSrc == nullptr) {
    //    return false;
    //}

    //QModelIndex modelIdxSource = pModelSrc->index(i_iSourceRow, 0, i_modelIdxSourceParent);
    //if (!modelIdxSource.isValid()) {
    //    return false;
    //}

    ////// Entry type filter (branches/leaves). The root entry itself is always
    ////// accepted (it is usually not shown by the view anyway but must not be
    ////// filtered out as otherwise none of its children would be reachable).
    ////if (!entryTypeOfSourceRowPassesFilter(modelIdxSource)) {
    ////    return false;
    ////}

    ////// Key-in-tree filter (restricting the model to a specific entry and,
    ////// depending on the recursion depth, some of its descendants).
    ////if (!m_strFilterKeyInTree.isEmpty()) {
    ////    if (!keyInTreePassesFilter(modelIdxSource)) {
    ////        return false;
    ////    }
    ////}

    return true;
#endif
}

//------------------------------------------------------------------------------
/*! Compares the two given source model indexes depending on the currently
    applied sort order.

    @param i_modelIdxSourceLeft [in] Left model index (in the source model) to be compared.
    @param i_modelIdxSourceRight [in] Right model index (in the source model) to be compared.

    @return true if the left index should be sorted before the right index.
*/
bool CSortFilterProxyIdxTreeModel::lessThan(
    const QModelIndex& i_modelIdxSourceLeft, const QModelIndex& i_modelIdxSourceRight) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs =  "ModelIdxSourceLeft {" + CIdxTreeModel::modelIdx2Str(i_modelIdxSourceLeft) + "}" +
            ", ModelIdxSourceRight {" + CIdxTreeModel::modelIdx2Str(i_modelIdxSourceRight) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "lessThan",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    //CIdxTreeEntry* pTreeEntryLeft = i_modelIdxSourceLeft.isValid()
    //    ? static_cast<CIdxTreeEntry*>(i_modelIdxSourceLeft.internalPointer()) : nullptr;
    //CIdxTreeEntry* pTreeEntryRight = i_modelIdxSourceRight.isValid()
    //    ? static_cast<CIdxTreeEntry*>(i_modelIdxSourceRight.internalPointer()) : nullptr;

    bool bLessThan = false;
    //if ((pTreeEntryLeft == nullptr) || (pTreeEntryRight == nullptr)) {
    //    bLessThan = QSortFilterProxyModel::lessThan(i_modelIdxSourceLeft, i_modelIdxSourceRight);
    //}
    //else {
    //    //switch (m_sortOrder) {
    //    //    case EIdxTreeSortOrder::ConfigAscending: {
    //    //        bLessThan = pTreeEntryLeft->indexInParentBranch() < pTreeEntryRight->indexInParentBranch();
    //    //        break;
    //    //    }
    //    //    case EIdxTreeSortOrder::ConfigDescending: {
    //    //        bLessThan = pTreeEntryLeft->indexInParentBranch() > pTreeEntryRight->indexInParentBranch();
    //    //        break;
    //    //    }
    //    //    case EIdxTreeSortOrder::NameAscending: {
    //    //        bLessThan = QString::compare(pTreeEntryLeft->name(), pTreeEntryRight->name(), Qt::CaseInsensitive) < 0;
    //    //        break;
    //    //    }
    //    //    case EIdxTreeSortOrder::NameDescending: {
    //    //        bLessThan = QString::compare(pTreeEntryLeft->name(), pTreeEntryRight->name(), Qt::CaseInsensitive) > 0;
    //    //        break;
    //    //    }
    //    //    default: {
    //    //        bLessThan = QSortFilterProxyModel::lessThan(i_modelIdxSourceLeft, i_modelIdxSourceRight);
    //    //        break;
    //    //    }
    //    //}
    //}
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bLessThan);
    }
    #endif
    return bLessThan;
}

/*==============================================================================
protected: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! Checks whether the entry addressed by the given source model index passes
    the currently applied entry type filter (branches and/or leaves).

    The root entry always passes this filter as otherwise none of its children
    could ever be reached by the view.

    @param i_modelIdxSource [in] Model index (in the source model) to be checked.

    @return true if the entry passes the filter - false otherwise.
*/
//bool CSortFilterProxyIdxTreeModel::entryTypeOfSourceRowPassesFilter(const QModelIndex& i_modelIdxSource) const
////------------------------------------------------------------------------------
//{
//    #ifdef ZS_TRACE_GUI_MODELS
//    QString strMthInArgs;
//    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
//        strMthInArgs =  "ModelIdxSource {" + CIdxTreeModel::modelIdx2Str(i_modelIdxSource) + "}";
//    }
//    CMethodTracer mthTracer(
//        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
//        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
//        /* strMethod          */ "entryTypeOfSourceRowPassesFilter",
//        /* strMethodInArgs    */ strMthInArgs );
//    #endif
//
//#if 0
//    bool bPassesFilter = false;
//    CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdxSource.internalPointer());
//    if (pTreeEntry != nullptr) {
//        if (pTreeEntry->isRoot()) {
//            // The root entry must always be accepted. Without accepting the root,
//            // none of its children could ever become visible in the view.
//            bPassesFilter = true;
//        }
//        else if (m_filterEntryTypes == EIdxTreeFilterEntryTypes::BranchesAndLeaves) {
//            bPassesFilter = true;
//        }
//        else if (m_filterEntryTypes == EIdxTreeFilterEntryTypes::BranchesOnly) {
//            bPassesFilter = pTreeEntry->isBranch();
//        }
//        else if (m_filterEntryTypes == EIdxTreeFilterEntryTypes::LeavesOnly) {
//            // Branches must still be accepted if they (recursively) contain at
//            // least one leave - otherwise the leaves below would never become
//            // visible as their parent branches would be filtered out.
//            if (pTreeEntry->isLeave()) {
//                bPassesFilter = true;
//            }
//            else if (pTreeEntry->isBranch()) {
//                for (int idxChild = 0; idxChild < pTreeEntry->count(); ++idxChild) {
//                    CIdxTreeEntry* pChildTreeEntry = pTreeEntry->at(idxChild);
//                    if (pChildTreeEntry != nullptr) {
//                        if (pChildTreeEntry->isLeave()) {
//                            bPassesFilter = true;
//                        }
//                        else if (pChildTreeEntry->isBranch() && (pChildTreeEntry->count() > 0)) {
//                            // Recursively check whether the child branch (eventually)
//                            // contains at least one leave.
//                            QAbstractItemModel* pModelSrc = sourceModel();
//                            if (pModelSrc != nullptr) {
//                                QModelIndex modelIdxChild = pModelSrc->index(
//                                    pChildTreeEntry->indexInParentBranch(), 0, i_modelIdxSource);
//                                if (modelIdxChild.isValid() && entryTypeOfSourceRowPassesFilter(modelIdxChild)) {
//                                    bPassesFilter = true;
//                                }
//                            }
//                        }
//                    }
//                    if (bPassesFilter) {
//                        break;
//                    }
//                }
//            }
//        }
//    }
//    #ifdef ZS_TRACE_GUI_MODELS
//    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
//        mthTracer.setMethodReturn(bPassesFilter);
//    }
//    #endif
//    return bPassesFilter;
//#else
//    //if (m_filterEntryTypes == EIdxTreeFilterEntryTypes::BranchesAndLeaves) {
//    //    return true;
//    //}
//
//    //CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdxSource.internalPointer());
//    //if (pTreeEntry == nullptr) {
//    //    return false;
//    //}
//    //if (pTreeEntry->isRoot()) {
//    //    // The root entry must always be accepted. Without accepting the root
//    //    // entry none of its children could ever become visible in the view.
//    //    return true;
//    //}
//    //if (m_filterEntryTypes == EIdxTreeFilterEntryTypes::BranchesOnly) {
//    //    return pTreeEntry->isBranch();
//    //}
//    //if (m_filterEntryTypes == EIdxTreeFilterEntryTypes::LeavesOnly) {
//    //    // Branches must still be accepted if they (recursively) contain at
//    //    // least one leave - otherwise the leaves below would never become
//    //    // visible as their parent branches would be filtered out.
//    //    if (pTreeEntry->isBranch()) {
//    //        for (int idxChild = 0; idxChild < pTreeEntry->count(); ++idxChild) {
//    //            CIdxTreeEntry* pChildTreeEntry = pTreeEntry->at(idxChild);
//    //            if (pChildTreeEntry != nullptr) {
//    //                if (pChildTreeEntry->isLeave()) {
//    //                    return true;
//    //                }
//    //                if (pChildTreeEntry->isBranch() && pChildTreeEntry->count() > 0) {
//    //                    // Recursively check whether the child branch (eventually)
//    //                    // contains at least one leave.
//    //                    QAbstractItemModel* pModelSrc = sourceModel();
//    //                    if (pModelSrc != nullptr) {
//    //                        QModelIndex modelIdxChild = pModelSrc->index(
//    //                            pChildTreeEntry->indexInParentBranch(), 0, i_modelIdxSource);
//    //                        if (modelIdxChild.isValid() && entryTypeOfSourceRowPassesFilter(modelIdxChild)) {
//    //                            return true;
//    //                        }
//    //                    }
//    //                }
//    //            }
//    //        }
//    //        return false;
//    //    }
//    //    return pTreeEntry->isLeave();
//    //}
//    return true;
//#endif
//}

//------------------------------------------------------------------------------
/*! Checks whether the entry addressed by the given source model index passes
    the currently applied key-in-tree filter.

    If the filtered entry is a branch or the root entry, its descendants pass
    the filter up to the configured recursion depth (see setFilterKeyInTree).
    Ancestors of the filtered entry must also pass the filter as otherwise the
    filtered entry (and its descendants) would never become reachable by the
    view (the view needs a valid model index chain from the (invisible) root
    down to the filtered entry).

    @param i_modelIdxSource [in] Model index (in the source model) to be checked.

    @return true if the entry passes the filter - false otherwise.
*/
//bool CSortFilterProxyIdxTreeModel::keyInTreePassesFilter(const QModelIndex& i_modelIdxSource) const
////------------------------------------------------------------------------------
//{
//    #ifdef ZS_TRACE_GUI_MODELS
//    QString strMthInArgs;
//    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
//        strMthInArgs =  "ModelIdxSource {" + CIdxTreeModel::modelIdx2Str(i_modelIdxSource) + "}";
//    }
//    CMethodTracer mthTracer(
//        /* pTrcAdminObj       */ m_pTrcAdminObjNoisyMethods,
//        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
//        /* strMethod          */ "keyInTreePassesFilter",
//        /* strMethodInArgs    */ strMthInArgs );
//    #endif
//
//#if 0
//    bool bPassesFilter = false;
//    if (m_strFilterKeyInTree.isEmpty()) {
//        bPassesFilter = true;
//    }
//    else {
//        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdxSource.internalPointer());
//        if (pTreeEntry == nullptr) {
//            bPassesFilter = false;
//        }
//        else {
//            QString strKeyInTree = pTreeEntry->keyInTree();
//            if (strKeyInTree == m_strFilterKeyInTree) {
//                // The filtered entry itself always passes the filter.
//                bPassesFilter = true;
//            }
//            else {
//                // Check whether the entry is an ancestor of the filtered entry. If so it
//                // must be accepted so that the filtered entry remains reachable via the
//                // model index hierarchy (parent/child chain) used by the view.
//                if (pTreeEntry->isBranch() || pTreeEntry->isRoot()) {
//                    for (int idxChild = 0; idxChild < pTreeEntry->count(); ++idxChild) {
//                        CIdxTreeEntry* pChildTreeEntry = pTreeEntry->at(idxChild);
//                        if (pChildTreeEntry != nullptr) {
//                            QString strChildKeyInTree = pChildTreeEntry->keyInTree();
//                            if (    (strChildKeyInTree == m_strFilterKeyInTree)
//                                ||  (m_strFilterKeyInTree.startsWith(strChildKeyInTree)))
//                            {
//                                bPassesFilter = true;
//                                break;
//                            }
//                        }
//                    }
//                }
//                if (!bPassesFilter) {
//                    // Check whether the entry is a descendant of the filtered entry. If so it
//                    // must only be accepted up to the configured recursion depth.
//                    CIdxTreeEntry* pFilterTreeEntry = pTreeEntry->tree() == nullptr
//                        ? nullptr : pTreeEntry->tree()->findEntry(m_strFilterKeyInTree);
//                    if ((pFilterTreeEntry != nullptr) && pTreeEntry->isChildOf(pFilterTreeEntry, false)) {
//                        if (m_iFilterKeyInTreeRecursionDepth == c_iRecursionDepthUnlimited) {
//                            bPassesFilter = true;
//                        }
//                        else if (m_iFilterKeyInTreeRecursionDepth == c_iRecursionDepthEntryOnly) {
//                            // Only the filtered entry itself may pass the filter - no descendants at all.
//                            bPassesFilter = false;
//                        }
//                        else {
//                            // Determine the actual recursion depth of pTreeEntry relative to the filtered entry.
//                            int iDepth = 0;
//                            CIdxTreeEntry* pBranchParent = pTreeEntry->parentBranch();
//                            while (pBranchParent != nullptr && pBranchParent != pFilterTreeEntry) {
//                                ++iDepth;
//                                pBranchParent = pBranchParent->parentBranch();
//                            }
//                            if (pBranchParent == pFilterTreeEntry) {
//                                ++iDepth; // Count the step from the direct parent to the filtered entry itself.
//                                bPassesFilter = (iDepth <= m_iFilterKeyInTreeRecursionDepth);
//                            }
//                        }
//                    }
//                }
//            }
//        }
//    }
//    #ifdef ZS_TRACE_GUI_MODELS
//    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
//        mthTracer.setMethodReturn(bPassesFilter);
//    }
//    #endif
//    return bPassesFilter;
//#else
//    //CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdxSource.internalPointer());
//    //if (pTreeEntry == nullptr) {
//    //    return false;
//    //}
//
//    //QString strKeyInTree = pTreeEntry->keyInTree();
//
//    //if (strKeyInTree == m_strFilterKeyInTree) {
//    //    // The filtered entry itself always passes the filter.
//    //    return true;
//    //}
//
//    //if (pTreeEntry->isChildOf(nullptr)) {
//    //    // Never true (isChildOf expects a valid pointer) - kept here only to
//    //    // document the intention; real check for ancestors/descendants follows below.
//    //}
//
//    //// Check whether the entry is an ancestor of the filtered entry. If so it
//    //// must be accepted so that the filtered entry remains reachable via the
//    //// model index hierarchy (parent/child chain) used by the view.
//    //if (pTreeEntry->isBranch() || pTreeEntry->isRoot()) {
//    //    for (int idxChild = 0; idxChild < pTreeEntry->count(); ++idxChild) {
//    //        CIdxTreeEntry* pChildTreeEntry = pTreeEntry->at(idxChild);
//    //        if (pChildTreeEntry != nullptr) {
//    //            QString strChildKeyInTree = pChildTreeEntry->keyInTree();
//    //            if (strChildKeyInTree == m_strFilterKeyInTree
//    //                || m_strFilterKeyInTree.startsWith(strChildKeyInTree)) {
//    //                return true;
//    //            }
//    //        }
//    //    }
//    //}
//
//    //// Check whether the entry is a descendant of the filtered entry. If so it
//    //// must only be accepted up to the configured recursion depth.
//    //CIdxTreeEntry* pFilterTreeEntry = pTreeEntry->tree() == nullptr
//    //    ? nullptr : pTreeEntry->tree()->findEntry(m_strFilterKeyInTree);
//    //if (pFilterTreeEntry != nullptr && pTreeEntry->isChildOf(pFilterTreeEntry, false)) {
//    //    if (m_iFilterKeyInTreeRecursionDepth == c_iRecursionDepthUnlimited) {
//    //        return true;
//    //    }
//    //    if (m_iFilterKeyInTreeRecursionDepth == c_iRecursionDepthEntryOnly) {
//    //        // Only the filtered entry itself may pass the filter - no descendants at all.
//    //        return false;
//    //    }
//    //    // Determine the actual recursion depth of pTreeEntry relative to the filtered entry.
//    //    int iDepth = 0;
//    //    CIdxTreeEntry* pBranchParent = pTreeEntry->parentBranch();
//    //    while (pBranchParent != nullptr && pBranchParent != pFilterTreeEntry) {
//    //        ++iDepth;
//    //        pBranchParent = pBranchParent->parentBranch();
//    //    }
//    //    if (pBranchParent == pFilterTreeEntry) {
//    //        ++iDepth; // Count the step from the direct parent to the filtered entry itself.
//    //        return iDepth <= m_iFilterKeyInTreeRecursionDepth;
//    //    }
//    //    return false;
//    //}
//    return false;
//#endif
//}

/*==============================================================================
protected: // to trace emitting signals for debugging purposes
==============================================================================*/

////------------------------------------------------------------------------------
//void CSortFilterProxyIdxTreeModel::emit_sortOrderChanged(const QString& i_strSortOrder)
////------------------------------------------------------------------------------
//{
//    #ifdef ZS_TRACE_GUI_MODELS
//    QString strMthInArgs;
//    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
//        strMthInArgs = i_strSortOrder;
//    }
//    CMethodTracer mthTracer(
//        /* pTrcAdminObj       */ m_pTrcAdminObj,
//        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
//        /* strMethod          */ "emit_sortOrderChanged",
//        /* strMethodInArgs    */ strMthInArgs );
//    #endif
//
//    emit sortOrderChanged(i_strSortOrder);
//}
//
////------------------------------------------------------------------------------
//void CSortFilterProxyIdxTreeModel::emit_sortOrderChanged(EIdxTreeSortOrder i_sortOrder)
////------------------------------------------------------------------------------
//{
//    #ifdef ZS_TRACE_GUI_MODELS
//    QString strMthInArgs;
//    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
//        strMthInArgs = idxTreeSortOrder2Str(i_sortOrder);
//    }
//    CMethodTracer mthTracer(
//        /* pTrcAdminObj       */ m_pTrcAdminObj,
//        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
//        /* strMethod          */ "emit_sortOrderChanged",
//        /* strMethodInArgs    */ strMthInArgs );
//    #endif
//
//    emit sortOrderChanged(i_sortOrder);
//}
//
////------------------------------------------------------------------------------
//void CSortFilterProxyIdxTreeModel::emit_filterEntryTypesChanged(EIdxTreeFilterEntryTypes i_filterEntryTypes)
////------------------------------------------------------------------------------
//{
//    #ifdef ZS_TRACE_GUI_MODELS
//    QString strMthInArgs;
//    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
//        strMthInArgs = idxTreeFilterEntryTypes2Str(i_filterEntryTypes);
//    }
//    CMethodTracer mthTracer(
//        /* pTrcAdminObj       */ m_pTrcAdminObj,
//        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
//        /* strMethod          */ "emit_filterEntryTypesChanged",
//        /* strMethodInArgs    */ strMthInArgs );
//    #endif
//
//    emit filterEntryTypesChanged(i_filterEntryTypes);
//}
//
////------------------------------------------------------------------------------
//void CSortFilterProxyIdxTreeModel::emit_filterKeyInTreeChanged(const QString& i_strKeyInTree)
////------------------------------------------------------------------------------
//{
//    #ifdef ZS_TRACE_GUI_MODELS
//    QString strMthInArgs;
//    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
//        strMthInArgs = i_strKeyInTree;
//    }
//    CMethodTracer mthTracer(
//        /* pTrcAdminObj       */ m_pTrcAdminObj,
//        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
//        /* strMethod          */ "emit_filterKeyInTreeChanged",
//        /* strMethodInArgs    */ strMthInArgs );
//    #endif
//
//    emit filterKeyInTreeChanged(i_strKeyInTree);
//}
