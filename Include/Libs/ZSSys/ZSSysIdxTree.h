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

#ifndef ZSSys_IdxTree_h
#define ZSSys_IdxTree_h

#include "ZSSys/ZSSysIdxTreeEntry.h"

#include <QtCore/qhash.h>
#include <QtCore/qobject.h>

namespace ZS::System
{
class CMethodTracer;
class CRecursiveMutex;
class CTrcAdminObj;
class CTrcMthFile;

//******************************************************************************
/*! @brief Entries in the index tree are structured both in a tree structure
           and in an index-based vector.

    Each entry within the tree is uniquely identified by its key. This key consists of
    the first letter for the type of the entry (L for leave, B for branch, R for root),
    the path to the entry and the actual name of the entry.

    If an entry is added, it is also entered in a free space in a vector and thus
    receives a unique index value within the tree. Access to the entry using this index
    value is faster than using the key. As long as the entry is not removed from the tree,
    it retains this index value. In other words, if entries are removed from the tree,
    all other entries retain their place within the vector. If the removed entry was not
    at the end of the vector, the element in the vector is marked as free and transferred
    to a list of free entries. Only when the last entry of the vector is removed, i.e. the
    entry with the currently highest possible index value, is the size of the vector and
    the list of free entries corrected.

    The class is particularly suitable for those applications in which the content of the
    tree is usually not changed at runtime and the individual entries must be accessed
    quickly. This is the case, for example, with the Trace Admin objects, in which the
    tree is only expanded but never reduced after program start, since entries from this
    tree are not removed at runtime, but only the reference counter is updated.

    Other applications such as in a database in which a large number of objects
    (groups, enumerations, parameters, tables) are to be managed, with the objects generally
    being created only once when the program is started and then no longer being removed.

    The use of the index tree generally makes sense if it is not only important to be able
    to access the index value as quickly as possible, but also if no (or hardly) entries
    are removed from it at runtime. It is also used for the test library or the structuring
    of physical units.

    If the tree can be changed from different threads at runtime, access to the tree must be
    serialized and protected via a mutex. If two threads make an entry in the tree at the
    same time, this could otherwise lead to inconsistencies within the tree. A flag in the
    structure of the index tree allows this mutex to be created optionally.

    If the tree is accessed from multiple threads and a thread requests that no other thread
    make changes to the tree during the access (e.g. when iterating through the tree), the
    tree can be locked for this thread as long as necessary (however only if the mutex was
    also created). Of course, it must then be ensured that the lock is then removed again.

    If the tree is accessed from multiple threads, but it is a tree that is only set up once
    at runtime, after which it is no longer changed but only accessed for reading, access
    don't has to be protected via a mutex and there is no need to create the mutex.

    If setup for multi threaded access the tree layout may be modified by concurrent threads.
    Nodes may be added, removed or moved within the tree by different threads.

    If consumers of the tree are receiving signals that a node has been removed
    or moved within the tree and this change has been trigger by another thread
    than the consumer's thread, the node may no longer exist if the signal
    consumer tries to access the node.

    To avoid those concurrent problems, the tree must be cloned by the consumer
    if entries may be removed or moved within the tree.

    The flag "entriesMayBeCuncurrentlyRemovedOrMoved" indicates that the nodes
    may be removed or moved by different threads and if set, consumers must
    clone the index tree before trying to access tree entries.
*/
class ZSSYSDLL_API CIdxTree : public QObject
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::System"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CIdxTree"; }
public: // type definitions and constants
    /*! Different concurrent access modes to the index tree. */
    enum class EConcurrentAccess {
        /*! Only one thread may access the tree. */
        None,
        /*! The nodes content may be changed by different threads but nodes may
            not be removed or moved within the tree. */
        IncreasedOnly,
        /*! The complete layout may be changed by different threads meaing that nodes
            may be removed or moved within the tree triggered by different threads. */
        RemovingAndMovingEntries
    };
    /*! Enumeration to define how to iterate through the tree. */
    enum EIteratorTraversalOrder {
        Index,          /*!< Iterate through the vector (following "treeEntry.indexInTree"). */
        PreOrder,       /*!< Iterate through the tree from top to bottom, recursively starting with
                             the first child of each entry following "treeEntry.indexInParentBranch" in
                             ascending order. This corresponds to the ConfigAscending sort order in tree views. */
        PostOrder,      /*!< Iterate through the tree from bottom to top, recursively starting with
                             the last child of each entry following "treeEntry.indexInParentBranch" in
                             descending order. This does not correspond to any sort order of a tree view. */
        IndexInParentBranchAscending,  /*!< Same as PreOrder. */
        IndexInParentBranchDescending, /*!< Iterate through the tree from top to bottom, recursively starting with
                             the last child of each entry following "treeEntry.indexInParentBranch" in
                             descending order. This corresponds to the ConfigDescending sort order in tree views. */
        KeyInParentBranchAscending,  /*!< Iterate through the tree from top to bottom, recursively starting with
                             the first child of each entry following "treeEntry.keyInParentBranch" in
                             ascending order. This corresponds to the NameAscending sort order in tree views
                             where branches should be listed together, sorted by names, and the leaves listed together,
                             sorted by names. */
        KeyInParentBranchDescending, /*!< Iterate through the tree from top to bottom, recursively starting with
                             the last child of each entry following "treeEntry.keyInParentBranch" in
                             descending order. This corresponds to the NameDescending sort order in tree views
                             where branches should be listed together, sorted by names, and the leaves listed together,
                             sorted by names. */
        NameAscending,  /*!< All childs of parent branches are alphabetically sorted by their names in ascending order.
                             This does not correspond to a view sort order as branches and leaves are mixed together. */
        NameDescending, /*!< All childs of parent branches are alphabetically sorted by their names in descending order.
                             This does not correspond to a view sort order as branches and leaves are mixed together. */
        Count,          /*!< Number of different iteration methods. */
        Undefined       /*!< To indicate that the iteration method is not defined. */
    };
    /*! @brief Iterator for iterating through the tree entries.
        The iterator may be used either to iterate through the trees vector of entries by index or
        through the tree in preorder.
        @note If the index tree is modified by different threads you need to lock the
              index tree when iterating through the entries. */
    class ZSSYSDLL_API iterator
    {
    friend class CIdxTree;
    public:
        /*! Creates an iterator. */
        iterator() {}
    protected:
        /*! Creates an iterator.
            @param i_pIdxTree [in] Pointer to index tree.
            @param i_traversalOrder [in] Defines the iteration method. */
        iterator(CIdxTree* i_pIdxTree, CIdxTree::EIteratorTraversalOrder i_traversalOrder) :
            m_pIdxTree(i_pIdxTree),
            m_pTreeEntryCurr(nullptr),
            m_traversalOrder(i_traversalOrder)
        {
        }
    public:
        CIdxTreeEntry* operator * () const;
        bool operator == ( const iterator& i_other ) const;
        bool operator == ( iterator& i_other ) const;
        bool operator != ( const iterator& i_other ) const;
        bool operator != ( iterator& i_other ) const;
        iterator& operator ++ ();
    private:
        /*!< Pointer to the index tree. */
        CIdxTree* m_pIdxTree = nullptr;
        /*!< Current position in the index tree. */
        CIdxTreeEntry* m_pTreeEntryCurr = nullptr;
        /*!< Iteration method. */
        EIteratorTraversalOrder m_traversalOrder = EIteratorTraversalOrder::Index;
    };
    class ZSSYSDLL_API const_iterator
    {
    friend class CIdxTree;
    public:
        /*! Creates an iterator. */
        const_iterator() {}
    protected:
        /*! Creates an iterator.
            @param i_pIdxTree [in] Pointer to index tree.
            @param i_traversalOrder [in] Defines the iteration method. */
        const_iterator(const CIdxTree* i_pIdxTree, CIdxTree::EIteratorTraversalOrder i_traversalOrder) :
            m_pIdxTree(i_pIdxTree),
            m_pTreeEntryCurr(nullptr),
            m_traversalOrder(i_traversalOrder)
        {
        }
    public:
        const CIdxTreeEntry* operator * () const;
        bool operator == ( const const_iterator& i_other ) const;
        bool operator == ( const_iterator& i_other ) const;
        bool operator != ( const const_iterator& i_other ) const;
        bool operator != ( const_iterator& i_other ) const;
        const_iterator& operator ++ ();
    private:
        /*!< Pointer to the index tree. */
        const CIdxTree* m_pIdxTree = nullptr;
        /*!< Current position in the index tree. */
        const CIdxTreeEntry* m_pTreeEntryCurr = nullptr;
        /*!< Iteration method. */
        EIteratorTraversalOrder m_traversalOrder = EIteratorTraversalOrder::Index;
    };
private: // class methods (shared implementation for iterator and const_iterator)
    static CIdxTreeEntry* nextTreeEntry(
        CIdxTree* i_pIdxTree, CIdxTreeEntry* i_pTreeEntryCurr, EIteratorTraversalOrder i_traversalOrder);
public: // ctors and dtor
    CIdxTree(
        const QString& i_strObjName,
        CIdxTreeEntry* i_pRootTreeEntry = nullptr,
        const QString& i_strNodeSeparator = "/",
        EConcurrentAccess i_concurrentAccess = EConcurrentAccess::None,
        QObject* i_pObjParent = nullptr,
        const QString& i_strNameSpaceOfDerivedClass = "",
        const QString& i_strNameOfDerivedClass = "",
        EMethodTraceDetailLevel i_eTrcDetailLevel = EMethodTraceDetailLevel::None,
        EMethodTraceDetailLevel i_eTrcDetailLevelMutex = EMethodTraceDetailLevel::None );
public:
    virtual ~CIdxTree();
public:
    QString nameSpace() const;
    QString className() const;
public: // must overridables
    virtual CIdxTree* clone(const QString& i_strObjName, bool i_bIncludeChilds = false) const = 0;
public: // instance methods
    void clear(); // keeps the root entry
signals:
    /*! Signal which will be emitted if the index tree is about to be destroyed. */
    void aboutToBeDestroyed();
    /*! Signal which will be emitted if a tree entry is going to be added to the index tree.
        If this signal is emitted the entry does not yet belong to the index tree.
        @param i_type [in] Type of the entry.
        @param i_strName [in] Name of the entry.
        @param i_strTargetBranchPath [in] Path of the branch the entry will be added as a child.
        @param i_idxInTargetBranch [in] Index of the entry within the parent. */
    void treeEntryAboutToBeAdded(
        CIdxTreeEntry::EEntryType i_type, const QString& i_strName,
        const QString& i_strTargetBranchPath, int i_idxInTargetBranch);
    /*! Signal which will be emitted if a tree entry has been added to the index tree.
        @param i_strKeyInTree [in] Key in index tree of tree entry which has been added. */
    void treeEntryAdded(const QString& i_strKeyInTree);
    /*! Signal which will be emitted if a tree entry has been changed.
        If a property of a tree entry is changed the method "onTreeEntryChanged" of the index tree got to
        be invoked to inform the index tree about the change whereupon the index tree emits this signal.
        This reduces the number of signal/slot connections and avoids that the tree entry base class must
        be derived from QObject.
        @param i_strKeyInTree [in] Unique key of the entry which has been changed. */
    void treeEntryChanged(const QString& i_strKeyInTree);
    /*! Signal which will be emitted if a tree entry is going to be removed from the index tree.
        If this signal is emitted the entry still belongs to the index tree and the keys and indices a returned
        by the entry are still valid.
        @param i_strKeyInTree [in] Unique key of the entry which will be removed from the tree.
        @param i_idxInTree [in] Index of the entry which will be removed from the tree. */
    void treeEntryAboutToBeRemoved(const QString& i_strKeyInTree, int i_idxInTree);
    /*! Signal which will be emitted if a tree entry has been removed from the index tree.
        If this signal is emitted the entry no longer belongs to the index tree and the keys and indices returned
        by the entry are invalid. For this the unique key and the index of the entry in the index valid before
        removing the entry from the index tree are provided as arguments with the signal. */
    void treeEntryRemoved();
    /*! Signal which will be emitted if a tree entry is going to be moved within the index tree.
        If this signal is emitted the entry is still a child of it's current branch and does not belong yet
        to the target parent branch. The signal is also emitted if the parent branch is not changed but the
        configured position of the entry withing the current parent branch is changed.
        @param i_strKeyInTreeOld [in] Unique key of the entry which is going to be moved to another parent branch.
        @param i_idxInSourceBranch [in] Index of the entry below the current parent branch.
        @param i_strKeyInTreeNew [in] Unique Key of the entry after it has been moved.
        @param i_idxInTargetBranch [in] Index of the entry below the new parent branch.
        @note The index of the entry in the index tree remains the same. */
    void treeEntryAboutToBeMoved(const QString& i_strKeyInTree, int i_idxInSourceBranch, const QString& i_strTargetBranchPath, int i_idxInTargetBranch);
    /*! Signal which will be emitted if a tree entry has been moved within the index tree.
        If this signal is emitted the entry already has been moved to the new target branch.
        @note The index of the entry in the index tree remains the same. */
    void treeEntryMoved();
    /*! Signal which will be emitted if a tree entry is going to be renamed.
        Only the name is changed but the entry remains below the current parent.
        If this signal is emitted the entry still has its old name and its old unique key in the index tree.
        @param i_strKeyInTreeOld [in] Unique key of the entry before changing the name.
        @param i_strNameOld [in] Name of the entry which will be changed.
        @param i_strNameNew [in] New name of the entry.
        @note The index of the entry in the index tree remains the same. */
    void treeEntryAboutToBeRenamed(const QString& i_strKeyInTree, const QString& i_strNameOld, const QString& i_strNameNew);
    /*! Signal which will be emitted if a tree entry has been renamed.
        If this signal is emitted the entry already has its new name and a the unique key in the index tree has been changed.
        @note The index of the entry in the index tree remains the same. */
    void treeEntryRenamed();
public: // instance methods
    void setConcurrentAccess(EConcurrentAccess i_concurrentAccess);
    EConcurrentAccess concurrentAccess() const;
    CRecursiveMutex* mutex();
    Q_INVOKABLE void lock();
    Q_INVOKABLE void unlock();
    void checkCorrectLockIfConcurrentAccess() const;
public: // instance methods
    /*! Returns the string used to separate the nodes within the entries path. */
    QString nodeSeparator() const { return m_strNodeSeparator; }
    /*! Returns the pointer to the root entry of the index tree. */
    CIdxTreeEntry* root() const { return m_pRoot; }
public: // instance methods
    QString buildPathStr(const QString& i_str1, const QString& i_str2) const;
    QString buildPathStr(const QString& i_str1, const QString& i_str2, const QString& i_str3) const;
    QString buildPathStr(const QString& i_str1, const QString& i_str2, const QString& i_str3, const QString& i_str4) const;
    QString buildPathStr(const QString& i_str1, const QString& i_str2, const QString& i_str3, const QString& i_str4, const QString& i_str5) const;
    QString buildKeyInTreeStr(const QString& i_strEntryTypeSymbol, const QString& i_str1) const;
    QString buildKeyInTreeStr(const QString& i_strEntryTypeSymbol, const QString& i_str1, const QString& i_str2) const;
    QString buildKeyInTreeStr(const QString& i_strEntryTypeSymbol, const QString& i_str1, const QString& i_str2, const QString& i_str3) const;
    QString buildKeyInTreeStr(const QString& i_strEntryTypeSymbol, const QString& i_str1, const QString& i_str2, const QString& i_str3, const QString& i_str4) const;
    QString buildKeyInTreeStr(const QString& i_strEntryTypeSymbol, const QString& i_str1, const QString& i_str2, const QString& i_str3, const QString& i_str4, const QString& i_str5) const;
    QString splitPathStr(const QString& i_strPath, QString* o_pstrBranchPath, QString* o_pstrName) const;
public: // overridables (createBranch and createLeave must be overridden to create entries using a generic tree view)
    virtual CIdxTreeEntry* createBranch(const QString& i_strName) const = 0;
    virtual CIdxTreeEntry* createLeave(const QString& i_strName) const = 0;
public: // instance methods
    int treeEntriesVectorSize() const; // the number of used entries might be less
    CIdxTreeEntry* getEntry(int i_idxInTree) const; // may return nullptr as some vector entries may have been freed
public: // instance methods
    CIdxTreeEntry* findBranch(const QString& i_strPath) const;
    CIdxTreeEntry* findBranch(const QString& i_strParentPath, const QString& i_strBranchName) const;
    CIdxTreeEntry* findLeave(const QString& i_strPath) const;
    CIdxTreeEntry* findLeave(const QString& i_strParentPath, const QString& i_strLeaveName) const;
    CIdxTreeEntry* findEntry(const QString& i_strKeyInTree) const;
public: // instance methods
    SErrResultInfo canAdd(CIdxTreeEntry* i_pTreeEntry, const QString& i_strTargetPath) const;
    SErrResultInfo canAdd(CIdxTreeEntry* i_pTreeEntry, CIdxTreeEntry* i_pTargetBranch) const;
public: // instance methods
    int add(CIdxTreeEntry* i_pTreeEntry, const QString& i_strTargetPath);
    int add(CIdxTreeEntry* i_pTreeEntry, CIdxTreeEntry* i_pTargetBranch = nullptr);
public: // instance methods
    SErrResultInfo canInsert(CIdxTreeEntry* i_pTreeEntry, const QString& i_strTargetPath, int i_idxInTargetBranch, int i_idxInTree = -1) const;
    SErrResultInfo canInsert(CIdxTreeEntry* i_pTreeEntry, CIdxTreeEntry* i_pTargetBranch, int i_idxInTargetBranch, int i_idxInTree = -1) const;
public: // instance methods
    int insert(CIdxTreeEntry* i_pTreeEntry, const QString& i_strTargetPath, int i_idxInTargetBranch, int i_idxInTree = -1);
    int insert(CIdxTreeEntry* i_pTreeEntry, CIdxTreeEntry* i_pTargetBranch, int i_idxInTargetBranch, int i_idxInTree = -1);
public: // instance methods
    SErrResultInfo canRemove(CIdxTreeEntry* i_pTreeEntry) const;
    SErrResultInfo canRemove(const QString& i_strKeyInTree) const;
public: // instance methods
    void remove(CIdxTreeEntry* i_pTreeEntry);
    void remove(const QString& i_strKeyInTree);
public: // instance methods
    SErrResultInfo canMove(const QString& i_strSourcePath, const QString& i_strTargetPath, int i_idxInTargetBranch = -1) const;
    SErrResultInfo canMove(CIdxTreeEntry* i_pTreeEntry, const QString& i_strTargetPath, int i_idxInTargetBranch = -1) const;
    SErrResultInfo canMove(CIdxTreeEntry* i_pTreeEntry, CIdxTreeEntry* i_pTargetBranch, int i_idxInTargetBranch = -1) const;
public: // instance methods
    int move(const QString& i_strSourcePath, const QString& i_strTargetPath, int i_idxInTargetBranch = -1);
    int move(CIdxTreeEntry* i_pTreeEntry, const QString& i_strTargetPath, int i_idxInTargetBranch = -1);
    int move(CIdxTreeEntry* i_pTreeEntry, CIdxTreeEntry* i_pTargetBranch, int i_idxInTargetBranch = -1);
public: // instance methods
    SErrResultInfo canCopy(const QString& i_strSourcePath, const QString& i_strTargetPath, int i_idxInTargetBranch = -1, int i_idxInTree = -1) const;
    SErrResultInfo canCopy(CIdxTreeEntry* i_pTreeEntry, const QString& i_strTargetPath, int i_idxInTargetBranch = -1, int i_idxInTree = -1) const;
    SErrResultInfo canCopy(CIdxTreeEntry* i_pTreeEntry, CIdxTreeEntry* i_pTargetBranch, int i_idxInTargetBranch = -1, int i_idxInTree = -1) const;
public: // instance methods
    int copy(const QString& i_strSourcePath, const QString& i_strTargetPath, int i_idxInTargetBranch = -1, int i_idxInTree = -1);
    int copy(CIdxTreeEntry* i_pTreeEntry, const QString& i_strTargetPath, int i_idxInTargetBranch = -1, int i_idxInTree = -1);
    int copy(CIdxTreeEntry* i_pTreeEntry, CIdxTreeEntry* i_pTargetBranch, int i_idxInTargetBranch = -1, int i_idxInTree = -1);
public: // instance methods
    SErrResultInfo canRename(const QString& i_strSourcePath, const QString& i_strNameNew) const;
    SErrResultInfo canRename(CIdxTreeEntry* i_pTreeEntry, const QString& i_strNameNew) const;
public: // instance methods
    void rename(const QString& i_strSourcePath, const QString& i_strNameNew);
    void rename(CIdxTreeEntry* i_pTreeEntry, const QString& i_strNameNew);
public: // instance methods
    SErrResultInfo canAddShortcut(const QString& i_strUniqueName) const;
    void addShortcut(CIdxTreeEntry* i_pTreeEntry, const QString& i_strUniqueName);
    SErrResultInfo removeShortcut(const QString& i_strUniqueName);
protected: // instance methods
    void updateKeyInTree(CIdxTreeEntry* i_pTreeEntry);
protected: // overrridables
    virtual void cloneTreeEntry(const CIdxTreeEntry* i_pTreeEntryOther);
    virtual void clear(CIdxTreeEntry* i_pBranch);
public: // instance methods for testing
    QMap<QString, CIdxTreeEntry*>& treeEntriesMap();
    QVector<CIdxTreeEntry*>& treeEntriesVec();
    QMap<int, int>& freeIdxsMap();
public: // iterator methods
    iterator begin(EIteratorTraversalOrder i_traversalOrder = EIteratorTraversalOrder::Index);
    iterator end();
    const_iterator cbegin(EIteratorTraversalOrder i_traversalOrder = EIteratorTraversalOrder::Index) const;
    const_iterator cend() const;
public: // overridable instance methods
    virtual void onTreeEntryChanged(CIdxTreeEntry* i_pTreeEntry);
protected: // instance methods (tracing of signals)
    void emit_treeEntryAboutToBeAdded(
        CIdxTreeEntry::EEntryType i_type, const QString& i_strName,
        const QString& i_strTargetBranchPath, int i_idxInTargetBranch);
    void emit_treeEntryAdded(const QString& i_strKeyInTree);
    void emit_treeEntryChanged(const QString& i_strKeyInTree);
    void emit_treeEntryAboutToBeRemoved(const QString& i_strKeyInTree, int i_idxInTree);
    void emit_treeEntryRemoved();
    void emit_treeEntryAboutToBeMoved(
        const QString& i_strKeyInTree, int i_idxInSourceBranch,
        const QString& i_strTargetBranchPath, int i_idxInTargetBranch);
    void emit_treeEntryMoved();
    void emit_treeEntryAboutToBeRenamed(
        const QString& i_strKeyInTree, const QString& i_strNameOld, const QString& i_strNameNew);
    void emit_treeEntryRenamed();
protected slots:
    void onTrcAdminObjChanged( QObject* i_pTrcAdminObj );
protected: // overridables
    void traceInternalStates(
        CMethodTracer& i_mthTracer,
        EMethodDir i_mthDir = ZS::System::EMethodDir::Undefined,
        const QString& i_strFilter = "",
        ELogDetailLevel i_detailLevel = ELogDetailLevel::Debug) const;
protected: // instance members
    QString m_strNameSpaceOfDerivedClass;
    QString m_strNameOfDerivedClass;
    /*!< String used to seperate the node names with an entries path. */
    QString m_strNodeSeparator;
    /*!< Mutex to protect the instance if concurrently modified by different threads. */
    mutable CRecursiveMutex* m_pMtx = nullptr;
    /*!< Flag to indicate whether entries may be concurrently modified, removed or moved within the tree. */
    EConcurrentAccess m_concurrentAccess = EConcurrentAccess::None;
    /*!< Map with pointers to all tree entries. */
    QMap<QString, CIdxTreeEntry*> m_mappTreeEntries;
    /*!< Vector with pointers to all tree entries. */
    QVector<CIdxTreeEntry*> m_arpTreeEntries;
    /*!< Map with free indices in the vector of entries. */
    QMap<int, int> m_mapFreeIdxs;
    /*!< Map with pointers to tree entry for which a unique name as a shortcut has been added. */
    QMap<QString, CIdxTreeEntry*> m_mappShortcutTreeEntries;
    /*!< Pointer to root entry. */
    CIdxTreeEntry* m_pRoot = nullptr;
    /*!< Trace detail level for method tracing.
         Trace output may not be controlled by trace admin objects
         if the index tree belongs the trace server. */
    EMethodTraceDetailLevel m_eTrcMthFileDetailLevel = EMethodTraceDetailLevel::None;
    /*<! Reference to local trace method file. Used if the Ipc Server belongs to
         the trace server itself and tracing through trace server cannot be used. */
    ZS::System::CTrcMthFile* m_pTrcMthFile = nullptr;
    /*!< Trace admin object to control trace outputs of the class.
         The object will not be created if the index tree's belongs to the trace server. */
    CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CIdxTree

//******************************************************************************
/*! @brief Locker class to lock and unlock the index tree instance.
*/
class CIdxTreeLocker
//******************************************************************************
{
public:
    CIdxTreeLocker(CIdxTree* i_pIdxTree) : m_pIdxTree(i_pIdxTree)
    {
        if (m_pIdxTree != nullptr) {
            m_pIdxTree->lock();
        }
    }
    ~CIdxTreeLocker()
    {
        if (m_pIdxTree != nullptr) {
            m_pIdxTree->unlock();
        }
    }
private:
    CIdxTree* m_pIdxTree = nullptr;
};

} // namespace ZS::System

#endif // #ifndef ZSSys_IdxTree_h
