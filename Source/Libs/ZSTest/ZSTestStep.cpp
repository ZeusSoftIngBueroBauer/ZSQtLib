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

#include "ZSTest/ZSTestStep.h"
#include "ZSTest/ZSTest.h"
#include "ZSTest/ZSTestStepGroup.h"
#include "ZSTest/ZSTestStepRoot.h"
#include "ZSTest/ZSTestStepIdxTree.h"

#include "ZSSys/ZSSysErrResult.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysMath.h"
#include "ZSSys/ZSSysTime.h"

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::Test;


/*******************************************************************************
class CTestStep : public CAbstractTestStepIdxTreeEntry
*******************************************************************************/

int CTestStep::s_iInstCount = 0;

//------------------------------------------------------------------------------
/*! @brief Returns the number of test step instances.
*/
int CTestStep::testStepCount()
//------------------------------------------------------------------------------
{
    return s_iInstCount;
}

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Creates a test step.

    The entry will be added to the index tree of the passed test instance.

    When the "doTestStep" method of the test step is called by the test the
    test method of the test step must be called. For this the "doTestStep" method
    emits the "doTestStep" signal wherupon the passed slot function is called.
    The slot function must belong to the test instance.
    The signature of the slot function must be:

    @code
    void doTestStep<xyz>(ZS::Test::CTestStep*)
    @endcode

    The slot function may be passed as follows:

    @code
    SLOT(doTestStep<xyz>(ZS::Test::CTestStep*))
    @endcode

    @param i_pTest [in] Reference to test instance the entry belongs to (must not be nullptr).
    @param i_strName [in] Name of the entry.
    @param i_strOperation [in] Should describe the operation which will be tested (e.g. "x + y").
    @param i_pTSGrpParent [in] Parent test group or nullptr. If nullptr is passed the tests root
                               entry will be used as the parent.
    @param i_szDoTestStepSlotFct [in] Slot function which will be called if the test instance calls "doTestStep".

*/
CTestStep::CTestStep(
    CTest* i_pTest,
    const QString& i_strName,
    const QString& i_strOperation,
    CTestStepGroup* i_pTSGrpParent,
    const char* i_szDoTestStepSlotFct) :
//------------------------------------------------------------------------------
    CAbstractTestStepIdxTreeEntry(
        i_pTest, CIdxTreeEntry::EEntryType::Leave, i_strName, i_pTSGrpParent),
    m_strOperation(i_strOperation),
    m_strDoTestStepSlotFct(i_szDoTestStepSlotFct)
{
    ++s_iInstCount;

    if (!QObject::connect(
            this, SIGNAL(doTestStep(ZS::Test::CTestStep*)),
            i_pTest, i_szDoTestStepSlotFct)) {
        throw ZS::System::CException(__FILE__, __LINE__, EResultSignalSlotConnectionFailed);
    }
}

//------------------------------------------------------------------------------
/*! @brief Destroys the test step instance.
*/
CTestStep::~CTestStep()
//------------------------------------------------------------------------------
{
}

/*==============================================================================
public: // overridables of base class CidxTreeEntry
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTreeEntry* CTestStep::clone() const
//------------------------------------------------------------------------------
{
    CTestStep* pStep = new CTestStep(m_pTest, m_strName, m_strOperation, nullptr, "");
    pStep->assign(*this);
    return pStep;
}

//------------------------------------------------------------------------------
void CTestStep::assign(const CIdxTreeEntry& i_other)
//------------------------------------------------------------------------------
{
    const CTestStep& other = dynamic_cast<const CTestStep&>(i_other);
    m_strName = other.m_strName;
    m_pTest = other.m_pTest;
    m_enabled = other.m_enabled;
    m_strToolTip = other.m_strToolTip;
    m_testResult = other.m_testResult;
    m_arDataRows = other.m_arDataRows;
    m_strOperation = other.m_strOperation;
    m_strDescription = other.m_strDescription;
    m_hshConfigValues = other.m_hshConfigValues;
    m_strInstruction = other.m_strInstruction;
    m_strlstExpectedValues = other.m_strlstExpectedValues;
    m_strlstResultValues = other.m_strlstResultValues;
    m_fTimeTestStart_s = other.m_fTimeTestStart_s;
    m_fTimeTestEnd_s = other.m_fTimeTestEnd_s;
    m_bBreakpoint = other.m_bBreakpoint;
    m_breakpointEnabled = other.m_breakpointEnabled;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Sets the operation of the test step.

    The operation should describe the method which will be tested.

    The string applied may be used by a test step slot method to retrieve further
    information like class name, instance name, method to be called and so on.

    By evaluating the content of the operation string a slot method might be reused
    by several test steps.

    A possible operation string could be:

    @code
    NameSpace::ClassName::InstName.method(args)
    @endcode

    @param i_strOperation [in] Operation of the test step.
*/
void CTestStep::setOperation( const QString& i_strOperation )
//------------------------------------------------------------------------------
{
    if (m_strOperation != i_strOperation) {
        m_strOperation = i_strOperation;
        emit_changed();
    }
}

//------------------------------------------------------------------------------
/*! @brief Sets the description of the test step.

    The description should describe what will be tested.

    E.g. "Returns after timeout".

    By evaluating the content of the description string a slot method might
    be reused by several test steps.

    @param i_strDescription [in] Description of the test step.
*/
void CTestStep::setDescription( const QString& i_strDescription )
//------------------------------------------------------------------------------
{
    if (m_strDescription != i_strDescription) {
        m_strDescription = i_strDescription;
        emit_changed();
    }
}

//------------------------------------------------------------------------------
/*! @brief Return the config value for the given key.

    @param i_strKey [in] Key for which the config value should be returned.

    @return Config value of the given key. If no value was set for the key an
            invalid QVariant value is returned.
*/
QStringList CTestStep::getConfigValueKeys() const
//------------------------------------------------------------------------------
{
    return m_hshConfigValues.keys();
}

//------------------------------------------------------------------------------
/*! @brief Checks whether a config value with the given key exists.

    @param i_strKey [in] Key to be checked.

    @return true, if the config value exists, false otherwise.
*/
bool CTestStep::hasConfigValue( const QString& i_strKey ) const
//------------------------------------------------------------------------------
{
    return m_hshConfigValues.contains(i_strKey);
}

//------------------------------------------------------------------------------
/*! @brief Return the config value for the given key.

    @param i_strKey [in] Key for which the config value should be returned.

    @return Config value of the given key. If no value was set for the key an
            invalid QVariant value is returned.
*/
QVariant CTestStep::getConfigValue( const QString& i_strKey ) const
//------------------------------------------------------------------------------
{
    return m_hshConfigValues.value(i_strKey, QVariant());
}

//------------------------------------------------------------------------------
/*! @brief Sets a config value of the test step.

    Config values may be used to configure a slot method of the test step so
    that the slot method might be reused by several slot methods.

    @param i_strKey [in] Key for which the config value should be set.
    @param i_val [in] Config value.
*/
void CTestStep::setConfigValue( const QString& i_strKey, const QVariant& i_val )
//------------------------------------------------------------------------------
{
    m_hshConfigValues[i_strKey] = i_val;
    emit_changed();
}

//------------------------------------------------------------------------------
/*! @brief Removes a config value from the test step.

    @param i_strKey [in] Key for which the config value should be removed.
*/
void CTestStep::removeConfigValue( const QString& i_strKey )
//------------------------------------------------------------------------------
{
    if (m_hshConfigValues.contains(i_strKey)) {
        m_hshConfigValues.remove(i_strKey);
        emit_changed();
    }
}

//------------------------------------------------------------------------------
/*! @brief Sets the instruction of the test step.

    The instruction should describe what has to be done to execute the test step.

    E.g. "Start the trace client.\n"
         "Is the client connected?"

    @param i_strInstruction [in] Instruction of the test step.
*/
void CTestStep::setInstruction( const QString& i_strInstruction )
//------------------------------------------------------------------------------
{
    if (m_strInstruction != i_strInstruction) {
        m_strInstruction = i_strInstruction;
        emit_changed();
    }
}

//------------------------------------------------------------------------------
/*! Sets the expected result values of the test step.

    @param i_strlstExpectedValues [in]
        List with strings defining the expected result values of the test step.
        The list will be compared with the result values.
*/
void CTestStep::setExpectedValues( const QStringList& i_strlstExpectedValues )
//------------------------------------------------------------------------------
{
    //if (m_strlstExpectedValues != i_strlstExpectedValues) {
        m_strlstExpectedValues = i_strlstExpectedValues;
        emit_changed();
    //}
}

//------------------------------------------------------------------------------
/*! Sets the expected result value of the test step.

    Provided for convenience. Converted to String List invoking "setExpectedValues".

    @param i_strlstExpectedValue [in]
        String defining the expected result value of the test step.
        The string will be compared with the result value.
*/
void CTestStep::setExpectedValue( const QString& i_strExpectedValue )
//------------------------------------------------------------------------------
{
    QStringList strlstExpectedValues;
    if (!i_strExpectedValue.isEmpty()) {
        strlstExpectedValues << i_strExpectedValue;
    }
    setExpectedValues(strlstExpectedValues);
}

//------------------------------------------------------------------------------
/*! Sets the actual result values of the test step and finishes the test step.

    The test result is evaluated and the signal "testStepFinished" is emitted.

    @param i_strlstResultValues [in]
        List with strings defining the actual result values of the test step.
        The list will be compared with the expected values.
        If equal the test result is Passed, otherwise Failed.
*/
void CTestStep::setResultValues( const QStringList& i_strlstResultValues )
//------------------------------------------------------------------------------
{
    m_strlstResultValues = i_strlstResultValues;
    CEnumTestResult result = detectTestResult(m_strlstExpectedValues, m_strlstResultValues);
    // Not necessary here to inform the index tree that the content of the entry
    // has been changed. Thats been done by "setTestResult".
    setTestResult(result);
}

//------------------------------------------------------------------------------
/*! Sets the actual result value of the test step and finished the test step.

    The test result is evaluated and the signal "testStepFinished" is emitted.

    Provided for convenience. Converted to String List invoking "setResultValues".

    @param i_strResultValue [in]
        String defining the actual result value of the test step.
        The value will be compared with the expected value.
        If equal the test result is Passed, otherwise Failed.
*/
void CTestStep::setResultValue( const QString& i_strResultValue )
//------------------------------------------------------------------------------
{
    QStringList strlstResultValues;
    if (!i_strResultValue.isEmpty()) {
        strlstResultValues << i_strResultValue;
    }
    setResultValues(strlstResultValues);
}

/*==============================================================================
public: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! Compares the given result values with the expected values returning the
    result of the comparison.

    @param i_strlstExpectedValues [in]
        List with strings defining the expected result values of the test step.
        The list will be compared with the result values.
    @param i_strlstResultValues [in]
        List with strings defining the actual result values of the test step.
        The list will be compared with the expected values.
        If equal the test result is Passed, otherwise Failed.
    @return Passed if the result values are equal to the expected values, otherwise false.
*/
CEnumTestResult CTestStep::detectTestResult(
    const QStringList& i_strlstExpectedValues,
    const QStringList& i_strlstResultValues )
//------------------------------------------------------------------------------
{
    CEnumTestResult result = ETestResult::TestPassed;
    if (i_strlstExpectedValues.size() != i_strlstResultValues.size()) {
        result = ETestResult::TestFailed;
    }
    else {
        for (int idxVal = 0; idxVal < i_strlstExpectedValues.size(); idxVal++) {
            if (i_strlstExpectedValues[idxVal] != i_strlstResultValues[idxVal]) {
                result = ETestResult::TestFailed;
                break;
            }
        }
    }
    return result;
}

//------------------------------------------------------------------------------
/*! Compares the given result value with the expected value returning the
    result of the comparison.

    Provided for convenience. Converted to String List invoking "detectTestResult"
    with string list as argument.

    @param i_strResultValue [in]
        String defining the actual result value of the test step.
        The value will be compared with the expected value.
        If equal the test result is Passed, otherwise Failed.
    @return Passed if the result values are equal to the expected values, otherwise false.
*/
CEnumTestResult CTestStep::detectTestResult(
    const QString& i_strExpectedValue,
    const QString& i_strResultValue )
//------------------------------------------------------------------------------
{
    QStringList strlstExpectedValues;
    QStringList strlstResultValues;
    if (!i_strExpectedValue.isEmpty()) {
        strlstExpectedValues << i_strExpectedValue;
    }
    if (!i_strResultValue.isEmpty()) {
        strlstResultValues << i_strResultValue;
    }
    return detectTestResult(strlstExpectedValues, strlstResultValues);
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! Returns true if the test step is finished and the result values has been set.

    @return true if the test step has been finished, false otherwise.
*/
bool CTestStep::isFinished() const
//------------------------------------------------------------------------------
{
    return (m_testResult != ETestResult::Undefined);
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! Sets a breakpoint for the test step and informs the tree that the content of the
    entry has been changed and got to be updated.
*/
void CTestStep::setBreakpoint()
//------------------------------------------------------------------------------
{
    if (!m_bBreakpoint) {
        m_bBreakpoint = true;
        emit_changed();
    }
}

//------------------------------------------------------------------------------
/*! Removes the breakpoint for the test step and informs the tree that the content of the
    entry has been changed and got to be updated.
*/
void CTestStep::removeBreakpoint()
//------------------------------------------------------------------------------
{
    if (m_bBreakpoint) {
        m_bBreakpoint = false;
        emit_changed();
    }
}

//------------------------------------------------------------------------------
/*! Enables or disables the breakpoint and informs the tree that the content of the
    entry has been changed and got to be updated.

    /param i_enabled [in] Flag to enable or disable the breakpoint.
*/
void CTestStep::setBreakpointEnabled( EEnabled i_enabled )
//------------------------------------------------------------------------------
{
    if (m_breakpointEnabled != i_enabled) {
        m_breakpointEnabled = i_enabled;
        emit_changed();
    }
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! Resets the test step to default values by clearing the result values and
    invalidating the start and end time of the test.
    The tree will be informed that the content of the entry has been changed
    and got to be updated.
*/
void CTestStep::reset()
//------------------------------------------------------------------------------
{
    m_strlstResultValues.clear();
    m_testResult = ETestResult::Undefined;
    m_fTimeTestStart_s = 0.0;
    m_fTimeTestEnd_s = 0.0;
    emit_changed();
}

//------------------------------------------------------------------------------
/*! Sets the test result of the test step and informs the tree that the content
    of the entry has been changed and got to be updated.

    If the test result has been changed and the entry has a parent group the parent
    group will also be informed that the test result has been changed.

    @param i_testResult [in]
*/
void CTestStep::setTestResult( const CEnumTestResult& i_testResult )
//------------------------------------------------------------------------------
{
    m_fTimeTestEnd_s = ZS::System::Time::getProcTimeInSec();
    CEnumTestResult testResultPrev = m_testResult;
    m_testResult = i_testResult;

    // The end time has been changed even if the result is the same.
    emit_changed();

    // Inform parent groups only if the test result of the
    // test step has really been changed.
    if (testResultPrev != i_testResult) {
        CTestStepGroup* pParentGroup = getParentGroup();
        if (pParentGroup != nullptr) {
            pParentGroup->onTestStepResultChanged(this, m_testResult);
        }
        else {
            CTestStepRoot* pRootEntry = dynamic_cast<CTestStepRoot*>(m_pTest->getTestStepIdxTree()->root());
            if (pRootEntry != nullptr) {
                pRootEntry->onTestStepResultChanged(this, m_testResult);
            }
        }
    }
    emit testStepFinished(this);
}

/*==============================================================================
public: // must overridables of base class CAbstractTestStepIdxTreeEntry
==============================================================================*/

//------------------------------------------------------------------------------
/*! Returns the duration of the test step in seconds.

    @return Duration in seconds.
*/
double CTestStep::getTestDurationInSec() const
//------------------------------------------------------------------------------
{
    return m_fTimeTestEnd_s - m_fTimeTestStart_s;
}

/*==============================================================================
public: // overridables
==============================================================================*/

//------------------------------------------------------------------------------
/*! Executes the test step by emitting the doTestStep signal.

    The slot function passed to the ctor of the test step is connected to this signal.
*/
void CTestStep::doTestStep()
//------------------------------------------------------------------------------
{
    m_fTimeTestStart_s = ZS::System::Time::getProcTimeInSec();
    m_fTimeTestEnd_s = -1.0;
    emit_changed();
    emit doTestStep(this);
}
