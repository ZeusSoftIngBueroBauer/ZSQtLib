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

#ifndef ZSSysGUI_IdxTreeSortFilterProxyModel_h
#define ZSSysGUI_IdxTreeSortFilterProxyModel_h

#include "ZSSysGUI/ZSSysGUIDllMain.h"
#include "ZSSys/ZSSysIdxTreeEntry.h"
#include <QtCore/qsortfilterproxymodel.h>

namespace ZS::System
{
#ifdef ZS_TRACE_GUI_MODELS
class CTrcAdminObj;
#endif
}

namespace ZS::System::GUI
{
/*******************************************************************************
Type definitions and constants
*******************************************************************************/

//------------------------------------------------------------------------------
enum class EIdxTreeSortOrder
//------------------------------------------------------------------------------
{
    ConfigAscending  = 0, /*!< As provided (configured) by the referenced index tree branches. */
    ConfigDescending = 1, /*!< As provided (configured) by the referenced index tree branches but in descending order. */
    NameAscending    = 2, /*!< Alphabetically sorted by names in ascending order. */
    NameDescending   = 3, /*!< Alphabetically sorted by names in descending order. */
    Count,
    Undefined
};

ZSSYSGUIDLL_API QString idxTreeSortOrder2Str(EIdxTreeSortOrder i_eVal, int i_alias = ZS::System::EEnumEntryAliasStrName);
ZSSYSGUIDLL_API QString idxTreeSortOrder2Str(int i_iVal, int i_alias = ZS::System::EEnumEntryAliasStrName);
ZSSYSGUIDLL_API QPixmap idxTreeSortOrder2Pixmap(EIdxTreeSortOrder i_eVal, const QSize& i_sz = QSize(24,24));
ZSSYSGUIDLL_API QPixmap idxTreeSortOrder2Pixmap(int i_iVal, const QSize& i_sz = QSize(24,24));
ZSSYSGUIDLL_API EIdxTreeSortOrder str2IdxTreeSortOrder(const QString& i_strVal, int i_alias = ZS::System::EEnumEntryAliasStrName);

//------------------------------------------------------------------------------
/*! @brief Defines which entry types should pass the filter of the proxy model. */
enum class EIdxTreeFilterEntryTypes
//------------------------------------------------------------------------------
{
    BranchesAndLeaves = 0, /*!< Branches and leaves pass the filter (default). */
    BranchesOnly      = 1, /*!< Only branches pass the filter. */
    LeavesOnly        = 2, /*!< Only leaves pass the filter. */
    Count,
    Undefined
};

ZSSYSGUIDLL_API QString idxTreeFilterEntryTypes2Str(EIdxTreeFilterEntryTypes i_eVal, int i_alias = ZS::System::EEnumEntryAliasStrName);
ZSSYSGUIDLL_API QString idxTreeFilterEntryTypes2Str(int i_iVal, int i_alias = ZS::System::EEnumEntryAliasStrName);
ZSSYSGUIDLL_API EIdxTreeFilterEntryTypes str2IdxTreeFilterEntryTypes(const QString& i_strVal, int i_alias = ZS::System::EEnumEntryAliasStrName);


//******************************************************************************
class ZSSYSGUIDLL_API CSortFilterProxyIdxTreeModel : public QSortFilterProxyModel
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CSortFilterProxyIdxTreeModel"; }
public: // type definitions and constants
    ///*! Used to indicate that no recursion depth limit should be applied
    //    if filtering for a specific key in tree (all descendants pass the filter). */
    //static const int c_iRecursionDepthUnlimited = -1;
    ///*! Used to indicate that only the entry itself (no descendants) should
    //    pass the filter if filtering for a specific key in tree. */
    //static const int c_iRecursionDepthEntryOnly = 0;
public: // ctors and dtor
    CSortFilterProxyIdxTreeModel(const QString& i_strName, QObject* i_pObjParent = nullptr);
    virtual ~CSortFilterProxyIdxTreeModel();
signals:
    ///*! Signal which will be emitted if the sort order has been changed. */
    //void sortOrderChanged(const QString& i_strSortOrder);
    ///*! Signal which will be emitted if the sort order has been changed. */
    //void sortOrderChanged(EIdxTreeSortOrder i_sortOrder);
    ///*! Signal which will be emitted if the filter for entry types has been changed. */
    //void filterEntryTypesChanged(EIdxTreeFilterEntryTypes i_filterEntryTypes);
    ///*! Signal which will be emitted if the filter for a specific key in tree has been changed. */
    //void filterKeyInTreeChanged(const QString& i_strKeyInTree);
public: // instance methods (sorting)
    //void setSortOrder(EIdxTreeSortOrder i_sortOrder);
    //EIdxTreeSortOrder sortOrder() const { return m_sortOrder; }
public: // instance methods (filtering by entry type)
    //void setFilterEntryTypes(EIdxTreeFilterEntryTypes i_filterEntryTypes);
    //EIdxTreeFilterEntryTypes filterEntryTypes() const { return m_filterEntryTypes; }
    //void setExcludeLeaves(bool i_bExcludeLeaves);
    //bool areLeavesExcluded() const { return m_filterEntryTypes == EIdxTreeFilterEntryTypes::BranchesOnly; }
    //void setExcludeBranches(bool i_bExcludeBranches);
    //bool areBranchesExcluded() const { return m_filterEntryTypes == EIdxTreeFilterEntryTypes::LeavesOnly; }
public: // instance methods (filtering by key in tree)
    //void setFilterKeyInTree(const QString& i_strKeyInTree, int i_iRecursionDepth = c_iRecursionDepthUnlimited);
    //QString filterKeyInTree() const { return m_strFilterKeyInTree; }
    //int filterKeyInTreeRecursionDepth() const { return m_iFilterKeyInTreeRecursionDepth; }
    //void resetFilterKeyInTree();
public: // overridables of base class QAbstractItemModel
    int rowCount(const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    int columnCount(const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    QModelIndex index(int i_iRow, int i_iCol, const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex& i_modelIdx) const override;
public: // overridables of base class QAbstractItemModel
    QVariant headerData(int i_iSection, Qt::Orientation i_orientation, int i_iRole = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex& i_modelIdx) const override;
    QVariant data(const QModelIndex& i_modelIdx, int i_iRole = Qt::DisplayRole) const override;
protected: // overridables of base class QSortFilterProxyModel
    bool filterAcceptsRow(int i_iSourceRow, const QModelIndex& i_modelIdxSourceParent) const override;
    bool lessThan(const QModelIndex& i_modelIdxSourceLeft, const QModelIndex& i_modelIdxSourceRight) const override;
//protected: // auxiliary instance methods
//    bool entryTypeOfSourceRowPassesFilter(const QModelIndex& i_modelIdxSource) const;
//    bool keyInTreePassesFilter(const QModelIndex& i_modelIdxSource) const;
//protected: // to trace emitting signals for debugging purposes
//    void emit_sortOrderChanged(const QString& i_strSortOrder);
//    void emit_sortOrderChanged(EIdxTreeSortOrder i_sortOrder);
//    void emit_filterEntryTypesChanged(EIdxTreeFilterEntryTypes i_filterEntryTypes);
//    void emit_filterKeyInTreeChanged(const QString& i_strKeyInTree);
protected: // instance members
    ///*!< Current sort order applied by the proxy model. */
    //EIdxTreeSortOrder m_sortOrder = EIdxTreeSortOrder::ConfigAscending;
    ///*!< Current filter for entry types (branches and/or leaves) applied by the proxy model. */
    //EIdxTreeFilterEntryTypes m_filterEntryTypes = EIdxTreeFilterEntryTypes::BranchesAndLeaves;
    ///*!< Key in tree of the entry to filter for (empty if filter is disabled). */
    //QString m_strFilterKeyInTree;
    ///*!< Recursion depth applied if filtering for a specific key in tree
    //     and the filtered entry is a branch or the root entry. */
    //int m_iFilterKeyInTreeRecursionDepth = c_iRecursionDepthUnlimited;
protected: // instance members
    #ifdef ZS_TRACE_GUI_MODELS
    /*!< Trace admin object to control trace outputs of the class.
         The object will not be created if the index tree's belongs to the trace server. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;
    /*!< Trace admin object to control trace outputs of the class.
         This trace admin object is used by very often called methods like "data".
         The object will not be created if the index tree's belongs to the trace server. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObjNoisyMethods = nullptr;
    #endif

}; // class CSortFilterProxyIdxTreeModel

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_IdxTreeSortFilterProxyModel_h
