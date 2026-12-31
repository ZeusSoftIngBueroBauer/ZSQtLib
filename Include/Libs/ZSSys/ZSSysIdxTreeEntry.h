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

#ifndef ZSSys_IdxTreeEntry_h
#define ZSSys_IdxTreeEntry_h

#include "ZSSys/ZSSysDllMain.h"
#include "ZSSys/ZSSysCommon.h"
#include "ZSSys/ZSSysErrResult.h"

#include <QtCore/qmap.h>
#include <QtCore/qvector.h>

class QRecursiveMutex;

namespace ZS::System
{
class CIdxTree;

//******************************************************************************
/*! @brief Base class for all entries in the index tree.

    This base class is used for both branch as well as leave entries.
    A flag indicates whether an entry may have children and is a branch.
    A leave may not have childrens.
    The root entry may not have a parent but children.

    A branch entry keeps its child branches and leaves in the order in which they
    are inserted. Models implemented to indicate the content of the index tree
    must provide features to sort the child entries. Sorting may be e.g.
    - unsorted (in the original order they have been added to the branch)
    - logically (child branches before child leaves both sorted alphabetically)
    - alphabetically (child branches and child leaves in mixed order).
    Please note that a branch may have two childs with the same name but with
    different entry types (one must be a branch and the other one must be leave).
*/
class ZSSYSDLL_API CIdxTreeEntry
//******************************************************************************
{
friend class CIdxTree;
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::System"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CIdxTreeEntry"; }
public: // type definitions and constants
    enum class EEntryType
    {
        Root    = 0,    /*! The root entry may have childrens but does not have a parent. */
        Branch  = 1,    /*! Branches may have childrens. */
        Leave   = 2,    /*! Leaves may not have childrens. */
        Count,
        Undefined
    };
    static QString entryType2Str(EEntryType i_entryType, int i_alias = EEnumEntryAliasStrName);
    static EEntryType str2EntryType(const QString& i_strEntryType, int i_alias = EEnumEntryAliasStrUndefined);
protected: // ctors and dtor
    CIdxTreeEntry(EEntryType i_entryType, const QString& i_strName);
    CIdxTreeEntry(const CIdxTreeEntry& i_other) = delete;
public:
    virtual ~CIdxTreeEntry();
public: // operators
    CIdxTreeEntry& operator=(const CIdxTreeEntry& i_other) = delete;
public: // must overridables
    virtual CIdxTreeEntry* clone() const = 0;
    virtual void assign(const CIdxTreeEntry& i_other) = 0;
protected: // instance methods (for ctors and dtor)
    void setTree(CIdxTree* i_pIdxTree);
    void clearWithoutDelete();
protected: // instance methods (for dtor)
    void clear();
public: // instance methods (debugging and tracing)
    QString toString(const QString& i_strFilter = "Keys|Idxs") const;
public: // instance methods
    EEntryType type() const;
    bool isRoot() const;
    bool isBranch() const;
    bool isLeave() const;
public: // overridable instance methods
    QString entryTypeSymbol() const;
    QString entryType2Str(int i_alias = EEnumEntryAliasStrName) const;
public: // instance methods
    virtual QString name() const;
    virtual QString path() const;
public: // instance methods
    CIdxTree* tree() const;
    QString nodeSeparator() const;
    QString keyInTree() const;
    int indexInTree() const { return m_idxInTree; }
public: // instance methods
    CIdxTreeEntry* parentBranch() const;
    QString parentBranchName() const;
    QString parentBranchPath() const;
    QString parentBranchKeyInTree() const;
    QString keyInParentBranch() const;
    int indexInParentBranch() const;
public: // instance methods
    bool isChildOf(const CIdxTreeEntry* i_pBranch, bool i_bOnlyDirectParent = false) const;
    bool isParentOf(const CIdxTreeEntry* i_pChildTreeEntry, bool i_bOnlyDirectChild = false) const;
public: // instance methods
    QString getCalculatedKeyInTree() const;
public: // instance methods
    bool isAboutToBeDestroyed() const;
public: // operators (for branch entries)
    CIdxTreeEntry* operator [] (int i_idx);
    const CIdxTreeEntry* operator [] (int i_idx) const;
public: // instance methods (for branch entries)
    bool empty() const;
    int count() const;
    int length() const;
    int size() const;
    const QVector<CIdxTreeEntry*>& childs() const;
    CIdxTreeEntry* at(int i_idx) const;
    CIdxTreeEntry* first() const;
    CIdxTreeEntry* last() const;
    QVector<CIdxTreeEntry*> getChildsSortedByName(Qt::SortOrder i_sortOrder = Qt::AscendingOrder) const;
    int indexOfChildSortedByName(const CIdxTreeEntry* i_pChildTreeEntry, Qt::SortOrder i_sortOrder = Qt::AscendingOrder) const;
    QVector<CIdxTreeEntry*> getChildsSortedByKey(Qt::SortOrder i_sortOrder = Qt::AscendingOrder) const;
    int indexOfChildSortedByKey(const CIdxTreeEntry* i_pChildTreeEntry, Qt::SortOrder i_sortOrder = Qt::AscendingOrder) const;
public: // instance methods (for branch entries)
    int indexOf(const CIdxTreeEntry* i_pChildTreeEntry) const;
    int indexOf(const QString& i_strKeyInParentBranch) const;
    int indexOf(const QString& i_strEntryTypeSymbol, const QString& i_strName) const;
public: // instance methods
    CIdxTreeEntry* findBranch(const QString& i_strName) const;
    CIdxTreeEntry* findLeave(const QString& i_strName) const;
    CIdxTreeEntry* findEntry(const QString& i_strKeyInParentBranch) const;
    CIdxTreeEntry* findEntry(const QString& i_strEntryTypeSymbol, const QString& i_strName) const;
public: // overridables (for branch entries)
    virtual int addChild(CIdxTreeEntry* i_pChildTreeEntry);
    virtual int insertChild(int i_iIdx, CIdxTreeEntry* i_pChildTreeEntry);
    virtual void moveChild(int i_iIdx, CIdxTreeEntry* i_pChildTreeEntry);
    virtual void removeChild(CIdxTreeEntry* i_pChildTreeEntry);
    virtual void renameChild(CIdxTreeEntry* i_pChildTreeEntry, const QString& i_strNameNew);
protected: // overridables (access only by CIdxTree)
    virtual void setName(const QString& i_strName);
    virtual void setKeyInTree(const QString& i_strKey);
    virtual void setIndexInTree(int i_idx);
protected: // instance methods
    void onChildRenamed(CIdxTreeEntry* i_pTreeEntry, const QString& i_strNamePrev);
protected: // overridables
    void setParentBranch(CIdxTreeEntry* i_pParent);
    void setKeyInParentBranch(const QString& i_strKey);
    void setIndexInParentBranch(int i_idx);
public: // instance methods
    void addShortcut(const QString& i_strUniqueName);
    void removeShortcut(const QString& i_strUniqueName);
    QStringList shortcuts() const { return m_strlstShortcuts; }
protected: // instance members
    /*!< Reference to index tree. */
    CIdxTree* m_pIdxTree = nullptr;
    /*!< The type may be either Root, Branch or Leave.
         Leave entries may not have children.
         A root entry may not have a parent. */
    EEntryType m_entryType = EEntryType::Undefined;
    /*!< Unique key in the index tree:
         composed of "<EntryTypeSymbol>:<ParentPath>/<Name>"
         (e.g. "L:ZS::Data::CDataTable::Customers"). */
    QString m_strKeyInTree;
    /*!< Name of node. */
    QString m_strName;
    /*!< Index of this entry in the tree's vector of entries
         ("global tree index or object Id"). */
    int m_idxInTree = -1;
    /*!< Reference to the parent branch. */
    CIdxTreeEntry* m_pParentBranch = nullptr;
    /*!< Unique key of the entry in the parent branch composed of
         "<EntryTypeSymbol>:<Name>" (e.g. "L:Customers"). */
    QString m_strKeyInParentBranch;
    /*!< Index of this entry in this parent branch's vector
         of child entries ("local branch index"). */
    int m_idxInParentBranch = -1;
    /*!< True if the destructor is active. */
    bool m_bIsAboutToBeDestroyed = false;
    /*!< Vector with all child entries of the branch. */
    QVector<CIdxTreeEntry*> m_arpTreeEntries;
    /*!< Map with all child entries of the branch sorted by the keys in ascending order.
         Key is: "<EntryTypeSymbol>:<Name>" (e.g. "L:Customers").
         @note QMap automatically sorts the entries by their keys. */
    QMap<QString, CIdxTreeEntry*> m_mappTreeEntriesKeysInAscendingOrder;
    /*!< Vector with all child entries of the branch sorted by their keys in descending order.
         This vector is only filled if needed and the result is cached. Invalidated (cleared)
         if entries are added, removed or renamed. */
    mutable QVector<CIdxTreeEntry*> m_arpTreeEntriesKeysInDescendingOrder;
    /*!< Vector with all child entries of the branch sorted by their names in ascending order.
         This vector is only filled if needed and the result is cached. Invalidated (cleared)
         if entries are added, removed or renamed. */
    mutable QVector<CIdxTreeEntry*> m_arpTreeEntriesNamesInAscendingOrder;
    /*!< Vector with all child entries of the branch sorted by their names in descending order.
         This vector is only filled if needed and the result is cached. Invalidated (cleared)
         if entries are added, removed or renamed. */
    mutable QVector<CIdxTreeEntry*> m_arpTreeEntriesNamesInDescendingOrder;
    /*!< For faster or easier access to the index tree entry
         unique names can be addes as shortcuts to the index tree.
         The shortcuts are stored in the tree entry so that they
         can be fastly removed (without scanning the whole shortcut map)
         from the index tree together with the tree entry. */
    QStringList m_strlstShortcuts;
    /*!< Mutex to protect the instance if several threads may access it
         (may be nullptr if not used).
         @note  If you want to protect the index tree entry via
                this mutex you must derive your own class for the tree entry and create the
                mutex in the constructor of the derived class. */
    QRecursiveMutex* m_pMtx = nullptr;

}; // class CIdxTreeEntry

//******************************************************************************
class ZSSYSDLL_API CIdxTreeRootEntry : public CIdxTreeEntry
//******************************************************************************
{
public: // ctors and dtor
    CIdxTreeRootEntry(const QString& i_strName);
    virtual ~CIdxTreeRootEntry();
public: // overridable instance methods
    CIdxTreeEntry* clone() const override;
    void assign(const CIdxTreeEntry& i_other) override;
};

//******************************************************************************
class ZSSYSDLL_API CIdxTreeBranchEntry : public CIdxTreeEntry
//******************************************************************************
{
public: // ctors and dtor
    CIdxTreeBranchEntry(const QString& i_strName);
    virtual ~CIdxTreeBranchEntry();
public: // overridable instance methods
    CIdxTreeEntry* clone() const override;
    void assign(const CIdxTreeEntry& i_other) override;
};

//******************************************************************************
class ZSSYSDLL_API CIdxTreeLeaveEntry : public CIdxTreeEntry
//******************************************************************************
{
public: // ctors and dtor
    CIdxTreeLeaveEntry(const QString& i_strName);
    virtual ~CIdxTreeLeaveEntry();
public: // overridable instance methods
    CIdxTreeEntry* clone() const override;
    void assign(const CIdxTreeEntry& i_other) override;
};

} // namespace ZS::System

#endif // #ifndef ZSSys_IdxTreeEntry_h
