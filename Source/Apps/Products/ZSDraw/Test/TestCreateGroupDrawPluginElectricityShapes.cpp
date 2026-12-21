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

#include "Electricity/ZSDrawObjFactoryElectricity.h"
#include "Electricity/ZSDrawGraphObjElectricityCapacitor.h"
#include "Electricity/ZSDrawGraphObjElectricityDiode.h"
#include "Electricity/ZSDrawGraphObjElectricityInductor.h"
#include "Electricity/ZSDrawGraphObjElectricityResistor.h"
#include "Electricity/ZSDrawGraphObjElectricitySwitch.h"
#include "Electricity/ZSDrawGraphObjElectricityTransistor.h"
#include "Electricity/ZSDrawGraphObjElectricityVoltageSource.h"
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

#if TEST_PLUGINS_ELECTRICITY_CAPACITORS == 1
    createTestGroupDrawPluginElectricityShapesCapacitors(pGrpAddPluginElectricityShapes);
#endif
#if TEST_PLUGINS_ELECTRICITY_DIODES == 1
    createTestGroupDrawPluginElectricityShapesDiodes(pGrpAddPluginElectricityShapes);
#endif
#if TEST_PLUGINS_ELECTRICITY_INDUCTORS == 1
    createTestGroupDrawPluginElectricityShapesInductors(pGrpAddPluginElectricityShapes);
#endif
#if TEST_PLUGINS_ELECTRICITY_RESISTORS == 1
    createTestGroupDrawPluginElectricityShapesResistors(pGrpAddPluginElectricityShapes);
#endif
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

    QString strFactoryGroupName = CObjFactoryElectricity::GroupName();
    QString strGraphObjType = CGraphObjCapacitor::TypeName();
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

    QString strFactoryGroupName = CObjFactoryElectricity::GroupName();
    QString strGraphObjType = CGraphObjDiode::TypeName();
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

    // D1
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityDiode1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityDiode1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityDiode1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityDiode1->setSize(CGraphObjDiode::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityDiode1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityDiode1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityDiode1);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityDiode1, *m_pPhysValRectElectricityDiode1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // D2
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityDiode2;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityDiode2;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityDiode2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityDiode2->setSize(CGraphObjDiode::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityDiode2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityDiode2, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityDiode2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityDiode2, *m_pPhysValRectElectricityDiode2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Group D1 and D2
    //----------------

    QString strGroupName = "Group-D1D2";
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
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityDiode1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityDiode1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityDiode2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityDiode2);
    ptMousePos1 = m_pPhysValRectElectricityDiode1->topLeft().toQPointF(Units.Length.px).toPoint() - QPoint(10, 10);
    ptMousePos2 = m_pPhysValRectElectricityDiode2->bottomRight().toQPointF(Units.Length.px).toPoint() + QPoint(10, 10);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", ptMousePos1);
    pTestStep->setConfigValue("P2", ptMousePos2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[strObjName]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityDiode1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityDiode2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // Group D1 and D2
    CPhysValRect physValRectGroupR1R2(*m_pDrawingScene);
    physValRectGroupR1R2.setTopLeft(m_pPhysValRectElectricityDiode1->topLeft());
    physValRectGroupR1R2.setBottomRight(m_pPhysValRectElectricityDiode2->bottomRight());
    QPointF ptPosGroupR1R2 = physValRectGroupR1R2.center().toQPointF(Units.Length.px);
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, ptPosGroupR1R2, physValRectGroupR1R2, false, iResultValuesPrecision));
    // D1
    m_ptPosElectricityDiode1 = QPointF(-100.0, 0.0);
    QPointF ptCenterDiode1 = bUnitPixel ? QPointF(21.0, 12.0) : QPointF(4.0, 2.5);
    m_pPhysValRectElectricityDiode1->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterDiode1));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityDiode1,
        m_ptPosElectricityDiode1, *m_pPhysValRectElectricityDiode1,
        false, iResultValuesPrecision));
    // D2
    m_ptPosElectricityDiode2 = QPointF(100.0, 0.0);
    QPointF ptCenterDiode2 = bUnitPixel ? QPointF(221.0, 12.0) : QPointF(54.0, 2.5);
    m_pPhysValRectElectricityDiode2->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterDiode2));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityDiode2,
        m_ptPosElectricityDiode2, *m_pPhysValRectElectricityDiode2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Ungroup D1 and D2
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
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityDiode1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityDiode1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityDiode2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityDiode2);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("GraphObjKeyInTree", m_hshGraphObjNameToKeys[strObjName]);
    pTestStep->setConfigValue("P0", ptPosGroupR1R2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    m_hshGraphObjNameToKeys.remove(strObjName);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityDiode1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityDiode2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // D1
    m_ptPosElectricityDiode1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityDiode1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityDiode1, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityDiode1,
        m_ptPosElectricityDiode1, *m_pPhysValRectElectricityDiode1,
        false, iResultValuesPrecision));
    // D2
    m_ptPosElectricityDiode2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityDiode2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityDiode2, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityDiode2,
        m_ptPosElectricityDiode2, *m_pPhysValRectElectricityDiode2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: D1.P2 -> D2.P1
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
    strObjName = c_strGraphObjNameConnectionLineD1P2D2P1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    QPointF ptScenePosCnctPtD1P2 = m_pPhysValRectElectricityDiode1->rightCenter().toQPointF(Units.Length.px);
    QPointF ptScenePosCnctPtD2P1 = m_pPhysValRectElectricityDiode2->leftCenter().toQPointF(Units.Length.px);
    QLineF lineD1P2D2P1(ptScenePosCnctPtD1P2, ptScenePosCnctPtD2P1);
    m_polygonConnectionLineD1P2D2P1 = QPolygonF({
        { ptScenePosCnctPtD1P2 - lineD1P2D2P1.center() },
        { ptScenePosCnctPtD2P1 - lineD1P2D2P1.center() },
        });
    *m_pPhysValPolygonConnectionLineD1P2D2P1 = CPhysValPolygon(*m_pDrawingScene, {
        {m_pPhysValRectElectricityDiode1->rightCenter()},
        {m_pPhysValRectElectricityDiode2->leftCenter()},
        });
    // We need a start position, from which we move to the first connection point.
    // The we add the position of the two connection points.
    // If more than 3 points are defined, the points from index 2 to the penultimate
    // index are additional polygon points.
    ptMousePos1 = m_pPhysValRectElectricityDiode1->rightCenter().toQPointF(Units.Length.px).toPoint();
    ptMousePos1.setX(ptMousePos1.x() + 20);
    ptMousePos1.setY(ptMousePos1.y() - 20);
    QPolygon points({
        ptMousePos1,
        m_pPhysValRectElectricityDiode1->rightCenter().toQPointF(Units.Length.px).toPoint(),
        m_pPhysValRectElectricityDiode2->leftCenter().toQPointF(Units.Length.px).toPoint(),
        });
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Points", points);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForConnectionLine(
        strObjName, "P2", "P1",
        m_polygonConnectionLineD1P2D2P1, *m_pPhysValPolygonConnectionLineD1P2D2P1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: D1.P2 -> D2.P1: setLineStyle(Color, SolidLine)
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

    // Connection Line: D1.P2 -> D2.P1: setLineEndStyle(EndPoint, Arrow)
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

    QString strFactoryGroupName = CObjFactoryElectricity::GroupName();
    QString strGraphObjType = CGraphObjInductor::TypeName();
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

    // L1
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityInductor1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityInductor1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityInductor1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityInductor1->setSize(CGraphObjInductor::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityInductor1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityInductor1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityInductor1);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityInductor1, *m_pPhysValRectElectricityInductor1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // L2
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityInductor2;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityInductor2;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityInductor2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityInductor2->setSize(CGraphObjInductor::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityInductor2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityInductor2, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityInductor2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityInductor2, *m_pPhysValRectElectricityInductor2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Group L1 and L2
    //----------------

    QString strGroupName = "Group-L1L2";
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
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityInductor1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityInductor1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityInductor2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityInductor2);
    ptMousePos1 = m_pPhysValRectElectricityInductor1->topLeft().toQPointF(Units.Length.px).toPoint() - QPoint(10, 10);
    ptMousePos2 = m_pPhysValRectElectricityInductor2->bottomRight().toQPointF(Units.Length.px).toPoint() + QPoint(10, 10);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", ptMousePos1);
    pTestStep->setConfigValue("P2", ptMousePos2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[strObjName]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityInductor1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityInductor2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // Group L1 and L2
    CPhysValRect physValRectGroupR1R2(*m_pDrawingScene);
    physValRectGroupR1R2.setTopLeft(m_pPhysValRectElectricityInductor1->topLeft());
    physValRectGroupR1R2.setBottomRight(m_pPhysValRectElectricityInductor2->bottomRight());
    QPointF ptPosGroupR1R2 = physValRectGroupR1R2.center().toQPointF(Units.Length.px);
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, ptPosGroupR1R2, physValRectGroupR1R2, false, iResultValuesPrecision));
    // L1
    m_ptPosElectricityInductor1 = QPointF(-100.0, 0.0);
    QPointF ptCenterInductor1 = bUnitPixel ? QPointF(21.0, 5.0) : QPointF(4.0, 1.5);
    m_pPhysValRectElectricityInductor1->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterInductor1));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityInductor1,
        m_ptPosElectricityInductor1, *m_pPhysValRectElectricityInductor1,
        false, iResultValuesPrecision));
    // L2
    m_ptPosElectricityInductor2 = QPointF(100.0, 0.0);
    QPointF ptCenterInductor2 = bUnitPixel ? QPointF(221.0, 5.0) : QPointF(54.0, 1.5);
    m_pPhysValRectElectricityInductor2->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterInductor2));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityInductor2,
        m_ptPosElectricityInductor2, *m_pPhysValRectElectricityInductor2,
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
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityInductor1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityInductor1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityInductor2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityInductor2);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("GraphObjKeyInTree", m_hshGraphObjNameToKeys[strObjName]);
    pTestStep->setConfigValue("P0", ptPosGroupR1R2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    m_hshGraphObjNameToKeys.remove(strObjName);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityInductor1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityInductor2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // L1
    m_ptPosElectricityInductor1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityInductor1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityInductor1, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityInductor1,
        m_ptPosElectricityInductor1, *m_pPhysValRectElectricityInductor1,
        false, iResultValuesPrecision));
    // L2
    m_ptPosElectricityInductor2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityInductor2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityInductor2, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityInductor2,
        m_ptPosElectricityInductor2, *m_pPhysValRectElectricityInductor2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: L1.P2 -> L2.P1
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
    strObjName = c_strGraphObjNameConnectionLineL1P2L2P1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    QPointF ptScenePosCnctPtL1P2 = m_pPhysValRectElectricityInductor1->rightCenter().toQPointF(Units.Length.px);
    QPointF ptScenePosCnctPtL2P1 = m_pPhysValRectElectricityInductor2->leftCenter().toQPointF(Units.Length.px);
    QLineF lineL1P2L2P1(ptScenePosCnctPtL1P2, ptScenePosCnctPtL2P1);
    m_polygonConnectionLineL1P2L2P1 = QPolygonF({
        { ptScenePosCnctPtL1P2 - lineL1P2L2P1.center() },
        { ptScenePosCnctPtL2P1 - lineL1P2L2P1.center() },
        });
    *m_pPhysValPolygonConnectionLineL1P2L2P1 = CPhysValPolygon(*m_pDrawingScene, {
        {m_pPhysValRectElectricityInductor1->rightCenter()},
        {m_pPhysValRectElectricityInductor2->leftCenter()},
        });
    // We need a start position, from which we move to the first connection point.
    // The we add the position of the two connection points.
    // If more than 3 points are defined, the points from index 2 to the penultimate
    // index are additional polygon points.
    ptMousePos1 = m_pPhysValRectElectricityInductor1->rightCenter().toQPointF(Units.Length.px).toPoint();
    ptMousePos1.setX(ptMousePos1.x() + 20);
    ptMousePos1.setY(ptMousePos1.y() - 20);
    QPolygon points({
        ptMousePos1,
        m_pPhysValRectElectricityInductor1->rightCenter().toQPointF(Units.Length.px).toPoint(),
        m_pPhysValRectElectricityInductor2->leftCenter().toQPointF(Units.Length.px).toPoint(),
        });
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Points", points);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForConnectionLine(
        strObjName, "P2", "P1",
        m_polygonConnectionLineL1P2L2P1, *m_pPhysValPolygonConnectionLineL1P2L2P1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: L1.P2 -> L2.P1: setLineStyle(Color, SolidLine)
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

    // Connection Line: L1.P2 -> L2.P1: setLineEndStyle(EndPoint, Arrow)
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

    QString strFactoryGroupName = CObjFactoryElectricity::GroupName();
    QString strGraphObjType = CGraphObjResistor::TypeName();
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

    QString strFactoryGroupName = CObjFactoryElectricity::GroupName();
    QString strGraphObjType = CGraphObjSwitch::TypeName();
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

    // S1
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricitySwitch1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricitySwitch1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricitySwitch1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricitySwitch1->setSize(CGraphObjSwitch::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricitySwitch1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricitySwitch1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricitySwitch1);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricitySwitch1, *m_pPhysValRectElectricitySwitch1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // S2
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricitySwitch2;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricitySwitch2;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricitySwitch2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricitySwitch2->setSize(CGraphObjSwitch::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricitySwitch2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricitySwitch2, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricitySwitch2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricitySwitch2, *m_pPhysValRectElectricitySwitch2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Group S1 and S2
    //----------------

    QString strGroupName = "Group-S1S2";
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
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricitySwitch1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricitySwitch1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricitySwitch2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricitySwitch2);
    ptMousePos1 = m_pPhysValRectElectricitySwitch1->topLeft().toQPointF(Units.Length.px).toPoint() - QPoint(10, 10);
    ptMousePos2 = m_pPhysValRectElectricitySwitch2->bottomRight().toQPointF(Units.Length.px).toPoint() + QPoint(10, 10);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", ptMousePos1);
    pTestStep->setConfigValue("P2", ptMousePos2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[strObjName]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricitySwitch1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricitySwitch2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // Group S1 and S2
    CPhysValRect physValRectGroupR1R2(*m_pDrawingScene);
    physValRectGroupR1R2.setTopLeft(m_pPhysValRectElectricitySwitch1->topLeft());
    physValRectGroupR1R2.setBottomRight(m_pPhysValRectElectricitySwitch2->bottomRight());
    QPointF ptPosGroupR1R2 = physValRectGroupR1R2.center().toQPointF(Units.Length.px);
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, ptPosGroupR1R2, physValRectGroupR1R2, false, iResultValuesPrecision));
    // S1
    m_ptPosElectricitySwitch1 = QPointF(-100.0, 0.0);
    QPointF ptCenterSwitch1 = bUnitPixel ? QPointF(12.0, 5.0) : QPointF(2.5, 1.0);
    m_pPhysValRectElectricitySwitch1->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterSwitch1));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricitySwitch1,
        m_ptPosElectricitySwitch1, *m_pPhysValRectElectricitySwitch1,
        false, iResultValuesPrecision));
    // S2
    m_ptPosElectricitySwitch2 = QPointF(100.0, 0.0);
    QPointF ptCenterSwitch2 = bUnitPixel ? QPointF(212.0, 5.0) : QPointF(52.5, 1.0);
    m_pPhysValRectElectricitySwitch2->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterSwitch2));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricitySwitch2,
        m_ptPosElectricitySwitch2, *m_pPhysValRectElectricitySwitch2,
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
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricitySwitch1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricitySwitch1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricitySwitch2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricitySwitch2);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("GraphObjKeyInTree", m_hshGraphObjNameToKeys[strObjName]);
    pTestStep->setConfigValue("P0", ptPosGroupR1R2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    m_hshGraphObjNameToKeys.remove(strObjName);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricitySwitch1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricitySwitch2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // S1
    m_ptPosElectricitySwitch1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricitySwitch1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricitySwitch1, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricitySwitch1,
        m_ptPosElectricitySwitch1, *m_pPhysValRectElectricitySwitch1,
        false, iResultValuesPrecision));
    // S2
    m_ptPosElectricitySwitch2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricitySwitch2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricitySwitch2, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricitySwitch2,
        m_ptPosElectricitySwitch2, *m_pPhysValRectElectricitySwitch2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: S1.P2 -> S2.P1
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
    strObjName = c_strGraphObjNameConnectionLineS1P2S2P1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    QPointF ptScenePosCnctPtS1P2 = m_pPhysValRectElectricitySwitch1->rightCenter().toQPointF(Units.Length.px);
    QPointF ptScenePosCnctPtS2P1 = m_pPhysValRectElectricitySwitch2->leftCenter().toQPointF(Units.Length.px);
    QLineF lineS1P2S2P1(ptScenePosCnctPtS1P2, ptScenePosCnctPtS2P1);
    m_polygonConnectionLineS1P2S2P1 = QPolygonF({
        { ptScenePosCnctPtS1P2 - lineS1P2S2P1.center() },
        { ptScenePosCnctPtS2P1 - lineS1P2S2P1.center() },
        });
    *m_pPhysValPolygonConnectionLineS1P2S2P1 = CPhysValPolygon(*m_pDrawingScene, {
        {m_pPhysValRectElectricitySwitch1->rightCenter()},
        {m_pPhysValRectElectricitySwitch2->leftCenter()},
        });
    // We need a start position, from which we move to the first connection point.
    // The we add the position of the two connection points.
    // If more than 3 points are defined, the points from index 2 to the penultimate
    // index are additional polygon points.
    ptMousePos1 = m_pPhysValRectElectricitySwitch1->rightCenter().toQPointF(Units.Length.px).toPoint();
    ptMousePos1.setX(ptMousePos1.x() + 20);
    ptMousePos1.setY(ptMousePos1.y() - 20);
    QPolygon points({
        ptMousePos1,
        m_pPhysValRectElectricitySwitch1->rightCenter().toQPointF(Units.Length.px).toPoint(),
        m_pPhysValRectElectricitySwitch2->leftCenter().toQPointF(Units.Length.px).toPoint(),
        });
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Points", points);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForConnectionLine(
        strObjName, "P2", "P1",
        m_polygonConnectionLineS1P2S2P1, *m_pPhysValPolygonConnectionLineS1P2S2P1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: S1.P2 -> S2.P1: setLineStyle(Color, SolidLine)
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

    // Connection Line: S1.P2 -> S2.P1: setLineEndStyle(EndPoint, Arrow)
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

    QString strFactoryGroupName = CObjFactoryElectricity::GroupName();
    QString strGraphObjType = CGraphObjTransistor::TypeName();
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

    // T1
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityTransistor1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityTransistor1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityTransistor1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityTransistor1->setSize(CGraphObjTransistor::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityTransistor1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityTransistor1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityTransistor1);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityTransistor1, *m_pPhysValRectElectricityTransistor1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // T2
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityTransistor2;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityTransistor2;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityTransistor2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityTransistor2->setSize(CGraphObjTransistor::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityTransistor2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityTransistor2, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityTransistor2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityTransistor2, *m_pPhysValRectElectricityTransistor2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Group T1 and T2
    //----------------

    QString strGroupName = "Group-T1T2";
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
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityTransistor1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityTransistor1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityTransistor2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityTransistor2);
    ptMousePos1 = m_pPhysValRectElectricityTransistor1->topLeft().toQPointF(Units.Length.px).toPoint() - QPoint(10, 10);
    ptMousePos2 = m_pPhysValRectElectricityTransistor2->bottomRight().toQPointF(Units.Length.px).toPoint() + QPoint(10, 10);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", ptMousePos1);
    pTestStep->setConfigValue("P2", ptMousePos2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[strObjName]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityTransistor1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityTransistor2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // Group T1 and T2
    CPhysValRect physValRectGroupR1R2(*m_pDrawingScene);
    physValRectGroupR1R2.setTopLeft(m_pPhysValRectElectricityTransistor1->topLeft());
    physValRectGroupR1R2.setBottomRight(m_pPhysValRectElectricityTransistor2->bottomRight());
    QPointF ptPosGroupR1R2 = physValRectGroupR1R2.center().toQPointF(Units.Length.px);
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, ptPosGroupR1R2, physValRectGroupR1R2, false, iResultValuesPrecision));
    // T1
    m_ptPosElectricityTransistor1 = QPointF(-100.0, 0.0);
    QPointF ptCenterTransistor1 = bUnitPixel ? QPointF(21.0, 24.0) : QPointF(4.0, 5.0);
    m_pPhysValRectElectricityTransistor1->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterTransistor1));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityTransistor1,
        m_ptPosElectricityTransistor1, *m_pPhysValRectElectricityTransistor1,
        false, iResultValuesPrecision));
    // T2
    m_ptPosElectricityTransistor2 = QPointF(100.0, 0.0);
    QPointF ptCenterTransistor2 = bUnitPixel ? QPointF(221.0, 24.0) : QPointF(54.0, 5.0);
    m_pPhysValRectElectricityTransistor2->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterTransistor2));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityTransistor2,
        m_ptPosElectricityTransistor2, *m_pPhysValRectElectricityTransistor2,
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
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityTransistor1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityTransistor1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityTransistor2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityTransistor2);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("GraphObjKeyInTree", m_hshGraphObjNameToKeys[strObjName]);
    pTestStep->setConfigValue("P0", ptPosGroupR1R2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    m_hshGraphObjNameToKeys.remove(strObjName);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityTransistor1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityTransistor2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // T1
    m_ptPosElectricityTransistor1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityTransistor1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityTransistor1, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityTransistor1,
        m_ptPosElectricityTransistor1, *m_pPhysValRectElectricityTransistor1,
        false, iResultValuesPrecision));
    // T2
    m_ptPosElectricityTransistor2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityTransistor2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityTransistor2, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityTransistor2,
        m_ptPosElectricityTransistor2, *m_pPhysValRectElectricityTransistor2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: T1.P2 -> T2.P1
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
    strObjName = c_strGraphObjNameConnectionLineT1P2T2P1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    QPointF ptScenePosCnctPtT1P2 = m_pPhysValRectElectricityTransistor1->topRight().toQPointF(Units.Length.px);
    QPointF ptScenePosCnctPtT2P1 = m_pPhysValRectElectricityTransistor2->leftCenter().toQPointF(Units.Length.px);
    QLineF lineT1P2T2P1(ptScenePosCnctPtT1P2, ptScenePosCnctPtT2P1);
    m_polygonConnectionLineT1P2T2P1 = QPolygonF({
        { ptScenePosCnctPtT1P2 - lineT1P2T2P1.center() },
        { ptScenePosCnctPtT2P1 - lineT1P2T2P1.center() },
        });
    *m_pPhysValPolygonConnectionLineT1P2T2P1 = CPhysValPolygon(*m_pDrawingScene, {
        {m_pPhysValRectElectricityTransistor1->topRight()},
        {m_pPhysValRectElectricityTransistor2->leftCenter()},
        });
    // We need a start position, from which we move to the first connection point.
    // The we add the position of the two connection points.
    // If more than 3 points are defined, the points from index 2 to the penultimate
    // index are additional polygon points.
    ptMousePos1 = m_pPhysValRectElectricityTransistor1->topRight().toQPointF(Units.Length.px).toPoint();
    ptMousePos1.setX(ptMousePos1.x() + 20);
    ptMousePos1.setY(ptMousePos1.y() - 20);
    QPolygon points({
        ptMousePos1,
        m_pPhysValRectElectricityTransistor1->topRight().toQPointF(Units.Length.px).toPoint(),
        m_pPhysValRectElectricityTransistor2->leftCenter().toQPointF(Units.Length.px).toPoint(),
        });
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Points", points);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForConnectionLine(
        strObjName, "P2", "P1",
        m_polygonConnectionLineT1P2T2P1, *m_pPhysValPolygonConnectionLineT1P2T2P1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: T1.P2 -> T2.P1: setLineStyle(Color, SolidLine)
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

    // Connection Line: T1.P2 -> T2.P1: setLineEndStyle(EndPoint, Arrow)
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

    QString strFactoryGroupName = CObjFactoryElectricity::GroupName();
    QString strGraphObjType = CGraphObjVoltageSource::TypeName();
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

    // V1
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityVoltageSource1;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityVoltageSource1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityVoltageSource1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityVoltageSource1->setSize(CGraphObjVoltageSource::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityVoltageSource1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityVoltageSource1, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityVoltageSource1);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityVoltageSource1, *m_pPhysValRectElectricityVoltageSource1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // V2
    //-----

    strObjName = "DrawingScene";
    strMethod = "dropGraphObj";
    strMthArgs = c_strGraphObjNameElectricityVoltageSource2;
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " " + strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* strOperation    */ strObjName + "." + strMethod + "(" + strMthArgs + ")",
        /* pGrpParent      */ pGrpShapes,
        /* szDoTestStepFct */ SLOT(doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep*)));
    strObjName = c_strGraphObjNameElectricityVoltageSource2;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    m_ptPosElectricityVoltageSource2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityVoltageSource2->setSize(CGraphObjVoltageSource::initialSize(m_pDrawingScene));
    m_pPhysValRectElectricityVoltageSource2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityVoltageSource2, Units.Length.px));
    pTestStep->setConfigValue("GraphObjFactoryGroup", strFactoryGroupName);
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", m_ptPosElectricityVoltageSource2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, m_ptPosElectricityVoltageSource2, *m_pPhysValRectElectricityVoltageSource2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Group V1 and V2
    //----------------

    QString strGroupName = "Group-V1V2";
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
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityVoltageSource1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityVoltageSource1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityVoltageSource2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, strObjName, c_strGraphObjNameElectricityVoltageSource2);
    ptMousePos1 = m_pPhysValRectElectricityVoltageSource1->topLeft().toQPointF(Units.Length.px).toPoint() - QPoint(10, 10);
    ptMousePos2 = m_pPhysValRectElectricityVoltageSource2->bottomRight().toQPointF(Units.Length.px).toPoint() + QPoint(10, 10);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("P1", ptMousePos1);
    pTestStep->setConfigValue("P2", ptMousePos2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[strObjName]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityVoltageSource1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityVoltageSource2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // Group V1 and V2
    CPhysValRect physValRectGroupR1R2(*m_pDrawingScene);
    physValRectGroupR1R2.setTopLeft(m_pPhysValRectElectricityVoltageSource1->topLeft());
    physValRectGroupR1R2.setBottomRight(m_pPhysValRectElectricityVoltageSource2->bottomRight());
    QPointF ptPosGroupR1R2 = physValRectGroupR1R2.center().toQPointF(Units.Length.px);
    strlstExpectedValues.append(resultValuesForGroup(
        strObjName, ptPosGroupR1R2, physValRectGroupR1R2, false, iResultValuesPrecision));
    // V1
    m_ptPosElectricityVoltageSource1 = QPointF(-100.0, 0.0);
    QPointF ptCenterVoltageSource1 = bUnitPixel ? QPointF(18.0, 8.0) : QPointF(3.5, 1.5);
    m_pPhysValRectElectricityVoltageSource1->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterVoltageSource1));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityVoltageSource1,
        m_ptPosElectricityVoltageSource1, *m_pPhysValRectElectricityVoltageSource1,
        false, iResultValuesPrecision));
    // V2
    m_ptPosElectricityVoltageSource2 = QPointF(100.0, 0.0);
    QPointF ptCenterVoltageSource2 = bUnitPixel ? QPointF(218.0, 8.0) : QPointF(53.5, 1.5);
    m_pPhysValRectElectricityVoltageSource2->setCenter(CPhysValPoint(*m_pDrawingScene, ptCenterVoltageSource2));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityVoltageSource2,
        m_ptPosElectricityVoltageSource2, *m_pPhysValRectElectricityVoltageSource2,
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
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityVoltageSource1] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityVoltageSource1);
    m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityVoltageSource2] = pIdxTree->buildKeyInTreeStr(
        strEntryType, c_strGraphObjNameElectricityVoltageSource2);
    pTestStep->setConfigValue("GraphObjType", graphObjType2Str(EGraphObjTypeGroup));
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("GraphObjKeyInTree", m_hshGraphObjNameToKeys[strObjName]);
    pTestStep->setConfigValue("P0", ptPosGroupR1R2);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    m_hshGraphObjNameToKeys.remove(strObjName);
    strlstGraphObjsKeyInTreeGetResultValues.clear();
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityVoltageSource1]);
    strlstGraphObjsKeyInTreeGetResultValues.append(m_hshGraphObjNameToKeys[c_strGraphObjNameElectricityVoltageSource2]);
    pTestStep->setConfigValue("GraphObjsKeyInTreeGetResultValues", strlstGraphObjsKeyInTreeGetResultValues);
    strlstExpectedValues.clear();
    // V1
    m_ptPosElectricityVoltageSource1 = QPointF(200.0, 200.0);
    m_pPhysValRectElectricityVoltageSource1->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityVoltageSource1, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityVoltageSource1,
        m_ptPosElectricityVoltageSource1, *m_pPhysValRectElectricityVoltageSource1,
        false, iResultValuesPrecision));
    // V2
    m_ptPosElectricityVoltageSource2 = QPointF(400.0, 200.0);
    m_pPhysValRectElectricityVoltageSource2->setCenter(
        CPhysValPoint(*m_pDrawingScene, m_ptPosElectricityVoltageSource2, Units.Length.px));
    strlstExpectedValues.append(resultValuesForGroup(
        c_strGraphObjNameElectricityVoltageSource2,
        m_ptPosElectricityVoltageSource2, *m_pPhysValRectElectricityVoltageSource2,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: V1.P2 -> V2.P1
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
    strObjName = c_strGraphObjNameConnectionLineV1P2V2P1;
    m_hshGraphObjNameToKeys.insert(strObjName, pIdxTree->buildKeyInTreeStr(strEntryType, strObjName));
    QPointF ptScenePosCnctPtV1P2 = m_pPhysValRectElectricityVoltageSource1->rightCenter().toQPointF(Units.Length.px);
    QPointF ptScenePosCnctPtV2P1 = m_pPhysValRectElectricityVoltageSource2->leftCenter().toQPointF(Units.Length.px);
    QLineF lineV1P2V2P1(ptScenePosCnctPtV1P2, ptScenePosCnctPtV2P1);
    m_polygonConnectionLineV1P2V2P1 = QPolygonF({
        { ptScenePosCnctPtV1P2 - lineV1P2V2P1.center() },
        { ptScenePosCnctPtV2P1 - lineV1P2V2P1.center() },
        });
    *m_pPhysValPolygonConnectionLineV1P2V2P1 = CPhysValPolygon(*m_pDrawingScene, {
        {m_pPhysValRectElectricityVoltageSource1->rightCenter()},
        {m_pPhysValRectElectricityVoltageSource2->leftCenter()},
        });
    // We need a start position, from which we move to the first connection point.
    // The we add the position of the two connection points.
    // If more than 3 points are defined, the points from index 2 to the penultimate
    // index are additional polygon points.
    ptMousePos1 = m_pPhysValRectElectricityVoltageSource1->rightCenter().toQPointF(Units.Length.px).toPoint();
    ptMousePos1.setX(ptMousePos1.x() + 20);
    ptMousePos1.setY(ptMousePos1.y() - 20);
    QPolygon points({
        ptMousePos1,
        m_pPhysValRectElectricityVoltageSource1->rightCenter().toQPointF(Units.Length.px).toPoint(),
        m_pPhysValRectElectricityVoltageSource2->leftCenter().toQPointF(Units.Length.px).toPoint(),
        });
    pTestStep->setConfigValue("GraphObjType", strGraphObjType);
    pTestStep->setConfigValue("GraphObjName", strObjName);
    pTestStep->setConfigValue("Points", points);
    pTestStep->setConfigValue("ResultValuesPrecision", iResultValuesPrecision);
    strlstExpectedValues.clear();
    strlstExpectedValues.append(resultValuesForConnectionLine(
        strObjName, "P2", "P1",
        m_polygonConnectionLineV1P2V2P1, *m_pPhysValPolygonConnectionLineV1P2V2P1,
        false, iResultValuesPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // Connection Line: V1.P2 -> V2.P1: setLineStyle(Color, SolidLine)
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

    // Connection Line: V1.P2 -> V2.P1: setLineEndStyle(EndPoint, Arrow)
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
