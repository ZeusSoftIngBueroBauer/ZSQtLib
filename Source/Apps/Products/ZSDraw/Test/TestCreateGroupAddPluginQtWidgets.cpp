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

#include "Test/Test.h"
#include "Test/TestConfig.h"

#include "QtWidgets/ZSDrawObjFactoryWdgt.h"
#include "QtWidgets/ZSDrawGraphObjWdgtCheckBox.h"
#include "QtWidgets/ZSDrawGraphObjWdgtComboBox.h"
#include "QtWidgets/ZSDrawGraphObjWdgtGroupBox.h"
#include "QtWidgets/ZSDrawGraphObjWdgtLabel.h"
#include "QtWidgets/ZSDrawGraphObjWdgtLineEdit.h"
#include "QtWidgets/ZSDrawGraphObjWdgtPushButton.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjsIdxTree.h"
#include "ZSPhysVal/ZSPhysVal.h"
#include "ZSTest/ZSTestStepGroup.h"
#include "ZSTest/ZSTestStep.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysMath.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"
#include <QtCore/qdir.h>

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::System;
using namespace ZS::Draw;
using namespace ZS::PhysVal;
using namespace ZS::Apps::Products::Draw;
using namespace ZS::Apps::Test::Draw;
using namespace ZS::Draw::Plugins::QtWidgets;


/*******************************************************************************
class CTest : public Test::CTest
*******************************************************************************/

/*==============================================================================
protected: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTest::createTestGroupAddPluginQtWidgets(ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupAddPluginQtWidgets",
        /* strAddInfo   */ strMthInArgs );

    ZS::Test::CTestStepGroup* pGrpPlugins = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " QtWidgets",
        /* pTSGrpParent */ i_pTestStepGroupParent);

#if TEST_PLUGINS_QTWIDGETS_CHECKBOS == 1
    createTestGroupAddPluginQtWidgetsCheckBoxes(pGrpPlugins);
#endif
#if TEST_PLUGINS_QTWIDGETS_COMBOBOX == 1
    createTestGroupAddPluginQtWidgetsComboBoxes(pGrpPlugins);
#endif
#if TEST_PLUGINS_QTWIDGETS_GROUPBOX == 1
    createTestGroupAddPluginQtWidgetsGroupBoxes(pGrpPlugins);
#endif
#if TEST_PLUGINS_QTWIDGETS_LABEL == 1
    createTestGroupAddPluginQtWidgetsLabels(pGrpPlugins);
#endif
#if TEST_PLUGINS_QTWIDGETS_LINEEDIT == 1
    createTestGroupAddPluginQtWidgetsLineEdits(pGrpPlugins);
#endif
#if TEST_PLUGINS_QTWIDGETS_PUSHBUTTON == 1
    createTestGroupAddPluginQtWidgetsPushButtons(pGrpPlugins);
#endif
}

//------------------------------------------------------------------------------
void CTest::createTestGroupAddPluginQtWidgetsCheckBoxes(
    ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupAddPluginQtWidgetsCheckBoxes",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactoryWdgt::GroupName();
    QString strGraphObjType = CGraphObjWdgtCheckBox::TypeName();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    bool bYAxisTopDown = (drawingSize.yScaleAxisOrientation() == EYScaleAxisOrientation::TopDown);
    bool bUnitPixel = (drawingSize.dimensionUnit() == EScaleDimensionUnit::Pixels);
    CUnit unit = drawingSize.unit();
    QString strUnit = unit.symbol();
    int iResultValuesPrecision = bUnitPixel ? 0 : drawingSize.metricImageCoorsDecimals();
    QFontMetricsF fontMetrics(m_pDrawingScene->font());

    /*-----------------------------------------------------------------------
    Pixels Drawing:
        Size: 800 * 600 Pixels
    Metrics Drawing:
        Size: 800 * 600 mm
        ScreenPixelResolution: 1.0 px/mm
        Decimals: 2
    -----------------------------------------------------------------------*/

    ZS::Test::CTestStep* pTestStep = nullptr;
    QStringList strlstExpectedValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;

    ZS::Test::CTestStepGroup* pGrpPlugin = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "es",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    // CheckBox1
    //----------

    strObjName = "DrawingScene";
    strMethod = "addGraphObj";
    strMthArgs = c_strGraphObjNameQtWidgetsCheckBox1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjPluginQtWidget(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameQtWidgetsCheckBox1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosQtWidgetsCheckBox1 = QPointF(200.0, 200.0);
    m_pPhysValRectQtWidgetsCheckBox1->setSize(CGraphObjWdgtCheckBox::initialSize(m_pDrawingScene));
    m_pPhysValRectQtWidgetsCheckBox1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosQtWidgetsCheckBox1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Pos", m_ptPosQtWidgetsCheckBox1);
    pTestStep->setConfigValue("Pos.Unit", "px");
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForPluginQtWidgetCheckBox(
        strObjName, m_ptPosQtWidgetsCheckBox1, false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);
}

//------------------------------------------------------------------------------
void CTest::createTestGroupAddPluginQtWidgetsComboBoxes(
    ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
    //------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupAddPluginQtWidgetsComboBoxes",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactoryWdgt::GroupName();
    QString strGraphObjType = CGraphObjWdgtComboBox::TypeName();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    bool bYAxisTopDown = (drawingSize.yScaleAxisOrientation() == EYScaleAxisOrientation::TopDown);
    bool bUnitPixel = (drawingSize.dimensionUnit() == EScaleDimensionUnit::Pixels);
    CUnit unit = drawingSize.unit();
    QString strUnit = unit.symbol();
    int iResultValuesPrecision = bUnitPixel ? 0 : drawingSize.metricImageCoorsDecimals();
    QFontMetricsF fontMetrics(m_pDrawingScene->font());

    /*-----------------------------------------------------------------------
    Pixels Drawing:
        Size: 800 * 600 Pixels
    Metrics Drawing:
        Size: 800 * 600 mm
        ScreenPixelResolution: 1.0 px/mm
        Decimals: 2
    -----------------------------------------------------------------------*/

    ZS::Test::CTestStep* pTestStep = nullptr;
    QStringList strlstExpectedValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;

    ZS::Test::CTestStepGroup* pGrpPlugin = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "es",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    // ComboBox1
    //----------

    strObjName = "DrawingScene";
    strMethod = "addGraphObj";
    strMthArgs = c_strGraphObjNameQtWidgetsComboBox1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjPluginQtWidget(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameQtWidgetsComboBox1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosQtWidgetsComboBox1 = QPointF(200.0, 200.0);
    m_pPhysValRectQtWidgetsComboBox1->setSize(CGraphObjWdgtComboBox::initialSize(m_pDrawingScene));
    m_pPhysValRectQtWidgetsComboBox1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosQtWidgetsComboBox1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Pos", m_ptPosQtWidgetsComboBox1);
    pTestStep->setConfigValue("Pos.Unit", "px");
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForPluginQtWidgetComboBox(
        strObjName, m_ptPosQtWidgetsComboBox1, false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);
}

//------------------------------------------------------------------------------
void CTest::createTestGroupAddPluginQtWidgetsGroupBoxes(
    ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
    //------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupAddPluginQtWidgetsGroupBoxes",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactoryWdgt::GroupName();
    QString strGraphObjType = CGraphObjWdgtGroupBox::TypeName();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    bool bYAxisTopDown = (drawingSize.yScaleAxisOrientation() == EYScaleAxisOrientation::TopDown);
    bool bUnitPixel = (drawingSize.dimensionUnit() == EScaleDimensionUnit::Pixels);
    CUnit unit = drawingSize.unit();
    QString strUnit = unit.symbol();
    int iResultValuesPrecision = bUnitPixel ? 0 : drawingSize.metricImageCoorsDecimals();
    QFontMetricsF fontMetrics(m_pDrawingScene->font());

    /*-----------------------------------------------------------------------
    Pixels Drawing:
        Size: 800 * 600 Pixels
    Metrics Drawing:
        Size: 800 * 600 mm
        ScreenPixelResolution: 1.0 px/mm
        Decimals: 2
    -----------------------------------------------------------------------*/

    ZS::Test::CTestStep* pTestStep = nullptr;
    QStringList strlstExpectedValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;

    ZS::Test::CTestStepGroup* pGrpPlugin = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "es",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    // GroupBox1
    //----------

    strObjName = "DrawingScene";
    strMethod = "addGraphObj";
    strMthArgs = c_strGraphObjNameQtWidgetsGroupBox1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjPluginQtWidget(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameQtWidgetsGroupBox1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosQtWidgetsGroupBox1 = QPointF(200.0, 200.0);
    m_pPhysValRectQtWidgetsGroupBox1->setSize(CGraphObjWdgtGroupBox::initialSize(m_pDrawingScene));
    m_pPhysValRectQtWidgetsGroupBox1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosQtWidgetsGroupBox1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Pos", m_ptPosQtWidgetsGroupBox1);
    pTestStep->setConfigValue("Pos.Unit", "px");
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForPluginQtWidgetGroupBox(
        strObjName, m_ptPosQtWidgetsGroupBox1, false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);
}

//------------------------------------------------------------------------------
void CTest::createTestGroupAddPluginQtWidgetsLabels(
    ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
    //------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupAddPluginQtWidgetsLabels",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactoryWdgt::GroupName();
    QString strGraphObjType = CGraphObjWdgtLabel::TypeName();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    bool bYAxisTopDown = (drawingSize.yScaleAxisOrientation() == EYScaleAxisOrientation::TopDown);
    bool bUnitPixel = (drawingSize.dimensionUnit() == EScaleDimensionUnit::Pixels);
    CUnit unit = drawingSize.unit();
    QString strUnit = unit.symbol();
    int iResultValuesPrecision = bUnitPixel ? 0 : drawingSize.metricImageCoorsDecimals();
    QFontMetricsF fontMetrics(m_pDrawingScene->font());

    /*-----------------------------------------------------------------------
    Pixels Drawing:
        Size: 800 * 600 Pixels
    Metrics Drawing:
        Size: 800 * 600 mm
        ScreenPixelResolution: 1.0 px/mm
        Decimals: 2
    -----------------------------------------------------------------------*/

    ZS::Test::CTestStep* pTestStep = nullptr;
    QStringList strlstExpectedValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;

    ZS::Test::CTestStepGroup* pGrpPlugin = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "s",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    // Label1
    //----------

    strObjName = "DrawingScene";
    strMethod = "addGraphObj";
    strMthArgs = c_strGraphObjNameQtWidgetsLabel1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjPluginQtWidget(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameQtWidgetsLabel1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosQtWidgetsLabel1 = QPointF(200.0, 200.0);
    m_pPhysValRectQtWidgetsLabel1->setSize(CGraphObjWdgtLabel::initialSize(m_pDrawingScene));
    m_pPhysValRectQtWidgetsLabel1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosQtWidgetsLabel1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Pos", m_ptPosQtWidgetsLabel1);
    pTestStep->setConfigValue("Pos.Unit", "px");
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForPluginQtWidgetLabel(
        strObjName, m_ptPosQtWidgetsLabel1, false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);
}

//------------------------------------------------------------------------------
void CTest::createTestGroupAddPluginQtWidgetsLineEdits(
    ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
    //------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupAddPluginQtWidgetsLineEdits",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactoryWdgt::GroupName();
    QString strGraphObjType = CGraphObjWdgtLineEdit::TypeName();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    bool bYAxisTopDown = (drawingSize.yScaleAxisOrientation() == EYScaleAxisOrientation::TopDown);
    bool bUnitPixel = (drawingSize.dimensionUnit() == EScaleDimensionUnit::Pixels);
    CUnit unit = drawingSize.unit();
    QString strUnit = unit.symbol();
    int iResultValuesPrecision = bUnitPixel ? 0 : drawingSize.metricImageCoorsDecimals();
    QFontMetricsF fontMetrics(m_pDrawingScene->font());

    /*-----------------------------------------------------------------------
    Pixels Drawing:
        Size: 800 * 600 Pixels
    Metrics Drawing:
        Size: 800 * 600 mm
        ScreenPixelResolution: 1.0 px/mm
        Decimals: 2
    -----------------------------------------------------------------------*/

    ZS::Test::CTestStep* pTestStep = nullptr;
    QStringList strlstExpectedValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;

    ZS::Test::CTestStepGroup* pGrpPlugin = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "s",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    // LineEdit1
    //----------

    strObjName = "DrawingScene";
    strMethod = "addGraphObj";
    strMthArgs = c_strGraphObjNameQtWidgetsLineEdit1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjPluginQtWidget(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameQtWidgetsLineEdit1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosQtWidgetsLineEdit1 = QPointF(200.0, 200.0);
    m_pPhysValRectQtWidgetsLineEdit1->setSize(CGraphObjWdgtLineEdit::initialSize(m_pDrawingScene));
    m_pPhysValRectQtWidgetsLineEdit1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosQtWidgetsLineEdit1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Pos", m_ptPosQtWidgetsLineEdit1);
    pTestStep->setConfigValue("Pos.Unit", "px");
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForPluginQtWidgetLineEdit(
        strObjName, m_ptPosQtWidgetsLineEdit1, false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);
}

//------------------------------------------------------------------------------
void CTest::createTestGroupAddPluginQtWidgetsPushButtons(
    ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
    //------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupAddPluginQtWidgetsPushButtons",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactoryWdgt::GroupName();
    QString strGraphObjType = CGraphObjWdgtPushButton::TypeName();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    bool bYAxisTopDown = (drawingSize.yScaleAxisOrientation() == EYScaleAxisOrientation::TopDown);
    bool bUnitPixel = (drawingSize.dimensionUnit() == EScaleDimensionUnit::Pixels);
    CUnit unit = drawingSize.unit();
    QString strUnit = unit.symbol();
    int iResultValuesPrecision = bUnitPixel ? 0 : drawingSize.metricImageCoorsDecimals();
    QFontMetricsF fontMetrics(m_pDrawingScene->font());

    /*-----------------------------------------------------------------------
    Pixels Drawing:
        Size: 800 * 600 Pixels
    Metrics Drawing:
        Size: 800 * 600 mm
        ScreenPixelResolution: 1.0 px/mm
        Decimals: 2
    -----------------------------------------------------------------------*/

    ZS::Test::CTestStep* pTestStep = nullptr;
    QStringList strlstExpectedValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;

    ZS::Test::CTestStepGroup* pGrpPlugin = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "s",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    // PushButton1
    //------------

    strObjName = "DrawingScene";
    strMethod = "addGraphObj";
    strMthArgs = c_strGraphObjNameQtWidgetsPushButton1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpPlugin,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjPluginQtWidget(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameQtWidgetsPushButton1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosQtWidgetsPushButton1 = QPointF(200.0, 200.0);
    m_pPhysValRectQtWidgetsPushButton1->setSize(CGraphObjWdgtPushButton::initialSize(m_pDrawingScene));
    m_pPhysValRectQtWidgetsPushButton1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosQtWidgetsPushButton1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Pos", m_ptPosQtWidgetsPushButton1);
    pTestStep->setConfigValue("Pos.Unit", "px");
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForPluginQtWidgetPushButton(
        strObjName, m_ptPosQtWidgetsPushButton1, false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);
}
