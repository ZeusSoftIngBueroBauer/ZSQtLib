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

#include "ZSTest/ZSTestStepRoot.h"

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::Test;


/*******************************************************************************
class CTestStepRoot : public CTestStepGroup
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! Constructs the root entry of the test step index tree.

    The entry will be added to the index tree of the passed test instance.

    @param i_pTest [in] Reference to test the entry belongs to (must not be nullptr).
    @param i_strName [in] Name of the entry.
*/
CTestStepRoot::CTestStepRoot(CTest* i_pTest, const QString& i_strName) :
//------------------------------------------------------------------------------
    CAbstractTestStepIdxTreeEntry(
        i_pTest, CIdxTreeEntry::EEntryType::Root, i_strName, nullptr)
{
}

//------------------------------------------------------------------------------
CTestStepRoot::~CTestStepRoot()
//------------------------------------------------------------------------------
{
}

/*==============================================================================
public: // overridables of base class CidxTreeEntry
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTreeEntry* CTestStepRoot::clone() const
//------------------------------------------------------------------------------
{
    CTestStepRoot* pRoot = new CTestStepRoot(m_pTest, m_strName);
    pRoot->assign(*this);
    return pRoot;
}

//------------------------------------------------------------------------------
void CTestStepRoot::assign(const CIdxTreeEntry& i_other)
//------------------------------------------------------------------------------
{
    const CTestStepRoot& other = dynamic_cast<const CTestStepRoot&>(i_other);
    m_strName = other.m_strName;
    m_pTest = other.m_pTest;
    m_enabled = other.m_enabled;
    m_strToolTip = other.m_strToolTip;
    m_testResult = other.m_testResult;
    m_arDataRows = other.m_arDataRows;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTestStepRoot::onTestStepResultChanged(
    CAbstractTestStepIdxTreeEntry* i_pTreeEntry,
    const CEnumTestResult& i_testResult )
//------------------------------------------------------------------------------
{
    // Don't invoke "i_pTreeEntry->getTestResult" here as that would recursively
    // go through all child of the tree entry to calculate the resulting test result
    // if "i_pTreeEntry" is a group.

    // Determine the resulting test result for the group entry.
    CEnumTestResult testResult = i_testResult == ETestResult::TestFailed ? i_testResult : m_testResult;
    // If the passed test result is Passed or Undefined, the result of all children
    // must be queried to get the groups resulting test result.
    if (testResult != ETestResult::TestFailed) {
        testResult = getTestResult();
    }
    if (m_testResult != testResult) {
        m_testResult = testResult;
        emit_changed();
    }
}

/*==============================================================================
public: // must overridables of base class CAbstractTestStepIdxTreeEntry
==============================================================================*/

//------------------------------------------------------------------------------
CEnumTestResult CTestStepRoot::getTestResult() const
//------------------------------------------------------------------------------
{
    CEnumTestResult testResult =
        m_arpTreeEntries.isEmpty() ? ETestResult::TestPassed : ETestResult::Undefined;
    for (const CIdxTreeEntry* pIdxTreeEntry : m_arpTreeEntries) {
        testResult = ETestResult::TestPassed;
        const CAbstractTestStepIdxTreeEntry* pTestStepEntry =
            dynamic_cast<const CAbstractTestStepIdxTreeEntry*>(pIdxTreeEntry);
        if (pTestStepEntry != nullptr) {
            CEnumTestResult testResultTmp = pTestStepEntry->getTestResult();
            if (testResultTmp == ETestResult::TestFailed) {
                testResult = ETestResult::TestFailed;
                break;
            }
            else if (testResultTmp == ETestResult::Undefined) {
                testResult = ETestResult::Undefined;
            }
        }
    }
    return testResult;
}

//------------------------------------------------------------------------------
/*! Returns the overall sum of the test duration in seconds for this group by
    recursively summing up the test duration of all children.

    @return Test duration of the group in seconds.
*/
double CTestStepRoot::getTestDurationInSec() const
//------------------------------------------------------------------------------
{
    double fDuration_s = 0.0;
    for (const CIdxTreeEntry* pIdxTreeEntry : m_arpTreeEntries) {
        const CAbstractTestStepIdxTreeEntry* pTestStepEntry =
            dynamic_cast<const CAbstractTestStepIdxTreeEntry*>(pIdxTreeEntry);
        if (pTestStepEntry != nullptr) {
            fDuration_s += pTestStepEntry->getTestDurationInSec();
        }
    }
    return fDuration_s;
}
