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

#ifndef ZSSysGUI_ThreadSafeIdxTreeModel_h
#define ZSSysGUI_ThreadSafeIdxTreeModel_h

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
class CThreadSafeIdxTreeModelEntry;

//******************************************************************************
class ZSSYSGUIDLL_API CThreadSafeIdxTreeModel : public QAbstractItemModel
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CThreadSafeIdxTreeModel"; }
public: // type definitions and constants
    /*! @brief Iterator for iterating through the tree entries.
        The iterator may be used either to iterate through the trees vector of entries by index or
        through the tree in preorder.
        @note If the index tree is modified by different threads you need to lock the
              index tree when iterating through the entries. */
    class ZSSYSGUIDLL_API iterator
    {
    friend class CThreadSafeIdxTreeModel;
    public:
        enum ETraversalOrder {
            Index,      // iterate throug the vector (index based)
            PreOrder,   // traverse through the tree in preorder (top to bottom, first to last child index of branches)
            Count,
            Undefined
        };
    public:
        iterator() {}
    protected:
        iterator(CThreadSafeIdxTreeModel* i_pModel, CThreadSafeIdxTreeModel::iterator::ETraversalOrder i_traversalOrder) :
            m_pModel(i_pModel),
            m_pModelTreeEntryCurr(nullptr),
            m_traversalOrder(i_traversalOrder)
        {
        }
    public:
        CThreadSafeIdxTreeModelEntry* operator * () const;
        bool operator == ( const iterator& i_other ) const;
        bool operator == ( iterator& i_other ) const;
        bool operator != ( const iterator& i_other ) const;
        bool operator != ( iterator& i_other ) const;
        iterator& operator ++ ();
    private:
        CThreadSafeIdxTreeModel* m_pModel = nullptr;
        CThreadSafeIdxTreeModelEntry* m_pModelTreeEntryCurr = nullptr;
        ETraversalOrder m_traversalOrder = ETraversalOrder::Index;
    };
public: // class methods
    Q_INVOKABLE static QString modelIdx2Str(const QModelIndex& i_modelIdx, int i_iRole = -1, bool i_bIncludeId = false);
public: // class methods
    static QString getImageUrl(const QString& i_strEntryType);
    static QIcon getIcon(const QString& i_strEntryType);
protected: // class methods
    static bool areIconsCreated();
public: // ctors and dtor
    CThreadSafeIdxTreeModel(
        QObject* i_pObjParent = nullptr,
        const QString& i_strNameSpaceOfDerivedClass = "",
        const QString& i_strNameOfDerivedClass = "");
    CThreadSafeIdxTreeModel(
        CIdxTree* i_pIdxTree,
        bool i_bNamesAreEditable = true,
        Qt::DropActions i_supportedDropActions = (Qt::CopyAction | Qt::MoveAction),
        QObject* i_pObjParent = nullptr,
        const QString& i_strNameSpaceOfDerivedClass = "",
        const QString& i_strNameOfDerivedClass = "");
    ~CThreadSafeIdxTreeModel() override;
signals:
    void idxTreeChanged(QObject* i_pIdxTree);
public: // instance methods
    Q_PROPERTY(QObject* idxTree READ idxTree WRITE setIdxTree NOTIFY idxTreeChanged)
    void setIdxTree( QObject* i_pIdxTree );
    QObject* idxTree();
public: // instance methods
    Q_PROPERTY(QString nodeSeparator READ nodeSeparator CONSTANT)
    QString nodeSeparator() const;
    CThreadSafeIdxTreeModelEntry* modelRootEntry() const { return m_pModelRootEntry; }
    QMap<QString, CThreadSafeIdxTreeModelEntry*> treeEntriesMap() const { return m_mappModelTreeEntries; }
public: // instance methods
    Q_INVOKABLE QString getTreeEntryTypeAsString(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE QString getTreeEntryName(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE QString getTreeEntryPath(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE QString getTreeEntryAbsoluteNodePath(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE QString getTreeEntryKeyInTree(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE int getTreeEntryIndexInTree(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE QString getTreeEntryKeyInParentPath(const QModelIndex& i_modelIdx) const;
    Q_INVOKABLE int getTreeEntryKeyIndexInParentPath(const QModelIndex& i_modelIdx) const;
//public: // instance methods
//    void setIsExpanded(CThreadSafeIdxTreeModelEntry* i_pModelBranch, bool i_bIsExpanded);
//    bool areAllParentBranchesExpanded(CThreadSafeIdxTreeModelEntry* i_pModelBranch) const;
//public: // instance methods
//    void setIsSelected(CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry, bool i_bIsSelected, bool i_bRecursive = false);
public: // instance methods
    CThreadSafeIdxTreeModelEntry* findBranch(const QString& i_strPath) const;
    CThreadSafeIdxTreeModelEntry* findBranch(const QString& i_strParentPath, const QString& i_strBranchName) const;
    CThreadSafeIdxTreeModelEntry* findLeave(const QString& i_strPath) const;
    CThreadSafeIdxTreeModelEntry* findLeave(const QString& i_strParentPath, const QString& i_strLeaveName) const;
    CThreadSafeIdxTreeModelEntry* findEntry(const QString& i_strKeyInTree) const;
public: // instance methods
    QModelIndex index(const QString& i_strKeyInTree, int i_iClm) const;
public: // iterator methods
    iterator begin( iterator::ETraversalOrder i_traversalOrder = iterator::ETraversalOrder::Index );
    iterator end();
protected slots:
    void onIdxTreeAboutToBeDestroyed();
protected slots: // overridables
    virtual void onIdxTreeEntryAdded(const QString& i_strKeyInTree);
    virtual void onIdxTreeEntryChanged(const QString& i_strKeyInTree);
    virtual void onIdxTreeEntryAboutToBeRemoved(const QString& i_strKeyInTree, int i_idxInTree);
    virtual void onIdxTreeEntryAboutToBeMoved(const QString& i_strKeyInTreeOld, int i_idxInSourceBranch, const QString& i_strTargetBranchPath, int i_idxInTargetBranch);
    virtual void onIdxTreeEntryAboutToBeRenamed(const QString& i_strKeyInTreeNew, const QString& i_strNameOld, const QString& i_strNameNew);
protected: // instance methods
    void clear(CThreadSafeIdxTreeModelEntry* i_pModelBranch, bool i_bDestroyTreeEntries = true);
    void collectEntriesRecursive(CThreadSafeIdxTreeModelEntry* i_pModelBranch, QVector<CThreadSafeIdxTreeModelEntry*>& io_arEntries);
    void remove(CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry);
    //void updateKeyInTree(CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry);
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
    void emit_dataChanged( const QModelIndex& i_modelIdxTL, const QModelIndex& i_modelIdxBR, const QVector<int>& i_ariRoles = QVector<int>() );
    void emit_headerDataChanged( Qt::Orientation i_orientation, int i_iFirstSection, int i_iLastSection );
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
protected: // instance members
    /*!< Pointer to index tree which should be indicated by the tree view
         connected to the model. */
    CIdxTree* m_pIdxTree = nullptr;
    /*!< Flag to indicate whether the names of the tree entries may be changed
         by the delegate assigned to the tree view.
         Default: true */
    bool m_bNamesAreEditable = true;
    /*!< Drop actions the model supports.
         Defaults is (Qt::CopyAction | Qt::MoveAction) */
    Qt::DropActions m_supportedDropActions;
    /*!< Need a copy of the index tree entries as entries may be added, changed
         or removed from different threads. When removing an entry the signal
         entryRemoved is emitted and may be queued. The model cannot access the
         removed entry as it is already deleted. But the model is able to find the
         entry in the internal list and can inform the views about the removed entry.
         @Note Key is: <EntryTypeSymbol>:<ParentPath>/<Name>
               (e.g. "L:ZS::Data::CDataTable::FDAC::RF1In") */
    QMap<QString, CThreadSafeIdxTreeModelEntry*> m_mappModelTreeEntries;
    /*!< The root model entry. */
    CThreadSafeIdxTreeModelEntry* m_pModelRootEntry = nullptr;
    /*!< Most recently calculated column widths. */
    QVector<int> m_ariClmWidths;
    /*!< Flag to indicate that the model is being destroyed to optimize (speed up)
         clearing the tree by suppressing emitting signals (begin/endRemoveRows). */
    bool m_bIsAboutToBeDestroyed = false;
    #ifdef ZS_TRACE_GUI_MODELS
    /*!< Trace admin object to control trace outputs of the class.
         The object will not be created if the index tree's belongs to the trace server. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;
    /*!< Trace admin object to control trace outputs of the class.
         This trace admin object is used by very often called methods like "data".
         The object will not be created if the index tree's belongs to the trace server. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObjNoisyMethods = nullptr;
    #endif

}; // class CThreadSafeIdxTreeModel

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_ThreadSafeIdxTreeModel_h
