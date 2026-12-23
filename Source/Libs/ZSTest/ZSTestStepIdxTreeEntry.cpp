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

#include "ZSTest/ZSTestStepIdxTreeEntry.h"
#include "ZSTest/ZSTest.h"
#include "ZSTest/ZSTestStepIdxTree.h"
#include "ZSTest/ZSTestStepGroup.h"
#include "ZSTest/ZSTestStepRoot.h"

#include "ZSSys/ZSSysErrResult.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysMath.h"

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::Test;


/*******************************************************************************
class CAbstractTestStepIdxTreeEntry : public QObject, public ZS::System::CIdxTreeEntry
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! Constructs an index tree entry.

    The entry will be added to the index tree of the passed test instance.

    @param i_pTest [in] Reference to test the entry belongs to (must not be nullptr).
    @param i_entryType [in] Tree entry type.
    @param i_strName [in] Name of the entry.
    @param i_pTSGrpParent [in] Parent test group or nullptr, if the entry does not have a parent.
*/
CAbstractTestStepIdxTreeEntry::CAbstractTestStepIdxTreeEntry(
    CTest* i_pTest,
    CIdxTreeEntry::EEntryType i_entryType,
    const QString& i_strName,
    CTestStepGroup* i_pTSGrpParent ) :
//------------------------------------------------------------------------------
    QObject(),
    CIdxTreeEntry(i_entryType, i_strName),
    m_pTest(i_pTest)
{
    //m_pIdxTree = i_pTest->getTestStepIdxTree();

    // The root entry will neither be added to the list nor to the map of tree entries.
    if (m_entryType != CIdxTreeEntry::EEntryType::Root) {
        m_pTest->getTestStepIdxTree()->add(this, i_pTSGrpParent);
    }
}

//------------------------------------------------------------------------------
/*! @brief

    @note The copy constructor does not add the entry to the index tree of the test.
*/
CAbstractTestStepIdxTreeEntry::CAbstractTestStepIdxTreeEntry(
    const CAbstractTestStepIdxTreeEntry& i_other) :
//------------------------------------------------------------------------------
    QObject(),
    CIdxTreeEntry(i_other),
    m_pTest(i_other.m_pTest)
{
}

//------------------------------------------------------------------------------
CAbstractTestStepIdxTreeEntry::~CAbstractTestStepIdxTreeEntry()
//------------------------------------------------------------------------------
{
    // The root entry will neither be added to the list nor to the map of tree entries.
    if (m_entryType != CIdxTreeEntry::EEntryType::Root) {
        m_pIdxTree->remove(this);
    }
}

/*==============================================================================
public: // must overridables of base class CAbstractTestStepIdxTreeEntry
==============================================================================*/

//------------------------------------------------------------------------------
bool CAbstractTestStepIdxTreeEntry::isGroup() const
//------------------------------------------------------------------------------
{
    return (m_entryType == CIdxTreeEntry::EEntryType::Branch);
}

//------------------------------------------------------------------------------
CTestStepGroup* CAbstractTestStepIdxTreeEntry::getParentGroup() const
//------------------------------------------------------------------------------
{
    return dynamic_cast<CTestStepGroup*>(parentBranch());
}

/*==============================================================================
public: // overridables
==============================================================================*/

//------------------------------------------------------------------------------
/*! Enables or disables the entry and informs the tree that the content of the
    entry has been changed and got to be updated.

    /param i_enabled [in] Flag to enable or disable the test step.
*/
void CAbstractTestStepIdxTreeEntry::setEnabled( EEnabled i_enabled )
//------------------------------------------------------------------------------
{
    if (m_enabled != i_enabled) {
        m_enabled = i_enabled;
        emit_changed();
    }
}

//------------------------------------------------------------------------------
/*! Sets the tool tip of the entry and informs the tree that the content of the
    entry has been changed and got to be updated.

    @param i_strToolTip [in]
*/
void CAbstractTestStepIdxTreeEntry::setToolTip( const QString& i_strToolTip )
//------------------------------------------------------------------------------
{
    if (m_strToolTip != i_strToolTip) {
        m_strToolTip = i_strToolTip;
        emit_changed();
    }
}

//------------------------------------------------------------------------------
/*! Sets the test result of the entry and informs the tree that the content
    of the entry has been changed and got to be updated.

    @param i_testResult [in]
*/
void CAbstractTestStepIdxTreeEntry::setTestResult(const CEnumTestResult& i_result)
//------------------------------------------------------------------------------
{
    if (m_testResult != i_result) {
        m_testResult = i_result;
        emit_changed();
    }
}

/*==============================================================================
public: // overridables
==============================================================================*/

//------------------------------------------------------------------------------
void CAbstractTestStepIdxTreeEntry::addDataRow(const QHash<QString, QVariant>& i_dataRow)
//------------------------------------------------------------------------------
{
    m_arDataRows.append(i_dataRow);
}

//------------------------------------------------------------------------------
void CAbstractTestStepIdxTreeEntry::addDataRow(QHash<QString, QVariant>&& i_dataRow)
//------------------------------------------------------------------------------
{
    m_arDataRows.append(std::move(i_dataRow));
}

//------------------------------------------------------------------------------
QHash<QString, QVariant> CAbstractTestStepIdxTreeEntry::getDataRow(int i_idxRow) const
//------------------------------------------------------------------------------
{
    return m_arDataRows[i_idxRow];
}

//------------------------------------------------------------------------------
QHash<QString, QVariant> CAbstractTestStepIdxTreeEntry::takeDataRow(int i_idxRow)
//------------------------------------------------------------------------------
{
    QHash<QString, QVariant> dataRow = m_arDataRows[i_idxRow];
    m_arDataRows.removeAt(i_idxRow);
    return dataRow;
}

//------------------------------------------------------------------------------
void CAbstractTestStepIdxTreeEntry::removeDataRow(int i_idxRow)
//------------------------------------------------------------------------------
{
    m_arDataRows.removeAt(i_idxRow);
}

/*==============================================================================
public: // overridables
==============================================================================*/

//------------------------------------------------------------------------------
QString CAbstractTestStepIdxTreeEntry::testDuration2StrInBestUnit() const
//------------------------------------------------------------------------------
{
    QString strDuration;
    double fDuration_s = getTestDurationInSec();

    if (fabs(fDuration_s) <= 1.0e-6) {
        strDuration = QString::number(1.0e9 * fDuration_s, 'f', 3) + " ns";
    }
    else if (fabs(fDuration_s) <= 1.0e-3) {
        strDuration = QString::number(1.0e6 * fDuration_s, 'f', 3) + " " + Math::c_chSymbolMicro + "s";
    }
    else if (fabs(fDuration_s) <= 1.0) {
        strDuration = QString::number(1.0e3 * fDuration_s, 'f', 3) + " ms";
    }
    else if (fabs(fDuration_s) <= 1.0e3) {
        strDuration = QString::number(fDuration_s, 'f', 3) + " s";
    }
    else {
        // I don't think that it is necessary to convert it to a time format with
        // hours and minutes (or even using days and years).
        strDuration = QString::number(fDuration_s, 'f', 3) + " s";
    }
    return strDuration;
}

/*==============================================================================
protected: // overridables
==============================================================================*/

//------------------------------------------------------------------------------
void CAbstractTestStepIdxTreeEntry::emit_changed()
//------------------------------------------------------------------------------
{
    emit changed(this);
    if (m_pIdxTree != nullptr) {
        m_pIdxTree->onTreeEntryChanged(this);
    }
}
