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

#ifndef ZSSysGUI_ThreadSafeIdxTreeModelEntry_h
#define ZSSysGUI_ThreadSafeIdxTreeModelEntry_h

#include "ZSSysGUI/ZSSysGUIDllMain.h"
#include "ZSSysGUI/ZSSysIdxTreeModel.h"

namespace ZS::System
{
class CIdxTreeEntry;
}

namespace ZS::System::GUI
{
//******************************************************************************
class ZSSYSGUIDLL_API CThreadSafeIdxTreeModelEntry : public CIdxTree
/* The index of the child entries (returned by methods as "at", "indexOf"
 * operator [], ..) depend on the selected sort order.
*******************************************************************************/
{
    friend class CThreadSafeIdxTreeModel;
public: // class methods
    static QString NameSpace() { return "ZS::System::GUI"; }
    static QString ClassName() { return "CThreadSafeIdxTreeModelEntry"; }
public: // ctors and dtor
    CThreadSafeIdxTreeModelEntry(CIdxTreeEntry* i_pTreeEntry);
    virtual ~CThreadSafeIdxTreeModelEntry();
public: // instance methods
    CIdxTreeEntry* getIdxTreeEntry();
public: // overridable instance methods
    /*! Virtual method which must be reimplemented by derived classes to
        create an instance of the derived class. */
    virtual CIdxTreeEntry* clone() const override;
public: // instance methods
    bool isRoot() const;
    bool isBranch() const;
    bool isLeave() const;
    QString entryTypeSymbol() const;
    QString entryType2Str(int i_alias = ZS::System::EEnumEntryAliasStrName) const;
public: // instance methods
    void setKeyInTree( const QString& i_strNewKeyInTree );
    QString keyInTree() const;
    int indexInTree() const;
    QString name() const;
    QString path() const;
public: // instance methods
    CThreadSafeIdxTreeModelEntry* parentBranch() const { return m_pParentBranch; }
    QString keyInParentBranch() const;
    int indexInParentBranch() const { return m_idxInParentBranch; }
public: // instance methods (applying filter)
    int indexInParentBranchsChildListWithSameEntryTypes() const;
public: // instance methods
    void setIsSelected(bool i_bIsSelected);
    bool isSelected() const { return m_bIsSelected; }
public: // instance methods
    void setParentBranch(CThreadSafeIdxTreeModelEntry* i_pParent) { m_pParentBranch = i_pParent; }
    void setIndexInParentBranch(int i_idx) { m_idxInParentBranch = i_idx; }
public: // operators
    CThreadSafeIdxTreeModelEntry* operator [] (int i_idx) { return m_arpTreeEntries[i_idx]; }
    const CThreadSafeIdxTreeModelEntry* operator [] (int i_idx) const { return m_arpTreeEntries[i_idx]; }
public: // instance methods
    bool empty() const { return m_arpTreeEntries.empty(); }
    int count() const { return m_arpTreeEntries.size(); }
    int length() const { return m_arpTreeEntries.size(); }
    int size() const { return m_arpTreeEntries.size(); }
    CThreadSafeIdxTreeModelEntry* at( int i_idx ) const { return m_arpTreeEntries.at(i_idx); }
public: // instance methods
    int indexOf(CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry) const;
    int indexOf(const QString& i_strKeyInParentBranch) const;
    int indexOf(const QString& i_strEntryType, const QString& i_strName) const;
public: // instance methods (applying filter)
    int indexOfChildInListWithSameEntryTypes(const CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry) const;
public: // instance methods
    CThreadSafeIdxTreeModelEntry* findBranch(const QString& i_strName) const;
    CThreadSafeIdxTreeModelEntry* findLeave(const QString& i_strName) const;
    CThreadSafeIdxTreeModelEntry* findEntry(const QString& i_strKeyInParentBranch) const;
    CThreadSafeIdxTreeModelEntry* findEntry(const QString& i_strEntryTypeSymbol, const QString& i_strName) const;
public: // instance methods
    int addChild(CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry);
    int insertChild(int i_iIdx, CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry);
    void moveChild(int i_iIdx, CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry);
    void removeChild(CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry);
    void removeChild(const QString& i_strKeyInParentBranch);
    void clearWithoutDelete();
protected: // instance methods
    void onChildRenamed(CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry, const QString& i_strNamePrev);
public: // instance methods
    void setIsExpanded(bool i_bIsExpanded);
    bool isExpanded() const { return m_bIsExpanded; }
protected: // instance methods (index tree entry properties)
    CIdxTree* m_pIdxTree = nullptr;
    CIdxTreeEntry::EEntryType m_entryType = CIdxTreeEntry::EEntryType::Undefined;
    QString m_strKeyInTree;
    int m_idxInTree = -1;
protected: // instance methods (model entry properties)
    CThreadSafeIdxTreeModelEntry* m_pParentBranch = nullptr;
    /*!< Index of this entry in this parent branch's vector
         of child entries ("local branch index"). */
    int m_idxInParentBranch = -1;
    bool m_bIsSelected = false;
protected: // instance members
    /*!< Key is KeyInParentBranch: <EntryTypeSymbol>:<Name>
         (e.g. "B:A0::B2::C3", "L:A0::B2::o1") */
    QMap<QString, CThreadSafeIdxTreeModelEntry*> m_mappModelTreeEntries;
    QVector<CThreadSafeIdxTreeModelEntry*> m_arpTreeEntries;
    bool m_bIsExpanded = false;

}; // class CThreadSafeIdxTreeModelEntry

} // namespace ZS::System::GUI

#endif // #ifndef ZSSysGUI_ThreadSafeIdxTreeModelEntry_h
