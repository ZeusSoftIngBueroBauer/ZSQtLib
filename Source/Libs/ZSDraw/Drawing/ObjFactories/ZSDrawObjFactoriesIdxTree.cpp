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

#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoriesIdxTree.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysMutex.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::System;
using namespace ZS::Draw;


/*******************************************************************************
class CObjFactoriesIdxTree : public ZS::System::CIdxTree
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CObjFactoriesIdxTree::CObjFactoriesIdxTree(const QString& i_strName) :
//------------------------------------------------------------------------------
    CIdxTree(
        /* strIdxTreeName   */ i_strName,
        /* pRootTreeEntry   */ nullptr,
        /* strNodeSeparator */ "::",
        /* concurrentAccess */ EConcurrentAccess::None,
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
CObjFactoriesIdxTree::CObjFactoriesIdxTree(const CObjFactoriesIdxTree& i_other) :
//------------------------------------------------------------------------------
    CIdxTree(i_other)
{
}

//------------------------------------------------------------------------------
CObjFactoriesIdxTree::~CObjFactoriesIdxTree()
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
CIdxTree* CObjFactoriesIdxTree::clone(bool i_bIncludeChilds) const
//------------------------------------------------------------------------------
{
    CMutexLocker mtxLocker(m_pMtx);

    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "IncludeChilds: " + bool2Str(i_bIncludeChilds);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iFilterLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "clone",
        /* strMthInArgs */ strMthInArgs );

    CObjFactoriesIdxTree* pIdxTree = nullptr;
    if (i_bIncludeChilds) {
        pIdxTree = new CObjFactoriesIdxTree(*this);
    }
    else {
        pIdxTree = new CObjFactoriesIdxTree(objectName());
    }
    return pIdxTree;
}

//------------------------------------------------------------------------------
CIdxTreeEntry* CObjFactoriesIdxTree::createBranch(const QString& i_strName) const
//------------------------------------------------------------------------------
{
    throw CException(__FILE__, __LINE__, EResultInvalidMethodCall);
    return nullptr;
}

//------------------------------------------------------------------------------
CIdxTreeEntry* CObjFactoriesIdxTree::createLeave(const QString& i_strName) const
//------------------------------------------------------------------------------
{
    throw CException(__FILE__, __LINE__, EResultInvalidMethodCall);
    return nullptr;
}
