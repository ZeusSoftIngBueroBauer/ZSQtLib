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

#include "ZSTest/ZSTestStepGroup.h"
#include "ZSTest/ZSTestStep.h"
#include "ZSSys/ZSSysTrcMethod.h"

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::System;
using namespace ZS::Draw;
using namespace ZS::PhysVal;
using namespace ZS::Apps::Products::Draw;
using namespace ZS::Apps::Test::Draw;


/*******************************************************************************
class CTest : public Test::CTest
*******************************************************************************/

/*==============================================================================
protected: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTest::createTestGroupAddConnections(ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupAddConnections",
        /* strAddInfo   */ strMthInArgs );

    ZS::Test::CTestStepGroup* pGrpConnections = i_pTestStepGroupParent;
    ZS::Test::CTestStep* pTestStep = nullptr;

#if TEST_CONNECTIONS_CONNECTIONPOINTS_NOT_ANCHORED == 1
    ZS::Test::CTestStepGroup* pGrpConnectionPointsNotAnchored = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " NotAnchored ConnectionPoints",
        /* pTSGrpParent */ pGrpConnections );

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpConnectionPointsNotAnchored,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)) );
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    createTestGroupAddStandardShapesConnectionPointsNotAnchored(pGrpConnectionPointsNotAnchored);
    createTestGroupAddStandardShapesConnectionPointsNotAnchoredModifications(pGrpConnectionPointsNotAnchored);

    createTestStepSaveLoadFile(pGrpConnectionPointsNotAnchored, 1);
#endif

#if TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED == 1
    ZS::Test::CTestStepGroup* pGrpConnectionPointsAnchored = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Anchored ConnectionPoints",
        /* pTSGrpParent */ pGrpConnections );

#if TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOLINES == 1
    ZS::Test::CTestStepGroup* pGrpConnectionPointsAnchoredToLines = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " ConnectionPoints Anchored to Lines",
        /* pTSGrpParent */ pGrpConnectionPointsAnchored );

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpConnectionPointsAnchoredToLines,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)) );
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    createTestGroupAddStandardShapesConnectionPointsAnchoredToLines(pGrpConnectionPointsAnchoredToLines);
    createTestGroupAddStandardShapesConnectionPointsAnchoredToLinesModifications(pGrpConnectionPointsAnchoredToLines);

    createTestStepSaveLoadFile(pGrpConnectionPointsAnchoredToLines, 1);
#endif

#if TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TORECTS == 1
    ZS::Test::CTestStepGroup* pGrpConnectionPointsAnchoredToRects = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " ConnectionPoints Anchored to Rectangles",
        /* pTSGrpParent */ pGrpConnectionPointsAnchored );

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpConnectionPointsAnchoredToRects,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)) );
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    createTestGroupAddStandardShapesConnectionPointsAnchoredToRects(pGrpConnectionPointsAnchoredToRects);
    createTestGroupAddStandardShapesConnectionPointsAnchoredToRectsModifications(pGrpConnectionPointsAnchoredToRects);

    createTestStepSaveLoadFile(pGrpConnectionPointsAnchoredToRects, 1);
#endif

#if TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOELLIPSES == 1
    ZS::Test::CTestStepGroup* pGrpConnectionPointsAnchoredToEllipses = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " ConnectionPoints Anchored to Ellipses",
        /* pTSGrpParent */ pGrpConnectionPointsAnchored );

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpConnectionPointsAnchoredToEllipses,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)) );
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    createTestGroupAddStandardShapesConnectionPointsAnchoredToEllipses(pGrpConnectionPointsAnchoredToEllipses);
    createTestGroupAddStandardShapesConnectionPointsAnchoredToEllipsesModifications(pGrpConnectionPointsAnchoredToEllipses);

    createTestStepSaveLoadFile(pGrpConnectionPointsAnchoredToEllipses, 1);
#endif

#if TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOPOLYGONS == 1
    ZS::Test::CTestStepGroup* pGrpConnectionPointsAnchoredToPolygons = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " ConnectionPoints Anchored to Polygons",
        /* pTSGrpParent */ pGrpConnectionPointsAnchored );

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpConnectionPointsAnchoredToPolygons,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)) );
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    createTestGroupAddStandardShapesConnectionPointsAnchoredToPolygons(pGrpConnectionPointsAnchoredToPolygons);
    createTestGroupAddStandardShapesConnectionPointsAnchoredToPolygonsModifications(pGrpConnectionPointsAnchoredToPolygons);

    createTestStepSaveLoadFile(pGrpConnectionPointsAnchoredToPolygons, 1);
#endif

#if TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOTEXTS == 1
    ZS::Test::CTestStepGroup* pGrpConnectionPointsAnchoredToTexts = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " ConnectionPoints Anchored to Texts",
        /* pTSGrpParent */ pGrpConnectionPointsAnchored );

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpConnectionPointsAnchoredToTexts,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)) );
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    createTestGroupAddStandardShapesConnectionPointsAnchoredToTexts(pGrpConnectionPointsAnchoredToTexts);
    createTestGroupAddStandardShapesConnectionPointsAnchoredToTextsModifications(pGrpConnectionPointsAnchoredToTexts);

    createTestStepSaveLoadFile(pGrpConnectionPointsAnchoredToTexts, 1);
#endif

#if TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOBITMAPS == 1
    //ZS::Test::CTestStepGroup* pGrpConnectionPointsAnchoredToBitmaps = new ZS::Test::CTestStepGroup(
    //    /* pTest        */ this,
    //    /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " ConnectionPoints Anchored to Bitmaps",
    //    /* pTSGrpParent */ pGrpConnectionPointsAnchored );

    //pTestStep = new ZS::Test::CTestStep(
    //    /* pTest           */ this,
    //    /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
    //    /* strOperation    */ "DrawingScene.clear",
    //    /* pGrpParent      */ pGrpConnectionPointsAnchoredToBitmaps,
    //    /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)) );
    //pTestStep->setExpectedValue("");

    //initInstCounts();
    //initObjectCoors();

    //createTestGroupAddStandardShapesConnectionPointsAnchoredToBitmaps(pGrpConnectionPointsAnchoredToBitmaps);
    //createTestGroupAddStandardShapesConnectionPointsAnchoredToBitmapsModifications(pGrpConnectionPointsAnchoredToBitmaps);

    //createTestStepSaveLoadFile(pGrpConnectionPointsAnchoredToBitmaps, 1);
#endif

#if TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOGROUPS == 1
    ZS::Test::CTestStepGroup* pGrpConnectionPointsAnchoredToGroups = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " ConnectionPoints Anchored to Groups",
        /* pTSGrpParent */ pGrpConnectionPointsAnchored );

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpConnectionPointsAnchoredToGroups,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)) );
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    createTestGroupAddStandardShapesConnectionPointsAnchoredToGroups(pGrpConnectionPointsAnchoredToGroups);
    createTestGroupAddStandardShapesConnectionPointsAnchoredToGroupsModifications(pGrpConnectionPointsAnchoredToGroups);

    createTestStepSaveLoadFile(pGrpConnectionPointsAnchoredToGroups, 1);
#endif
#endif // TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED

    // Connection Points in Groups
    //----------------------------

#if TEST_STANDARDSHAPES_GROUPS == 1
#if TEST_STANDARDSHAPES_GROUPS_CONNECTIONPOINTS == 1

    ZS::Test::CTestStepGroup* pGrpGroupsConnections = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Group-Ungroup Connected Shapes",
        /* pTSGrpParent */ pGrpConnections);

    ZS::Test::CTestStepGroup* pGrpGroupsConnectionPointsNotAnchored = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " NotAnchored ConnectionPoints",
        /* pTSGrpParent */ pGrpGroupsConnections);

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpGroupsConnectionPointsNotAnchored,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)) );
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    createTestGroupAddStandardShapesGroupConnectionPointsNotAnchored(pGrpGroupsConnectionPointsNotAnchored);
    createTestStepSaveLoadFile(pGrpGroupsConnectionPointsNotAnchored, 3);

    ZS::Test::CTestStepGroup* pGrpGroupsConnectionPointsAnchored = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Anchored ConnectionPoints",
        /* pTSGrpParent */ pGrpGroupsConnections);

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpGroupsConnectionPointsAnchored,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)) );
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();

    createTestGroupAddStandardShapesGroupConnectionPointsAnchored(pGrpGroupsConnectionPointsAnchored);
    createTestStepSaveLoadFile(pGrpGroupsConnectionPointsAnchored, 1);

#endif
#endif // TEST_STANDARDSHAPES_GROUPS
}
