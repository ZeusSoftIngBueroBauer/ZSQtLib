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

#ifndef ZSSysGUI_LoggerIdxTreeModel_h
#define ZSSysGUI_LoggerIdxTreeModel_h

#include "ZSSysGUI/ZSSysGUIDllMain.h"
#include "ZSSysGUI/ZSSysIdxTreeModel.h"

namespace ZS::System
{
class CLogger;
class CLoggersIdxTree;
}

namespace ZS::System::GUI
{
//******************************************************************************
class ZSSYSGUIDLL_API CLoggersIdxTreeModel : public CIdxTreeModel
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CLoggersIdxTreeModel"; }
public: // type definitions and constants
    enum EColumn {
        EColumnEnabled       = CIdxTreeModel::EColumnCount + 0,
        EColumnLogLevel      = CIdxTreeModel::EColumnCount + 1,
        EColumnDataFilter    = CIdxTreeModel::EColumnCount + 2,
        EColumnAddThreadName = CIdxTreeModel::EColumnCount + 3,
        EColumnAddDateTime   = CIdxTreeModel::EColumnCount + 4,
        EColumnAddSystemTime = CIdxTreeModel::EColumnCount + 5,
        EColumnNameSpace     = CIdxTreeModel::EColumnCount + 6,
        EColumnClassName     = CIdxTreeModel::EColumnCount + 7,
        EColumnObjName       = CIdxTreeModel::EColumnCount + 8,
        EColumnObjAddress    = CIdxTreeModel::EColumnCount + 9,
        EColumnCount
    };
public: // class methods
    static QIcon GetIcon(const QString& i_strEntryType);
public: // ctors and dtor
    CLoggersIdxTreeModel(QObject* i_pObjParent = nullptr);
    virtual ~CLoggersIdxTreeModel();
public: // instance methods
    void setEnabled(CIdxTreeEntry* i_pTreeEntry, EEnabled i_enabled);
    void setLogLevel(CIdxTreeEntry* i_pTreeEntry, ELogDetailLevel i_detailLevel);
    void setDataFilter(CIdxTreeEntry* i_pTreeEntry, const QString& i_strFilter);
protected slots: // overridables of base class CIdxTreeModel
    void onIdxTreeEntryChanged(const QString& i_strKeyInTree) override;
public: // overridables of base class QAbstractItemModel
    virtual int columnCount(const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    virtual QVariant headerData(int i_iSection, Qt::Orientation i_orientation, int i_iRole = Qt::DisplayRole) const;
    virtual Qt::ItemFlags flags(const QModelIndex& i_modelIdx) const override;
    virtual QVariant data(const QModelIndex& i_modelIdx, int i_iRole = Qt::DisplayRole) const override;
    virtual bool setData(const QModelIndex& i_modelIdx, const QVariant& i_value, int i_iRole = Qt::EditRole) override;
protected: // class members (hiding class members of base class CIdxTreeModel)
    static bool     s_bIconsCreated;
    static QPixmap* s_pPxmBranchEntryNormalOff;
    static QPixmap* s_pPxmBranchEntrySelectedOff;
    static QPixmap* s_pPxmLeaveEntryNormalOff;
    static QPixmap* s_pPxmLeaveEntrySelectedOff;
    static QIcon*   s_pIconBranch;
    static QIcon*   s_pIconLeave;

}; // class CLoggersIdxTreeModel

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_LoggerIdxTreeModel_h
