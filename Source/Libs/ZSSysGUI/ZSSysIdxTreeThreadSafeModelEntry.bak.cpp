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
#include "ZSSys/ZSSysIdxTree.h"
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
CThreadSafeIdxTreeModelEntry::CThreadSafeIdxTreeModelEntry(CIdxTreeEntry* i_pTreeEntry) :
//-----------------------------------------------------------------------------
    CIdxTreeEntry(*i_pTreeEntry)
{
}

//-----------------------------------------------------------------------------
CThreadSafeIdxTreeModelEntry::CThreadSafeIdxTreeModelEntry(
    const CThreadSafeIdxTreeModelEntry& i_other) :
//-----------------------------------------------------------------------------
    CIdxTreeEntry(i_other)
{
}

//-----------------------------------------------------------------------------
CThreadSafeIdxTreeModelEntry::~CThreadSafeIdxTreeModelEntry()
//-----------------------------------------------------------------------------
{
    if (!m_arpTreeEntries.empty()) {
        for (int idxEntry = m_arpTreeEntries.size() - 1; idxEntry >= 0; --idxEntry) {
            CIdxTreeEntry* pTreeEntry = m_arpTreeEntries[idxEntry];
            try {
                delete pTreeEntry; // calls "removeChild" as reentry
            }
            catch(...) {
            }
            pTreeEntry = nullptr;
        }
    }

    // As "removeChild" has been called as reentry for the deleted children
    // the map and vector must already be empty.
    if (!m_mappTreeEntries.empty() || !m_arpTreeEntries.empty()) {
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
CIdxTreeEntry* CThreadSafeIdxTreeModelEntry::getIdxTreeEntry() const
//-----------------------------------------------------------------------------
{
    CIdxTreeLocker idxTreeLocker(m_pIdxTree);
    return m_pIdxTree->findEntry(m_strKeyInTree);
}

/*=============================================================================
public: // overridables of base class CIdxTreeEntry
=============================================================================*/

//-----------------------------------------------------------------------------
/*! Creates a clone of the entry.

    @note Cloning a branch does not copy the childs of the branch but creates an empty branch.
*/
CIdxTreeEntry* CThreadSafeIdxTreeModelEntry::clone() const
//-----------------------------------------------------------------------------
{
    QMutexLocker mtxLocker(m_pMtx);
    return new CThreadSafeIdxTreeModelEntry(*this);
}

/*=============================================================================
public: // instance methods
=============================================================================*/

//-----------------------------------------------------------------------------
void CThreadSafeIdxTreeModelEntry::setIsSelected( bool i_bIsSelected )
//-----------------------------------------------------------------------------
{
    m_bIsSelected = i_bIsSelected;
}

//-----------------------------------------------------------------------------
void CThreadSafeIdxTreeModelEntry::setIsExpanded( bool i_bIsExpanded )
//-----------------------------------------------------------------------------
{
    m_bIsExpanded = i_bIsExpanded;
}
