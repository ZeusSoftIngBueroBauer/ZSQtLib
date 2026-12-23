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

#ifndef ZSSysGUI_TrcAdminObjIdxTreeModel_h
#define ZSSysGUI_TrcAdminObjIdxTreeModel_h

#include "ZSSysGUI/ZSSysGUIDllMain.h"
#include "ZSSysGUI/ZSSysIdxTreeModel.h"

namespace ZS::System
{
class CTrcAdminObj;
class CTrcAdminObjsIdxTree;
}

namespace ZS::System::GUI
{
//******************************************************************************
class ZSSYSGUIDLL_API CTrcAdminObjsIdxTreeModel : public CIdxTreeModel
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CTrcAdminObjsIdxTreeModel"; }
public: // type definitions and constants
    enum EColumn {
        EColumnRefCount               = CIdxTreeModel::EColumnCount +  0,
        EColumnEnabled                = CIdxTreeModel::EColumnCount +  1,
        EColumnMethodCallsDetailLevel = CIdxTreeModel::EColumnCount +  2,
        EColumnRuntimeInfoDetailLevel = CIdxTreeModel::EColumnCount +  3,
        EColumnObjNameFilter          = CIdxTreeModel::EColumnCount +  4,
        EColumnMethodNameFilter       = CIdxTreeModel::EColumnCount +  5,
        EColumnDataFilter             = CIdxTreeModel::EColumnCount +  6,
        EColumnNameSpace              = CIdxTreeModel::EColumnCount +  7,
        EColumnClassName              = CIdxTreeModel::EColumnCount +  8,
        EColumnObjName                = CIdxTreeModel::EColumnCount +  9,
        EColumnObjThreadName          = CIdxTreeModel::EColumnCount + 10,
        EColumnObjAddress             = CIdxTreeModel::EColumnCount + 11,
        EColumnCount
    };
public: // class methods
    static QIcon GetIcon(const QString& i_strEntryType);
public: // ctors and dtor
    CTrcAdminObjsIdxTreeModel(QObject* i_pObjParent = nullptr );
    virtual ~CTrcAdminObjsIdxTreeModel();
public: // instance methods
    void setEnabled(CIdxTreeEntry* i_pTreeEntry, EEnabled i_enabled);
    void setMethodCallsTraceDetailLevel(CIdxTreeEntry* i_pTreeEntry, EMethodTraceDetailLevel i_detailLevel);
    void setRuntimeInfoTraceDetailLevel(CIdxTreeEntry* i_pTreeEntry, ELogDetailLevel i_detailLevel);
    void setObjectNameFilter(CIdxTreeEntry* i_pTreeEntry, const QString& i_strFilter);
    void setMethodNameFilter(CIdxTreeEntry* i_pTreeEntry, const QString& i_strFilter);
    void setTraceDataFilter(CIdxTreeEntry* i_pTreeEntry, const QString& i_strFilter);
protected slots: // overridables of base class CIdxTreeModel
    void onIdxTreeEntryChanged(const QString& i_strKeyInTree) override;
public: // overridables of base class QAbstractItemModel
    int columnCount(const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    QVariant headerData(int i_iSection, Qt::Orientation i_orientation, int i_iRole = Qt::DisplayRole) const;
    Qt::ItemFlags flags(const QModelIndex& i_modelIdx) const override;
    QVariant data(const QModelIndex& i_modelIdx, int i_iRole = Qt::DisplayRole) const override;
    bool setData(const QModelIndex& i_modelIdx, const QVariant& i_value, int i_iRole = Qt::EditRole) override;
protected: // class members (hiding class members of base class CIdxTreeModel)
    static bool     s_bIconsCreated;
    static QPixmap* s_pPxmBranchEntryNormalOff;
    static QPixmap* s_pPxmBranchEntrySelectedOff;
    static QPixmap* s_pPxmLeaveEntryNormalOff;
    static QPixmap* s_pPxmLeaveEntrySelectedOff;
    static QIcon*   s_pIconRoot;
    static QIcon*   s_pIconBranch;
    static QIcon*   s_pIconLeave;

}; // class CTrcAdminObjsIdxTreeModel

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_TrcAdminObjIdxTreeModel_h
