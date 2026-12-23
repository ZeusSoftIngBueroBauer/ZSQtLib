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

#include "ZSTest/ZSTestStepIdxTree.h"
#include "ZSTest/ZSTestStep.h"
#include "ZSTest/ZSTestStepGroup.h"
#include "ZSTest/ZSTestStepRoot.h"
#include "ZSTest/ZSTest.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysErrLog.h"
#include "ZSSys/ZSSysErrResult.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysMutex.h"

#include <QtCore/qcoreapplication.h>
#include <QtCore/qmutex.h>
#include <QtCore/qdir.h>
#include <QtCore/qfile.h>
#include <QtCore/qfileinfo.h>
#include <QtCore/qsettings.h>
#include <QtCore/qxmlstream.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::Test;


/*******************************************************************************
class CTestStepIdxTree : public ZS::System::CIdxTree
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CTestStepIdxTree::CTestStepIdxTree(
    CTest* i_pTest, const QString& i_strName, EConcurrentAccess i_concurrentAccess) :
//------------------------------------------------------------------------------
    CIdxTree(
        /* strIdxTreeName   */ "TestSteps-" + i_pTest->objectName(),
        /* pRootTreeEntry   */ new CTestStepRoot(i_pTest, i_pTest->objectName()),
        /* strNodeSeparator */ "\\",
        /* concurrentAccess */ i_concurrentAccess,
        /* pObjParent       */ nullptr,
        /* strNameSpace     */ NameSpace(),
        /* strClassName     */ ClassName()),
    m_pTest(i_pTest)
{
    setObjectName(i_strName.isEmpty() ? "TestSteps-" + i_pTest->objectName() : i_strName);

    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iFilterLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "ctor",
        /* strMthArgs   */ "");
}

//------------------------------------------------------------------------------
CTestStepIdxTree::CTestStepIdxTree(const CTestStepIdxTree& i_other) :
//------------------------------------------------------------------------------
    CIdxTree(i_other),
    m_pTest(i_other.m_pTest)
{
}

//------------------------------------------------------------------------------
CTestStepIdxTree::~CTestStepIdxTree()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iFilterLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "dtor",
        /* strMthArgs   */ "");
}

/*==============================================================================
public: // overridables of base class CIdxTree
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTree* CTestStepIdxTree::clone(bool i_bIncludeChilds) const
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

    CTestStepIdxTree* pIdxTree = nullptr;
    if (i_bIncludeChilds) {
        pIdxTree = new CTestStepIdxTree(*this);
    }
    else {
        pIdxTree = new CTestStepIdxTree(m_pTest, objectName());
    }
    return pIdxTree;
}

//------------------------------------------------------------------------------
CIdxTreeEntry* CTestStepIdxTree::createBranch(const QString& i_strName) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_strName;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iFilterLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createBranch",
        /* strMthInArgs */ strMthInArgs );
    return new CTestStepGroup(m_pTest, i_strName);
}

//------------------------------------------------------------------------------
CIdxTreeEntry* CTestStepIdxTree::createLeave(const QString& i_strName) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_strName;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iFilterLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createLeave",
        /* strMthInArgs */ strMthInArgs );
    return new CTestStep(m_pTest, i_strName, "", nullptr, "");
}

/*==============================================================================
public: // instance methods find test step groups
==============================================================================*/

//------------------------------------------------------------------------------
CTestStepGroup* CTestStepIdxTree::findTestStepGroup(
    const QString& i_strParentPath,
    const QString& i_strGroupName )
//------------------------------------------------------------------------------
{
    return dynamic_cast<CTestStepGroup*>(findBranch(i_strParentPath, i_strGroupName));
}

//------------------------------------------------------------------------------
CTestStepGroup* CTestStepIdxTree::findTestStepGroup(
    CTestStepGroup* i_pTestGroupParent,
    const QString&  i_strGroupName )
//------------------------------------------------------------------------------
{
    QString strParentPath;
    if (i_pTestGroupParent != nullptr && !i_pTestGroupParent->isRoot()) {
        strParentPath = i_pTestGroupParent->path();
    }
    return findTestStepGroup(strParentPath, i_strGroupName);
}

/*==============================================================================
public: // instance methods to find test steps
==============================================================================*/

//------------------------------------------------------------------------------
CTestStep* CTestStepIdxTree::findTestStep(
    const QString& i_strName,
    const QString& i_strParentPath )
//------------------------------------------------------------------------------
{
    return dynamic_cast<CTestStep*>(findLeave(i_strParentPath, i_strName));
}

//------------------------------------------------------------------------------
CTestStep* CTestStepIdxTree::findTestStep(
    CTestStepGroup* i_pTestGroupParent,
    const QString&  i_strName )
//------------------------------------------------------------------------------
{
    QString strParentPath;
    if (i_pTestGroupParent != nullptr) {
        strParentPath = i_pTestGroupParent->path();
    }
    return findTestStep(i_strName, strParentPath);
}

/*==============================================================================
public: // overridables
==============================================================================*/

//------------------------------------------------------------------------------
/*! Recursively resets the test results of all test step groups and test steps.
*/
void CTestStepIdxTree::reset()
//------------------------------------------------------------------------------
{
    reset(m_pRoot);
}

/*==============================================================================
protected: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! Helper method to recursively reset the test results of all test step groups
    and test steps below the specified node.

    @param i_pTreeEntry Tree entry to be reset together with all its children.
*/
void CTestStepIdxTree::reset( CIdxTreeEntry* i_pTreeEntry )
//------------------------------------------------------------------------------
{
    QMutexLocker mtxLocker(m_pMtx);
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TreeEntry {" + QString(i_pTreeEntry == nullptr ? "null" : i_pTreeEntry->keyInTree()) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iFilterLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "reset",
        /* strMthInArgs */ strMthInArgs );

    // The list of objects must be protected as adding and removing
    // objects might be called from within different thread contexts.
    // But this is a protected method called by the public reset method
    // and the mutex has already been locked.
    for (int idxEntry = 0; idxEntry < i_pTreeEntry->count(); ++idxEntry) {
        CIdxTreeEntry* pTreeEntry = i_pTreeEntry->at(idxEntry);
        if (pTreeEntry != nullptr) {
            if (pTreeEntry->isLeave()) {
                CTestStep* pTestStep = dynamic_cast<CTestStep*>(pTreeEntry);
                pTestStep->reset();
            }
            else {
                reset(pTreeEntry);
            }
        }
    }
    CTestStepGroup* pTestStepGroup = dynamic_cast<CTestStepGroup*>(i_pTreeEntry);
    if (pTestStepGroup != nullptr) {
        pTestStepGroup->setTestResult(ETestResult::Undefined);
    }
}

/*==============================================================================
public: // overridables
==============================================================================*/

//------------------------------------------------------------------------------
/*! Saves the settings of the test steps and test step groups in an XML file.

    The attributes (enabled, breakpoints) will be save so that they can be
    recalled on restarting the test.

    Please note that only the settings for those index tree entries may be recalled
    which again will be found on recalling the test tree.

    @param i_strAbsFilePath [in] Absolute path name of the test steps file.
*/
SErrResultInfo CTestStepIdxTree::save( const QString& i_strAbsFilePath ) const
//------------------------------------------------------------------------------
{
    QMutexLocker mtxLocker(m_pMtx);
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "AbsFilePath: " + i_strAbsFilePath;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iFilterLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "save",
        /* strMthInArgs */ strMthInArgs );

    QString strMth = "save";
    SErrResultInfo errResultInfo(NameSpace(), ClassName(), objectName(), strMth);
    QFile file;
    if (i_strAbsFilePath.isEmpty()) {
        errResultInfo.setSeverity(EResultSeverityError);
        errResultInfo.setResult(EResultInvalidFileName);
    }
    else {
        QFileInfo fileInfo(i_strAbsFilePath);
        QDir dir = fileInfo.absoluteDir();
        if (!dir.exists()) {
            dir.mkpath(dir.absolutePath());
        }
        file.setFileName(i_strAbsFilePath);
        if (!file.open(QIODevice::WriteOnly)) {
            errResultInfo.setSeverity(EResultSeverityError);
            errResultInfo.setResult(EResultFileOpenForWrite);
            errResultInfo.setAddErrInfoDscr(i_strAbsFilePath);
        }
    }
    if (!errResultInfo.isErrorResult()) {
        QByteArray byteArrSchema;
        QXmlStreamWriter xmlStreamWriter(&byteArrSchema);
        xmlStreamWriter.setAutoFormatting(true);
        xmlStreamWriter.writeStartDocument();
        xmlStreamWriter.writeStartElement("Test");
        xmlStreamWriter.writeAttribute( "Name", m_pRoot->name() );
        save(xmlStreamWriter, m_pRoot);
        xmlStreamWriter.writeEndElement();
        xmlStreamWriter.writeEndDocument();
        if (!errResultInfo.isErrorResult()) {
            file.write(byteArrSchema);
        }
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(errResultInfo);
    }
    return errResultInfo;
}

//------------------------------------------------------------------------------
/*! Recalls the settings of the test steps and test step groups from an XML file.

    The attributes (enabled, breakpoints) will be recalled so that they can be
    reused on restarting the test.

    Please note that only the settings for those index tree entries may be recalled
    which will still be found in the test tree. Test steps and groups which will
    not be found will be ignored.

    @param i_strAbsFilePath [in] Absolute path name of the test steps file.
*/
SErrResultInfo CTestStepIdxTree::recall( const QString& i_strAbsFilePath )
//------------------------------------------------------------------------------
{
    QMutexLocker mtxLocker(m_pMtx);
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "AbsFilePath: " + i_strAbsFilePath;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iFilterLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod       */ "recall",
        /* strMthInArgs    */ strMthInArgs );

    QString strMth = "recall";
    QString strAddErrInfo;
    SErrResultInfo errResultInfo(NameSpace(), ClassName(), objectName(), strMth);

    QFile file;

    if (i_strAbsFilePath.isEmpty()) {
        errResultInfo.setSeverity(EResultSeverityError);
        errResultInfo.setResult(EResultInvalidFileName);
    }
    else {
        file.setFileName(i_strAbsFilePath);
        if (!file.open(QIODevice::ReadOnly)) {
            errResultInfo.setSeverity(EResultSeverityError);
            errResultInfo.setResult(EResultFileOpenForRead);
            errResultInfo.setAddErrInfoDscr(i_strAbsFilePath);
        }
    }

    if (!errResultInfo.isErrorResult()) {
        QXmlStreamReader xmlStreamReader(&file);
        SErrResultInfo errResultInfoTmp = ErrResultInfoSuccess(strMth);
        CTestStepGroup* pTSGrp = dynamic_cast<CTestStepGroup*>(m_pRoot);
        CTestStep* pTestStep = nullptr;
        QString strName;
        QString strVal;
        EEnabled enabled = EEnabled::No;
        bool bVal = false;
        bool bConverted = false;

        QXmlStreamReader::TokenType xmlStreamTokenType = xmlStreamReader.readNext();
        if (xmlStreamTokenType != QXmlStreamReader::StartDocument) {
            xmlStreamReader.raiseError("Invalid XML document");
        }
        xmlStreamTokenType = xmlStreamReader.readNext();
        QString strElemName = xmlStreamReader.name().toString();

        if (xmlStreamTokenType != QXmlStreamReader::StartElement || strElemName != "Test") {
            xmlStreamReader.raiseError("Invalid XML document (missing root node \"Test\")");
        }
        if (!xmlStreamReader.hasError()) {
            while (!xmlStreamReader.atEnd()) {
                xmlStreamTokenType = xmlStreamReader.readNext();
                if (xmlStreamReader.isStartElement() || xmlStreamReader.isEndElement()) {
                    strElemName = xmlStreamReader.name().toString();

                    if (strElemName == "TestStepGroup") {
                        if (xmlStreamTokenType == QXmlStreamReader::StartElement) {
                            strName = xmlStreamReader.attributes().value("Name").toString();
                            if (strName.isEmpty()) {
                                strAddErrInfo = "Attribute \"Name\" for \"" + strElemName + "\" not defined";
                                xmlStreamReader.raiseError(strAddErrInfo);
                            }
                            else {
                                CTestStepGroup* pTSGrpTmp = findTestStepGroup(pTSGrp, strName);
                                if (pTSGrpTmp != nullptr) {
                                    pTSGrp = pTSGrpTmp;
                                    if (xmlStreamReader.attributes().hasAttribute("Enabled")) {
                                        strVal = xmlStreamReader.attributes().value("Enabled").toString();
                                        enabled = CEnumEnabled::toEnumerator(strVal);
                                        if (enabled == EEnabled::Undefined) {
                                            strAddErrInfo = "Attribute \"Enabled\" for " + strElemName + " \"" + pTSGrp->path() + "\" is out of range.";
                                            errResultInfoTmp.setSeverity(EResultSeverityError);
                                            errResultInfoTmp.setResult(EResultValueOutOfRange);
                                            errResultInfoTmp.setAddErrInfoDscr(strAddErrInfo);
                                            if (CErrLog::GetInstance() != nullptr) {
                                                CErrLog::GetInstance()->addEntry(errResultInfoTmp);
                                            }
                                        }
                                        else {
                                            pTSGrp->setEnabled(enabled);
                                        }
                                    }
                                }
                            }
                        }
                        else if (xmlStreamTokenType == QXmlStreamReader::EndElement) {
                            if (pTSGrp != nullptr) {
                                pTSGrp = pTSGrp->getParentGroup();
                            }
                        }
                    } // if (strElemName == "TestStepGroup") {

                    else if (strElemName == "TestStep") {
                        if (xmlStreamTokenType == QXmlStreamReader::StartElement) {
                            strName = xmlStreamReader.attributes().value("Name").toString();
                            if (strName.isEmpty()) {
                                strAddErrInfo = "Attribute \"Name\" for \"" + strElemName + "\" not defined";
                                xmlStreamReader.raiseError(strAddErrInfo);
                            }
                            else {
                                pTestStep = findTestStep(pTSGrp, strName);
                                if (pTestStep != nullptr) {
                                    if (xmlStreamReader.attributes().hasAttribute("Enabled")) {
                                        strVal = xmlStreamReader.attributes().value("Enabled").toString();
                                        enabled = CEnumEnabled::toEnumerator(strVal);
                                        if (enabled == EEnabled::Undefined) {
                                            strAddErrInfo = "Attribute \"Enabled\" for " + strElemName + " \"" + pTestStep->path() + "\" is out of range.";
                                            errResultInfoTmp.setSeverity(EResultSeverityError);
                                            errResultInfoTmp.setResult(EResultValueOutOfRange);
                                            errResultInfoTmp.setAddErrInfoDscr(strAddErrInfo);
                                            if (CErrLog::GetInstance() != nullptr) {
                                                CErrLog::GetInstance()->addEntry(errResultInfoTmp);
                                            }
                                        }
                                        else {
                                            pTestStep->setEnabled(enabled);
                                        }
                                    }
                                    if (xmlStreamReader.attributes().hasAttribute("Breakpoint")) {
                                        strVal = xmlStreamReader.attributes().value("Breakpoint").toString();
                                        bVal = str2Bool(strVal, &bConverted);
                                        if (!bConverted) {
                                            strAddErrInfo = "Attribute \"Breakpoint\" for " + strElemName + " \"" + pTestStep->path() + "\" is out of range.";
                                            errResultInfoTmp.setSeverity(EResultSeverityError);
                                            errResultInfoTmp.setResult(EResultValueOutOfRange);
                                            errResultInfoTmp.setAddErrInfoDscr(strAddErrInfo);
                                            if (CErrLog::GetInstance() != nullptr) {
                                                CErrLog::GetInstance()->addEntry(errResultInfoTmp);
                                            }
                                        }
                                        else if (!bVal) {
                                            pTestStep->removeBreakpoint();
                                        }
                                        else {
                                            pTestStep->setBreakpoint();
                                            if (xmlStreamReader.attributes().hasAttribute("BreakpointEnabled")) {
                                                strVal = xmlStreamReader.attributes().value("BreakpointEnabled").toString();
                                                enabled = CEnumEnabled::toEnumerator(strVal);
                                                if (enabled == EEnabled::Undefined) {
                                                    strAddErrInfo = "Attribute \"BreakpointEnabled\" for " + strElemName + " \"" + pTestStep->path() + "\" is out of range.";
                                                    errResultInfoTmp.setSeverity(EResultSeverityError);
                                                    errResultInfoTmp.setResult(EResultValueOutOfRange);
                                                    errResultInfoTmp.setAddErrInfoDscr(strAddErrInfo);
                                                    if (CErrLog::GetInstance() != nullptr) {
                                                        CErrLog::GetInstance()->addEntry(errResultInfoTmp);
                                                    }
                                                }
                                                else {
                                                    pTestStep->setBreakpointEnabled(enabled);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        else if (xmlStreamTokenType == QXmlStreamReader::EndElement){
                            pTestStep = nullptr;
                        }
                    } // if( strElemName == "TestStep" )

                    else if (strElemName == "Test") {
                        if (xmlStreamTokenType != QXmlStreamReader::EndElement) {
                            xmlStreamReader.raiseError("Invalid element name \"" + strElemName + "\"");
                        }
                    }
                    else {
                        xmlStreamReader.raiseError("Invalid element name \"" + strElemName + "\"");
                    }
                }
            } // while( !xmlStreamReader.atEnd() )
        } // if( !xmlStreamReader.hasError() )

        if (xmlStreamReader.hasError()) {
            strAddErrInfo  = xmlStreamReader.errorString() + " on reading " + i_strAbsFilePath + " ";
            strAddErrInfo += "Line:" + QString::number(xmlStreamReader.lineNumber()) + ", ";
            strAddErrInfo += "Column:" + QString::number(xmlStreamReader.columnNumber());
            errResultInfo.setSeverity(EResultSeverityError);
            errResultInfo.setResult(EResultFileReadContent);
            errResultInfo.setAddErrInfoDscr(strAddErrInfo);
        }
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(errResultInfo);
    }
    return errResultInfo;
}

/*==============================================================================
protected: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTestStepIdxTree::save(
    QXmlStreamWriter& i_xmlStreamWriter, CIdxTreeEntry* i_pTreeEntry ) const
//------------------------------------------------------------------------------
{
    // This is a protected method which may only be called through the public
    // methods. The mutex to protect the list and tree has already been locked.
    if (i_pTreeEntry->isLeave()) {
        CTestStep* pTestStep = dynamic_cast<CTestStep*>(i_pTreeEntry);
        i_xmlStreamWriter.writeStartElement("TestStep");
        i_xmlStreamWriter.writeAttribute("Name", pTestStep->name());
        i_xmlStreamWriter.writeAttribute("Enabled", CEnumEnabled::toString(pTestStep->getEnabled()));
        i_xmlStreamWriter.writeAttribute("Breakpoint", bool2Str(pTestStep->isBreakpointSet()));
        if (pTestStep->isBreakpointSet()) {
            i_xmlStreamWriter.writeAttribute( "BreakpointEnabled", CEnumEnabled::toString(pTestStep->getBreakpointEnabled()) );
        }
        i_xmlStreamWriter.writeEndElement(/*"TestStep"*/);
    }
    else if (i_pTreeEntry->isBranch()) {
        CTestStepGroup* pTestStepGroup = dynamic_cast<CTestStepGroup*>(i_pTreeEntry);
        i_xmlStreamWriter.writeStartElement("TestStepGroup");
        i_xmlStreamWriter.writeAttribute("Name", pTestStepGroup->name());
        i_xmlStreamWriter.writeAttribute("Enabled", CEnumEnabled::toString(pTestStepGroup->getEnabled()));
        for (int idxEntry = 0; idxEntry < i_pTreeEntry->count(); ++idxEntry) {
            CIdxTreeEntry* pTreeEntry = i_pTreeEntry->at(idxEntry);
            if (pTreeEntry != nullptr) {
                save(i_xmlStreamWriter, pTreeEntry);
            }
        }
        i_xmlStreamWriter.writeEndElement(/*"TestStepGroup"*/);
    }
    else {
        for (int idxEntry = 0; idxEntry < i_pTreeEntry->count(); ++idxEntry) {
            CIdxTreeEntry* pTreeEntry = i_pTreeEntry->at(idxEntry);
            if (pTreeEntry != nullptr) {
                save(i_xmlStreamWriter, pTreeEntry);
            }
        }
    }
}
