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

#ifndef ZSSysGUI_IdxTreeModel_h
#define ZSSysGUI_IdxTreeModel_h

#include "ZSSysGUI/ZSSysGUIDllMain.h"
#include "ZSSys/ZSSysIdxTree.h"
#include <QtCore/qabstractitemmodel.h>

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

//******************************************************************************
class ZSSYSGUIDLL_API CIdxTreeModel : public QAbstractItemModel
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CIdxTreeModel"; }
public: // type definitions and constants
    enum EColumn {
        EColumnTreeEntryName          = 0,
        EColumnTreeEntryNameDecorated = 1,
        EColumnTreeEntryTypeImageUrl  = 2,
        EColumnTreeEntryTypeIcon      = 3,
        EColumnTreeEntryType          = 4,
        EColumnInternalId             = 5,
        EColumnIdxInTree              = 6,
        EColumnIdxInParentBranch      = 7,
        EColumnKeyInTree              = 8,
        EColumnKeyInParentBranch      = 9,
        EColumnCount,
        EColumnUndefined
    };
    static QString column2Str(EColumn i_clm);
    static QByteArray column2Name(EColumn i_clm);
public: // type definitions and constants
    enum class ERole {
        Sort = Qt::UserRole,
        ImageUrl,
        Type,
        FirstDataColumnRole
    };
    Q_ENUM(ERole);
public: // class methods
    static EColumn role2Column(int i_iRole);
    static QString role2Str(int i_iRole);
    static int byteArr2Role(const QByteArray& i_byteArrRole);
    static int column2Role(EColumn i_clm);
    Q_INVOKABLE static QString modelIdx2Str(const QModelIndex& i_modelIdx, int i_iRole = -1, bool i_bIncludeId = false);
public: // class methods
    static QString getImageUrl(const QString& i_strEntryType);
    static QIcon getIcon(const QString& i_strEntryType);
protected: // class methods
    static bool areIconsCreated();
public: // ctors and dtor
    CIdxTreeModel(
        const QString& i_strName,
        bool i_bNamesAreEditable,
        Qt::DropActions i_supportedDropActions = (Qt::CopyAction | Qt::MoveAction),
        QObject* i_pObjParent = nullptr,
        const QString& i_strNameSpaceOfDerivedClass = "",
        const QString& i_strNameOfDerivedClass = "");
    virtual ~CIdxTreeModel();
protected: // ctor
    //CIdxTreeModel(
    //    QObject* i_pObjParent = nullptr,
    //    const QString& i_strNameSpaceOfDerivedClass = "",
    //    const QString& i_strNameOfDerivedClass = "");
signals:
    void idxTreeChanged(QObject* i_pIdxTree);
public: // instance methods
    Q_PROPERTY(QObject* idxTree READ idxTree WRITE setIdxTree NOTIFY idxTreeChanged)
    void setIdxTree(QObject* i_pIdxTree);
    QObject* idxTree();
public: // instance methods
    Q_PROPERTY(QString nodeSeparator READ nodeSeparator CONSTANT)
    QString nodeSeparator() const;
public: // instance methods
    Q_INVOKABLE QString getTreeEntryTypeAsString(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE QString getTreeEntryName(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE QString getTreeEntryPath(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE QString getTreeEntryAbsoluteNodePath(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE QString getTreeEntryKeyInTree(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE int getTreeEntryIndexInTree(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE QString getTreeEntryKeyInParentPath(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE int getTreeEntryKeyIndexInParentPath(const QModelIndex& i_modelIdx) const;
public: // instance methods
    CIdxTreeEntry* findBranch(const QString& i_strPath) const;
    CIdxTreeEntry* findBranch(const QString& i_strParentPath, const QString& i_strBranchName) const;
    CIdxTreeEntry* findLeave(const QString& i_strPath) const;
    CIdxTreeEntry* findLeave(const QString& i_strParentPath, const QString& i_strLeaveName) const;
    CIdxTreeEntry* findEntry(const QString& i_strKeyInTree) const;
public: // instance methods
    QModelIndex index(const QString& i_strKeyInTree, int i_iClm) const;
protected slots:
    void onIdxTreeAboutToBeDestroyed();
protected slots: // overridables
    virtual void onIdxTreeEntryAdded(const QString& i_strKeyInTree);
    virtual void onIdxTreeEntryChanged(const QString& i_strKeyInTree);
    virtual void onIdxTreeEntryAboutToBeRemoved(const QString& i_strKeyInTree, int i_idxInTree);
    virtual void onIdxTreeEntryRemoved();
    virtual void onIdxTreeEntryAboutToBeMoved(const QString& i_strKeyInTreeOld, int i_idxInSourceBranch, const QString& i_strTargetBranchPath, int i_idxInTargetBranch);
    virtual void onIdxTreeEntryMoved();
    virtual void onIdxTreeEntryAboutToBeRenamed(const QString& i_strKeyInTreeNew, const QString& i_strNameOld, const QString& i_strNameNew);
    virtual void onIdxTreeEntryRenamed();
protected: // instance methods
    void clear(CIdxTreeEntry* i_pBranch = nullptr, bool i_bDestroyTreeEntries = true);
    void collectEntriesRecursive(CIdxTreeEntry* i_pBranch, QVector<CIdxTreeEntry*>& io_arEntries);
    void remove(CIdxTreeEntry* i_pTreeEntry);
public: // instance methods
    Q_INVOKABLE int columnWidthByColumn(int i_iClm, int i_iFontPixelSize = 0, const QModelIndex& i_modelIdxParent = QModelIndex());
    Q_INVOKABLE int columnWidthByRole(const QByteArray& i_byteArrRole, int i_iFontPixelSize = 0, const QModelIndex& i_modelIdxParent = QModelIndex());
public: // overridables of base class QAbstractItemModel
    virtual QHash<int, QByteArray> roleNames() const override;
    virtual int rowCount(const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    virtual int columnCount(const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    virtual QModelIndex index(int i_iRow, int i_iCol, const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    virtual QModelIndex parent(const QModelIndex& i_modelIdx) const override;
public: // overridables of base class QAbstractItemModel
    virtual QVariant headerData(int i_iSection, Qt::Orientation i_orientation, int i_iRole = Qt::DisplayRole) const override;
    virtual Qt::ItemFlags flags(const QModelIndex& i_modelIdx) const override;
    virtual Qt::DropActions supportedDropActions() const override;
    virtual QVariant data(const QModelIndex& i_modelIdx, int i_iRole = Qt::DisplayRole) const override;
    virtual bool setData(const QModelIndex& i_modelIdx, const QVariant& i_value, int i_iRole = Qt::EditRole) override;
public: // overridables of base class QAbstractItemModel
    virtual QStringList mimeTypes() const override;
    virtual QMimeData* mimeData(const QModelIndexList& i_arModelIdxs) const override;
    virtual bool canDropMimeData(const QMimeData* i_pMimeData, Qt::DropAction i_dropAction, int i_iRow, int i_iClm, const QModelIndex& i_modelIdxParent) const; // override; virtual method of base class since Qt version ?
    virtual bool dropMimeData(const QMimeData* i_pMimeData, Qt::DropAction i_dropAction, int i_iRow, int i_iClm, const QModelIndex& i_modelIdxParent) override;
public: // instance methods for editing data
    SErrResultInfo canSetData(const QModelIndex& i_modelIdx, const QVariant& i_value, int i_iRole = Qt::EditRole) const;
protected: // to trace emitting signals for debugging purposes
    void emit_dataChanged(const QModelIndex& i_modelIdxTL, const QModelIndex& i_modelIdxBR, const QVector<int>& i_ariRoles = QVector<int>());
    void emit_headerDataChanged(Qt::Orientation i_orientation, int i_iFirstSection, int i_iLastSection);
protected: // reimplemented to trace emitting signals for debugging purposes
    inline QModelIndex _createIndex(int i_iRow, int i_iCol, void* i_pvData = Q_NULLPTR) const;
    inline QModelIndex _createIndex(int i_iRow, int i_iCol, quintptr i_uId ) const;
    void _beginInsertRows(const QModelIndex& i_modelIdxParent, int i_iFirstRow, int i_iLastRow);
    void _endInsertRows();
    void _beginRemoveRows(const QModelIndex &i_modelIdxParent, int i_iFirstRow, int i_iLastRow);
    void _endRemoveRows();
    bool _beginMoveRows(const QModelIndex& i_modelIdxSourceParent, int i_iRowSourceFirst, int i_iRowSourceLast, const QModelIndex& i_modelIdxDestParent, int i_iRowDest);
    void _endMoveRows();
    void _beginInsertColumns(const QModelIndex& i_modelIdxParent, int i_iFirstCol, int i_iLastCol);
    void _endInsertColumns();
    void _beginRemoveColumns(const QModelIndex& i_modelIdxParent, int i_iFirstCol, int i_iLastCol);
    void _endRemoveColumns();
    bool _beginMoveColumns(const QModelIndex& i_modelIdxSourceParent, int i_iColSourceStart, int i_iColSourceEnd, const QModelIndex& i_modelIdxDestParent, int i_iColDest);
    void _endMoveColumns();
    void _beginResetModel();
    void _endResetModel();
protected: // auxiliary instance methods
    void fillRoleNames();
protected: // class members
    static int s_iInstCount;
    static bool s_bIconsCreated;
    static QPixmap* s_pPxmRoot;
    static QPixmap* s_pPxmBranch;
    static QPixmap* s_pPxmLeave;
    static QIcon* s_pIconRoot;
    static QIcon* s_pIconBranch;
    static QIcon* s_pIconLeave;
protected: // class members
    static QHash<int, QByteArray> s_roleNames;
    static QHash<QByteArray, int> s_roleValues;
    static QHash<int, QByteArray> s_clm2Name;
protected: // instance members
    /*!< Pointer to the original index tree which should be indicated by the tree view using the model. */
    CIdxTree* m_pIdxTreeOrig = nullptr;
    /*!< Pointer to the used index tree. If the original index tree does not live in the GUI thread
         or if the index tree may be modified by different threads, the original index tree must be
         cloned for thread safe access In this case, the cloned index true is used by the model.
         If the original tree may be directly accesses (as it lives in the GUI thread or is not
         modified by different threads), the original index tree is used. */
    CIdxTree* m_pIdxTreeUsed = nullptr;
    /*!< Flag to indicate whether the names of the tree entries may be changed
         by the delegate assigned to the tree view.
         Default: true */
    bool m_bNamesAreEditable = true;
    /*!< Drop actions the model supports.
         Defaults is (Qt::CopyAction | Qt::MoveAction) */
    Qt::DropActions m_supportedDropActions;
    /*!< Most recently calculated column widths. */
    QVector<int> m_ariClmWidths;
    /*!< Flag to indicate that the model is being destroyed to optimize (speed up)
         clearing the tree by suppressing emitting signals (begin/endRemoveRows). */
    bool m_bIsAboutToBeDestroyed = false;
    /*!< Flag indicating that the signal rowAboutToBeRemoved has been called whereupon
         the signal rowRemoved is expected and the method endRemoveRows must be called. */
    bool m_bEndRemoveRowsPending = false;
    /*!< Flag indicating that the signal rowAboutToBeMoved has been called whereupon
         the signal rowMoved is expected and the method endMoveRows must be called. */
    bool m_bEndMoveRowsPending = false;
    /*!< Flag indicating that the signal rowAboutToBeRenamed has been called whereupon
         the signal rowRenamed is expected. As there is not endRenameRows call but only
         the dataChanged signal is emitted, this flag is just reset if rowRenamed is called. */
    bool m_bEndRenameRowsPending = false;
    #ifdef ZS_TRACE_GUI_MODELS
    /*!< Trace admin object to control trace outputs of the class.
         The object will not be created if the index tree's belongs to the trace server. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;
    /*!< Trace admin object to control trace outputs of the class.
         This trace admin object is used by very often called methods like "data".
         The object will not be created if the index tree's belongs to the trace server. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObjNoisyMethods = nullptr;
    #endif

}; // class CIdxTreeModel

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_IdxTreeModel_h
