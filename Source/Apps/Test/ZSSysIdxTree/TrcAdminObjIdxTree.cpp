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

#include "TrcAdminObjIdxTree.h"

#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysMutex.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::Apps::Test::IdxTree;
using namespace ZS::System;


/*******************************************************************************
class CTestTrcAdminObj : public CIdxTreeEntry
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CTestTrcAdminObj::CTestTrcAdminObj(const QString& i_strTreeEntryName) :
//------------------------------------------------------------------------------
    CIdxTreeLeaveEntry(i_strTreeEntryName)
{
}

//------------------------------------------------------------------------------
CTestTrcAdminObj::~CTestTrcAdminObj()
//------------------------------------------------------------------------------
{
}

/*==============================================================================
public: // must overridables of base class CIdxTreeEntry
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTreeEntry* CTestTrcAdminObj::clone() const
//------------------------------------------------------------------------------
{
    CTestTrcAdminObj* pTrcAdminObj = new CTestTrcAdminObj(m_strName);
    pTrcAdminObj->assign(*this);
    return pTrcAdminObj;
}

//------------------------------------------------------------------------------
void CTestTrcAdminObj::assign(const CIdxTreeEntry& i_other)
//------------------------------------------------------------------------------
{
    const CTestTrcAdminObj& other = dynamic_cast<const CTestTrcAdminObj&>(i_other);
    m_strName = other.m_strName;
}

/*******************************************************************************
class CTrcAdminObjIdxTree : public ZS::System::CIdxTree
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CTrcAdminObjIdxTree::CTrcAdminObjIdxTree(const QString& i_strName) :
//------------------------------------------------------------------------------
    CIdxTree(
        /* strIdxTreeName   */ i_strName,
        /* pRootTreeEntry   */ nullptr,
        /* strNodeSeparator */ "::",
        /* concurrentAccess */ EConcurrentAccess::RemovingAndMovingEntries,
        /* pObjParent       */ nullptr,
        /* strNameSpace     */ NameSpace(),
        /* strClassName     */ ClassName())
{
    CMethodTracer mthTracer(
        /* pTrcMthFile        */ m_pTrcMthFile,
        /* eTrcDetailLevel    */ m_eTrcMthFileDetailLevel,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strNameSpace       */ NameSpace(),
        /* strClassName       */ ClassName(),
        /* strObjName         */ objectName(),
        /* strMethod          */ "ctor",
        /* strMethodInArgs    */ "" );
}

//------------------------------------------------------------------------------
CTrcAdminObjIdxTree::~CTrcAdminObjIdxTree()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pTrcMthFile        */ m_pTrcMthFile,
        /* eTrcDetailLevel    */ m_eTrcMthFileDetailLevel,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strNameSpace       */ NameSpace(),
        /* strClassName       */ ClassName(),
        /* strObjName         */ objectName(),
        /* strMethod          */ "dtor",
        /* strMethodInArgs    */ "" );
}

/*==============================================================================
public: // overridables of base class CIdxTree
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTree* CTrcAdminObjIdxTree::clone(const QString& i_strObjName, bool i_bIncludeChilds) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ObjName: " + i_strObjName + ", IncludeChilds: " + bool2Str(i_bIncludeChilds);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iFilterLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "clone",
        /* strMthInArgs */ strMthInArgs );

    CMutexLocker mtxLocker(m_pMtx);
    const QString strObjName = i_strObjName.isEmpty() ? objectName() : i_strObjName;
    CTrcAdminObjIdxTree* pIdxTree = new CTrcAdminObjIdxTree(strObjName);
    if (i_bIncludeChilds && (m_pRoot != nullptr)) {
        for (const CIdxTreeEntry* pTreeEntryOther : m_pRoot->childs()) {
            pIdxTree->cloneTreeEntry(pTreeEntryOther);
        }
    }
    return pIdxTree;
}

//------------------------------------------------------------------------------
CIdxTreeEntry* CTrcAdminObjIdxTree::createBranch(const QString& i_strName) const
//------------------------------------------------------------------------------
{
    QString strAddTrcInfo;
    if (m_eTrcMthFileDetailLevel >= EMethodTraceDetailLevel::ArgsNormal) {
        strAddTrcInfo = "Name: " + i_strName;
    }
    CMethodTracer mthTracer(
        /* pTrcMthFile     */ m_pTrcMthFile,
        /* eTrcDetailLevel */ m_eTrcMthFileDetailLevel,
        /* iFilterLevel    */ EMethodTraceDetailLevel::EnterLeave,
        /* strNameSpace    */ "ZS::Apps::Test::IdxTree",
        /* strClassName    */ "CTrcAdmObjIdxTree",
        /* strObjName      */ objectName(),
        /* strMethod       */ "createBranch",
        /* strMthInArgs    */ strAddTrcInfo );

    CIdxTreeEntry* pBranch = new CIdxTreeBranchEntry(i_strName);
    if (m_eTrcMthFileDetailLevel >= EMethodTraceDetailLevel::ArgsNormal) {
        mthTracer.setMethodReturn(pBranch == nullptr ? "null" : pBranch->name());
    }
    return pBranch;
}

//------------------------------------------------------------------------------
CIdxTreeEntry* CTrcAdminObjIdxTree::createLeave(const QString& i_strName) const
//------------------------------------------------------------------------------
{
    QString strAddTrcInfo;
    if (m_eTrcMthFileDetailLevel >= EMethodTraceDetailLevel::ArgsNormal) {
        strAddTrcInfo = "Name: " + i_strName;
    }
    CMethodTracer mthTracer(
        /* pTrcMthFile     */ m_pTrcMthFile,
        /* eTrcDetailLevel */ m_eTrcMthFileDetailLevel,
        /* iFilterLevel    */ EMethodTraceDetailLevel::EnterLeave,
        /* strNameSpace    */ "ZS::Apps::Test::IdxTree",
        /* strClassName    */ "CTrcAdmObjIdxTree",
        /* strObjName      */ objectName(),
        /* strMethod       */ "createLeave",
        /* strMthInArgs    */ strAddTrcInfo );

    CTestTrcAdminObj* pTrcAdminObj = new CTestTrcAdminObj(i_strName);
    if (m_eTrcMthFileDetailLevel >= EMethodTraceDetailLevel::ArgsNormal) {
        mthTracer.setMethodReturn(pTrcAdminObj == nullptr ? "null" : pTrcAdminObj->name());
    }
    return pTrcAdminObj;
}
