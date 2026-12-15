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

#include "ZSSysGUI/ZSSysIdxTreeThreadSafeModelEntry.h"
#include "ZSSys/ZSSysErrLog.h"
#include "ZSSys/ZSSysException.h"

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::System;
using namespace ZS::System::GUI;


/******************************************************************************
class CThreadSafeIdxTreeModelEntry
******************************************************************************/

/*=============================================================================
public: // ctors and dtor
=============================================================================*/

//-----------------------------------------------------------------------------
CThreadSafeIdxTreeModelEntry::CThreadSafeIdxTreeModelEntry( CIdxTreeEntry* i_pTreeEntry ) :
//-----------------------------------------------------------------------------
    m_pIdxTree(i_pTreeEntry->tree()),
    m_strKeyInTree(i_pTreeEntry->keyInTree()),
    m_idxInTree(i_pTreeEntry->indexInTree())
{
    if (i_pTreeEntry->isRoot()) {
        m_entryType = CIdxTreeEntry::EEntryType::Root;
    }
    else if (i_pTreeEntry->isBranch()) {
        m_entryType = CIdxTreeEntry::EEntryType::Branch;
    }
    else if (i_pTreeEntry->isLeave()) {
        m_entryType = CIdxTreeEntry::EEntryType::Leave;
    }
}

//-----------------------------------------------------------------------------
CThreadSafeIdxTreeModelEntry::~CThreadSafeIdxTreeModelEntry()
//-----------------------------------------------------------------------------
{
    if (!m_arpTreeEntries.empty()) {
        for (int idxEntry = m_arpTreeEntries.size() - 1; idxEntry >= 0; --idxEntry) {
            CThreadSafeIdxTreeModelEntry* pModelTreeEntry = m_arpTreeEntries[idxEntry];
            try {
                delete pModelTreeEntry; // calls "remove" as reentry
            }
            catch(...) {
            }
            pModelTreeEntry = nullptr;
        }
    }

    // As "remove" has been called as reentry for the deleted children
    // the map and vector must already be empty.
    if (!m_mappModelTreeEntries.empty() || !m_arpTreeEntries.empty()) {
        if (CErrLog::GetInstance() != nullptr) {
            SErrResultInfo errResultInfo(
                /* errSource */ NameSpace(), ClassName(), keyInTree(), "dtor",
                /* result    */ EResultListNotEmpty,
                /* severity  */ EResultSeverityCritical );
            CErrLog::GetInstance()->addEntry(errResultInfo);
        }
    }

    if (m_pParentBranch != nullptr) {
        m_pParentBranch->removeChild(this);
    }
}

/*=============================================================================
public: // instance methods
=============================================================================*/

//-----------------------------------------------------------------------------
/*! @brief Returns the pointer to the real index tree entry.

    The real index tree entry is accessed through the key in the tree.
    As the index tree might be modified from different threads the
    real index tree entry may already have been deleted before the
    model gets informed by queued signal/slot connections about the
    deletion of tree entries.

    @note Lock the tree as long as you access the index tree entry and don't
          access the tree entry after removing the lock.
*/
CIdxTreeEntry* CThreadSafeIdxTreeModelEntry::getIdxTreeEntry()
//-----------------------------------------------------------------------------
{
    CIdxTreeLocker idxTreeLocker(m_pIdxTree);
    return m_pIdxTree->findEntry(m_strKeyInTree);
}

/*=============================================================================
public: // instance methods
=============================================================================*/

//-----------------------------------------------------------------------------
bool CThreadSafeIdxTreeModelEntry::isRoot() const
//-----------------------------------------------------------------------------
{
    return (m_entryType == CIdxTreeEntry::EEntryType::Root);
}

//-----------------------------------------------------------------------------
bool CThreadSafeIdxTreeModelEntry::isBranch() const
//-----------------------------------------------------------------------------
{
    return (m_entryType == CIdxTreeEntry::EEntryType::Branch);
}

//-----------------------------------------------------------------------------
bool CThreadSafeIdxTreeModelEntry::isLeave() const
//-----------------------------------------------------------------------------
{
    return (m_entryType == CIdxTreeEntry::EEntryType::Leave);
}

//-----------------------------------------------------------------------------
QString CThreadSafeIdxTreeModelEntry::entryTypeSymbol() const
//-----------------------------------------------------------------------------
{
    return CIdxTreeEntry::entryType2Str(m_entryType, EEnumEntryAliasStrSymbol);
}

//-----------------------------------------------------------------------------
QString CThreadSafeIdxTreeModelEntry::entryType2Str( int i_alias ) const
//-----------------------------------------------------------------------------
{
    return CIdxTreeEntry::entryType2Str(m_entryType, i_alias);
}


/*=============================================================================
public: // instance methods
=============================================================================*/

//-----------------------------------------------------------------------------
void CThreadSafeIdxTreeModelEntry::setKeyInTree( const QString& i_strNewKeyInTree )
//-----------------------------------------------------------------------------
{
    QString strNamePrev = name();
    m_strKeyInTree = i_strNewKeyInTree;
    m_pParentBranch->onChildRenamed(this, strNamePrev);
}

//-----------------------------------------------------------------------------
QString CThreadSafeIdxTreeModelEntry::keyInTree() const
//-----------------------------------------------------------------------------
{
    return m_strKeyInTree;
}

//-----------------------------------------------------------------------------
int CThreadSafeIdxTreeModelEntry::indexInTree() const
//-----------------------------------------------------------------------------
{
    return m_idxInTree;
}

//-----------------------------------------------------------------------------
QString CThreadSafeIdxTreeModelEntry::name() const
//-----------------------------------------------------------------------------
{
    QString strName;
    m_pIdxTree->splitPathStr(m_strKeyInTree, nullptr, &strName);
    return strName;
}

//-----------------------------------------------------------------------------
QString CThreadSafeIdxTreeModelEntry::path() const
//-----------------------------------------------------------------------------
{
    QString strPath;
    m_pIdxTree->splitPathStr(m_strKeyInTree, &strPath, nullptr);
    return strPath;
}

//-----------------------------------------------------------------------------
QString CThreadSafeIdxTreeModelEntry::keyInParentBranch() const
//-----------------------------------------------------------------------------
{
    return entryType2Str(EEnumEntryAliasStrSymbol) + ":" + name();
}

////-----------------------------------------------------------------------------
//int CThreadSafeIdxTreeModelEntry::indexInParentBranch() const
////-----------------------------------------------------------------------------
//{
//    CIdxTreeLocker idxTreeLocker(m_pIdxTree);
//    int idx = -1;
//    CIdxTreeEntry* pTreeEntry = m_pIdxTree->findEntry(m_strKeyInTree);
//    if( pTreeEntry != nullptr )
//    {
//        idx = pTreeEntry->indexInParentBranch();
//    }
//    return idx;
//}

////-----------------------------------------------------------------------------
//int CThreadSafeIdxTreeModelEntry::indexInParentBranchsChildListWithSameEntryTypes() const
////-----------------------------------------------------------------------------
//{
//    CIdxTreeLocker idxTreeLocker(m_pIdxTree);
//    int idx = -1;
//    CIdxTreeEntry* pTreeEntry = m_pIdxTree->findEntry(m_strKeyInTree);
//    if( pTreeEntry != nullptr )
//    {
//        idx = pTreeEntry->indexInParentBranchsChildListWithSameEntryTypes();
//    }
//    return idx;
//}

/*=============================================================================
public: // instance methods (applying filter)
=============================================================================*/

//-----------------------------------------------------------------------------
int CThreadSafeIdxTreeModelEntry::indexInParentBranchsChildListWithSameEntryTypes() const
//-----------------------------------------------------------------------------
{
    int idx = -1;

    // To be filtered by entry type
    if( m_pParentBranch != nullptr )
    {
        idx = m_pParentBranch->indexOfChildInListWithSameEntryTypes(this);
    }
    return idx;
}

/*=============================================================================
public: // instance methods
=============================================================================*/

////-----------------------------------------------------------------------------
//QString CThreadSafeIdxTreeModelEntry::getCalculatedKeyInModel() const
////-----------------------------------------------------------------------------
//{
//    CIdxTree* pIdxTree = m_pModel->idxTree();
//
//    QString strEntryType     = entryType2Str(EEnumEntryAliasStrSymbol);
//    QString strNodeSeparator = pIdxTree != nullptr ? pIdxTree->nodeSeparator() : "/";
//    QString strKeyInModel    = strEntryType + ":";
//    QString strParentPath;
//
//    CThreadSafeIdxTreeModelEntry* pParentBranch = modelParentBranch();
//
//    CThreadSafeIdxTreeModelEntry* pRoot = m_pModel != nullptr ? m_pModel->modelRoot() : nullptr;
//
//    if( pParentBranch != nullptr && pParentBranch != pRoot )
//    {
//        strParentPath = pParentBranch->path();
//    }
//    if( !strParentPath.isEmpty() )
//    {
//        strKeyInModel += strParentPath;
//
//        if( !strKeyInModel.endsWith(strNodeSeparator) )
//        {
//            strKeyInModel += strNodeSeparator;
//        }
//    }
//
//    strKeyInModel += name();
//
//    return strKeyInModel;
//
//} // getCalculatedKeyInModel

////-----------------------------------------------------------------------------
//QString CThreadSafeIdxTreeModelEntry::getCalculatedKeyInTree() const
////-----------------------------------------------------------------------------
//{
//    QString strKeyInTree;
//
//    if( m_pTreeEntry != nullptr )
//    {
//        strKeyInTree = m_pTreeEntry->getCalculatedKeyInTree();
//    }
//    return strKeyInTree;
//}

/*=============================================================================
public: // instance methods
=============================================================================*/

//-----------------------------------------------------------------------------
void CThreadSafeIdxTreeModelEntry::setIsSelected( bool i_bIsSelected )
//-----------------------------------------------------------------------------
{
    m_bIsSelected = i_bIsSelected;
}

/*=============================================================================
public: // instance methods
=============================================================================*/

//-----------------------------------------------------------------------------
int CThreadSafeIdxTreeModelEntry::indexOf( CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry ) const
//-----------------------------------------------------------------------------
{
    return m_arpTreeEntries.indexOf(i_pModelTreeEntry);
}

//-----------------------------------------------------------------------------
int CThreadSafeIdxTreeModelEntry::indexOf( const QString& i_strKeyInParentBranch ) const
//-----------------------------------------------------------------------------
{
    CThreadSafeIdxTreeModelEntry* pModelTreeEntry = findEntry(i_strKeyInParentBranch);
    return m_arpTreeEntries.indexOf(pModelTreeEntry);
}

//-----------------------------------------------------------------------------
int CThreadSafeIdxTreeModelEntry::indexOf( const QString& i_strEntryTypeSymbol, const QString& i_strName ) const
//-----------------------------------------------------------------------------
{
    CThreadSafeIdxTreeModelEntry* pModelTreeEntry = findEntry(i_strEntryTypeSymbol, i_strName);
    return m_arpTreeEntries.indexOf(pModelTreeEntry);
}

/*=============================================================================
public: // instance methods (applying filter)
=============================================================================*/

//-----------------------------------------------------------------------------
int CThreadSafeIdxTreeModelEntry::indexOfChildInListWithSameEntryTypes(
    const CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry ) const
//-----------------------------------------------------------------------------
{
    int idxInParentBranch = -1;

    QString strEntryTypeFilter = i_pModelTreeEntry->entryTypeSymbol();

    CThreadSafeIdxTreeModelEntry* pModelTreeEntryTmp;

    for( int idxTmp = 0; idxTmp < m_arpTreeEntries.size(); ++idxTmp )
    {
        pModelTreeEntryTmp = m_arpTreeEntries[idxTmp];

        if( pModelTreeEntryTmp->entryTypeSymbol() == strEntryTypeFilter )
        {
            ++idxInParentBranch;
        }
        if( pModelTreeEntryTmp == i_pModelTreeEntry )
        {
            break;
        }
    }
    return idxInParentBranch;
}

/*=============================================================================
public: // instance methods
=============================================================================*/

//-----------------------------------------------------------------------------
CThreadSafeIdxTreeModelEntry* CThreadSafeIdxTreeModelEntry::findBranch( const QString& i_strName ) const
//-----------------------------------------------------------------------------
{
    QString strEntryType =
        CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInParentBranch = i_strName;
    if (!strKeyInParentBranch.startsWith(strEntryType + ":")) {
        strKeyInParentBranch.insert(0, strEntryType + ":");
    }
    return m_mappModelTreeEntries.value(strKeyInParentBranch, nullptr);
}

//-----------------------------------------------------------------------------
CThreadSafeIdxTreeModelEntry* CThreadSafeIdxTreeModelEntry::findLeave( const QString& i_strName ) const
//-----------------------------------------------------------------------------
{
    QString strEntryType =
        CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Leave, EEnumEntryAliasStrSymbol);
    QString strKeyInParentBranch = i_strName;
    if (!strKeyInParentBranch.startsWith(strEntryType + ":")) {
        strKeyInParentBranch.insert(0, strEntryType + ":");
    }
    return m_mappModelTreeEntries.value(strKeyInParentBranch, nullptr);
}

//-----------------------------------------------------------------------------
CThreadSafeIdxTreeModelEntry* CThreadSafeIdxTreeModelEntry::findEntry( const QString& i_strKeyInParentBranch ) const
//-----------------------------------------------------------------------------
{
    return m_mappModelTreeEntries.value(i_strKeyInParentBranch, nullptr);
}

//-----------------------------------------------------------------------------
CThreadSafeIdxTreeModelEntry* CThreadSafeIdxTreeModelEntry::findEntry(
    const QString& i_strEntryTypeSymbol, const QString& i_strName ) const
//-----------------------------------------------------------------------------
{
    QString strKeyInParentBranch = i_strName;
    if( !strKeyInParentBranch.startsWith(i_strEntryTypeSymbol + ":") ) {
        strKeyInParentBranch.insert(0, i_strEntryTypeSymbol + ":");
    }
    return m_mappModelTreeEntries.value(strKeyInParentBranch, nullptr);
}

/*=============================================================================
public: // instance methods
=============================================================================*/

//-----------------------------------------------------------------------------
int CThreadSafeIdxTreeModelEntry::addChild( CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry )
//-----------------------------------------------------------------------------
{
    QString strKeyInParentBranch = i_pModelTreeEntry->keyInParentBranch();
    if (m_mappModelTreeEntries.contains(strKeyInParentBranch)) {
        throw CException(__FILE__, __LINE__, EResultObjAlreadyInList, strKeyInParentBranch);
    }

    CIdxTreeLocker idxTreeLocker(m_pIdxTree);
    CIdxTreeEntry* pTreeEntry = i_pModelTreeEntry->getIdxTreeEntry();
    int idxInParentBranch = pTreeEntry->indexInParentBranch();
    if (idxInParentBranch < 0 || idxInParentBranch > m_arpTreeEntries.size()) {
        QString strAddErrInfo;
        strAddErrInfo  = "IdxInParentBranch (=" + QString::number(idxInParentBranch) + ") is out of range";
        strAddErrInfo += " [0 .. " + QString::number(m_arpTreeEntries.size()) + "]";
        SErrResultInfo errResultInfo(
            /* errSource  */ NameSpace(), ClassName(), keyInTree(), "add(" + i_pModelTreeEntry->keyInTree() + ")",
            /* result     */ EResultInternalProgramError,
            /* severity   */ EResultSeverityCritical,
            /* strAddInfo */ strAddErrInfo );
        throw CException(__FILE__, __LINE__, errResultInfo);
    }
    m_mappModelTreeEntries.insert(strKeyInParentBranch, i_pModelTreeEntry);

    // If appended at the end ..
    if (idxInParentBranch == m_arpTreeEntries.size()) {
        m_arpTreeEntries.append(i_pModelTreeEntry);
    }
    // If inserted before an existing entry ..
    else {
        m_arpTreeEntries.append(nullptr);
        // Move all following entries one index backwards.
        for (int idxEntry = m_arpTreeEntries.size()-2; idxEntry >= idxInParentBranch; --idxEntry) {
            CThreadSafeIdxTreeModelEntry* pModelTreeEntry = m_arpTreeEntries[idxEntry];
            m_arpTreeEntries[idxEntry+1] = pModelTreeEntry;
            pModelTreeEntry->setIndexInParentBranch(idxEntry+1);
        }
        m_arpTreeEntries[idxInParentBranch] = i_pModelTreeEntry;
    }
    i_pModelTreeEntry->setParentBranch(this);
    i_pModelTreeEntry->setIndexInParentBranch(idxInParentBranch);
    return idxInParentBranch;
}

//-----------------------------------------------------------------------------
int CThreadSafeIdxTreeModelEntry::insertChild( int i_iIdx, CThreadSafeIdxTreeModelEntry* i_pChildTreeEntry )
//-----------------------------------------------------------------------------
{
    int idxInParentBranch = -1;
    QString strEntryType = i_pChildTreeEntry->entryType2Str(EEnumEntryAliasStrSymbol);
    QString strKeyInParentBranch = strEntryType + ":" + i_pChildTreeEntry->name();
    if (i_pChildTreeEntry->parentBranch() != nullptr) {
        QString strAddErrInfo = i_pChildTreeEntry->keyInTree() + " already belongs to "
            + i_pChildTreeEntry->parentBranch()->keyInTree();
        SErrResultInfo errResultInfo = ZS::System::SErrResultInfo(
            NameSpace(), ClassName(), keyInTree(), "insertChild",
            EResultObjAlreadyInList, ZS::System::EResultSeverityCritical, strAddErrInfo);
        throw CException(__FILE__, __LINE__, errResultInfo);
    }
    if (m_mappModelTreeEntries.contains(strKeyInParentBranch)) {
        SErrResultInfo errResultInfo = ZS::System::SErrResultInfo(
            NameSpace(), ClassName(), keyInTree(), "insertChild",
            EResultObjAlreadyInList, ZS::System::EResultSeverityCritical, strKeyInParentBranch);
        throw CException(__FILE__, __LINE__, errResultInfo);
    }
    if (i_iIdx >= 0 && i_iIdx < m_arpTreeEntries.size()) {
        idxInParentBranch = i_iIdx;
        m_arpTreeEntries.insert(idxInParentBranch, i_pChildTreeEntry);
        for (int idxEntry = idxInParentBranch+1; idxEntry < m_arpTreeEntries.size(); ++idxEntry) {
            CThreadSafeIdxTreeModelEntry* pTreeEntry = m_arpTreeEntries[idxEntry];
            pTreeEntry->setIndexInParentBranch(idxEntry);
        }
    }
    else {
        idxInParentBranch = m_arpTreeEntries.size();
        m_arpTreeEntries.append(i_pChildTreeEntry);
    }
    m_mappModelTreeEntries.insert(strKeyInParentBranch, i_pChildTreeEntry);
    i_pChildTreeEntry->setParentBranch(this);
    i_pChildTreeEntry->setIndexInParentBranch(idxInParentBranch);
    return idxInParentBranch;
}

//-----------------------------------------------------------------------------
void CThreadSafeIdxTreeModelEntry::moveChild( int i_iIdx, CThreadSafeIdxTreeModelEntry* i_pChildTreeEntry )
//-----------------------------------------------------------------------------
{
    if (i_pChildTreeEntry->parentBranch() == nullptr) {
        QString strAddErrInfo = i_pChildTreeEntry->keyInTree() + " does not belong to any parent";
        SErrResultInfo errResultInfo = ZS::System::SErrResultInfo(
            NameSpace(), ClassName(), keyInTree(), "moveChild",
            EResultObjAlreadyInList, ZS::System::EResultSeverityCritical, strAddErrInfo);
        throw CException(__FILE__, __LINE__, errResultInfo);
    }
    if (i_iIdx < 0 || i_iIdx > m_arpTreeEntries.size()) {
        QString strAddErrInfo = i_pChildTreeEntry->keyInTree() +
            " index " + QString::number(i_iIdx) + " is out of range";
        SErrResultInfo errResultInfo = ZS::System::SErrResultInfo(
            NameSpace(), ClassName(), keyInTree(), "moveChild",
            EResultObjAlreadyInList, ZS::System::EResultSeverityCritical, strAddErrInfo);
        throw CException(__FILE__, __LINE__, errResultInfo);
    }
    int iIdxPrev = i_pChildTreeEntry->indexInParentBranch();
    int iFirstIdxToBeCorrected = i_iIdx < iIdxPrev ? i_iIdx : iIdxPrev;
    m_arpTreeEntries.remove(iIdxPrev);
    m_arpTreeEntries.insert(i_iIdx, i_pChildTreeEntry);
    for (int idxEntry = iFirstIdxToBeCorrected; idxEntry < m_arpTreeEntries.size(); ++idxEntry) {
        CThreadSafeIdxTreeModelEntry* pTreeEntry = m_arpTreeEntries[idxEntry];
        pTreeEntry->setIndexInParentBranch(idxEntry);
    }
}

//-----------------------------------------------------------------------------
void CThreadSafeIdxTreeModelEntry::removeChild(CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry)
//-----------------------------------------------------------------------------
{
    int idxInParentBranch = i_pModelTreeEntry->indexInParentBranch();
    if (idxInParentBranch < 0 || idxInParentBranch >= m_arpTreeEntries.size()) {
        throw CException(__FILE__, __LINE__, EResultIdxOutOfRange, QString::number(idxInParentBranch));
    }

    QString strKeyInParentBranch = i_pModelTreeEntry->keyInParentBranch();
    if (!m_mappModelTreeEntries.contains(strKeyInParentBranch)) {
        throw CException(__FILE__, __LINE__, EResultObjNotInList, strKeyInParentBranch);
    }

    m_arpTreeEntries.remove(idxInParentBranch);
    m_mappModelTreeEntries.remove(strKeyInParentBranch);

    i_pModelTreeEntry->setParentBranch(nullptr);
    i_pModelTreeEntry->setIndexInParentBranch(-1);

    for (int idxEntry = idxInParentBranch; idxEntry < m_arpTreeEntries.size(); ++idxEntry) {
        CThreadSafeIdxTreeModelEntry* pModelTreeEntry = m_arpTreeEntries[idxEntry];
        pModelTreeEntry->setIndexInParentBranch(idxEntry);
    }
}

//-----------------------------------------------------------------------------
void CThreadSafeIdxTreeModelEntry::removeChild(const QString& i_strKeyInParentBranch)
//-----------------------------------------------------------------------------
{
    CThreadSafeIdxTreeModelEntry* pModelTreeEntry = m_mappModelTreeEntries.value(i_strKeyInParentBranch, nullptr);
    if (pModelTreeEntry == nullptr) {
        throw CException(__FILE__, __LINE__, EResultObjNotInList, i_strKeyInParentBranch);
    }

    int idxInParentBranch = m_arpTreeEntries.indexOf(pModelTreeEntry);
    if (idxInParentBranch < 0 || idxInParentBranch >= m_arpTreeEntries.size()) {
        throw CException(__FILE__, __LINE__, EResultIdxOutOfRange, QString::number(idxInParentBranch));
    }

    m_arpTreeEntries.remove(idxInParentBranch);
    m_mappModelTreeEntries.remove(i_strKeyInParentBranch);

    pModelTreeEntry->setParentBranch(nullptr);
    pModelTreeEntry->setIndexInParentBranch(-1);

    for (int idxEntry = idxInParentBranch; idxEntry < m_arpTreeEntries.size(); ++idxEntry) {
        pModelTreeEntry = m_arpTreeEntries[idxEntry];
        pModelTreeEntry->setIndexInParentBranch(idxEntry);
    }
}

//------------------------------------------------------------------------------
void CThreadSafeIdxTreeModelEntry::clearWithoutDelete()
//------------------------------------------------------------------------------
{
    // Rapid clearing without destructor calls
    if (!m_arpTreeEntries.empty()) {
        for (int idxEntry = 0; idxEntry < m_arpTreeEntries.size(); ++idxEntry) {
            CThreadSafeIdxTreeModelEntry* pModelTreeEntry = m_arpTreeEntries[idxEntry];
            pModelTreeEntry->clearWithoutDelete();
        }
    }
    m_mappModelTreeEntries.clear();
    m_arpTreeEntries.clear();
}

/*==============================================================================
protected: // instance methods
==============================================================================*/

//-----------------------------------------------------------------------------
void CThreadSafeIdxTreeModelEntry::onChildRenamed(
    CThreadSafeIdxTreeModelEntry* i_pModelTreeEntry, const QString& i_strNamePrev )
//-----------------------------------------------------------------------------
{
    int idxInParentBranchPrev = i_pModelTreeEntry->indexInParentBranch();
    if (idxInParentBranchPrev < 0 || idxInParentBranchPrev >= m_arpTreeEntries.size()) {
        throw CException(__FILE__, __LINE__, EResultIdxOutOfRange, QString::number(idxInParentBranchPrev));
    }

    QString strKeyInParentBranchPrev = i_pModelTreeEntry->entryType2Str(EEnumEntryAliasStrSymbol) + ":" + i_strNamePrev;;
    QString strKeyInParentBranchNew = i_pModelTreeEntry->keyInParentBranch();

    if (strKeyInParentBranchNew != strKeyInParentBranchPrev) {
        if (!m_mappModelTreeEntries.contains(strKeyInParentBranchPrev)) {
            throw CException(__FILE__, __LINE__, EResultObjAlreadyInList, strKeyInParentBranchNew);
        }
        if (m_mappModelTreeEntries.contains(strKeyInParentBranchNew)) {
            throw CException(__FILE__, __LINE__, EResultObjAlreadyInList, strKeyInParentBranchNew);
        }
        m_mappModelTreeEntries.remove(strKeyInParentBranchPrev);
        m_mappModelTreeEntries.insert(strKeyInParentBranchNew, i_pModelTreeEntry);
    }
}

/*=============================================================================
public: // instance methods
=============================================================================*/

//-----------------------------------------------------------------------------
void CThreadSafeIdxTreeModelEntry::setIsExpanded( bool i_bIsExpanded )
//-----------------------------------------------------------------------------
{
    m_bIsExpanded = i_bIsExpanded;
}
