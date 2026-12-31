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
class CMethodTracer;
class CTrcAdminObj;
#endif
}

namespace ZS::System::GUI
{
/*******************************************************************************
Type definitions and constants
*******************************************************************************/

//******************************************************************************
/*! @brief Class used to provide the content of index trees to views.

    If the index tree to be shown lives in a different thread or is modified
    in concurrent mode by different threads, the original index tree cannot
    be directly indicated in the views.

    If in concurrent mode another thread than the GUI thread would e.g. delete
    a node, signals like "aboutToBeDeleted" and "deleted" must be queued via
    Qt's event loop. Otherwise it may happen that, on receiving the deleted signal,
    the node has already been deleted and the model cannot find the corresponding
    model index anymore.
*/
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
signals:
    void idxTreeChanged(CIdxTree* i_pIdxTree);
public: // instance methods
    Q_PROPERTY(CIdxTree* idxTree READ idxTree WRITE setIdxTree NOTIFY idxTreeChanged)
    void setIdxTree(CIdxTree* i_pIdxTree);
    CIdxTree* idxTree() const;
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
    CIdxTreeEntry* getRootEntry() const;
    CIdxTreeEntry* findBranch(const QString& i_strPath) const;
    CIdxTreeEntry* findBranch(const QString& i_strParentPath, const QString& i_strBranchName) const;
    CIdxTreeEntry* findLeave(const QString& i_strPath) const;
    CIdxTreeEntry* findLeave(const QString& i_strParentPath, const QString& i_strLeaveName) const;
    CIdxTreeEntry* findEntry(const QString& i_strKeyInTree) const;
public: // instance methods
    QModelIndex index(const QString& i_strKeyInTree, int i_iClm) const;
public: // instance methods
    Q_INVOKABLE int columnWidthByColumn(int i_iClm, int i_iFontPixelSize = 0, const QModelIndex& i_modelIdxParent = QModelIndex());
    Q_INVOKABLE int columnWidthByRole(const QByteArray& i_byteArrRole, int i_iFontPixelSize = 0, const QModelIndex& i_modelIdxParent = QModelIndex());
public: // overridables of base class QAbstractItemModel
    QHash<int, QByteArray> roleNames() const override;
    int rowCount(const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    int columnCount(const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    QModelIndex index(int i_iRow, int i_iCol, const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex& i_modelIdx) const override;
public: // overridables of base class QAbstractItemModel
    QVariant headerData(int i_iSection, Qt::Orientation i_orientation, int i_iRole = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex& i_modelIdx) const override;
    Qt::DropActions supportedDropActions() const override;
    QVariant data(const QModelIndex& i_modelIdx, int i_iRole = Qt::DisplayRole) const override;
    bool setData(const QModelIndex& i_modelIdx, const QVariant& i_value, int i_iRole = Qt::EditRole) override;
public: // overridables of base class QAbstractItemModel
    QStringList mimeTypes() const override;
    QMimeData* mimeData(const QModelIndexList& i_arModelIdxs) const override;
    bool canDropMimeData(const QMimeData* i_pMimeData, Qt::DropAction i_dropAction, int i_iRow, int i_iClm, const QModelIndex& i_modelIdxParent) const; // override; virtual method of base class since Qt version ?
    bool dropMimeData(const QMimeData* i_pMimeData, Qt::DropAction i_dropAction, int i_iRow, int i_iClm, const QModelIndex& i_modelIdxParent) override;
public: // instance methods for editing data
    SErrResultInfo canSetData(const QModelIndex& i_modelIdx, const QVariant& i_value, int i_iRole = Qt::EditRole) const;
protected slots:
    void onIdxTreeAboutToBeDestroyed();
protected slots: // overridables
    virtual void onIdxTreeEntryAboutToBeAdded(
        CIdxTreeEntry::EEntryType i_entryType, const QString& i_strName,
        const QString& i_strTargetBranchPath, int i_idxInTargetBranch);
    virtual void onIdxTreeEntryAdded(const QString& i_strKeyInTree);
    virtual void onIdxTreeEntryChanged(const QString& i_strKeyInTree);
    virtual void onIdxTreeEntryAboutToBeRemoved(const QString& i_strKeyInTree, int i_idxInTree);
    virtual void onIdxTreeEntryRemoved();
    virtual void onIdxTreeEntryAboutToBeMoved(
        const QString& i_strKeyInTreeOld, int i_idxInSourceBranch,
        const QString& i_strTargetBranchPath, int i_idxInTargetBranch);
    virtual void onIdxTreeEntryMoved();
    virtual void onIdxTreeEntryAboutToBeRenamed(
        const QString& i_strKeyInTreeNew, const QString& i_strNameOld, const QString& i_strNameNew);
    virtual void onIdxTreeEntryRenamed();
protected: // instance methods
    void clear(CIdxTreeEntry* i_pBranch = nullptr, bool i_bDestroyTreeEntries = true);
    void collectEntriesRecursive(CIdxTreeEntry* i_pBranch, QVector<CIdxTreeEntry*>& io_arEntries);
    void remove(CIdxTreeEntry* i_pTreeEntry);
    void connectWithIdxTreeSignals(CIdxTree* i_pIdxTree);
    void disconnectFromIdxTreeSignals(CIdxTree* i_pIdxTree);
protected: // to trace emitting signals for debugging purposes
    void emit_idxTreeChanged(CIdxTree* i_pIdxTree);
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
#ifdef ZS_TRACE_GUI_MODELS
    void traceInternalStates(
        CMethodTracer& i_mthTracer,
        EMethodDir i_mthDir = ZS::System::EMethodDir::Undefined,
        const QString& i_strFilter = "",
        ELogDetailLevel i_detailLevel = ELogDetailLevel::Debug) const;
#endif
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
    /*!< Pointer to the cloned index tree or nullptr, if cloning is not necessary.
         If the original index tree does not live in the GUI thread or is modified from different threads,
         the original index tree cannot be directly indicated in the GUI and must be cloned for thread safe access.
         In this case, the cloned index true is indicated by the views via the model. */
    CIdxTree* m_pIdxTreeClone = nullptr;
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
    /*!< Flag indicating that beginResetModel has been called as the whole index tree
         is about to be changed and the method endResetModel must be called. */
    bool m_bEndResetModelPending = false;
    /*!< Flag indicating that the signal treeEntryAboutToBeAdded has been called whereupon
         the signal treeEntryAdded is expected and the method endInsertRows must be called. */
    bool m_bEndInsertRowsPending = false;
    /*!< Flag indicating that the signal treeEntryAboutToBeRemoved has been called whereupon
         the signal treeEntryRemoved is expected and the method endRemoveRows must be called. */
    bool m_bEndRemoveRowsPending = false;
    /*!< Flag indicating that the signal treeEntryAboutToBeMoved has been called whereupon
         the signal treeEntryMoved is expected and the method endMoveRows must be called. */
    bool m_bEndMoveRowsPending = false;
    /*!< Flag indicating that the signal treeEntryAboutToBeRenamed has been called whereupon the
         signal treeEntryRenamed is expected. As the method endRenameRows is not existing, the
         dataChanged signal is emitte and this flag is just reset after treeEntryRenamed has been called. */
    bool m_bEndRenameRowsPending = false;
    #ifdef ZS_TRACE_GUI_MODELS
    /*!< Trace admin object to control trace outputs of the class.
         The object will not be created if the index tree's belongs to the trace server. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;
    /*!< Trace admin object to control trace outputs of the class.
         This trace admin object is used by very often called methods like "data".
         The object will not be created if the index tree's belongs to the trace server. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObjNoisyMethods = nullptr;
    /*!< Counter to suppress tracing internal states. */
    int m_iTraceInternalStatesBlockedCounter = 0;
    #endif

}; // class CIdxTreeModel

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_IdxTreeModel_h
