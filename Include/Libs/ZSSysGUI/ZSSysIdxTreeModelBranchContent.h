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

#ifndef ZSSysGUI_IdxTreeModelBranchContent_h
#define ZSSysGUI_IdxTreeModelBranchContent_h

#include "ZSSysGUI/ZSSysIdxTreeSortFilterProxyModel.h"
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
//******************************************************************************
class ZSSYSGUIDLL_API CIdxTreeBranchContentModel : public QAbstractTableModel
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CIdxTreeBranchContentModel"; }
public: // type definitions and constants
    enum EColumn {
        EColumnUndefined         = -1,
        EColumnTreeEntryName     = 0,
        EColumnTreeEntryType     = 1,
        EColumnInternalId        = 2,
        EColumnIdxInTree         = 3,
        EColumnIdxInParentBranch = 4,
        EColumnKeyInTree         = 5,
        EColumnKeyInParentBranch = 6,
        EColumnCount
    };
    static QString column2Str(EColumn i_clm);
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
    Q_INVOKABLE static QString modelIdx2Str( const QModelIndex& i_modelIdx, int i_iRole = -1, bool i_bIncludeId = false );
public: // ctors and dtor
    CIdxTreeBranchContentModel(
        const QString& i_strName,
        QObject* i_pObjParent = nullptr,
        EMethodTraceDetailLevel i_eTrcDetailLevel = EMethodTraceDetailLevel::None,
        EMethodTraceDetailLevel i_eTrcDetailLevelNoisyMethods = EMethodTraceDetailLevel::None );
    virtual ~CIdxTreeBranchContentModel();
signals:
    /*! Signal which will be emitted if the index tree instance has been changed.
        @param i_pIdxTree Newly referenced index tree. */
    void idxTreeChanged( QObject* i_pIdxTree );
    /*! Signal which will be emitted if the root entries key in the index tree has been changed
        and therefore the content of the model will be complete exchanged.
        @param i_strKeyInTree Key of the root entry in the index tree. */
    void keyInTreeOfRootBranchEntryChanged(const QString& i_strKeyInTree);
public: // instance methods
    Q_PROPERTY(CIdxTree* idxTree READ idxTree WRITE setIdxTree NOTIFY idxTreeChanged)
    virtual void setIdxTree(CIdxTree* i_pIdxTree);
    CIdxTree* idxTree();
public: // instance methods
    Q_PROPERTY(QString keyInTreeOfRootBranchEntry READ getKeyInTreeOfRootBranchEntry WRITE setKeyInTreeOfRootBranchEntry NOTIFY keyInTreeOfRootBranchEntryChanged)
    virtual void setKeyInTreeOfRootBranchEntry(const QString& i_strKeyInTree);
    QString getKeyInTreeOfRootBranchEntry() const;
public: // instance methods
    CIdxTreeEntry* findEntry(const QString& i_strKeyInTree) const;
public: // instance methods
    QModelIndex index(const QString& i_strKeyInTree, int i_iClm) const;
public: // instance methods
    Q_INVOKABLE int columnWidthByColumn(int i_iClm, int i_iFontPixelSize = 0);
    Q_INVOKABLE int columnWidthByRole(const QByteArray& i_byteArrRole, int i_iFontPixelSize = 0);
public: // overridables of base class QAbstractItemModel
    virtual QHash<int, QByteArray> roleNames() const override;
    virtual int rowCount(const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    virtual int columnCount(const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
    virtual QModelIndex index(int i_iRow, int i_iCol, const QModelIndex& i_modelIdxParent = QModelIndex()) const override;
public: // overridables of base class QAbstractItemModel
    virtual QVariant headerData(int i_iSection, Qt::Orientation i_orientation, int i_iRole = Qt::DisplayRole) const override;
    virtual Qt::ItemFlags flags(const QModelIndex& i_modelIdx) const override;
    virtual Qt::DropActions supportedDropActions() const override;
    virtual QVariant data(const QModelIndex& i_modelIdx, int i_iRole = Qt::DisplayRole) const override;
    virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
public: // instance methods for editing data
    SErrResultInfo canSetData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) const;
protected slots:
    void onIdxTreeAboutToBeDestroyed();
protected slots:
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
    void connectWithIdxTreeSignals(CIdxTree* i_pIdxTree);
    void disconnectFromIdxTreeSignals(CIdxTree* i_pIdxTree);
protected: // to trace emitting signals for debugging purposes
    void emit_keyInTreeOfRootBranchEntryChanged(const QString& i_strKeyInTree);
protected: // reimplemented to trace emitting signals for debugging purposes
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
    static QHash<int, QByteArray> s_roleNames;
    static QHash<QByteArray, int> s_roleValues;
    static QHash<int, QByteArray> s_clm2Name;
protected: // instance members
    /*!< Pointer to the original index tree for which the childs of a branch should be indicated.
         Please note that entries may be added, removed, renamed or moved concurrently
         from different threads. If so before accessing the entries the index tree
         instance the index tree instance must be locked - and unlocked afterwards. */
    CIdxTree* m_pIdxTreeOrig = nullptr;
    /*!< Model tree entry of the branch to be indicated by the table view.
         In contrast to the branch model entries of the index tree model the branch entries
         of this root entry may not contain further childs.
         Please also note to indicate the nodes of the index tree a copy of the index tree
         entries must be created as entries in the index may be added, changed or removed
         from different threads. When removing an entry the signal entryRemoved is emitted
         and may be queued. The model cannot access the removed entry as it is already deleted.
         But the model is able to find the entry in the internal list and can inform the views
         about the removed entry. */
    QString m_strKeyInTreeOfRootBranchEntry;
    /*!< Pointer to the branch entry whose childs have to be indicated by this model or
         nullptr, if the key of the branch to be indicated has not yet been set. */
    CIdxTreeBranchEntry* m_pIdxTreeRootBranchEntryOrig = nullptr;
    /*!< Pointer to the cloned branch entry whose childs have to be indicated by this model or
         nullptr, if the key of the branch to be indicated has not yet been set or cloning the
         original branch entry is not necessary.
         If the original index tree does not live in the GUI thread or is modified from different threads,
         the original branch entry cannot be directly indicated in the GUI and must be cloned for thread
         safe access. In this case, the original entry is cloned and the cloned entry is indicated by
         the views via the model. */
    CIdxTreeBranchEntry* m_pIdxTreeRootBranchEntryClone = nullptr;
    /*!< The QMLs table view don't take the header labels into account when resizing the
         columns to fit their contents. The model provides methods to calculate the maximum
         width of a column depending on the used font. To speed up the calculation the
         recently calculated widths are stored in this member. Only if an indicated
         entry is added/removed/modified the widths need to be recalculated.
         2022-12-23: TODO: The optimization is not yet implemented. */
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
    #endif

}; // class CIdxTreeBranchContentModel

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_IdxTreeModelBranchContent_h
