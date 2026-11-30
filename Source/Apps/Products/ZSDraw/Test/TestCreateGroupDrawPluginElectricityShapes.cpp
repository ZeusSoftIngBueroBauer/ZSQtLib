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

#include "Electricity/ZSDrawGraphObjElectricityCapacitor.h"
#include "Electricity/ZSDrawGraphObjElectricityDiode.h"
#include "Electricity/ZSDrawGraphObjElectricityInductor.h"
#include "Electricity/ZSDrawGraphObjElectricityResistor.h"
#include "Electricity/ZSDrawGraphObjElectricitySwitch.h"
#include "Electricity/ZSDrawGraphObjElectricityTransistor.h"
#include "Electricity/ZSDrawGraphObjElectricityVoltageSource.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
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
using namespace ZS::Draw::Plugins::Electricity;


/*******************************************************************************
class CTest : public Test::CTest
*******************************************************************************/

/*==============================================================================
protected: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTest::createTestGroupDrawPluginElectricityShapes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupDrawPluginElectricityShapes",
        /* strAddInfo   */ strMthInArgs );

    ZS::Test::CTestStepGroup* pGrpAddPluginElectricityShapes = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Electricity",
        /* pTSGrpParent */ i_pTestStepGroupParent);

#if TEST_PLUGINS_ELECTRICITY_RESISTORS == 1
    createTestGroupDrawPluginElectricityShapesResistors(pGrpAddPluginElectricityShapes);
#endif
#if TEST_PLUGINS_ELECTRICITY_CAPACITORS == 1
    createTestGroupDrawPluginElectricityShapesCapacitors(pGrpAddPluginElectricityShapes);
#endif
#if TEST_PLUGINS_ELECTRICITY_DIODES == 1
    createTestGroupDrawPluginElectricityShapesDiodes(pGrpAddPluginElectricityShapes);
#endif
#if TEST_PLUGINS_ELECTRICITY_INDUCTORS == 1
    createTestGroupDrawPluginElectricityShapesInductors(pGrpAddPluginElectricityShapes);
#endif
//#if TEST_PLUGINS_ELECTRICITY_RESISTORS == 1
//    createTestGroupDrawPluginElectricityShapesResistors(pGrpAddPluginElectricityShapes);
//#endif
#if TEST_PLUGINS_ELECTRICITY_SWITCHES == 1
    createTestGroupDrawPluginElectricityShapesSwitches(pGrpAddPluginElectricityShapes);
#endif
#if TEST_PLUGINS_ELECTRICITY_TRANSISTORS == 1
    createTestGroupDrawPluginElectricityShapesTransistors(pGrpAddPluginElectricityShapes);
#endif
#if TEST_PLUGINS_ELECTRICITY_VOLTAGESOURCES == 1
    createTestGroupDrawPluginElectricityShapesVoltageSources(pGrpAddPluginElectricityShapes);
#endif
}

//------------------------------------------------------------------------------
void CTest::createTestGroupDrawPluginElectricityShapesCapacitors(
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
        /* strMethod    */ "createTestGroupDrawPluginElectricityShapesCapacitors",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = "Electricity";
    QString strGraphObjType = "Capacitor";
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
    QStringList strlstGraphObjsKeyInTreeGetResultValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;
    QPoint ptMousePos1;
    QPoint ptMousePos2;

    ZS::Test::CTestStepGroup* pGrpShapes = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "s",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    // C1
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityCapacitor1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityCapacitor1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityCapacitor1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityCapacitor1->setSize(CGraphObjCapacitor::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityCapacitor1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityCapacitor1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityCapacitor1);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityCapacitor1, *m_pPhysValRectElectricityCapacitor1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // C2
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityCapacitor2;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityCapacitor2;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityCapacitor2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityCapacitor2->setSize(CGraphObjCapacitor::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityCapacitor2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityCapacitor2, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityCapacitor2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityCapacitor2, *m_pPhysValRectElectricityCapacitor2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Group C1 and C2
    //----------------

    QString strGroupName = "Group-C1C2";
    strObjName = "DrawingScene";
    strMethod = "createGroup";
    strMthArgs = strGroupName;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepDrawGraphObjGroup(ZS::Test::CTestStep*)));
    strObjName = strGroupName;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityCapacitor1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityCapacitor1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityCapacitor2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityCapacitor2);
    ptMousePos1 = m_pPhysValRectElectricityCapacitor1->topLeft().toQPointF(Units.Length.px).toPoint() - QPoint(10, 10);
    ptMousePos2 = m_pPhysValRectElectricityCapacitor2->bottomRight().toQPointF(Units.Length.px).toPoint() + QPoint(10, 10);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", ptMousePos1);
    pTestStep->setConfigValue("P2", ptMousePos2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[strObjName]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityCapacitor1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityCapacitor2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // Group C1 and C2
    CPhysValRect physValRectGroupR1R2(*m_pDrawingScene);
    physValRectGroupR1R2.setTopLeft(m_pPhysValRectElectricityCapacitor1->topLeft());
    physValRectGroupR1R2.setBottomRight(m_pPhysValRectElectricityCapacitor2->bottomRight());
    QPointF ptPosGroupR1R2 = physValRectGroupR1R2.center().toQPointF(Units.Length.px);
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, ptPosGroupR1R2, physValRectGroupR1R2, false, iResultValuesPrecision));
    // C1
    m_ptPosElectricityCapacitor1 = QPointF(-100.0, 0.0);
    QPointF ptCenterCapacitor1 = bUnitPixel ? QPointF(12.0, 12.0) : QPointF(2.5, 2.5);
    m_pPhysValRectElectricityCapacitor1->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterCapacitor1));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityCapacitor1,
        m_ptPosElectricityCapacitor1, *m_pPhysValRectElectricityCapacitor1,
        false, iResultValuesPrecision));
    // C2
    m_ptPosElectricityCapacitor2 = QPointF(100.0, 0.0);
    QPointF ptCenterCapacitor2 = bUnitPixel ? QPointF(212.0, 12.0) : QPointF(52.5, 2.5);
    m_pPhysValRectElectricityCapacitor2->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterCapacitor2));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityCapacitor2,
        m_ptPosElectricityCapacitor2, *m_pPhysValRectElectricityCapacitor2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Ungroup R1 and R2
    //------------------

    strObjName = "DrawingScene";
    strMethod = "ungroup";
    strMthArgs = strGroupName;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepSelectAndUngroup(ZS::Test::CTestStep*)));
    strObjName = strGroupName;
    m_hshGraphObjNameToKeys[strObjName] = pIdxTree->buildKeyInTreeStr(strEntryType, strObjName);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityCapacitor1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityCapacitor1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityCapacitor2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityCapacitor2);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("GraphObjKeyInTree", m_hshGraphObjNameToKeys[strObjName]);
    pTestStep->setConfigValue("P0", ptPosGroupR1R2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    m_hshGraphObjNameToKeys.remove(strObjName);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityCapacitor1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityCapacitor2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // C1
    m_ptPosElectricityCapacitor1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityCapacitor1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityCapacitor1, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityCapacitor1,
        m_ptPosElectricityCapacitor1, *m_pPhysValRectElectricityCapacitor1,
        false, iResultValuesPrecision));
    // C2
    m_ptPosElectricityCapacitor2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityCapacitor2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityCapacitor2, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityCapacitor2,
        m_ptPosElectricityCapacitor2, *m_pPhysValRectElectricityCapacitor2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: C1.P2 -> C2.P1
    //--------------------------------

    strGraphObjType = graphObjType2Str(EGraphObjTypeConnectionLine);
    strObjName = "DrawingScene";
    strMethod = "drawGraphObj";
    strMthArgs = c_strGraphObjNameConnectionLineR1P2R2P1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepDrawGraphObjConnectionLine(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameConnectionLineC1P2C2P1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    QPointF ptScenePosCnctPtC1P2 = m_pPhysValRectElectricityCapacitor1->rightCenter().toQPointF(Units.Length.px);
    QPointF ptScenePosCnctPtC2P1 = m_pPhysValRectElectricityCapacitor2->leftCenter().toQPointF(Units.Length.px);
    QLineF lineC1P2C2P1(ptScenePosCnctPtC1P2, ptScenePosCnctPtC2P1);
    m_polygonConnectionLineC1P2C2P1 = QPolygonF({
        { ptScenePosCnctPtC1P2 - lineC1P2C2P1.center() },
        { ptScenePosCnctPtC2P1 - lineC1P2C2P1.center() },
        });
    *m_pPhysValPolygonConnectionLineC1P2C2P1 = CPhysValPolygon(*m_pDrawingScene, {
        {m_pPhysValRectElectricityCapacitor1->rightCenter()},
        {m_pPhysValRectElectricityCapacitor2->leftCenter()},
        });
    // We need a start position, from which we move to the first connection point.
    // The we add the position of the two connection points.
    // If more than 3 points are defined, the points from index 2 to the penultimate
    // index are additional polygon points.
    ptMousePos1 = m_pPhysValRectElectricityCapacitor1->rightCenter().toQPointF(Units.Length.px).toPoint();
    ptMousePos1.setX(ptMousePos1.x() + 20);
    ptMousePos1.setY(ptMousePos1.y() - 20);
    QPolygon points({
        ptMousePos1,
        m_pPhysValRectElectricityCapacitor1->rightCenter().toQPointF(Units.Length.px).toPoint(),
        m_pPhysValRectElectricityCapacitor2->leftCenter().toQPointF(Units.Length.px).toPoint(),
        });
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Points", points);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForConnectionLine(
        strObjName, "P2", "P1",
        m_polygonConnectionLineC1P2C2P1, *m_pPhysValPolygonConnectionLineC1P2C2P1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: C1.P2 -> C2.P1: setLineStyle(Color, SolidLine)
    //--------------------------------------------------------------------

    strMethod = "setDrawSettings";
    strMthArgs = "{LineStyle, blue, Solid}";
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepSetDrawSettings(ZS::Test::CTestStep*)));
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeConnectionLine));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("GraphObjKeyInTree", m_hshGraphObjNameToKeys[strObjName]);
    pTestStep->setConfigValue("ImmediatelyApplySettings", false);
    strlstExpectedValues.clear();
    pTestStep->setExpectedValues(strlstExpectedValues);
    pTestStep->addDataRow({
        {"Method", "setPenColor"},
        {"PenColor", "blue"}
        });
    pTestStep->addDataRow({
        {"Method", "setLineStyle"},
        {"LineStyle", CEnumLineStyle(ELineStyle::SolidLine).toString()}
        });

    // Connection Line: C1.P2 -> C2.P1: setLineEndStyle(EndPoint, Arrow)
    //----------------------------------------------------------------------

    strMethod = "setDrawSettings";
    strMthArgs = "{LineEndPoint, Arrow}";
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepSetDrawSettings(ZS::Test::CTestStep*)));
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeConnectionLine));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("GraphObjKeyInTree", m_hshGraphObjNameToKeys[strObjName]);
    pTestStep->setConfigValue("ImmediatelyApplySettings", false);
    strlstExpectedValues.clear();
    pTestStep->setExpectedValues(strlstExpectedValues);
    pTestStep->addDataRow({
        {"Method", "setLineEndStyle"},
        {"LinePoint", CEnumLinePoint(ELinePoint::End).toString()},
        {"LineEndStyle", CEnumLineEndStyle(ELineEndStyle::ArrowHead).toString()},
        });
    pTestStep->addDataRow({
        {"Method", "setArrowHeadBaseLineType"},
        {"LinePoint", CEnumLinePoint(ELinePoint::End).toString()},
        {"ArrowHeadBaseLineType", CEnumArrowHeadBaseLineType(EArrowHeadBaseLineType::Normal).toString()},
        });
    pTestStep->addDataRow({
        {"Method", "setArrowHeadFillStyle"},
        {"LinePoint", CEnumLinePoint(ELinePoint::End).toString()},
        {"ArrowHeadFillStyle", CEnumArrowHeadFillStyle(EArrowHeadFillStyle::SolidPattern).toString()},
        });
    pTestStep->addDataRow({
        {"Method", "setArrowHeadWidth"},
        {"LinePoint", CEnumLinePoint(ELinePoint::End).toString()},
        {"ArrowHeadWidth", CEnumArrowHeadWidth(EArrowHeadWidth::Thin).toString()},
        });
    pTestStep->addDataRow({
        {"Method", "setArrowHeadLength"},
        {"LinePoint", CEnumLinePoint(ELinePoint::End).toString()},
        {"ArrowHeadLength", CEnumArrowHeadLength(EArrowHeadLength::Medium).toString()},
        });
}

//------------------------------------------------------------------------------
void CTest::createTestGroupDrawPluginElectricityShapesDiodes(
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
        /* strMethod    */ "createTestGroupDrawPluginElectricityShapesDiodes",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = "Electricity";
    QString strGraphObjType = "Diode";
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
    QStringList strlstGraphObjsKeyInTreeGetResultValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;
    QPoint ptMousePos1;
    QPoint ptMousePos2;

    ZS::Test::CTestStepGroup* pGrpShapes = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "s",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();
}

//------------------------------------------------------------------------------
void CTest::createTestGroupDrawPluginElectricityShapesInductors(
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
        /* strMethod    */ "createTestGroupDrawPluginElectricityShapesInductors",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = "Electricity";
    QString strGraphObjType = "Inductor";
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
    QStringList strlstGraphObjsKeyInTreeGetResultValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;
    QPoint ptMousePos1;
    QPoint ptMousePos2;

    ZS::Test::CTestStepGroup* pGrpShapes = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "s",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();
}

//------------------------------------------------------------------------------
void CTest::createTestGroupDrawPluginElectricityShapesResistors(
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
        /* strMethod    */ "createTestGroupDrawPluginElectricityShapesResistors",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = "Electricity";
    QString strGraphObjType = "Resistor";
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
    QStringList strlstGraphObjsKeyInTreeGetResultValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;
    QPoint ptMousePos1;
    QPoint ptMousePos2;

    ZS::Test::CTestStepGroup* pGrpResistorShapes = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "s",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpResistorShapes,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    // R1
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityResistor1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpResistorShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityResistor1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityResistor1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityResistor1->setSize(CGraphObjResistor::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityResistor1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityResistor1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityResistor1);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityResistor1, *m_pPhysValRectElectricityResistor1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // R2
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityResistor2;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpResistorShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityResistor2;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityResistor2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityResistor2->setSize(CGraphObjResistor::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityResistor2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityResistor2, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityResistor2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityResistor2, *m_pPhysValRectElectricityResistor2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Group R1 and R2
    //----------------

    QString strGroupName = "Group-R1R2";
    strObjName = "DrawingScene";
    strMethod = "createGroup";
    strMthArgs = strGroupName;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpResistorShapes,
        /* szDoTestStepFct */ SLOT(doTestStepDrawGraphObjGroup(ZS::Test::CTestStep*)));
    strObjName = strGroupName;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityResistor1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityResistor1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityResistor2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityResistor2);
    ptMousePos1 = m_pPhysValRectElectricityResistor1->topLeft().toQPointF(Units.Length.px).toPoint() - QPoint(10, 10);
    ptMousePos2 = m_pPhysValRectElectricityResistor2->bottomRight().toQPointF(Units.Length.px).toPoint() + QPoint(10, 10);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", ptMousePos1);
    pTestStep->setConfigValue("P2", ptMousePos2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[strObjName]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityResistor1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityResistor2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // Group R1 and R2
    CPhysValRect physValRectGroupR1R2(*m_pDrawingScene);
    physValRectGroupR1R2.setTopLeft(m_pPhysValRectElectricityResistor1->topLeft());
    physValRectGroupR1R2.setBottomRight(m_pPhysValRectElectricityResistor2->bottomRight());
    QPointF ptPosGroupR1R2 = physValRectGroupR1R2.center().toQPointF(Units.Length.px);
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, ptPosGroupR1R2, physValRectGroupR1R2, false, iResultValuesPrecision));
    // R1
    m_ptPosElectricityResistor1 = QPointF(-100.0, 0.0);
    QPointF ptCenterResistor1 = bUnitPixel ? QPointF(30.0, 5.0) : QPointF(6.0, 1.5);
    m_pPhysValRectElectricityResistor1->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterResistor1));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityResistor1,
        m_ptPosElectricityResistor1, *m_pPhysValRectElectricityResistor1,
        false, iResultValuesPrecision));
    // R2
    m_ptPosElectricityResistor2 = QPointF(100.0, 0.0);
    QPointF ptCenterResistor2 = bUnitPixel ? QPointF(230.0, 5.0) : QPointF(56.0, 1.5);
    m_pPhysValRectElectricityResistor2->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterResistor2));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityResistor2,
        m_ptPosElectricityResistor2, *m_pPhysValRectElectricityResistor2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Ungroup R1 and R2
    //------------------

    strObjName = "DrawingScene";
    strMethod = "ungroup";
    strMthArgs = strGroupName;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpResistorShapes,
        /* szDoTestStepFct */ SLOT(doTestStepSelectAndUngroup(ZS::Test::CTestStep*)));
    strObjName = strGroupName;
    m_hshGraphObjNameToKeys[strObjName] = pIdxTree->buildKeyInTreeStr(strEntryType, strObjName);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityResistor1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityResistor1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityResistor2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityResistor2);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("GraphObjKeyInTree", m_hshGraphObjNameToKeys[strObjName]);
    pTestStep->setConfigValue("P0", ptPosGroupR1R2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    m_hshGraphObjNameToKeys.remove(strObjName);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityResistor1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityResistor2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // R1
    m_ptPosElectricityResistor1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityResistor1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityResistor1, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityResistor1,
        m_ptPosElectricityResistor1, *m_pPhysValRectElectricityResistor1,
        false, iResultValuesPrecision));
    // R2
    m_ptPosElectricityResistor2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityResistor2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityResistor2, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityResistor2,
        m_ptPosElectricityResistor2, *m_pPhysValRectElectricityResistor2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: R1.P2 -> R2.P1
    //--------------------------------

    strGraphObjType = graphObjType2Str(EGraphObjTypeConnectionLine);
    strObjName = "DrawingScene";
    strMethod = "drawGraphObj";
    strMthArgs = c_strGraphObjNameConnectionLineR1P2R2P1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpResistorShapes,
        /* szDoTestStepFct */ SLOT(doTestStepDrawGraphObjConnectionLine(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameConnectionLineR1P2R2P1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    QPointF ptScenePosCnctPtR1P2 = m_pPhysValRectElectricityResistor1->rightCenter().toQPointF(Units.Length.px);
    QPointF ptScenePosCnctPtR2P1 = m_pPhysValRectElectricityResistor2->leftCenter().toQPointF(Units.Length.px);
    QLineF lineR1P2R2P1(ptScenePosCnctPtR1P2, ptScenePosCnctPtR2P1);
    m_polygonConnectionLineR1P2R2P1 = QPolygonF({
        { ptScenePosCnctPtR1P2 - lineR1P2R2P1.center() },
        { ptScenePosCnctPtR2P1 - lineR1P2R2P1.center() },
        });
    *m_pPhysValPolygonConnectionLineR1P2R2P1 = CPhysValPolygon(*m_pDrawingScene, {
        {m_pPhysValRectElectricityResistor1->rightCenter()},
        {m_pPhysValRectElectricityResistor2->leftCenter()},
        });
    // We need a start position, from which we move to the first connection point.
    // The we add the position of the two connection points.
    // If more than 3 points are defined, the points from index 2 to the penultimate
    // index are additional polygon points.
    ptMousePos1 = m_pPhysValRectElectricityResistor1->rightCenter().toQPointF(Units.Length.px).toPoint();
    ptMousePos1.setX(ptMousePos1.x() + 20);
    ptMousePos1.setY(ptMousePos1.y() - 20);
    QPolygon points({
        ptMousePos1,
        m_pPhysValRectElectricityResistor1->rightCenter().toQPointF(Units.Length.px).toPoint(),
        m_pPhysValRectElectricityResistor2->leftCenter().toQPointF(Units.Length.px).toPoint(),
        });
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Points", points);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForConnectionLine(
        strObjName, "P2", "P1",
        m_polygonConnectionLineR1P2R2P1, *m_pPhysValPolygonConnectionLineR1P2R2P1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: R1.P2 -> R2.P1: setLineStyle(Color, SolidLine)
    //--------------------------------------------------------------------

    strMethod = "setDrawSettings";
    strMthArgs = "{LineStyle, blue, Solid}";
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpResistorShapes,
        /* szDoTestStepFct */ SLOT(doTestStepSetDrawSettings(ZS::Test::CTestStep*)));
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeConnectionLine));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("GraphObjKeyInTree", m_hshGraphObjNameToKeys[strObjName]);
    pTestStep->setConfigValue("ImmediatelyApplySettings", false);
    strlstExpectedValues.clear();
    pTestStep->setExpectedValues(strlstExpectedValues);
    pTestStep->addDataRow({
        {"Method", "setPenColor"},
        {"PenColor", "blue"}
        });
    pTestStep->addDataRow({
        {"Method", "setLineStyle"},
        {"LineStyle", CEnumLineStyle(ELineStyle::SolidLine).toString()}
        });

    // Connection Line: R1.P2 -> R2.P1: setLineEndStyle(EndPoint, Arrow)
    //----------------------------------------------------------------------

    strMethod = "setDrawSettings";
    strMthArgs = "{LineEndPoint, Arrow}";
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpResistorShapes,
        /* szDoTestStepFct */ SLOT(doTestStepSetDrawSettings(ZS::Test::CTestStep*)));
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeConnectionLine));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("GraphObjKeyInTree", m_hshGraphObjNameToKeys[strObjName]);
    pTestStep->setConfigValue("ImmediatelyApplySettings", false);
    strlstExpectedValues.clear();
    pTestStep->setExpectedValues(strlstExpectedValues);
    pTestStep->addDataRow({
        {"Method", "setLineEndStyle"},
        {"LinePoint", CEnumLinePoint(ELinePoint::End).toString()},
        {"LineEndStyle", CEnumLineEndStyle(ELineEndStyle::ArrowHead).toString()},
        });
    pTestStep->addDataRow({
        {"Method", "setArrowHeadBaseLineType"},
        {"LinePoint", CEnumLinePoint(ELinePoint::End).toString()},
        {"ArrowHeadBaseLineType", CEnumArrowHeadBaseLineType(EArrowHeadBaseLineType::Normal).toString()},
        });
    pTestStep->addDataRow({
        {"Method", "setArrowHeadFillStyle"},
        {"LinePoint", CEnumLinePoint(ELinePoint::End).toString()},
        {"ArrowHeadFillStyle", CEnumArrowHeadFillStyle(EArrowHeadFillStyle::SolidPattern).toString()},
        });
    pTestStep->addDataRow({
        {"Method", "setArrowHeadWidth"},
        {"LinePoint", CEnumLinePoint(ELinePoint::End).toString()},
        {"ArrowHeadWidth", CEnumArrowHeadWidth(EArrowHeadWidth::Thin).toString()},
        });
    pTestStep->addDataRow({
        {"Method", "setArrowHeadLength"},
        {"LinePoint", CEnumLinePoint(ELinePoint::End).toString()},
        {"ArrowHeadLength", CEnumArrowHeadLength(EArrowHeadLength::Medium).toString()},
        });
}

//------------------------------------------------------------------------------
void CTest::createTestGroupDrawPluginElectricityShapesSwitches(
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
        /* strMethod    */ "createTestGroupDrawPluginElectricityShapesSwitches",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = "Electricity";
    QString strGraphObjType = "Switch";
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
    QStringList strlstGraphObjsKeyInTreeGetResultValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;
    QPoint ptMousePos1;
    QPoint ptMousePos2;

    ZS::Test::CTestStepGroup* pGrpShapes = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "es",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();
}

//------------------------------------------------------------------------------
void CTest::createTestGroupDrawPluginElectricityShapesTransistors(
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
        /* strMethod    */ "createTestGroupDrawPluginElectricityShapesTransistors",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = "Electricity";
    QString strGraphObjType = "Transistor";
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
    QStringList strlstGraphObjsKeyInTreeGetResultValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;
    QPoint ptMousePos1;
    QPoint ptMousePos2;

    ZS::Test::CTestStepGroup* pGrpShapes = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "s",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();
}

//------------------------------------------------------------------------------
void CTest::createTestGroupDrawPluginElectricityShapesVoltageSources(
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
        /* strMethod    */ "createTestGroupDrawPluginElectricityShapesVoltageSources",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = "Electricity";
    QString strGraphObjType = "VoltageSource";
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
    QStringList strlstGraphObjsKeyInTreeGetResultValues;
    QString strObjName;
    QString strMethod;
    QString strMthArgs;
    QPoint ptMousePos1;
    QPoint ptMousePos2;

    ZS::Test::CTestStepGroup* pGrpShapes = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " " + strGraphObjType + "s",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    // Clear Drawing
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)));
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();
}
