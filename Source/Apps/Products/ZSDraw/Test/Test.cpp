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

*******************************************************************************/

#include "Test/Test.h"
#include "Test/TestConfig.h"
#include "MainWindow.h"
#include "WidgetCentral.h"

#include "Electricity/ZSDrawGraphObjElectricity.h"
#include "Electricity/ZSDrawObjFactoryElectricity.h"
#include "QtWidgets/ZSDrawGraphObjWdgtCheckBox.h"
#include "QtWidgets/ZSDrawGraphObjWdgtComboBox.h"
#include "QtWidgets/ZSDrawGraphObjWdgtGroupBox.h"
#include "QtWidgets/ZSDrawGraphObjWdgtLabel.h"
#include "QtWidgets/ZSDrawGraphObjWdgtLineEdit.h"
#include "QtWidgets/ZSDrawGraphObjWdgtPushButton.h"
#include "QtWidgets/ZSDrawObjFactoryWdgt.h"

#include "ZSDraw/Common/ZSDrawAux.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSDraw/Widgets/Drawing/ZSDrawingView.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactories.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactory.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjConnectionLine.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjConnectionPoint.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjEllipse.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjGroup.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLabel.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryAngle.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryWidth.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryHeight.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryLength.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLabelGeometryPosition.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLine.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjPixmap.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjPolygon.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjRect.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjText.h"
#include "ZSTest/ZSTestStepGroup.h"
#include "ZSTest/ZSTestStep.h"
#include "ZSSysGUI/ZSSysGUIAux.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysErrLog.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysMath.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtCore/qdir.h>
#include <QtCore/qfileinfo.h>
#include <QtCore/qfile.h>
#include <QtCore/qmimedata.h>
#include <QtCore/qstandardpaths.h>
#include <QtCore/qtextstream.h>
#include <QtCore/qtimer.h>

#include <QtGui/qevent.h>

#if QT_VERSION < 0x050000
#include <QtGui/qapplication.h>
#include <QtGui/qaction.h>
#else
#include <QtWidgets/qapplication.h>
#include <QtWidgets/qaction.h>
#endif

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::System;
using namespace ZS::Draw;
using namespace ZS::Draw::Plugins::Electricity;
using namespace ZS::Draw::Plugins::QtWidgets;
using namespace ZS::PhysVal;
using namespace ZS::Apps::Products::Draw;
using namespace ZS::Apps::Test::Draw;


/*******************************************************************************
class CTest : public Test::CTest
*******************************************************************************/

QHash<QString, int> CTest::s_hshGraphObjsInstCounts = {
    { CObjFactory::c_strGroupNameStandardShapes + "::" + graphObjType2Str(EGraphObjTypeLine), 0},
    { CObjFactory::c_strGroupNameStandardShapes + "::" + graphObjType2Str(EGraphObjTypeRect), 0},
    { CObjFactory::c_strGroupNameStandardShapes + "::" + graphObjType2Str(EGraphObjTypeEllipse), 0},
    { CObjFactory::c_strGroupNameStandardShapes + "::" + graphObjType2Str(EGraphObjTypePolygon), 0},
    { CObjFactory::c_strGroupNameStandardShapes + "::" + graphObjType2Str(EGraphObjTypePolyline), 0},
    { CObjFactory::c_strGroupNameStandardShapes + "::" + graphObjType2Str(EGraphObjTypeText), 0},
    { CObjFactory::c_strGroupNameStandardShapes + "::" + graphObjType2Str(EGraphObjTypePixmap), 0},
    { CObjFactory::c_strGroupNameStandardShapes + "::" + graphObjType2Str(EGraphObjTypeGroup), 0},
    { CObjFactory::c_strGroupNameConnections + "::" + graphObjType2Str(EGraphObjTypeConnectionLine), 0},
    { CObjFactory::c_strGroupNameConnections + "::" + graphObjType2Str(EGraphObjTypeConnectionPoint), 0}
};

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CTest::CTest() :
//------------------------------------------------------------------------------
    ZS::Test::CTest("Apps-Products-Draw"),
    m_physValAngleSmallPlusSign(0.0, Units.Angle.Degree, 0.1),
    m_physValAngleBigPlusSign(0.0, Units.Angle.Degree, 0.1),
    m_physValAngleCheckmark(0.0, Units.Angle.Degree, 0.1),
    m_physValAngleSmallRect(0.0, Units.Angle.Degree, 0.1),
    m_physValAngleTopGroup(0.0, Units.Angle.Degree, 0.1)
{
    m_pTrcAdminObjDrawTestSteps = CTrcServer::GetTraceAdminObj(NameSpace(), ClassName(), "theTest");

    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "ctor",
        /* strAddInfo   */ "" );

} // ctor

//------------------------------------------------------------------------------
CTest::~CTest()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "dtor",
        /* strAddInfo   */ "" );

    SErrResultInfo errResultInfo = saveTestSteps();
    if (errResultInfo.isErrorResult()) {
        if(CErrLog::GetInstance() != nullptr) {
            CErrLog::GetInstance()->addEntry(errResultInfo);
        }
    }

    mthTracer.onAdminObjAboutToBeReleased();
    CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObjDrawTestSteps);
    m_pTrcAdminObjDrawTestSteps = nullptr;

    delete m_pPhysValLine1;
    m_pPhysValLine1 = nullptr;
    delete m_pPhysValLine2;
    m_pPhysValLine2 = nullptr;
    delete m_pPhysValLine3;
    m_pPhysValLine3 = nullptr;
    delete m_pPhysValLine4;
    m_pPhysValLine4 = nullptr;

    delete m_pPhysValLineSmallPlusSignVerticalLine;
    m_pPhysValLineSmallPlusSignVerticalLine = nullptr;
    delete m_pPhysValLineSmallPlusSignHorizontalLine;
    m_pPhysValLineSmallPlusSignHorizontalLine = nullptr;

    delete m_pPhysValLineBigPlusSignVerticalLine;
    m_pPhysValLineBigPlusSignVerticalLine = nullptr;
    delete m_pPhysValLineBigPlusSignHorizontalLine;
    m_pPhysValLineBigPlusSignHorizontalLine = nullptr;

    delete m_pPhysValLineCheckmarkLeftLine;
    m_pPhysValLineCheckmarkLeftLine = nullptr;
    delete m_pPhysValLineCheckmarkRightLine;
    m_pPhysValLineCheckmarkRightLine = nullptr;

    delete m_pPhysValLineSmallRectTopLine;
    m_pPhysValLineSmallRectTopLine = nullptr;
    delete m_pPhysValLineSmallRectRightLine;
    m_pPhysValLineSmallRectRightLine = nullptr;
    delete m_pPhysValLineSmallRectBottomLine;
    m_pPhysValLineSmallRectBottomLine = nullptr;
    delete m_pPhysValLineSmallRectLeftLine;
    m_pPhysValLineSmallRectLeftLine = nullptr;

    delete m_pPhysValRect1;
    m_pPhysValRect1 = nullptr;
    delete m_pPhysValRect2;
    m_pPhysValRect2 = nullptr;
    delete m_pPhysValRect3;
    m_pPhysValRect3 = nullptr;
    delete m_pPhysValRect4;
    m_pPhysValRect4 = nullptr;
    delete m_pPhysValRectBigCrossVerticalBar;
    m_pPhysValRectBigCrossVerticalBar = nullptr;
    delete m_pPhysValRectBigCrossHorizontalBar;
    m_pPhysValRectBigCrossHorizontalBar = nullptr;
    delete m_pPhysValRectSmallCross1VerticalBar;
    m_pPhysValRectSmallCross1VerticalBar = nullptr;
    delete m_pPhysValRectSmallCross1HorizontalBar;
    m_pPhysValRectSmallCross1HorizontalBar = nullptr;
    delete m_pPhysValRectSmallCross2VerticalBar;
    m_pPhysValRectSmallCross2VerticalBar = nullptr;
    delete m_pPhysValRectSmallCross2HorizontalBar;
    m_pPhysValRectSmallCross2HorizontalBar = nullptr;

    delete m_pPhysValRectEllipse1;
    m_pPhysValRectEllipse1 = nullptr;
    delete m_pPhysValRectEllipse2;
    m_pPhysValRectEllipse2 = nullptr;
    delete m_pPhysValRectEllipse3;
    m_pPhysValRectEllipse3 = nullptr;
    delete m_pPhysValRectEllipse4;
    m_pPhysValRectEllipse4 = nullptr;

    delete m_pPhysValRectText1;
    m_pPhysValRectText1 = nullptr;
    delete m_pPhysValRectText2;
    m_pPhysValRectText2 = nullptr;
    delete m_pPhysValRectText3;
    m_pPhysValRectText3 = nullptr;
    delete m_pPhysValRectText4;
    m_pPhysValRectText4 = nullptr;

    delete m_pPhysValPolygonOpenArrow;
    m_pPhysValPolygonOpenArrow = nullptr;
    delete m_pPhysValPolygonTriangle;
    m_pPhysValPolygonTriangle = nullptr;
    delete m_pPhysValPolygonStar1;
    m_pPhysValPolygonStar1 = nullptr;
    delete m_pPhysValPolygonStar2;
    m_pPhysValPolygonStar2 = nullptr;
    delete m_pPhysValPolygonStar3;
    m_pPhysValPolygonStar3 = nullptr;
    delete m_pPhysValPolygonStar4;
    m_pPhysValPolygonStar4 = nullptr;

    delete m_pPhysValRectPixmap1;
    m_pPhysValRectPixmap1 = nullptr;

    delete m_pPhysValConnectionPoint1;
    m_pPhysValConnectionPoint1 = nullptr;
    delete m_pPhysValConnectionPoint2;
    m_pPhysValConnectionPoint2 = nullptr;
    delete m_pPhysValConnectionPoint3;
    m_pPhysValConnectionPoint3 = nullptr;
    delete m_pPhysValConnectionPoint4;
    m_pPhysValConnectionPoint4 = nullptr;

    delete m_pPhysValPolygonConnectionLineCnctPt1CnctPt2;
    m_pPhysValPolygonConnectionLineCnctPt1CnctPt2 = nullptr;
    delete m_pPhysValPolygonConnectionLineCnctPt3CnctPt4;
    m_pPhysValPolygonConnectionLineCnctPt3CnctPt4 = nullptr;
    delete m_pPhysValPolygonConnectionLineCnctPt1CnctPt4;
    m_pPhysValPolygonConnectionLineCnctPt1CnctPt4 = nullptr;
    delete m_pPhysValPolygonConnectionLineCnctPt3CnctPt2;
    m_pPhysValPolygonConnectionLineCnctPt3CnctPt2 = nullptr;

    delete m_pPhysValPolygonConnectionLineLine1P2Line2P2;
    m_pPhysValPolygonConnectionLineLine1P2Line2P2 = nullptr;
    delete m_pPhysValPolygonConnectionLineLine2P1Line4P2;
    m_pPhysValPolygonConnectionLineLine2P1Line4P2 = nullptr;
    delete m_pPhysValPolygonConnectionLineLine4P1Line3P1;
    m_pPhysValPolygonConnectionLineLine4P1Line3P1 = nullptr;
    delete m_pPhysValPolygonConnectionLineLine3P2Line1P1;
    m_pPhysValPolygonConnectionLineLine3P2Line1P1 = nullptr;

    delete m_pPhysValPolygonConnectionLineRect1BottomCenterRect2TopCenter;
    m_pPhysValPolygonConnectionLineRect1BottomCenterRect2TopCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineRect1RightCenterRect4LeftCenter;
    m_pPhysValPolygonConnectionLineRect1RightCenterRect4LeftCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineRect3BottomCenterRect4TopCenter;
    m_pPhysValPolygonConnectionLineRect3BottomCenterRect4TopCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineRect3LeftCenterRect2RightCenter;
    m_pPhysValPolygonConnectionLineRect3LeftCenterRect2RightCenter = nullptr;

    delete m_pPhysValPolygonConnectionLineEllipse1BottomCenterEllipse2TopCenter;
    m_pPhysValPolygonConnectionLineEllipse1BottomCenterEllipse2TopCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineEllipse1RightCenterEllipse4LeftCenter;
    m_pPhysValPolygonConnectionLineEllipse1RightCenterEllipse4LeftCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineEllipse3BottomCenterEllipse4TopCenter;
    m_pPhysValPolygonConnectionLineEllipse3BottomCenterEllipse4TopCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineEllipse3LeftCenterEllipse2RightCenter;
    m_pPhysValPolygonConnectionLineEllipse3LeftCenterEllipse2RightCenter = nullptr;

    delete m_pPhysValPolygonConnectionLineStar1BottomCenterStar2TopCenter;
    m_pPhysValPolygonConnectionLineStar1BottomCenterStar2TopCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineStar2RightCenterStar4LeftCenter;
    m_pPhysValPolygonConnectionLineStar2RightCenterStar4LeftCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineStar4TopCenterStar3BottomCenter;
    m_pPhysValPolygonConnectionLineStar4TopCenterStar3BottomCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineStar3LeftCenterStar1RightCenter;
    m_pPhysValPolygonConnectionLineStar3LeftCenterStar1RightCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineStar1LineCenterPt1Pt2Star3LineCenterPt8Pt0;
    m_pPhysValPolygonConnectionLineStar1LineCenterPt1Pt2Star3LineCenterPt8Pt0 = nullptr;
    delete m_pPhysValPolygonConnectionLineStar2LineCenterPt4Pt5Star4LineCenterPt5Pt6;
    m_pPhysValPolygonConnectionLineStar2LineCenterPt4Pt5Star4LineCenterPt5Pt6 = nullptr;

    delete m_pPhysValPolygonConnectionLineText1BottomCenterText2TopCenter;
    m_pPhysValPolygonConnectionLineText1BottomCenterText2TopCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineText1RightCenterText4LeftCenter;
    m_pPhysValPolygonConnectionLineText1RightCenterText4LeftCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineText3BottomCenterText4TopCenter;
    m_pPhysValPolygonConnectionLineText3BottomCenterText4TopCenter = nullptr;
    delete m_pPhysValPolygonConnectionLineText3LeftCenterText2RightCenter;
    m_pPhysValPolygonConnectionLineText3LeftCenterText2RightCenter = nullptr;

    delete m_pPhysValRectGroup1;
    m_pPhysValRectGroup1 = nullptr;
    delete m_pPhysValRectGroup2;
    m_pPhysValRectGroup2 = nullptr;

    delete m_pPhysValRectSmallPlusSign;
    m_pPhysValRectSmallPlusSign = nullptr;
    delete m_pPhysValRectBigPlusSign;
    m_pPhysValRectBigPlusSign = nullptr;
    delete m_pPhysValRectCheckmark;
    m_pPhysValRectCheckmark = nullptr;
    delete m_pPhysValRectSmallRect;
    m_pPhysValRectSmallRect = nullptr;

    delete m_pPhysValRectCrosses;
    m_pPhysValRectCrosses = nullptr;
    delete m_pPhysValRectBigCross;
    m_pPhysValRectBigCross = nullptr;
    delete m_pPhysValRectSmallCross1;
    m_pPhysValRectSmallCross1 = nullptr;
    delete m_pPhysValRectSmallCross2;
    m_pPhysValRectSmallCross2 = nullptr;
    delete m_pPhysValRectPolygons;
    m_pPhysValRectPolygons = nullptr;
    delete m_pPhysValRectConnectionPoints;
    m_pPhysValRectConnectionPoints = nullptr;
    delete m_pPhysValRect1Rect2;
    m_pPhysValRect1Rect2 = nullptr;
    delete m_pPhysValRectTopGroup;
    m_pPhysValRectTopGroup = nullptr;

    delete m_pPhysValRectElectricityCapacitor1;
    m_pPhysValRectElectricityCapacitor1 = nullptr;
    delete m_pPhysValRectElectricityCapacitor2;
    m_pPhysValRectElectricityCapacitor2 = nullptr;
    delete m_pPhysValRectElectricityCapacitor3;
    m_pPhysValRectElectricityCapacitor3 = nullptr;
    delete m_pPhysValRectElectricityCapacitor4;
    m_pPhysValRectElectricityCapacitor4 = nullptr;

    delete m_pPhysValPolygonConnectionLineC1P2C2P1;
    m_pPhysValPolygonConnectionLineC1P2C2P1 = nullptr;

    delete m_pPhysValRectElectricityDiode1;
    m_pPhysValRectElectricityDiode1 = nullptr;
    delete m_pPhysValRectElectricityDiode2;
    m_pPhysValRectElectricityDiode2 = nullptr;
    delete m_pPhysValRectElectricityDiode3;
    m_pPhysValRectElectricityDiode3 = nullptr;
    delete m_pPhysValRectElectricityDiode4;
    m_pPhysValRectElectricityDiode4 = nullptr;

    delete m_pPhysValPolygonConnectionLineD1P2D2P1;
    m_pPhysValPolygonConnectionLineD1P2D2P1 = nullptr;

    delete m_pPhysValRectElectricityInductor1;
    m_pPhysValRectElectricityInductor1 = nullptr;
    delete m_pPhysValRectElectricityInductor2;
    m_pPhysValRectElectricityInductor2 = nullptr;
    delete m_pPhysValRectElectricityInductor3;
    m_pPhysValRectElectricityInductor3 = nullptr;
    delete m_pPhysValRectElectricityInductor4;
    m_pPhysValRectElectricityInductor4 = nullptr;

    delete m_pPhysValPolygonConnectionLineL1P2L2P1;
    m_pPhysValPolygonConnectionLineL1P2L2P1 = nullptr;

    delete m_pPhysValRectElectricityResistor1;
    m_pPhysValRectElectricityResistor1 = nullptr;
    delete m_pPhysValRectElectricityResistor2;
    m_pPhysValRectElectricityResistor2 = nullptr;
    delete m_pPhysValRectElectricityResistor3;
    m_pPhysValRectElectricityResistor3 = nullptr;
    delete m_pPhysValRectElectricityResistor4;
    m_pPhysValRectElectricityResistor4 = nullptr;

    delete m_pPhysValPolygonConnectionLineR1P2R2P1;
    m_pPhysValPolygonConnectionLineR1P2R2P1 = nullptr;

    delete m_pPhysValRectElectricitySwitch1;
    m_pPhysValRectElectricitySwitch1 = nullptr;
    delete m_pPhysValRectElectricitySwitch2;
    m_pPhysValRectElectricitySwitch2 = nullptr;
    delete m_pPhysValRectElectricitySwitch3;
    m_pPhysValRectElectricitySwitch3 = nullptr;
    delete m_pPhysValRectElectricitySwitch4;
    m_pPhysValRectElectricitySwitch4 = nullptr;

    delete m_pPhysValPolygonConnectionLineS1P2S2P1;
    m_pPhysValPolygonConnectionLineS1P2S2P1 = nullptr;

    delete m_pPhysValRectElectricityTransistor1;
    m_pPhysValRectElectricityTransistor1 = nullptr;
    delete m_pPhysValRectElectricityTransistor2;
    m_pPhysValRectElectricityTransistor2 = nullptr;
    delete m_pPhysValRectElectricityTransistor3;
    m_pPhysValRectElectricityTransistor3 = nullptr;
    delete m_pPhysValRectElectricityTransistor4;
    m_pPhysValRectElectricityTransistor4 = nullptr;

    delete m_pPhysValPolygonConnectionLineT1P2T2P1;
    m_pPhysValPolygonConnectionLineT1P2T2P1 = nullptr;

    delete m_pPhysValRectElectricityVoltageSource1;
    m_pPhysValRectElectricityVoltageSource1 = nullptr;
    delete m_pPhysValRectElectricityVoltageSource2;
    m_pPhysValRectElectricityVoltageSource2 = nullptr;
    delete m_pPhysValRectElectricityVoltageSource3;
    m_pPhysValRectElectricityVoltageSource3 = nullptr;
    delete m_pPhysValRectElectricityVoltageSource4;
    m_pPhysValRectElectricityVoltageSource4 = nullptr;

    delete m_pPhysValPolygonConnectionLineV1P2V2P1;
    m_pPhysValPolygonConnectionLineV1P2V2P1 = nullptr;

    delete m_pPhysValRectQtWidgetsCheckBox1;
    m_pPhysValRectQtWidgetsCheckBox1 = nullptr;
    delete m_pPhysValRectQtWidgetsCheckBox2;
    m_pPhysValRectQtWidgetsCheckBox2 = nullptr;
    delete m_pPhysValRectQtWidgetsCheckBox3;
    m_pPhysValRectQtWidgetsCheckBox3 = nullptr;
    delete m_pPhysValRectQtWidgetsCheckBox4;
    m_pPhysValRectQtWidgetsCheckBox4 = nullptr;

    delete m_pPhysValRectQtWidgetsComboBox1;
    m_pPhysValRectQtWidgetsComboBox1 = nullptr;
    delete m_pPhysValRectQtWidgetsComboBox2;
    m_pPhysValRectQtWidgetsComboBox2 = nullptr;
    delete m_pPhysValRectQtWidgetsComboBox3;
    m_pPhysValRectQtWidgetsComboBox3 = nullptr;
    delete m_pPhysValRectQtWidgetsComboBox4;
    m_pPhysValRectQtWidgetsComboBox4 = nullptr;

    delete m_pPhysValRectQtWidgetsGroupBox1;
    m_pPhysValRectQtWidgetsGroupBox1 = nullptr;
    delete m_pPhysValRectQtWidgetsGroupBox2;
    m_pPhysValRectQtWidgetsGroupBox2 = nullptr;
    delete m_pPhysValRectQtWidgetsGroupBox3;
    m_pPhysValRectQtWidgetsGroupBox3 = nullptr;
    delete m_pPhysValRectQtWidgetsGroupBox4;
    m_pPhysValRectQtWidgetsGroupBox4 = nullptr;

    delete m_pPhysValRectQtWidgetsLabel1;
    m_pPhysValRectQtWidgetsLabel1 = nullptr;
    delete m_pPhysValRectQtWidgetsLabel2;
    m_pPhysValRectQtWidgetsLabel2 = nullptr;
    delete m_pPhysValRectQtWidgetsLabel3;
    m_pPhysValRectQtWidgetsLabel3 = nullptr;
    delete m_pPhysValRectQtWidgetsLabel4;
    m_pPhysValRectQtWidgetsLabel4 = nullptr;

    delete m_pPhysValRectQtWidgetsLineEdit1;
    m_pPhysValRectQtWidgetsLineEdit1 = nullptr;
    delete m_pPhysValRectQtWidgetsLineEdit2;
    m_pPhysValRectQtWidgetsLineEdit2 = nullptr;
    delete m_pPhysValRectQtWidgetsLineEdit3;
    m_pPhysValRectQtWidgetsLineEdit3 = nullptr;
    delete m_pPhysValRectQtWidgetsLineEdit4;
    m_pPhysValRectQtWidgetsLineEdit4 = nullptr;

    delete m_pPhysValRectQtWidgetsPushButton1;
    m_pPhysValRectQtWidgetsPushButton1 = nullptr;
    delete m_pPhysValRectQtWidgetsPushButton2;
    m_pPhysValRectQtWidgetsPushButton2 = nullptr;
    delete m_pPhysValRectQtWidgetsPushButton3;
    m_pPhysValRectQtWidgetsPushButton3 = nullptr;
    delete m_pPhysValRectQtWidgetsPushButton4;
    m_pPhysValRectQtWidgetsPushButton4 = nullptr;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTest::setMainWindow( CMainWindow* i_pMainWindow )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString(i_pMainWindow == nullptr ? "null" : i_pMainWindow->objectName());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "setMainWindow",
        /* strAddInfo   */ strMthInArgs );

    m_pMainWindow = i_pMainWindow;
    m_pDrawingView = CWidgetCentral::GetInstance()->drawingView();
    m_pDrawingScene = CWidgetCentral::GetInstance()->drawingScene();

    initObjectCoors();
    createTestGroups();

    // Recall test step settings
    //--------------------------

    recallTestSteps();

    // Start with pixel drawing
    //-------------------------

    CDrawGridSettings gridSettings;
    gridSettings.setLinesVisible(true);
    gridSettings.setLinesDistMin(20);
    gridSettings.setLabelsVisible(true);
    gridSettings.setLabelsFont(QFont("Terminal"));

    CDrawingSize drawingSize;
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Pixels);
    drawingSize.setScreenResolutionInPxPerMM(1.0);
    drawingSize.setImageSize(CPhysVal(800, Units.Length.px, 1.0), CPhysVal(600, Units.Length.px, 1.0));
    m_pDrawingScene->setDrawingSize(drawingSize);
    m_pDrawingScene->setGridSettings(gridSettings);
}

/*==============================================================================
protected: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTest::createTestGroups()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroups",
        /* strAddInfo   */ "");

#if TEST_AUX_METHODS == 1
    createTestGroupAuxMethods(nullptr);
#endif

#if TEST_DRAWINGSIZE == 1
    createTestGroupDrawingSize(nullptr);
#endif

#if TEST_OBJECTCOORDINATES == 1
    createTestGroupObjectCoordinates(nullptr);
#endif

#if TEST_ADD_OBJECTS
    createTestGroupAddObjects(nullptr);
#endif

#if TEST_DRAW_OBJECTS
    createTestGroupDrawObjects(nullptr);
#endif
}

//------------------------------------------------------------------------------
void CTest::createTestGroupAuxMethods(ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupAuxMethods",
        /* strAddInfo   */ strMthInArgs);

    QStringList strlstExpectedValues;

    ZS::Test::CTestStepGroup* pGrpAuxMethods = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Auxiliary Math Methods",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    int iPrecision = 6;

    // getLineEndArrowPolygons
    //------------------------

    ZS::Test::CTestStep* pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " getLineEndArrowPolygons",
        /* strOperation    */ "Draw::getLineEndArrowPolygons",
        /* pGrpParent      */ pGrpAuxMethods,
        /* szDoTestStepFct */ SLOT(doTestStepGetLineEndArrowPolygons(ZS::Test::CTestStep*)));
    strlstExpectedValues.clear();
    // Horizontal line, Normal
    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(100.0, 100.0), QPointF(200.0, 100.0))},
        {"ArrowHeadBaseLineType", CEnumArrowHeadBaseLineType(EArrowHeadBaseLineType::Normal).toString()},
        {"ArrowHeadWidth", CEnumArrowHeadWidth(EArrowHeadWidth::Thin).toString()},
        {"ArrowHeadLength", CEnumArrowHeadLength(EArrowHeadLength::Medium).toString()},
        {"ResultValuesPrecision", iPrecision}
        });
    QPolygonF polygonLineStartArrowHead({
        QPointF(109.0, 103.0), QPointF(100.0, 100.0), QPointF(109.0, 97.0)
        });
    QPolygonF polygonLineEndArrowHead({
        QPointF(191.0, 97.0), QPointF(200.0, 100.0), QPointF(191.0, 103.0)
        });
    strlstExpectedValues.append(qPolygon2Str(polygonLineStartArrowHead, ", ", 'f', iPrecision));
    strlstExpectedValues.append(qPolygon2Str(polygonLineEndArrowHead, ", ", 'f', iPrecision));
    // Vertical line, Normal
    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(100.0, 100.0), QPointF(100.0, 200.0))},
        {"ArrowHeadBaseLineType", CEnumArrowHeadBaseLineType(EArrowHeadBaseLineType::Normal).toString()},
        {"ArrowHeadWidth", CEnumArrowHeadWidth(EArrowHeadWidth::Thin).toString()},
        {"ArrowHeadLength", CEnumArrowHeadLength(EArrowHeadLength::Medium).toString()},
        {"ResultValuesPrecision", iPrecision}
        });
    polygonLineStartArrowHead = QPolygonF({
        QPointF(97.0, 109.0), QPointF(100.0, 100.0), QPointF(103.0, 109.0)
        });
    polygonLineEndArrowHead = QPolygonF({
        QPointF(103.0, 191.0), QPointF(100.0, 200.0), QPointF(97.0, 191.0)
        });
    strlstExpectedValues.append(qPolygon2Str(polygonLineStartArrowHead, ", ", 'f', iPrecision));
    strlstExpectedValues.append(qPolygon2Str(polygonLineEndArrowHead, ", ", 'f', iPrecision));
    // Horizontal line, Indented
    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(100.0, 100.0), QPointF(200.0, 100.0))},
        {"ArrowHeadBaseLineType", CEnumArrowHeadBaseLineType(EArrowHeadBaseLineType::Indented).toString()},
        {"ArrowHeadWidth", CEnumArrowHeadWidth(EArrowHeadWidth::Thin).toString()},
        {"ArrowHeadLength", CEnumArrowHeadLength(EArrowHeadLength::Medium).toString()},
        {"ResultValuesPrecision", iPrecision}
        });
    polygonLineStartArrowHead = QPolygonF({
        QPointF(109.0, 103.0), QPointF(100.0, 100.0), QPointF(109.0, 97.0), QPointF(105.0, 100.0)
        });
    polygonLineEndArrowHead = QPolygonF({
        QPointF(191.0, 97.0), QPointF(200.0, 100.0), QPointF(191.0, 103.0), QPointF(195.0, 100.0)
        });
    strlstExpectedValues.append(qPolygon2Str(polygonLineStartArrowHead, ", ", 'f', iPrecision));
    strlstExpectedValues.append(qPolygon2Str(polygonLineEndArrowHead, ", ", 'f', iPrecision));
    // Vertical line, Indented
    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(100.0, 100.0), QPointF(100.0, 200.0))},
        {"ArrowHeadBaseLineType", CEnumArrowHeadBaseLineType(EArrowHeadBaseLineType::Indented).toString()},
        {"ArrowHeadWidth", CEnumArrowHeadWidth(EArrowHeadWidth::Thin).toString()},
        {"ArrowHeadLength", CEnumArrowHeadLength(EArrowHeadLength::Medium).toString()},
        {"ResultValuesPrecision", iPrecision}
        });
    polygonLineStartArrowHead = QPolygonF({
        QPointF(97.0, 109.0), QPointF(100.0, 100.0), QPointF(103.0, 109.0), QPointF(100.0, 105.0)
        });
    polygonLineEndArrowHead = QPolygonF({
        QPointF(103.0, 191.0), QPointF(100.0, 200.0), QPointF(97.0, 191.0), QPointF(100.0, 195.0)
        });
    strlstExpectedValues.append(qPolygon2Str(polygonLineStartArrowHead, ", ", 'f', iPrecision));
    strlstExpectedValues.append(qPolygon2Str(polygonLineEndArrowHead, ", ", 'f', iPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // getLineFromPolar
    //-----------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " getLineFromPolar",
        /* strOperation    */ "Draw::getLineFromPolar",
        /* pGrpParent      */ pGrpAuxMethods,
        /* szDoTestStepFct */ SLOT(doTestStepGetLineFromPolar(ZS::Test::CTestStep*)));
    strlstExpectedValues.clear();

    /*    P1 + (100/100)
              \
         100px \  45°
                \
                 \
                  + P2 */
    pTestStep->addDataRow({
        {"Length", "100.0 px"},
        {"Angle", "45.0 " + QString(Math::c_chSymbolDegree)},
        {"P1", QPointF(100.0, 100.0)},
        {"ResultValuesPrecision", iPrecision}
        });
    strlstExpectedValues.append(qLine2Str(QLineF(QPointF(100.0, 100.0), QPointF(170.710678, 170.710678)), ", ", 'f', iPrecision));
    /*           P2
                 /
           315° / 100px
               /
              /
             + P1 */
    pTestStep->addDataRow({
        {"Length", "100.0 px"},
        {"Angle", "315.0 " + QString(Math::c_chSymbolDegree)},
        {"P1", QPointF(100.0, 100.0)},
        {"ResultValuesPrecision", iPrecision}
        });
    strlstExpectedValues.append(qLine2Str(QLineF(QPointF(100.0, 100.0), QPointF(170.710678, 29.289322)), ", ", 'f', iPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // getPolarCoors
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " getPolarCoors",
        /* strOperation    */ "Draw::getPolarCoors",
        /* pGrpParent      */ pGrpAuxMethods,
        /* szDoTestStepFct */ SLOT(doTestStepGetPolarCoors(ZS::Test::CTestStep*)));
    SPolarCoors polarCoors;
    strlstExpectedValues.clear();

    /*    Pt *
             |
        270° | 50
             |
             + PtCenter */
    pTestStep->addDataRow({
        {"PtCenter", QPointF(100.0, 150.0)},
        {"Pt", QPointF(100.0, 100.0)}
        });
    polarCoors = SPolarCoors(50.0, 270.0);
    strlstExpectedValues.append(polarCoors.toString(true, ", "));

    /* PtCenter +
                |
             50 | 90°
                |
                * Pt */
    pTestStep->addDataRow({
        {"PtCenter", QPointF(100.0, 100.0)},
        {"Pt", QPointF(100.0, 150.0)}
        });
    polarCoors = SPolarCoors(50.0, 90.0);
    strlstExpectedValues.append(polarCoors.toString(true, ", "));

    pTestStep->setExpectedValues(strlstExpectedValues);

    // getPerpendicularLine
    //---------------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " getPerpendicularLine",
        /* strOperation    */ "Draw::getPerpendicularLine",
        /* pGrpParent      */ pGrpAuxMethods,
        /* szDoTestStepFct */ SLOT(doTestStepGetPerpendicularLine(ZS::Test::CTestStep*)));
    QLineF perpendicularLine;
    strlstExpectedValues.clear();
    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(100.0, 100.0), QPointF(200.0, 100.0))},
        {"Point", QPointF(100.0, 200.0)},
        {"MinLength", 100.0},
        {"ResultValuesPrecision", iPrecision}
        });
    strlstExpectedValues.append(qLine2Str(QLineF(QPointF(100.0, 200.0), QPointF(100.0, 100.0)), ", ", 'f', iPrecision));
    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(100.0, 100.0), QPointF(200.0, 100.0))},
        {"Point", QPointF(150.0, 200.0)},
        {"MinLength", 100.0},
        {"ResultValuesPrecision", iPrecision}
        });
    strlstExpectedValues.append(qLine2Str(QLineF(QPointF(150.0, 200.0), QPointF(150.0, 100.0)), ", ", 'f', iPrecision));
    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(100.0, 100.0), QPointF(200.0, 200.0))},
        {"Point", QPointF(200.0, 100.0)},
        {"MinLength", 100.0},
        {"ResultValuesPrecision", iPrecision}
        });
    strlstExpectedValues.append(qLine2Str(QLineF(QPointF(200.0, 100.0), QPointF(129.289322, 170.710678)), ", ", 'f', iPrecision));
    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(100.0, 100.0), QPointF(200.0, 200.0))},
        {"Point", QPointF(100.0, 200.0)},
        {"MinLength", 100.0},
        {"ResultValuesPrecision", iPrecision}
        });
    strlstExpectedValues.append(qLine2Str(QLineF(QPointF(100.0, 200.0), QPointF(170.710678, 129.289322)), ", ", 'f', iPrecision));
    pTestStep->setExpectedValues(strlstExpectedValues);

    // isLineHit
    //--------------

    SGraphObjHitInfo hitInfo;

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " isLineHit",
        /* strOperation    */ "Draw::isLineHit",
        /* pGrpParent      */ pGrpAuxMethods,
        /* szDoTestStepFct */ SLOT(doTestStepIsLineHit(ZS::Test::CTestStep*)));
    strlstExpectedValues.clear();

    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(0.0, 0.0), QPointF(100.0, 100.0))},
        {"Point", QPointF(-10.0, -10.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(0.0, 0.0), QPointF(100.0, 100.0))},
        {"Point", QPointF(0.0, 0.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::PolygonPoint;
    hitInfo.m_idxPolygonShapePoint = 0;
    hitInfo.m_ptHit = QPointF(0.0, 0.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(0.0, 0.0), QPointF(100.0, 100.0))},
        {"Point", QPointF(10.0, 10.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_idxLineSegment = 0;
    hitInfo.m_ptHit = QPointF(10.0, 10.0);
    hitInfo.m_cursor = Qt::SizeAllCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(0.0, 0.0), QPointF(100.0, 100.0))},
        {"Point", QPointF(50.0, 50.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 0;
    hitInfo.m_ptHit = QPointF(50.0, 50.0);
    hitInfo.m_cursor = Qt::SizeAllCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(0.0, 0.0), QPointF(100.0, 100.0))},
        {"Point", QPointF(90.0, 90.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_idxLineSegment = 0;
    hitInfo.m_ptHit = QPointF(90.0, 90.0);
    hitInfo.m_cursor = Qt::SizeAllCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(0.0, 0.0), QPointF(100.0, 100.0))},
        {"Point", QPointF(100.0, 100.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::PolygonPoint;
    hitInfo.m_idxPolygonShapePoint = 1;
    hitInfo.m_ptHit = QPointF(100.0, 100.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(0.0, 0.0), QPointF(100.0, 100.0))},
        {"Point", QPointF(110.0, 110.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(0.0, 0.0), QPointF(100.0, 100.0))},
        {"Point", QPointF(52.0, 48.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 0;
    hitInfo.m_ptHit = QPointF(50.0, 50.0);
    hitInfo.m_cursor = Qt::SizeAllCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(0.0, 0.0), QPointF(100.0, 100.0))},
        {"Point", QPointF(48.0, 52.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 0;
    hitInfo.m_ptHit = QPointF(50.0, 50.0);
    hitInfo.m_cursor = Qt::SizeAllCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(0.0, 0.0), QPointF(100.0, 100.0))},
        {"Point", QPointF(54.0, 46.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Line", QLineF(QPointF(0.0, 0.0), QPointF(100.0, 100.0))},
        {"Point", QPointF(46.0, 54.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->setExpectedValues(strlstExpectedValues);

    // isRectHit
    //--------------

    QRectF rect(QPointF(100.0, 100.0), QSizeF(100.0, 100.0));

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " isRectHit",
        /* strOperation    */ "Draw::isRectHit",
        /* pGrpParent      */ pGrpAuxMethods,
        /* szDoTestStepFct */ SLOT(doTestStepIsRectHit(ZS::Test::CTestStep*)));
    strlstExpectedValues.clear();

    pTestStep->addDataRow({
        {"Rect", rect},
        {"FillStyle", CEnumFillStyle(EFillStyle::None).toString()},
        {"Point", QPointF(150.0, 150.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Rect", rect},
        {"FillStyle", CEnumFillStyle(EFillStyle::SolidPattern).toString()},
        {"Point", QPointF(150.0, 150.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_ptHit = QPointF(150.0, 150.0);
    hitInfo.m_cursor = Qt::SizeAllCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->setExpectedValues(strlstExpectedValues);

    // isEllipseHit
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " isEllipseHit",
        /* strOperation    */ "Draw::isEllipseHit",
        /* pGrpParent      */ pGrpAuxMethods,
        /* szDoTestStepFct */ SLOT(doTestStepIsEllipseHit(ZS::Test::CTestStep*)));
    strlstExpectedValues.clear();

    pTestStep->addDataRow({
        {"Rect", rect},
        {"FillStyle", CEnumFillStyle(EFillStyle::None).toString()},
        {"Point", QPointF(150.0, 150.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Rect", rect},
        {"FillStyle", CEnumFillStyle(EFillStyle::SolidPattern).toString()},
        {"Point", QPointF(150.0, 150.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_ptHit = QPointF(150.0, 150.0);
    hitInfo.m_cursor = Qt::SizeAllCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->setExpectedValues(strlstExpectedValues);

    // isPolylineHit
    //--------------

    QPolygonF polygon({ QPointF(300.0, 200.0), QPointF(280.0, 250.0), QPointF(290.0, 300.0), QPointF(280.0, 350.0), QPointF(300.0, 400.0) });

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " isPolylineHit",
        /* strOperation    */ "Draw::isPolylineHit",
        /* pGrpParent      */ pGrpAuxMethods,
        /* szDoTestStepFct */ SLOT(doTestStepIsPolylineHit(ZS::Test::CTestStep*)));
    strlstExpectedValues.clear();

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(300.0, 200.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::PolygonPoint;
    hitInfo.m_idxPolygonShapePoint = 0;
    hitInfo.m_ptHit = QPointF(300.0, 200.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(290.0, 225.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 0;
    hitInfo.m_ptHit = QPointF(290.0, 225.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(280.0, 250.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::PolygonPoint;
    hitInfo.m_idxPolygonShapePoint = 1;
    hitInfo.m_ptHit = QPointF(280.0, 250.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(296.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(295.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(294.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(289.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(288.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 1;
    hitInfo.m_ptHit = QPointF(285.0, 275.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(287.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 1;
    hitInfo.m_ptHit = QPointF(285.0, 275.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(286.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 1;
    hitInfo.m_ptHit = QPointF(285.0, 275.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(285.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 1;
    hitInfo.m_ptHit = QPointF(285.0, 275.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(284.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 1;
    hitInfo.m_ptHit = QPointF(285.0, 275.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(283.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 1;
    hitInfo.m_ptHit = QPointF(285.0, 275.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(282.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 1;
    hitInfo.m_ptHit = QPointF(285.0, 275.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(282.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 1;
    hitInfo.m_ptHit = QPointF(285.0, 275.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(290.0, 300.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::PolygonPoint;
    hitInfo.m_idxPolygonShapePoint = 2;
    hitInfo.m_ptHit = QPointF(290.0, 300.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(285.0, 325.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 2;
    hitInfo.m_ptHit = QPointF(285.0, 325.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(280.0, 350.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::PolygonPoint;
    hitInfo.m_idxPolygonShapePoint = 3;
    hitInfo.m_ptHit = QPointF(280.0, 350.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(290.0, 375.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::LineCenterPoint;
    hitInfo.m_idxLineSegment = 3;
    hitInfo.m_ptHit = QPointF(290.0, 375.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(300.0, 400.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_selPt = ESelectionPoint::PolygonPoint;
    hitInfo.m_idxPolygonShapePoint = 4;
    hitInfo.m_ptHit = QPointF(300.0, 400.0);
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"Point", QPointF(294.0, 391.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_idxLineSegment = 3;
    hitInfo.m_ptHit = QPointF(296.1, 390.2); // intersection point at perpendicular line
    hitInfo.m_cursor = Qt::CrossCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->setExpectedValues(strlstExpectedValues);

    // isPolygonHit
    //--------------

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " isPolygonHit",
        /* strOperation    */ "Draw::isPolygonHit",
        /* pGrpParent      */ pGrpAuxMethods,
        /* szDoTestStepFct */ SLOT(doTestStepIsPolygonHit(ZS::Test::CTestStep*)));
    strlstExpectedValues.clear();

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"FillStyle", CEnumFillStyle(EFillStyle::None).toString()},
        {"Point", QPointF(296.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->addDataRow({
        {"Polygon", polygon},
        {"FillStyle", CEnumFillStyle(EFillStyle::SolidPattern).toString()},
        {"Point", QPointF(296.0, 275.0)},
        {"Tolerance", 3.0},
        {"ResultValuesPrecision", iPrecision}
        });
    hitInfo.reset();
    hitInfo.m_ptHit = QPointF(296.0, 275.0);
    hitInfo.m_cursor = Qt::SizeAllCursor;
    strlstExpectedValues.append(hitInfo.toString());

    pTestStep->setExpectedValues(strlstExpectedValues);
}

//------------------------------------------------------------------------------
void CTest::createTestGroupDrawingSize(ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupDrawingSize",
        /* strAddInfo   */ strMthInArgs);

    ZS::Test::CTestStepGroup* pGrpDrawingSize = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Drawing Size",
        /* pTSGrpParent */ i_pTestStepGroupParent);

    ZS::Test::CTestStep* pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " DrawingSize",
        /* strOperation    */ "DrawingSize",
        /* pGrpParent      */ pGrpDrawingSize,
        /* szDoTestStepFct */ SLOT(doTestStepDrawingSize(ZS::Test::CTestStep*)));
    pTestStep->setConfigValue("setScreenResolutionInPxPerMM", 3.5);

    QStringList strlstExpectedValues;
    strlstExpectedValues.append("IsValid: false, DimensionUnit: Pixels, YScale: TopDown, "
        "ScreenResolution: 3.5 px/mm, Size/mm {0.00, 0.00}, Size/px {0, 0}, "
        "Scale: 1:1, PaperSize: ?, Orientation: ?");
    pTestStep->setExpectedValues(strlstExpectedValues);

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " DrawingSize",
        /* strOperation    */ "DrawingSize",
        /* pGrpParent      */ pGrpDrawingSize,
        /* szDoTestStepFct */ SLOT(doTestStepDrawingSize(ZS::Test::CTestStep*)));
    pTestStep->setConfigValue("1: setScreenResolutionInPxPerMM", 3.5);
    pTestStep->setConfigValue("2: setDimensionUnit", CEnumScaleDimensionUnit(EScaleDimensionUnit::Pixels).toString());
    pTestStep->setConfigValue("3: setImageSize", "700, 350, 1.0, px");

    strlstExpectedValues.clear();
    strlstExpectedValues.append("IsValid: true, DimensionUnit: Pixels, YScale: TopDown, "
        "ScreenResolution: 3.5 px/mm, Size/mm {200.00, 100.00}, Size/px {700, 350}, "
        "Scale: 1:1, PaperSize: ?, Orientation: ?");
    pTestStep->setExpectedValues(strlstExpectedValues);

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " DrawingSize",
        /* strOperation    */ "DrawingSize",
        /* pGrpParent      */ pGrpDrawingSize,
        /* szDoTestStepFct */ SLOT(doTestStepDrawingSize(ZS::Test::CTestStep*)));
    pTestStep->setConfigValue("1: setScreenResolutionInPxPerMM", 3.5);
    pTestStep->setConfigValue("2: setDimensionUnit", CEnumScaleDimensionUnit(EScaleDimensionUnit::Metric).toString());
    pTestStep->setConfigValue("3: setMetricImageCoorsDecimals", 2);
    pTestStep->setConfigValue("4: setMetricUnit", "mm");
    pTestStep->setConfigValue("5: setScaleFactor", "1:1");
    pTestStep->setConfigValue("6: setYScaleAxisOrientation", CEnumYScaleAxisOrientation(EYScaleAxisOrientation::TopDown).toString());
    pTestStep->setConfigValue("7: setImageSize", "100, 100, 1.0, mm");

    strlstExpectedValues.clear();
    strlstExpectedValues.append("IsValid: true, DimensionUnit: Metric, YScale: TopDown, "
        "ScreenResolution: 3.5 px/mm, Size/mm {100.00, 100.00}, Size/px {351, 351}, "
        "Scale: 1:1, PaperSize: ?, Orientation: ?");
    pTestStep->setExpectedValues(strlstExpectedValues);
}

//------------------------------------------------------------------------------
void CTest::createTestGroupAddObjects(ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupAddObjects",
        /* strAddInfo   */ strMthInArgs);

    CDrawGridSettings gridSettings;
    gridSettings.setLinesVisible(true);
    gridSettings.setLinesDistMin(20);
    gridSettings.setLabelsVisible(true);
    gridSettings.setLabelsFont(QFont("Terminal"));

    CDrawingSize drawingSize;

    // For 100x100 pixel drawing we want to show that the right and bottom lines don't become visible.
    // But for this the painter must not use Antialiasing.
    const QMap<EGraphObjType, QPainter::RenderHints> mapGraphObjTypeRenderHints({
        {EGraphObjTypeLine, QPainter::RenderHints()}
        });

    ZS::Test::CTestStepGroup* pGrpAddObjects = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Add Objects",
        /* pTSGrpParent */ i_pTestStepGroupParent);

#if TEST_STANDARDSHAPES
    ZS::Test::CTestStepGroup* pGrpStandardShapes = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Standard Shapes",
        /* pTSGrpParent */ pGrpAddObjects);

#if TEST_PIXELS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Pixels);
    drawingSize.setScreenResolutionInPxPerMM(1.0);
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    drawingSize.setMetricImageCoorsDecimals(2);
    ZS::Test::CTestStepGroup* pGrpStandardShapesPixelsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Pixels Drawing",
        /* pTSGrpParent */ pGrpStandardShapes);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.px, 1.0), CPhysVal(600, Units.Length.px, 1.0));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpStandardShapesPixelsDrawing800x600px = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 px)",
        /* pTSGrpParent */ pGrpStandardShapesPixelsDrawing);

    createTestGroupPrepareScene(pGrpStandardShapesPixelsDrawing800x600px, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupAddStandardShapes(pGrpStandardShapesPixelsDrawing800x600px);
#endif
#endif // TEST_PIXELS_DRAWINGS

#if TEST_METRICS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Metric);
    drawingSize.setScreenResolutionInPxPerMM(1.0);
    drawingSize.setMetricUnit(Units.Length.mm);
    drawingSize.setMetricImageCoorsDecimals(1);
    ZS::Test::CTestStepGroup* pGrpStandardShapesMetricsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Metrics Drawing",
        /* pTSGrpParent */ pGrpStandardShapes);

#if TEST_YSCALE_TOPDOWN == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    ZS::Test::CTestStepGroup* pGrpStandardShapesMetricsDrawingYScaleTopDown = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale TopDown",
        /* pTSGrpParent */ pGrpStandardShapesMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.mm), CPhysVal(600, Units.Length.mm));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpStandardShapesMetricsDrawingYScaleTopDown800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 mm)",
        /* pTSGrpParent */ pGrpStandardShapesMetricsDrawingYScaleTopDown);

    createTestGroupPrepareScene(pGrpStandardShapesMetricsDrawingYScaleTopDown800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupAddStandardShapes(pGrpStandardShapesMetricsDrawingYScaleTopDown800x600mm);
#endif
#endif

#if TEST_YSCALE_BOTTOMUP == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::BottomUp);
    ZS::Test::CTestStepGroup* pGrpStandardShapesMetricsDrawingYScaleBottomUp = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale BottomUp",
        /* pTSGrpParent */ pGrpStandardShapesMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.mm), CPhysVal(600, Units.Length.mm));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpStandardShapesMetricsDrawingYScaleBottomUp800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 mm)",
        /* pTSGrpParent */ pGrpStandardShapesMetricsDrawingYScaleBottomUp);

    createTestGroupPrepareScene(pGrpStandardShapesMetricsDrawingYScaleBottomUp800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupAddStandardShapes(pGrpStandardShapesMetricsDrawingYScaleBottomUp800x600mm);
#endif
#endif
#endif // TEST_METRICS_DRAWINGS
#endif // TEST_STANDARDSHAPES

#if TEST_CONNECTIONS
    ZS::Test::CTestStepGroup* pGrpConnections = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Connections",
        /* pTSGrpParent */ pGrpAddObjects);

#if TEST_PIXELS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Pixels);
    drawingSize.setScreenResolutionInPxPerMM(1.0);
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    drawingSize.setMetricImageCoorsDecimals(2);
    ZS::Test::CTestStepGroup* pGrpConnectionsPixelsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Pixels Drawing",
        /* pTSGrpParent */ pGrpConnections);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.px, 1.0), CPhysVal(600, Units.Length.px, 1.0));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpConnectionsPixelsDrawing800x600px = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 px)",
        /* pTSGrpParent */ pGrpConnectionsPixelsDrawing);

    createTestGroupPrepareScene(pGrpConnectionsPixelsDrawing800x600px, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupAddConnections(pGrpConnectionsPixelsDrawing800x600px);
#endif
#endif // TEST_PIXELS_DRAWINGS

#if TEST_METRICS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Metric);
    drawingSize.setScreenResolutionInPxPerMM(1.0);
    drawingSize.setMetricUnit(Units.Length.mm);
    drawingSize.setMetricImageCoorsDecimals(1);
    ZS::Test::CTestStepGroup* pGrpConnectionsMetricsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Metrics Drawing",
        /* pTSGrpParent */ pGrpConnections);

#if TEST_YSCALE_TOPDOWN == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    ZS::Test::CTestStepGroup* pGrpConnectionsMetricsDrawingYScaleTopDown = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale TopDown",
        /* pTSGrpParent */ pGrpConnectionsMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.mm), CPhysVal(600, Units.Length.mm));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpConnectionsMetricsDrawingYScaleTopDown800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 mm)",
        /* pTSGrpParent */ pGrpConnectionsMetricsDrawingYScaleTopDown);

    createTestGroupPrepareScene(pGrpConnectionsMetricsDrawingYScaleTopDown800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupAddConnections(pGrpConnectionsMetricsDrawingYScaleTopDown800x600mm);
#endif
#endif

#if TEST_YSCALE_BOTTOMUP == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::BottomUp);
    ZS::Test::CTestStepGroup* pGrpConnectionsMetricsDrawingYScaleBottomUp = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale BottomUp",
        /* pTSGrpParent */ pGrpConnectionsMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.mm), CPhysVal(600, Units.Length.mm));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpConnectionsMetricsDrawingYScaleBottomUp800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 mm)",
        /* pTSGrpParent */ pGrpConnectionsMetricsDrawingYScaleBottomUp);

    createTestGroupPrepareScene(pGrpConnectionsMetricsDrawingYScaleBottomUp800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupAddConnections(pGrpConnectionsMetricsDrawingYScaleBottomUp800x600mm);
#endif
#endif
#endif // TEST_METRICS_DRAWINGS
#endif // TEST_CONNECTIONS

#if TEST_PLUGINS
    ZS::Test::CTestStepGroup* pGrpPlugins = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Plugins",
        /* pTSGrpParent */ pGrpAddObjects);

#if TEST_PIXELS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Pixels);
    drawingSize.setScreenResolutionInPxPerMM(1.0);
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    drawingSize.setMetricImageCoorsDecimals(2);
    ZS::Test::CTestStepGroup* pGrpPluginsPixelsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Pixels Drawing",
        /* pTSGrpParent */ pGrpPlugins);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.px, 1.0), CPhysVal(600, Units.Length.px, 1.0));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpPluginsPixelsDrawing800x600px = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 px)",
        /* pTSGrpParent */ pGrpPluginsPixelsDrawing);

    createTestGroupPrepareScene(pGrpPluginsPixelsDrawing800x600px, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupAddPlugins(pGrpPluginsPixelsDrawing800x600px);
#endif
#endif // TEST_PIXELS_DRAWINGS

#if TEST_METRICS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Metric);
    drawingSize.setMetricUnit(Units.Length.mm);
    drawingSize.setMetricImageCoorsDecimals(1);
    ZS::Test::CTestStepGroup* pGrpPluginsMetricsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Metrics Drawing",
        /* pTSGrpParent */ pGrpPlugins);

#if TEST_YSCALE_TOPDOWN == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    ZS::Test::CTestStepGroup* pGrpPluginsMetricsDrawingYScaleTopDown = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale TopDown",
        /* pTSGrpParent */ pGrpPluginsMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(200, Units.Length.mm), CPhysVal(150, Units.Length.mm));
    drawingSize.setScreenResolutionInPxPerMM(4.0);
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpPluginsMetricsDrawingYScaleTopDown800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(200 x 150 mm)",
        /* pTSGrpParent */ pGrpPluginsMetricsDrawingYScaleTopDown);

    createTestGroupPrepareScene(pGrpPluginsMetricsDrawingYScaleTopDown800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupAddPlugins(pGrpPluginsMetricsDrawingYScaleTopDown800x600mm);
#endif
#endif

#if TEST_YSCALE_BOTTOMUP == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::BottomUp);
    ZS::Test::CTestStepGroup* pGrpPluginsMetricsDrawingYScaleBottomUp = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale BottomUp",
        /* pTSGrpParent */ pGrpPluginsMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(200, Units.Length.mm), CPhysVal(150, Units.Length.mm));
    drawingSize.setScreenResolutionInPxPerMM(4.0);
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpPluginsMetricsDrawingYScaleBottomUp800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(200 x 150 mm)",
        /* pTSGrpParent */ pGrpPluginsMetricsDrawingYScaleBottomUp);

    createTestGroupPrepareScene(pGrpPluginsMetricsDrawingYScaleBottomUp800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupAddPlugins(pGrpPluginsMetricsDrawingYScaleBottomUp800x600mm);
#endif
#endif
#endif // TEST_METRICS_DRAWINGS
#endif // TEST_PLUGINS
}

//------------------------------------------------------------------------------
void CTest::createTestGroupAddPlugins(ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupAddPlugins",
        /* strAddInfo   */ strMthInArgs);

    ZS::Test::CTestStepGroup* pGrpPlugins = i_pTestStepGroupParent;

#if TEST_PLUGINS_ELECTRICITY == 1
    if (CObjFactories::isFactoryGroupRegistered(CObjFactoryElectricity::GroupName())) {
        createTestGroupAddPluginElectricityShapes(pGrpPlugins);
    }
#endif
#if TEST_PLUGINS_QTWIDGETS == 1
    if (CObjFactories::isFactoryGroupRegistered(CObjFactoryWdgt::GroupName())) {
        createTestGroupAddPluginQtWidgets(pGrpPlugins);
    }
#endif
}

//------------------------------------------------------------------------------
void CTest::createTestGroupDrawObjects(ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupDrawObjects",
        /* strAddInfo   */ strMthInArgs);

    CDrawGridSettings gridSettings;
    gridSettings.setLinesVisible(true);
    gridSettings.setLinesDistMin(20);
    gridSettings.setLabelsVisible(true);
    gridSettings.setLabelsFont(QFont("Terminal"));

    CDrawingSize drawingSize;

    // For 100x100 pixel drawing we want to show that the right and bottom lines don't become visible.
    // But for this the painter must not use Antialiasing.
    const QMap<EGraphObjType, QPainter::RenderHints> mapGraphObjTypeRenderHints({
        {EGraphObjTypeLine, QPainter::RenderHints()}
        });

    ZS::Test::CTestStepGroup* pGrpDrawObjects = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Draw Objects",
        /* pTSGrpParent */ i_pTestStepGroupParent);

#if TEST_STANDARDSHAPES
    ZS::Test::CTestStepGroup* pGrpStandardShapes = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Standard Shapes",
        /* pTSGrpParent */ pGrpDrawObjects);

#if TEST_PIXELS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Pixels);
    drawingSize.setScreenResolutionInPxPerMM(1.0);
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    drawingSize.setMetricImageCoorsDecimals(2);
    ZS::Test::CTestStepGroup* pGrpStandardShapesPixelsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Pixels Drawing",
        /* pTSGrpParent */ pGrpStandardShapes);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.px, 1.0), CPhysVal(600, Units.Length.px, 1.0));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpStandardShapesPixelsDrawing800x600px = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 px)",
        /* pTSGrpParent */ pGrpStandardShapesPixelsDrawing);

    createTestGroupPrepareScene(pGrpStandardShapesPixelsDrawing800x600px, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupDrawStandardShapes(pGrpStandardShapesPixelsDrawing800x600px);
#endif
#endif // TEST_PIXELS_DRAWINGS

#if TEST_METRICS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Metric);
    drawingSize.setScreenResolutionInPxPerMM(1.0);
    drawingSize.setMetricUnit(Units.Length.mm);
    drawingSize.setMetricImageCoorsDecimals(1);
    ZS::Test::CTestStepGroup* pGrpStandardShapesMetricsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Metrics Drawing",
        /* pTSGrpParent */ pGrpStandardShapes);

#if TEST_YSCALE_TOPDOWN == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    ZS::Test::CTestStepGroup* pGrpStandardShapesMetricsDrawingYScaleTopDown = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale TopDown",
        /* pTSGrpParent */ pGrpStandardShapesMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.mm), CPhysVal(600, Units.Length.mm));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpStandardShapesMetricsDrawingYScaleTopDown800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 mm)",
        /* pTSGrpParent */ pGrpStandardShapesMetricsDrawingYScaleTopDown);

    createTestGroupPrepareScene(pGrpStandardShapesMetricsDrawingYScaleTopDown800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupDrawStandardShapes(pGrpStandardShapesMetricsDrawingYScaleTopDown800x600mm);
#endif
#endif

#if TEST_YSCALE_BOTTOMUP == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::BottomUp);
    ZS::Test::CTestStepGroup* pGrpStandardShapesMetricsDrawingYScaleBottomUp = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale BottomUp",
        /* pTSGrpParent */ pGrpStandardShapesMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.mm), CPhysVal(600, Units.Length.mm));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpStandardShapesMetricsDrawingYScaleBottomUp800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 mm)",
        /* pTSGrpParent */ pGrpStandardShapesMetricsDrawingYScaleBottomUp);

    createTestGroupPrepareScene(pGrpStandardShapesMetricsDrawingYScaleBottomUp800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupDrawStandardShapes(pGrpStandardShapesMetricsDrawingYScaleBottomUp800x600mm);
#endif
#endif
#endif // TEST_METRICS_DRAWINGS
#endif // TEST_STANDARDSHAPES

#if TEST_CONNECTIONS
    ZS::Test::CTestStepGroup* pGrpConnections = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Connections",
        /* pTSGrpParent */ pGrpDrawObjects);

#if TEST_PIXELS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Pixels);
    drawingSize.setScreenResolutionInPxPerMM(1.0);
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    drawingSize.setMetricImageCoorsDecimals(2);
    ZS::Test::CTestStepGroup* pGrpConnectionsPixelsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Pixels Drawing",
        /* pTSGrpParent */ pGrpConnections);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.px, 1.0), CPhysVal(600, Units.Length.px, 1.0));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpConnectionsPixelsDrawing800x600px = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 px)",
        /* pTSGrpParent */ pGrpConnectionsPixelsDrawing);

    createTestGroupPrepareScene(pGrpConnectionsPixelsDrawing800x600px, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupDrawConnections(pGrpConnectionsPixelsDrawing800x600px);
#endif
#endif // TEST_PIXELS_DRAWINGS

#if TEST_METRICS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Metric);
    drawingSize.setScreenResolutionInPxPerMM(1.0);
    drawingSize.setMetricUnit(Units.Length.mm);
    drawingSize.setMetricImageCoorsDecimals(1);
    ZS::Test::CTestStepGroup* pGrpConnectionsMetricsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Metrics Drawing",
        /* pTSGrpParent */ pGrpConnections);

#if TEST_YSCALE_TOPDOWN == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    ZS::Test::CTestStepGroup* pGrpConnectionsMetricsDrawingYScaleTopDown = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale TopDown",
        /* pTSGrpParent */ pGrpConnectionsMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.mm), CPhysVal(600, Units.Length.mm));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpConnectionsMetricsDrawingYScaleTopDown800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 mm)",
        /* pTSGrpParent */ pGrpConnectionsMetricsDrawingYScaleTopDown);

    createTestGroupPrepareScene(pGrpConnectionsMetricsDrawingYScaleTopDown800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupDrawConnections(pGrpConnectionsMetricsDrawingYScaleTopDown800x600mm);
#endif
#endif

#if TEST_YSCALE_BOTTOMUP == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::BottomUp);
    ZS::Test::CTestStepGroup* pGrpConnectionsMetricsDrawingYScaleBottomUp = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale BottomUp",
        /* pTSGrpParent */ pGrpConnectionsMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.mm), CPhysVal(600, Units.Length.mm));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpConnectionsMetricsDrawingYScaleBottomUp800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 mm)",
        /* pTSGrpParent */ pGrpConnectionsMetricsDrawingYScaleBottomUp);

    createTestGroupPrepareScene(pGrpConnectionsMetricsDrawingYScaleBottomUp800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupDrawConnections(pGrpConnectionsMetricsDrawingYScaleBottomUp800x600mm);
#endif
#endif
#endif // TEST_METRICS_DRAWINGS
#endif // TEST_CONNECTIONS

#if TEST_PLUGINS
    ZS::Test::CTestStepGroup* pGrpPlugins = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Plugins",
        /* pTSGrpParent */ pGrpDrawObjects);

#if TEST_PIXELS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Pixels);
    drawingSize.setScreenResolutionInPxPerMM(1.0);
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    drawingSize.setMetricImageCoorsDecimals(2);
    ZS::Test::CTestStepGroup* pGrpPluginsPixelsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Pixels Drawing",
        /* pTSGrpParent */ pGrpPlugins);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(800, Units.Length.px, 1.0), CPhysVal(600, Units.Length.px, 1.0));
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpPluginsPixelsDrawing800x600px = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(800 x 600 px)",
        /* pTSGrpParent */ pGrpPluginsPixelsDrawing);

    createTestGroupPrepareScene(pGrpPluginsPixelsDrawing800x600px, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupDrawPlugins(pGrpPluginsPixelsDrawing800x600px);
#endif
#endif // TEST_PIXELS_DRAWINGS

#if TEST_METRICS_DRAWINGS == 1
    drawingSize.setDimensionUnit(EScaleDimensionUnit::Metric);
    drawingSize.setMetricUnit(Units.Length.mm);
    drawingSize.setMetricImageCoorsDecimals(1);
    ZS::Test::CTestStepGroup* pGrpPluginsMetricsDrawing = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Metrics Drawing",
        /* pTSGrpParent */ pGrpPlugins);

#if TEST_YSCALE_TOPDOWN == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::TopDown);
    ZS::Test::CTestStepGroup* pGrpPluginsMetricsDrawingYScaleTopDown = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale TopDown",
        /* pTSGrpParent */ pGrpPluginsMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(200, Units.Length.mm), CPhysVal(150, Units.Length.mm));
    drawingSize.setScreenResolutionInPxPerMM(4.0);
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpPluginsMetricsDrawingYScaleTopDown800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(200 x 150 mm)",
        /* pTSGrpParent */ pGrpPluginsMetricsDrawingYScaleTopDown);

    createTestGroupPrepareScene(pGrpPluginsMetricsDrawingYScaleTopDown800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupDrawPlugins(pGrpPluginsMetricsDrawingYScaleTopDown800x600mm);
#endif
#endif

#if TEST_YSCALE_BOTTOMUP == 1
    drawingSize.setYScaleAxisOrientation(EYScaleAxisOrientation::BottomUp);
    ZS::Test::CTestStepGroup* pGrpPluginsMetricsDrawingYScaleBottomUp = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Y-Scale BottomUp",
        /* pTSGrpParent */ pGrpPluginsMetricsDrawing);

#if TEST_DRAWINGSIZE_800x600 == 1
    drawingSize.setImageSize(CPhysVal(200, Units.Length.mm), CPhysVal(150, Units.Length.mm));
    drawingSize.setScreenResolutionInPxPerMM(4.0);
    // Must be set before creating test groups and test steps as the methods access the drawing scenes
    // drawing size to name test groups and steps and to parametrize the test steps.
    m_pDrawingScene->setDrawingSize(drawingSize);

    ZS::Test::CTestStepGroup* pGrpPluginsMetricsDrawingYScaleBottomUp800x600mm = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " DrawingSize(200 x 150 mm)",
        /* pTSGrpParent */ pGrpPluginsMetricsDrawingYScaleBottomUp);

    createTestGroupPrepareScene(pGrpPluginsMetricsDrawingYScaleBottomUp800x600mm, drawingSize, gridSettings, mapGraphObjTypeRenderHints);
    createTestGroupDrawPlugins(pGrpPluginsMetricsDrawingYScaleBottomUp800x600mm);
#endif
#endif
#endif // TEST_METRICS_DRAWINGS
#endif // TEST_PLUGINS
}

//------------------------------------------------------------------------------
void CTest::createTestGroupDrawPlugins(ZS::Test::CTestStepGroup* i_pTestStepGroupParent)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStepGroupParent->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupDrawPlugins",
        /* strAddInfo   */ strMthInArgs);

    ZS::Test::CTestStepGroup* pGrpPlugins = i_pTestStepGroupParent;

#if TEST_PLUGINS_ELECTRICITY == 1
    if (CObjFactories::isFactoryGroupRegistered(CObjFactoryElectricity::GroupName())) {
        createTestGroupDrawPluginElectricityShapes(pGrpPlugins);
    }
#endif
#if TEST_PLUGINS_QTWIDGETS == 1
    if (CObjFactories::isFactoryGroupRegistered(CObjFactoryWdgt::GroupName())) {
        createTestGroupDrawPluginQtWidgets(pGrpPlugins);
    }
#endif
}

//------------------------------------------------------------------------------
void CTest::createTestGroupPrepareScene(
    ZS::Test::CTestStepGroup* i_pTestStepGroupParent,
    const CDrawingSize& i_drawingSize,
    const CDrawGridSettings& i_gridSettings,
    const QMap<EGraphObjType, QPainter::RenderHints> i_mapGraphObjTypeRenderHints)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path()) +
                       ", DrawingSize {" + i_drawingSize.toString() + "}",
                       ", GridSettings {" + i_gridSettings.toString() + "}" +
                       ", RenderHints [" + QString::number(i_mapGraphObjTypeRenderHints.size()) + "]";
        if (i_mapGraphObjTypeRenderHints.size() > 0) {
            strMthInArgs += "(";
            for (const EGraphObjType graphObjType : i_mapGraphObjTypeRenderHints.keys()) {
                if (!strMthInArgs.endsWith("(")) strMthInArgs += ", ";
                strMthInArgs += "{" + graphObjType2Str(graphObjType) + ": " + GUI::qPainterRenderHints2Str(i_mapGraphObjTypeRenderHints[graphObjType]) + "}";
            }
            strMthInArgs += ")";
        }
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestGroupPrepareScene",
        /* strAddInfo   */ strMthInArgs );

    ZS::Test::CTestStep* pTestStep = nullptr;

    ZS::Test::CTestStepGroup* pGrpPrepareScene = new ZS::Test::CTestStepGroup(
        /* pTest        */ this,
        /* strName      */ "Group " + QString::number(ZS::Test::CTestStepGroup::testGroupCount()) + " Prepare Scene",
        /* pTSGrpParent */ i_pTestStepGroupParent );

    QSize sizeMainWindow(2000, 846);
    QString strMainWindowInfo = "{" + qSize2Str(sizeMainWindow) + " px}";
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " MainWindow.SetGeometry(" + strMainWindowInfo + ")",
        /* strOperation    */ "MainWindow.setGeometry(" + strMainWindowInfo + ")",
        /* pGrpParent      */ pGrpPrepareScene,
        /* szDoTestStepFct */ SLOT(doTestStepMainWindowSetGeometry(ZS::Test::CTestStep*)) );
    pTestStep->setConfigValue("Size", sizeMainWindow);
    pTestStep->setExpectedValue(qSize2Str(sizeMainWindow));

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " Clear Drawing",
        /* strOperation    */ "DrawingScene.clear",
        /* pGrpParent      */ pGrpPrepareScene,
        /* szDoTestStepFct */ SLOT(doTestStepClearDrawingScene(ZS::Test::CTestStep*)) );
    pTestStep->setExpectedValue("");

    //initInstCounts();
    //initObjectCoors();

    QString strDrawingSizeInfo = "{" + qSize2Str(i_drawingSize.imageSizeInPixels()) + "} px";
    if (i_drawingSize.dimensionUnit() == EScaleDimensionUnit::Metric) {
        CPhysValSize physValSize(*m_pDrawingScene, i_drawingSize.metricImageWidth(), i_drawingSize.metricImageHeight());
        strDrawingSizeInfo += " " + i_drawingSize.dimensionUnit().toString()
            + " " + i_drawingSize.yScaleAxisOrientation().toString()
            + " {" + physValSize.toString() + "} " + physValSize.unit().symbol();
    }
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " SetDrawingSize(" + strDrawingSizeInfo + ")",
        /* strOperation    */ "DrawingScene.setDrawingSize(" + strDrawingSizeInfo + ")",
        /* pGrpParent      */ pGrpPrepareScene,
        /* szDoTestStepFct */ SLOT(doTestStepSetDrawingSize(ZS::Test::CTestStep*)) );
    pTestStep->setConfigValue(
        XmlStreamParser::c_strXmlElemNameDimensionUnit, i_drawingSize.dimensionUnit().toString());
    pTestStep->setConfigValue(
        XmlStreamParser::c_strXmlElemNameScreenResolutionPxPerMilliMeter, i_drawingSize.screenResolutionInPxPerMM());
    if (i_drawingSize.dimensionUnit() == EScaleDimensionUnit::Pixels) {
        pTestStep->setConfigValue(
            XmlStreamParser::c_strXmlElemNameWidth, i_drawingSize.imageWidthInPixels());
        pTestStep->setConfigValue(
            XmlStreamParser::c_strXmlElemNameHeight, i_drawingSize.imageHeightInPixels());
    }
    else {
        pTestStep->setConfigValue(
            XmlStreamParser::c_strXmlElemNameUnit, i_drawingSize.metricUnit().symbol());
        pTestStep->setConfigValue(
            XmlStreamParser::c_strXmlElemNameMetricImageCoorsDecimals, i_drawingSize.metricImageCoorsDecimals());
        pTestStep->setConfigValue(
            XmlStreamParser::c_strXmlElemNameWidth, i_drawingSize.metricImageWidth().getVal());
        pTestStep->setConfigValue(
            XmlStreamParser::c_strXmlElemNameHeight, i_drawingSize.metricImageHeight().getVal());
        pTestStep->setConfigValue(
            XmlStreamParser::c_strXmlElemNameYScaleAxisOrientation, i_drawingSize.yScaleAxisOrientation().toString());
    }
    pTestStep->setExpectedValue(i_drawingSize.toString());

    QString strGridSettingsInfo = "Lines {" + QString(i_gridSettings.areLinesVisible() ? "Visible" : "Invisible") +
        ", MinDist: " + QString::number(i_gridSettings.linesDistMin()) + " px}" +
        ", Labels {" + QString(i_gridSettings.areLabelsVisible() ? "Visible" : "Invisible") + "}";
    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " SetGridSettings(" + strGridSettingsInfo + ")",
        /* strOperation    */ "DrawingScene.setGridSettings(" + strGridSettingsInfo + ")",
        /* pGrpParent      */ pGrpPrepareScene,
        /* szDoTestStepFct */ SLOT(doTestStepSetGridSettings(ZS::Test::CTestStep*)) );
    pTestStep->setConfigValue(
        XmlStreamParser::c_strXmlElemNameLinesVisible, i_gridSettings.areLinesVisible());
    pTestStep->setConfigValue(
        XmlStreamParser::c_strXmlElemNameLinesDistMin, i_gridSettings.linesDistMin());
    pTestStep->setConfigValue(
        XmlStreamParser::c_strXmlElemNameLabelsVisible, i_gridSettings.areLabelsVisible());
    pTestStep->setConfigValue(
        XmlStreamParser::c_strXmlElemNameFont, i_gridSettings.labelsFont().family());
    pTestStep->setExpectedValue(i_gridSettings.toString());

    pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " SetPainterRenderHints",
        /* strOperation    */ "GraphObjTypes.setPainterRenderHints",
        /* pGrpParent      */ pGrpPrepareScene,
        /* szDoTestStepFct */ SLOT(doTestStepSetPainterRenderHints(ZS::Test::CTestStep*)) );
    for (const EGraphObjType graphObjType : i_mapGraphObjTypeRenderHints.keys()) {
        pTestStep->addDataRow({
            {"GraphObjType", graphObjType2Str(graphObjType)},
            {"PainterRenderHints", static_cast<uint>(i_mapGraphObjTypeRenderHints[graphObjType])}
        });
    }
    pTestStep->setExpectedValue("");

    initInstCounts();
    initObjectCoors();
}

//------------------------------------------------------------------------------
void CTest::createTestStepSaveLoadFile(ZS::Test::CTestStepGroup* i_pTestStepGroupParent, int i_iResultValuesPrecision)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Parent: " + QString(i_pTestStepGroupParent == nullptr ? "nullptr" : i_pTestStepGroupParent->path());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createTestStepSaveLoadFile",
        /* strAddInfo   */ strMthInArgs );

    QString strAbsDirPath =
        QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + QDir::separator() + "Test";
    QString strFileName;
    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    if (drawingSize.dimensionUnit() == EScaleDimensionUnit::Pixels) {
        strFileName = QString::number(drawingSize.imageWidthInPixels()) + "x" +
                      QString::number(drawingSize.imageHeightInPixels()) + "px.xml";
    }
    else {
        strFileName = QString::number(static_cast<int>(drawingSize.metricImageWidth().getVal())) + "x" +
                      QString::number(static_cast<int>(drawingSize.metricImageHeight().getVal())) +
                      drawingSize.metricUnit().symbol() + "-" + drawingSize.yScaleAxisOrientation().toString() + ".xml";
    }

    ZS::Test::CTestStep* pTestStep = new ZS::Test::CTestStep(
        /* pTest           */ this,
        /* strName         */ "Step " + QString::number(ZS::Test::CTestStep::testStepCount()) + " SaveLoadFile",
        /* strOperation    */ "DrawingScene.save.load(" + strAbsDirPath + "/" + strFileName + ")",
        /* pGrpParent      */ i_pTestStepGroupParent,
        /* szDoTestStepFct */ SLOT(doTestStepSaveLoadFile(ZS::Test::CTestStep*)) );
    pTestStep->setConfigValue("AbsDirPath", strAbsDirPath);
    pTestStep->setConfigValue("FileName", strFileName);
    pTestStep->setConfigValue("ResultValuesPrecision", i_iResultValuesPrecision);
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CTest::doTestStepGetLineEndArrowPolygons(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepGetLineEndArrowPolygons",
        /* strAddInfo   */ strMthInArgs );

    QLineF line;
    CDrawSettings drawSettingsArrowHeads(EGraphObjTypePolygon);
    drawSettingsArrowHeads.setLineEndStyle(ELinePoint::Start, ELineEndStyle::ArrowHead);
    drawSettingsArrowHeads.setLineEndStyle(ELinePoint::End, ELineEndStyle::ArrowHead);
    int iPrecision = -1;
    QStringList strlstResultValues;

    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        line = dataRow["Line"].toLineF();
        if (dataRow.contains("ArrowHeadBaseLineType")) {
            CEnumArrowHeadBaseLineType arrowHeadBaseLineType = dataRow["ArrowHeadBaseLineType"].toString();
            drawSettingsArrowHeads.setArrowHeadBaseLineType(ELinePoint::Start, arrowHeadBaseLineType);
            drawSettingsArrowHeads.setArrowHeadBaseLineType(ELinePoint::End, arrowHeadBaseLineType);
        }
        if (dataRow.contains("ArrowHeadWidth")) {
            CEnumArrowHeadWidth arrowHeadWidth = dataRow["ArrowHeadWidth"].toString();
            drawSettingsArrowHeads.setArrowHeadWidth(ELinePoint::Start, arrowHeadWidth);
            drawSettingsArrowHeads.setArrowHeadWidth(ELinePoint::End, arrowHeadWidth);
        }
        if (dataRow.contains("ArrowHeadLength")) {
            CEnumArrowHeadLength arrowHeadLength = dataRow["ArrowHeadLength"].toString();
            drawSettingsArrowHeads.setArrowHeadLength(ELinePoint::Start, arrowHeadLength);
            drawSettingsArrowHeads.setArrowHeadLength(ELinePoint::End, arrowHeadLength);
        }
        if (dataRow.contains("ResultValuesPrecision")) {
            iPrecision = dataRow["ResultValuesPrecision"].toInt();
        }
        QPolygonF polygonLineStartArrowHead;
        QPolygonF polygonLineEndArrowHead;
        ZS::Draw::getLineEndArrowPolygons(line, drawSettingsArrowHeads, &polygonLineStartArrowHead, &polygonLineEndArrowHead);
        strlstResultValues.append(qPolygon2Str(polygonLineStartArrowHead, ", ", 'f', iPrecision));
        strlstResultValues.append(qPolygon2Str(polygonLineEndArrowHead, ", ", 'f', iPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepGetLineFromPolar(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepGetLineFromPolar",
        /* strAddInfo   */ strMthInArgs );

    QStringList strlstResultValues;

    CPhysVal physValLength(Units.Length.px);
    CPhysVal physValAngle(Units.Angle.Degree);

    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        physValLength = dataRow["Length"].toString();
        physValAngle = dataRow["Angle"].toString();
        QPointF p1 = dataRow["P1"].toPointF();
        int iPrecision = 1;
        if (dataRow.contains("ResultValuesPrecision")) {
            iPrecision = dataRow["ResultValuesPrecision"].toInt();
        }
        SPolarCoors polarCoors(physValLength.getVal(Units.Length.px), physValAngle.getVal(Units.Angle.Degree));
        QLineF lineResult = ZS::Draw::getLineFromPolar(p1, polarCoors);
        strlstResultValues.append(qLine2Str(lineResult, ", ", 'f', iPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepGetPolarCoors(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepGetPolarCoors",
        /* strAddInfo   */ strMthInArgs );

    QStringList strlstResultValues;
    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        QPointF ptCenter = dataRow["PtCenter"].toPointF();
        QPointF pt = dataRow["Pt"].toPointF();
        SPolarCoors polarCoors = ZS::Draw::getPolarCoors(pt, ptCenter);
        strlstResultValues.append(polarCoors.toString(true, ", "));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepGetPerpendicularLine(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepGetPerpendicularLine",
        /* strAddInfo   */ strMthInArgs );

    QStringList strlstResultValues;
    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        QLineF line = dataRow["Line"].toLineF();
        QPointF pt = dataRow["Point"].toPointF();
        double fMinLength  = dataRow["MinLength"].toDouble();
        int iPrecision = 1;
        if (dataRow.contains("ResultValuesPrecision")) {
            iPrecision = dataRow["ResultValuesPrecision"].toInt();
        }
        QLineF lineResult = ZS::Draw::getPerpendicularLine(line, pt, fMinLength);
        strlstResultValues.append(qLine2Str(lineResult, ", ", 'f', iPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepIsLineHit(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepIsLineHit",
        /* strAddInfo   */ strMthInArgs );

    QStringList strlstResultValues;
    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        QLineF line = dataRow["Line"].toLineF();
        QPointF pt = dataRow["Point"].toPointF();
        double fTolerance = dataRow["Tolerance"].toDouble();
        int iPrecision = 1;
        if (dataRow.contains("ResultValuesPrecision")) {
            iPrecision = dataRow["ResultValuesPrecision"].toInt();
        }
        SGraphObjHitInfo hitInfoResult;
        bool bIsHit = ZS::Draw::isLineHit(line, pt, fTolerance, &hitInfoResult);
        strlstResultValues.append(hitInfoResult.toString());
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepIsRectHit(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepIsRectHit",
        /* strAddInfo   */ strMthInArgs );

    QStringList strlstResultValues;
    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        QRectF rect = dataRow["Rect"].toRectF();
        CEnumFillStyle fillStyle = dataRow["FillStyle"].toString();
        QPointF pt = dataRow["Point"].toPointF();
        double fTolerance = dataRow["Tolerance"].toDouble();
        int iPrecision = 1;
        if (dataRow.contains("ResultValuesPrecision")) {
            iPrecision = dataRow["ResultValuesPrecision"].toInt();
        }
        SGraphObjHitInfo hitInfoResult;
        bool bIsHit = ZS::Draw::isRectHit(rect, fillStyle, pt, fTolerance, &hitInfoResult);
        strlstResultValues.append(hitInfoResult.toString());
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepIsEllipseHit(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepIsEllipseHit",
        /* strAddInfo   */ strMthInArgs );

    QStringList strlstResultValues;
    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        QRectF rect = dataRow["Rect"].toRectF();
        CEnumFillStyle fillStyle = dataRow["FillStyle"].toString();
        QPointF pt = dataRow["Point"].toPointF();
        double fTolerance = dataRow["Tolerance"].toDouble();
        int iPrecision = 1;
        if (dataRow.contains("ResultValuesPrecision")) {
            iPrecision = dataRow["ResultValuesPrecision"].toInt();
        }
        SGraphObjHitInfo hitInfoResult;
        bool bIsHit = ZS::Draw::isEllipseHit(rect, fillStyle, pt, fTolerance, &hitInfoResult);
        strlstResultValues.append(hitInfoResult.toString());
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepIsPolylineHit(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepIsPolylineHit",
        /* strAddInfo   */ strMthInArgs );

    QStringList strlstResultValues;
    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        QPolygonF polygon = dataRow["Polygon"].value<QPolygonF>();
        QPointF pt = dataRow["Point"].toPointF();
        double fTolerance = dataRow["Tolerance"].toDouble();
        int iPrecision = 1;
        if (dataRow.contains("ResultValuesPrecision")) {
            iPrecision = dataRow["ResultValuesPrecision"].toInt();
        }
        SGraphObjHitInfo hitInfoResult;
        bool bIsHit = ZS::Draw::isPolylineHit(polygon, pt, fTolerance, &hitInfoResult);
        strlstResultValues.append(hitInfoResult.toString());
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepIsPolygonHit(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepIsPolygonHit",
        /* strAddInfo   */ strMthInArgs );

    QStringList strlstResultValues;
    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        QPolygonF polygon = dataRow["Polygon"].value<QPolygonF>();
        CEnumFillStyle fillStyle = dataRow["FillStyle"].toString();
        QPointF pt = dataRow["Point"].toPointF();
        double fTolerance = dataRow["Tolerance"].toDouble();
        int iPrecision = 1;
        if (dataRow.contains("ResultValuesPrecision")) {
            iPrecision = dataRow["ResultValuesPrecision"].toInt();
        }
        SGraphObjHitInfo hitInfoResult;
        bool bIsHit = ZS::Draw::isPolygonHit(polygon, fillStyle, pt, fTolerance, &hitInfoResult);
        strlstResultValues.append(hitInfoResult.toString());
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepDrawingSize(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepDrawingSize",
        /* strAddInfo   */ strMthInArgs );

    CDrawingSize drawingSize;

    QStringList strlstConfigValueKeys = i_pTestStep->getConfigValueKeys();
    QStringList strlstMethodCallsSorted;

    for (const QString& strKey : strlstConfigValueKeys) {
        QStringList strlst = strKey.split(":");
        if (strlst.size() == 2) {
            bool bOk = false;
            int iNr = strlst[0].toInt(&bOk);
            if (bOk && iNr >= 0) {
                while (strlstMethodCallsSorted.size() < (iNr+1)) {
                    strlstMethodCallsSorted.append("");
                }
                strlstMethodCallsSorted[iNr] = strKey;
            }
        }
        else {
            strlstMethodCallsSorted.append(strKey);
        }
    }
    for (const QString& strKey : strlstMethodCallsSorted) {
        QString strConfigValue = i_pTestStep->getConfigValue(strKey).toString();
        if (strKey.contains("setDimensionUnit", Qt::CaseInsensitive)) {
            CEnumScaleDimensionUnit dimensionUnit = strConfigValue;
            drawingSize.setDimensionUnit(dimensionUnit);
        }
        if (strKey.contains("setScreenResolutionInPxPerMM", Qt::CaseInsensitive)) {
            double fRes_px_mm = strConfigValue.toDouble();
            drawingSize.setScreenResolutionInPxPerMM(fRes_px_mm);
        }
        if (strKey.contains("setMetricImageCoorsDecimals", Qt::CaseInsensitive)) {
            int iDecimals = strConfigValue.toInt();
            drawingSize.setMetricImageCoorsDecimals(iDecimals);
        }
        if (strKey.contains("setMetricUnit", Qt::CaseInsensitive)) {
            CUnit unit = strConfigValue.simplified();
            drawingSize.setMetricUnit(unit);
        }
        if (strKey.contains("setNormedPaperSize", Qt::CaseInsensitive)) {
            CEnumNormedPaperSize paperSize = strConfigValue;
            drawingSize.setNormedPaperSize(paperSize);
        }
        if (strKey.contains("setNormedPaperOrientation", Qt::CaseInsensitive)) {
            CEnumOrientation orientation = strConfigValue;
            drawingSize.setNormedPaperOrientation(orientation);
        }
        if (strKey.contains("setScaleFactor", Qt::CaseInsensitive)) {
            QStringList strlstFactor = strConfigValue.split(":");
            if (strlstFactor.size() == 2) {
                bool bDividendOk = false;
                bool bDivisorOk = false;
                int iDividend = strlstFactor[0].toInt(&bDividendOk);
                int iDivisor = strlstFactor[1].toInt(&bDivisorOk);
                if (bDividendOk && iDividend > 0 && bDivisorOk && iDivisor > 0) {
                    drawingSize.setScaleFactor(iDividend, iDivisor);
                }
            }
        }
        if (strKey.contains("setYScaleAxisOrientation", Qt::CaseInsensitive)) {
            CEnumYScaleAxisOrientation yScaleAxisOrientation = strConfigValue;
            drawingSize.setYScaleAxisOrientation(yScaleAxisOrientation);
        }
        if (strKey.contains("setImageSize", Qt::CaseInsensitive)) {
            QStringList strlstImageSize = strConfigValue.split(",");
            if (strlstImageSize.size() == 4) {
                bool bWidthOk = false;
                double fWidth = strlstImageSize[0].toDouble(&bWidthOk);
                bool bHeightOk = false;
                double fHeight = strlstImageSize[1].toDouble(&bHeightOk);
                bool bResolutionOk = false;
                double fResolution = strlstImageSize[2].toDouble(&bResolutionOk);
                CUnit unit = strlstImageSize[3].simplified();
                if (bWidthOk && bHeightOk && bResolutionOk) {
                    drawingSize.setImageSize(CPhysValSize(*m_pDrawingScene, fWidth, fHeight, unit));
                }
            }
        }
    }

    QStringList strlstResultValues;
    strlstResultValues.append(drawingSize.toString());
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepMainWindowSetGeometry(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepMainWindowSetGeometry",
        /* strAddInfo   */ strMthInArgs );

    QSize size = i_pTestStep->getConfigValue("Size").toSize();

    QRect rectMainWindow = m_pMainWindow->geometry();
    rectMainWindow.setSize(size);
    m_pMainWindow->setGeometry(rectMainWindow);

    QString strResultValue = qSize2Str(m_pMainWindow->size());
    i_pTestStep->setResultValue(strResultValue);
}

//------------------------------------------------------------------------------
void CTest::doTestStepClearDrawingScene(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepClearDrawingScene",
        /* strAddInfo   */ strMthInArgs );

    m_pDrawingScene->clear();
    m_pDrawingScene->removeAndDeleteAllPhysValShapes();

    initInstCounts();
    initObjectCoors();

    i_pTestStep->setResultValue("");
}

//------------------------------------------------------------------------------
void CTest::doTestStepSetDrawingSize(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepSetDrawingSize",
        /* strAddInfo   */ strMthInArgs );

#pragma message(__TODO__"Test with different scale factors")

    CDrawingSize drawingSize;
    drawingSize.setDimensionUnit(
        i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameDimensionUnit).toString());
    if (i_pTestStep->hasConfigValue(XmlStreamParser::c_strXmlElemNameScreenResolutionPxPerMilliMeter)) {
        double fResPxPerMM = i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameScreenResolutionPxPerMilliMeter).toDouble();
        drawingSize.setScreenResolutionInPxPerMM(fResPxPerMM);
    }
    if (drawingSize.dimensionUnit() == EScaleDimensionUnit::Pixels) {
        int cxWidth = i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameWidth).toInt();
        int cyHeight = i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameHeight).toInt();
        drawingSize.setImageSize(CPhysVal(cxWidth, Units.Length.px), CPhysVal(cyHeight, Units.Length.px));
    }
    else {
        CUnit unit = drawingSize.metricUnit();
        if (i_pTestStep->hasConfigValue(XmlStreamParser::c_strXmlElemNameUnit)) {
            unit = i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameUnit).toString();
            drawingSize.setMetricUnit(unit);
        }
        if (i_pTestStep->hasConfigValue(XmlStreamParser::c_strXmlElemNameMetricImageCoorsDecimals)) {
            int iDecimals = i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameMetricImageCoorsDecimals).toInt();
            drawingSize.setMetricImageCoorsDecimals(iDecimals);
        }
        double fxWidth = i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameWidth).toDouble();
        double fyHeight = i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameHeight).toDouble();
        drawingSize.setImageSize(CPhysVal(fxWidth, unit), CPhysVal(fyHeight, unit));
        bool bOk = false;
        if (i_pTestStep->hasConfigValue(XmlStreamParser::c_strXmlElemNameYScaleAxisOrientation)) {
            CEnumYScaleAxisOrientation eYScaleOrientation = CEnumYScaleAxisOrientation::fromString(
                i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameYScaleAxisOrientation).toString(), &bOk);
            if (bOk) {
                drawingSize.setYScaleAxisOrientation(eYScaleOrientation);
            }
        }
    }

    m_pDrawingScene->setDrawingSize(drawingSize);

    i_pTestStep->setResultValue(m_pDrawingScene->drawingSize().toString());
}

//------------------------------------------------------------------------------
void CTest::doTestStepSetGridSettings(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepSetGridSettings",
        /* strAddInfo   */ strMthInArgs );

    CDrawGridSettings gridSettings;
    gridSettings.setLinesVisible(
        i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameLinesVisible).toBool());
    gridSettings.setLinesDistMin(
        i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameLinesDistMin).toInt());
    gridSettings.setLabelsVisible(
        i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameLabelsVisible).toBool());
    gridSettings.setLabelsFont(
        i_pTestStep->getConfigValue(XmlStreamParser::c_strXmlElemNameFont).toString());

    m_pDrawingScene->setGridSettings(gridSettings);

    i_pTestStep->setResultValue(m_pDrawingScene->gridSettings().toString());
}

//------------------------------------------------------------------------------
void CTest::doTestStepSetPainterRenderHints(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepSetPainterRenderHints",
        /* strAddInfo   */ strMthInArgs );

    CGraphObjLine::resetPainterRenderHints();
    CGraphObjRect::resetPainterRenderHints();
    CGraphObjEllipse::resetPainterRenderHints();
    CGraphObjPolygon::resetPainterRenderHints();
    CGraphObjText::resetPainterRenderHints();
    //CGraphObjPixmap::resetPainterRenderHints();
    //CGraphObjConnectionPoint::resetPainterRenderHints();
    //CGraphObjConnectionLine::resetPainterRenderHints();
    CGraphObjGroup::resetPainterRenderHints();
    //CGraphObjSelectionPoint::resetPainterRenderHints();
    CGraphObjLabel::resetPainterRenderHints();
    CGraphObjLabelGeometryPosition::resetPainterRenderHints();
    CGraphObjLabelGeometryWidth::resetPainterRenderHints();
    CGraphObjLabelGeometryHeight::resetPainterRenderHints();
    CGraphObjLabelGeometryLength::resetPainterRenderHints();
    CGraphObjLabelGeometryAngle::resetPainterRenderHints();

    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        QString strGraphObjType = dataRow["GraphObjType"].toString();
        EGraphObjType graphObjType = str2GraphObjType(strGraphObjType);
        QPainter::RenderHints uPainterRenderHints = dataRow["PainterRenderHints"].value<QPainter::RenderHints>();
        if (graphObjType == EGraphObjTypeLine) {
            CGraphObjLine::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeRect) {
            CGraphObjRect::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeEllipse) {
            CGraphObjEllipse::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypePolygon || graphObjType == EGraphObjTypePolyline) {
            CGraphObjPolygon::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeText) {
            CGraphObjText::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypePixmap) {
            //CGraphObjPixmap::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeConnectionPoint) {
            //CGraphObjConnectionPoint::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeConnectionLine) {
            //CGraphObjConnectionLine::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeGroup) {
            CGraphObjGroup::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeSelectionPoint) {
            //CGraphObjSelectionPoint::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeLabel) {
            CGraphObjLabel::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeLabelGeometryPosition) {
            CGraphObjLabelGeometryPosition::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeLabelGeometryWidth) {
            CGraphObjLabelGeometryWidth::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeLabelGeometryHeight) {
            CGraphObjLabelGeometryHeight::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeLabelGeometryLength) {
            CGraphObjLabelGeometryLength::setPainterRenderHints(uPainterRenderHints);
        }
        else if (graphObjType == EGraphObjTypeLabelGeometryAngle) {
            CGraphObjLabelGeometryAngle::setPainterRenderHints(uPainterRenderHints);
        }
    }
    i_pTestStep->setResultValue("");
}

//------------------------------------------------------------------------------
void CTest::doTestStepTransformPhysValRect(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepTransformPhysValRect",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CPhysValRect physValRectResult(*m_pDrawingScene);

    QPointF ptTL;
    if (i_pTestStep->hasConfigValue("create.topLeft")) {
        ptTL = i_pTestStep->getConfigValue("create.topLeft").toPointF();
    }
    if (i_pTestStep->hasConfigValue("create.bottomRight")) {
        QPointF ptBR = i_pTestStep->getConfigValue("create.bottomRight").toPointF();
        if (i_pTestStep->hasConfigValue("create.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("create.unit").toString();
            CUnit unit = strUnitPoint;
            physValRectResult = CPhysValRect(*m_pDrawingScene, ptTL, ptBR, unit);
        }
        else {
            physValRectResult = CPhysValRect(*m_pDrawingScene, ptTL, ptBR);
        }
    }
    else if (i_pTestStep->hasConfigValue("create.size")) {
        QSizeF size = i_pTestStep->getConfigValue("create.size").toSizeF();
        if (i_pTestStep->hasConfigValue("create.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("create.unit").toString();
            CUnit unit = strUnitPoint;
            physValRectResult = CPhysValRect(*m_pDrawingScene, ptTL, size, unit);
        }
        else {
            physValRectResult = CPhysValRect(*m_pDrawingScene, ptTL, size);
        }
    }

    if (i_pTestStep->hasConfigValue("removeAndDeleteAllPhysValShapes")) {
        m_pDrawingScene->removeAndDeleteAllPhysValShapes();
    }

    // Draw original shape in blue color
    if (i_pTestStep->hasConfigValue("addPhysValShape")) {
        CDrawSettings drawSettings(EGraphObjTypeRect);
        drawSettings.setPenColor(Qt::blue);
        CPhysValRect* pPhysValRect = new CPhysValRect(physValRectResult);
        m_pDrawingScene->addPhysValShape(pPhysValRect, drawSettings);
        pPhysValRect = nullptr;
    }

    // Draw rotated shape in green color
    if (i_pTestStep->hasConfigValue("setAngle")) {
        CPhysVal physValAngle = i_pTestStep->getConfigValue("setAngle").toString();
        physValAngle.setRes(0.1);
        physValRectResult.setAngle(physValAngle);
        if (physValAngle.getVal() != 0.0 && i_pTestStep->hasConfigValue("addPhysValShape")) {
            CDrawSettings drawSettings(EGraphObjTypeRect);
            drawSettings.setPenColor(Qt::darkGreen);
            CPhysValRect* pPhysValRect = new CPhysValRect(physValRectResult);
            m_pDrawingScene->addPhysValShape(pPhysValRect, drawSettings);
            pPhysValRect = nullptr;
        }
    }

    // Apply further methods and draw resulting shape in red color
    if (i_pTestStep->hasConfigValue("setCenter")) {
        QPointF pt = i_pTestStep->getConfigValue("setCenter").toPointF();
        if (i_pTestStep->hasConfigValue("setCenter.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("setCenter.unit").toString();
            CUnit unit = strUnitPoint;
            CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
            physValRectResult.setCenter(physValPt);
        }
        else {
            CPhysValPoint physValPt(*m_pDrawingScene, pt);
            physValRectResult.setCenter(physValPt);
        }
    }
    if (i_pTestStep->hasConfigValue("setSize")) {
        QSizeF sizeF = i_pTestStep->getConfigValue("setSize").toSizeF();
        if (i_pTestStep->hasConfigValue("setSize.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("setSize.unit").toString();
            CUnit unit = strUnitPoint;
            CPhysValSize physValSize(*m_pDrawingScene, sizeF, unit);
            physValRectResult.setSize(physValSize);
        }
        else {
            CPhysValSize physValSize(*m_pDrawingScene, sizeF);
            physValRectResult.setSize(physValSize);
        }
    }
    if (i_pTestStep->hasConfigValue("setWidth")) {
        CPhysVal physValWidth = i_pTestStep->getConfigValue("setWidth").toString();
        physValRectResult.setWidth(physValWidth);
    }
    if (i_pTestStep->hasConfigValue("setWidthByMovingLeftCenter")) {
        QPointF pt = i_pTestStep->getConfigValue("setWidthByMovingLeftCenter").toPointF();
        if (i_pTestStep->hasConfigValue("setWidthByMovingLeftCenter.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("setWidthByMovingLeftCenter.unit").toString();
            CUnit unit = strUnitPoint;
            CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
            physValRectResult.setWidthByMovingLeftCenter(physValPt);
        }
        else {
            CPhysValPoint physValPt(*m_pDrawingScene, pt);
            physValRectResult.setWidthByMovingLeftCenter(physValPt);
        }
    }
    if (i_pTestStep->hasConfigValue("setWidthByMovingRightCenter")) {
        QPointF pt = i_pTestStep->getConfigValue("setWidthByMovingRightCenter").toPointF();
        if (i_pTestStep->hasConfigValue("setWidthByMovingRightCenter.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("setWidthByMovingRightCenter.unit").toString();
            CUnit unit = strUnitPoint;
            CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
            physValRectResult.setWidthByMovingRightCenter(physValPt);
        }
        else {
            CPhysValPoint physValPt(*m_pDrawingScene, pt);
            physValRectResult.setWidthByMovingRightCenter(physValPt);
        }
    }
    if (i_pTestStep->hasConfigValue("setHeight")) {
        CPhysVal physValHeight = i_pTestStep->getConfigValue("setHeight").toString();
        physValRectResult.setHeight(physValHeight);
    }
    if (i_pTestStep->hasConfigValue("setHeightByMovingTopCenter")) {
        QPointF pt = i_pTestStep->getConfigValue("setHeightByMovingTopCenter").toPointF();
        if (i_pTestStep->hasConfigValue("setTopCenter.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("setHeightByMovingTopCenter.unit").toString();
            CUnit unit = strUnitPoint;
            CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
            physValRectResult.setHeightByMovingTopCenter(physValPt);
        }
        else {
            CPhysValPoint physValPt(*m_pDrawingScene, pt);
            physValRectResult.setHeightByMovingTopCenter(physValPt);
        }
    }
    if (i_pTestStep->hasConfigValue("setHeightByMovingBottomCenter")) {
        QPointF pt = i_pTestStep->getConfigValue("setHeightByMovingBottomCenter").toPointF();
        if (i_pTestStep->hasConfigValue("setHeightByMovingBottomCenter.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("setHeightByMovingBottomCenter.unit").toString();
            CUnit unit = strUnitPoint;
            CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
            physValRectResult.setHeightByMovingBottomCenter(physValPt);
        }
        else {
            CPhysValPoint physValPt(*m_pDrawingScene, pt);
            physValRectResult.setHeightByMovingBottomCenter(physValPt);
        }
    }
    if (i_pTestStep->hasConfigValue("setTopLeft")) {
        QPointF pt = i_pTestStep->getConfigValue("setTopLeft").toPointF();
        if (i_pTestStep->hasConfigValue("setTopLeft.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("setTopLeft.unit").toString();
            CUnit unit = strUnitPoint;
            CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
            physValRectResult.setTopLeft(physValPt);
        }
        else {
            CPhysValPoint physValPt(*m_pDrawingScene, pt);
            physValRectResult.setTopLeft(physValPt);
        }
    }
    if (i_pTestStep->hasConfigValue("setTopRight")) {
        QPointF pt = i_pTestStep->getConfigValue("setTopRight").toPointF();
        if (i_pTestStep->hasConfigValue("setTopRight.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("setTopRight.unit").toString();
            CUnit unit = strUnitPoint;
            CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
            physValRectResult.setTopRight(physValPt);
        }
        else {
            CPhysValPoint physValPt(*m_pDrawingScene, pt);
            physValRectResult.setTopRight(physValPt);
        }
    }
    if (i_pTestStep->hasConfigValue("setBottomRight")) {
        QPointF pt = i_pTestStep->getConfigValue("setBottomRight").toPointF();
        if (i_pTestStep->hasConfigValue("setBottomRight.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("setBottomRight.unit").toString();
            CUnit unit = strUnitPoint;
            CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
            physValRectResult.setBottomRight(physValPt);
        }
        else {
            CPhysValPoint physValPt(*m_pDrawingScene, pt);
            physValRectResult.setBottomRight(physValPt);
        }
    }
    if (i_pTestStep->hasConfigValue("setBottomLeft")) {
        QPointF pt = i_pTestStep->getConfigValue("setBottomLeft").toPointF();
        if (i_pTestStep->hasConfigValue("setBottomLeft.unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue("setBottomLeft.unit").toString();
            CUnit unit = strUnitPoint;
            CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
            physValRectResult.setBottomLeft(physValPt);
        }
        else {
            CPhysValPoint physValPt(*m_pDrawingScene, pt);
            physValRectResult.setBottomLeft(physValPt);
        }
    }
    if (i_pTestStep->hasConfigValue("addPhysValShape")) {
        CDrawSettings drawSettings(EGraphObjTypeRect);
        drawSettings.setPenColor(Qt::red);
        CPhysValRect* pPhysValRect = new CPhysValRect(physValRectResult);
        m_pDrawingScene->addPhysValShape(pPhysValRect, drawSettings);
        pPhysValRect = nullptr;
    }

    QStringList strlstResultValues;
    if (!ptTL.isNull()) {
        int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
            i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;

        strlstResultValues.append(
            "Center {" + physValRectResult.center().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValRectResult.center().unit().symbol());
        strlstResultValues.append(
            "Width: " + QString::number(Math::round2Nearest(physValRectResult.width().getVal(), iResultValuesPrecision), 'f', iResultValuesPrecision) + " " +
            physValRectResult.width().unit().symbol());
        strlstResultValues.append(
            "Height: " + QString::number(Math::round2Nearest(physValRectResult.height().getVal(), iResultValuesPrecision), 'f', iResultValuesPrecision) + " " +
            physValRectResult.height().unit().symbol());
        strlstResultValues.append("Angle: " + physValRectResult.angle().toString());
        strlstResultValues.append(
            "TopLeft {" + physValRectResult.topLeft().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValRectResult.topLeft().unit().symbol());
        strlstResultValues.append(
            "TopRight {" + physValRectResult.topRight().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValRectResult.topRight().unit().symbol());
        strlstResultValues.append(
            "BottomRight {" + physValRectResult.bottomRight().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValRectResult.bottomRight().unit().symbol());
        strlstResultValues.append(
            "BottomLeft {" + physValRectResult.bottomLeft().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValRectResult.bottomLeft().unit().symbol());
        strlstResultValues.append(
            "TopCenter {" + physValRectResult.topCenter().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValRectResult.topCenter().unit().symbol());
        strlstResultValues.append(
            "RightCenter {" + physValRectResult.rightCenter().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValRectResult.rightCenter().unit().symbol());
        strlstResultValues.append(
            "BottomCenter {" + physValRectResult.bottomCenter().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValRectResult.bottomCenter().unit().symbol());
        strlstResultValues.append(
            "LeftCenter {" + physValRectResult.leftCenter().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValRectResult.leftCenter().unit().symbol());
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepTransformPhysValPolygon(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepTransformPhysValPolygon",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CPhysValPolygon physValPolygonResult(*m_pDrawingScene);
    CPhysValPoint physValPointTaken(*m_pDrawingScene);

    if (i_pTestStep->hasConfigValue("removeAndDeleteAllPhysValShapes")) {
        m_pDrawingScene->removeAndDeleteAllPhysValShapes();
    }

    QString strMethod = "create";
    if (i_pTestStep->hasConfigValue(strMethod + ".numberOfPoints")) {
        int iNumberOfPoints = i_pTestStep->getConfigValue(strMethod + ".numberOfPoints").toInt();
        QPolygonF polygon;
        for (int idxPt = 0; idxPt < iNumberOfPoints; ++idxPt) {
            polygon.append(i_pTestStep->getConfigValue(strMethod + ".P" + QString::number(idxPt)).toPointF());
        }
        if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
            QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
            CUnit unit = strUnitPoint;
            physValPolygonResult = CPhysValPolygon(*m_pDrawingScene, polygon, unit);
        }
        else {
            physValPolygonResult = CPhysValPolygon(*m_pDrawingScene, polygon);
        }
        if (i_pTestStep->hasConfigValue("addPhysValShape")) {
            CDrawSettings drawSettings(EGraphObjTypePolygon);
            drawSettings.setPenColor(QColor(i_pTestStep->getConfigValue("addPhysValShape").toString()));
            CPhysValPolygon* pPhysValPolygon = new CPhysValPolygon(physValPolygonResult);
            m_pDrawingScene->addPhysValShape(pPhysValPolygon, drawSettings);
            pPhysValPolygon = nullptr;
        }

        int idxMethod = 0;
        bool bHasMethod = true;
        while (bHasMethod) {
            bHasMethod = false;
            QString strIdxMethod = "_" + QString::number(idxMethod);
            strMethod = "setAngle" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                CPhysVal physValAngle;
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnit = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnit;
                    physValAngle = CPhysVal(i_pTestStep->getConfigValue(strMethod).toDouble(), unit);
                }
                else {
                    physValAngle = i_pTestStep->getConfigValue(strMethod).toString();
                }
                physValAngle.setRes(0.1);
                physValPolygonResult.setAngle(physValAngle);
            }
            strMethod = "setCenter" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                QPointF pt = i_pTestStep->getConfigValue(strMethod).toPointF();
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnitPoint;
                    CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                    physValPolygonResult.setCenter(physValPt);
                }
                else {
                    CPhysValPoint physValPt(*m_pDrawingScene, pt);
                    physValPolygonResult.setCenter(physValPt);
                }
            }
            strMethod = "setSize" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                QSizeF sizeF = i_pTestStep->getConfigValue(strMethod).toSizeF();
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnitPoint;
                    CPhysValSize physValSize(*m_pDrawingScene, sizeF, unit);
                    physValPolygonResult.setSize(physValSize);
                }
                else {
                    CPhysValSize physValSize(*m_pDrawingScene, sizeF);
                    physValPolygonResult.setSize(physValSize);
                }
            }
            strMethod = "setWidth" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                CPhysVal physValWidth;
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnit = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnit;
                    physValWidth = CPhysVal(i_pTestStep->getConfigValue(strMethod).toDouble(), unit);
                }
                else {
                    physValWidth = i_pTestStep->getConfigValue(strMethod).toString();
                }
                physValPolygonResult.setWidth(physValWidth);
            }
            strMethod = "setWidthByMovingLeftCenter" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                QPointF pt = i_pTestStep->getConfigValue(strMethod).toPointF();
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnitPoint;
                    CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                    physValPolygonResult.setWidthByMovingLeftCenter(physValPt);
                }
                else {
                    CPhysValPoint physValPt(*m_pDrawingScene, pt);
                    physValPolygonResult.setWidthByMovingLeftCenter(physValPt);
                }
            }
            strMethod = "setWidthByMovingRightCenter" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                QPointF pt = i_pTestStep->getConfigValue(strMethod).toPointF();
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnitPoint;
                    CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                    physValPolygonResult.setWidthByMovingRightCenter(physValPt);
                }
                else {
                    CPhysValPoint physValPt(*m_pDrawingScene, pt);
                    physValPolygonResult.setWidthByMovingRightCenter(physValPt);
                }
            }
            strMethod = "setHeight" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                CPhysVal physValHeight;
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnit = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnit;
                    physValHeight = CPhysVal(i_pTestStep->getConfigValue(strMethod).toDouble(), unit);
                }
                else {
                    physValHeight = i_pTestStep->getConfigValue(strMethod).toString();
                }
                physValPolygonResult.setHeight(physValHeight);
            }
            strMethod = "setHeightByMovingTopCenter" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                QPointF pt = i_pTestStep->getConfigValue(strMethod).toPointF();
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnitPoint;
                    CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                    physValPolygonResult.setHeightByMovingTopCenter(physValPt);
                }
                else {
                    CPhysValPoint physValPt(*m_pDrawingScene, pt);
                    physValPolygonResult.setHeightByMovingTopCenter(physValPt);
                }
            }
            strMethod = "setHeightByMovingBottomCenter" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                QPointF pt = i_pTestStep->getConfigValue(strMethod).toPointF();
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnitPoint;
                    CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                    physValPolygonResult.setHeightByMovingBottomCenter(physValPt);
                }
                else {
                    CPhysValPoint physValPt(*m_pDrawingScene, pt);
                    physValPolygonResult.setHeightByMovingBottomCenter(physValPt);
                }
            }
            strMethod = "setTopLeft" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                QPointF pt = i_pTestStep->getConfigValue(strMethod).toPointF();
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnitPoint;
                    CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                    physValPolygonResult.setTopLeft(physValPt);
                }
                else {
                    CPhysValPoint physValPt(*m_pDrawingScene, pt);
                    physValPolygonResult.setTopLeft(physValPt);
                }
            }
            strMethod = "setTopRight" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                QPointF pt = i_pTestStep->getConfigValue(strMethod).toPointF();
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnitPoint;
                    CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                    physValPolygonResult.setTopRight(physValPt);
                }
                else {
                    CPhysValPoint physValPt(*m_pDrawingScene, pt);
                    physValPolygonResult.setTopRight(physValPt);
                }
            }
            strMethod = "setBottomRight" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                QPointF pt = i_pTestStep->getConfigValue(strMethod).toPointF();
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnitPoint;
                    CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                    physValPolygonResult.setBottomRight(physValPt);
                }
                else {
                    CPhysValPoint physValPt(*m_pDrawingScene, pt);
                    physValPolygonResult.setBottomRight(physValPt);
                }
            }
            strMethod = "setBottomLeft" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                QPointF pt = i_pTestStep->getConfigValue(strMethod).toPointF();
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnitPoint;
                    CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                    physValPolygonResult.setBottomLeft(physValPt);
                }
                else {
                    CPhysValPoint physValPt(*m_pDrawingScene, pt);
                    physValPolygonResult.setBottomLeft(physValPt);
                }
            }
            strMethod = "replace" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                int idxPt = i_pTestStep->getConfigValue(strMethod).toInt();
                if (i_pTestStep->hasConfigValue(strMethod + ".point")) {
                    QPointF pt = i_pTestStep->getConfigValue(strMethod + ".point").toPointF();
                    if (i_pTestStep->hasConfigValue(strMethod + ".point.unit")) {
                        QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".point.unit").toString();
                        CUnit unit = strUnitPoint;
                        CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                        physValPolygonResult.replace(idxPt, physValPt);
                    }
                    else {
                        CPhysValPoint physValPt(*m_pDrawingScene, pt);
                        physValPolygonResult.replace(idxPt, physValPt);
                    }
                }
            }
            strMethod = "append" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                QPointF pt = i_pTestStep->getConfigValue(strMethod).toPointF();
                if (i_pTestStep->hasConfigValue(strMethod + ".unit")) {
                    QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".unit").toString();
                    CUnit unit = strUnitPoint;
                    CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                    physValPolygonResult.append(physValPt);
                }
                else {
                    CPhysValPoint physValPt(*m_pDrawingScene, pt);
                    physValPolygonResult.append(physValPt);
                }
            }
            strMethod = "insert" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                int idxPt = i_pTestStep->getConfigValue(strMethod).toInt();
                if (i_pTestStep->hasConfigValue(strMethod + ".point")) {
                    QPointF pt = i_pTestStep->getConfigValue(strMethod + ".point").toPointF();
                    if (i_pTestStep->hasConfigValue(strMethod + ".point.unit")) {
                        QString strUnitPoint = i_pTestStep->getConfigValue(strMethod + ".point.unit").toString();
                        CUnit unit = strUnitPoint;
                        CPhysValPoint physValPt(*m_pDrawingScene, pt, unit);
                        physValPolygonResult.insert(idxPt, physValPt);
                    }
                    else {
                        CPhysValPoint physValPt(*m_pDrawingScene, pt);
                        physValPolygonResult.insert(idxPt, physValPt);
                    }
                }
            }
            strMethod = "remove" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                int idxPt = i_pTestStep->getConfigValue(strMethod).toInt();
                if (i_pTestStep->hasConfigValue(strMethod + ".count")) {
                    int iCount = i_pTestStep->getConfigValue(strMethod + ".count").toInt();
                    physValPolygonResult.remove(idxPt, iCount);
                }
            }
            strMethod = "removeAt" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                int idxPt = i_pTestStep->getConfigValue(strMethod).toInt();
                physValPolygonResult.removeAt(idxPt);
            }
            strMethod = "removeFirst" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                physValPolygonResult.removeFirst();
            }
            strMethod = "removeLast" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                physValPolygonResult.removeLast();
            }
            strMethod = "takeAt" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                int idxPt = i_pTestStep->getConfigValue(strMethod).toInt();
                physValPointTaken = physValPolygonResult.takeAt(idxPt);
            }
            strMethod = "takeFirst" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                physValPointTaken = physValPolygonResult.takeFirst();
            }
            strMethod = "takeLast" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                bHasMethod = true;
                physValPointTaken = physValPolygonResult.takeLast();
            }
            strMethod = "addPhysValShape" + strIdxMethod;
            if (i_pTestStep->hasConfigValue(strMethod)) {
                CDrawSettings drawSettings(EGraphObjTypePolygon);
                drawSettings.setPenColor(QColor(i_pTestStep->getConfigValue(strMethod).toString()));
                CPhysValPolygon* pPhysValPolygon = new CPhysValPolygon(physValPolygonResult);
                m_pDrawingScene->addPhysValShape(pPhysValPolygon, drawSettings);
                pPhysValPolygon = nullptr;
            }
            ++idxMethod;
        }
    }

    QStringList strlstResultValues;
    if (!physValPolygonResult.isNull()) {
        int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
            i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;

        strlstResultValues.append(
            "Center {" + physValPolygonResult.center().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPolygonResult.center().unit().symbol());
        strlstResultValues.append(
            "Size {" + physValPolygonResult.size().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPolygonResult.size().unit().symbol());
        strlstResultValues.append("Angle: " + physValPolygonResult.angle().toString());
        strlstResultValues.append(
            "TopLeft {" + physValPolygonResult.topLeft().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPolygonResult.topLeft().unit().symbol());
        strlstResultValues.append(
            "TopRight {" + physValPolygonResult.topRight().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPolygonResult.topRight().unit().symbol());
        strlstResultValues.append(
            "BottomRight {" + physValPolygonResult.bottomRight().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPolygonResult.bottomRight().unit().symbol());
        strlstResultValues.append(
            "BottomLeft {" + physValPolygonResult.bottomLeft().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPolygonResult.bottomLeft().unit().symbol());
        strlstResultValues.append(
            "TopCenter {" + physValPolygonResult.topCenter().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPolygonResult.topCenter().unit().symbol());
        strlstResultValues.append(
            "RightCenter {" + physValPolygonResult.rightCenter().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPolygonResult.rightCenter().unit().symbol());
        strlstResultValues.append(
            "BottomCenter {" + physValPolygonResult.bottomCenter().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPolygonResult.bottomCenter().unit().symbol());
        strlstResultValues.append(
            "LeftCenter {" + physValPolygonResult.leftCenter().toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPolygonResult.leftCenter().unit().symbol());
        if (!physValPointTaken.isNull()) {
            strlstResultValues.append(
                "Taken: {" +
                physValPointTaken.toString(false, ", ", iResultValuesPrecision) + "} " +
                physValPointTaken.unit().symbol());
        }
        for (int idxPt = 0; idxPt < physValPolygonResult.count(); ++idxPt) {
            strlstResultValues.append(
                "P" + QString::number(idxPt) + ": {" +
                physValPolygonResult.at(idxPt).toString(false, ", ", iResultValuesPrecision) + "} " +
                physValPolygonResult.at(idxPt).unit().symbol());
        }
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepDrawingSceneConvertToPhysValPoint(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepDrawingSceneConvertToPhysValPoint",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unitSource = Units.Length.px;
    CUnit unitDest = drawingSize.unit();
    if (i_pTestStep->hasConfigValue("Point.Unit")) {
        QString strUnitPoint = i_pTestStep->getConfigValue("Point.Unit").toString();
        unitSource = strUnitPoint;
    }
    if (i_pTestStep->hasConfigValue("UnitDest")) {
        QString strUnitDest = i_pTestStep->getConfigValue("UnitDest").toString();
        unitDest = strUnitDest;
    }
    QPointF pt = i_pTestStep->getConfigValue("Point").toPointF();
    CPhysValPoint physValPointResult(*m_pDrawingScene);
    if (Units.Length.isMetricUnit(unitSource)) {
        CPhysValPoint physValPoint(*m_pDrawingScene, pt, unitSource);
        physValPointResult = m_pDrawingScene->convert(physValPoint, unitDest);
    }
    else {
        physValPointResult = m_pDrawingScene->convert(pt, unitDest);
    }
    QString strResultValue = "{" + physValPointResult.toString(false) + "} " + physValPointResult.unit().symbol();
    i_pTestStep->setResultValue(strResultValue);
}

//------------------------------------------------------------------------------
void CTest::doTestStepDrawingSceneConvertToPhysValSize(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepDrawingSceneConvertToPhysValSize",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unitSource = Units.Length.px;
    CUnit unitDest = drawingSize.unit();
    if (i_pTestStep->hasConfigValue("Size.Unit")) {
        QString strUnitPoint = i_pTestStep->getConfigValue("Size.Unit").toString();
        unitSource = strUnitPoint;
    }
    if (i_pTestStep->hasConfigValue("UnitDest")) {
        QString strUnitDest = i_pTestStep->getConfigValue("UnitDest").toString();
        unitDest = strUnitDest;
    }
    QSizeF sizeF = i_pTestStep->getConfigValue("Size").toSizeF();
    CPhysValSize physValSizeResult(*m_pDrawingScene);
    if (Units.Length.isMetricUnit(unitSource)) {
        CPhysValSize physValSize(*m_pDrawingScene, sizeF, unitSource);
        physValSizeResult = m_pDrawingScene->convert(physValSize, unitDest);
    }
    else {
        physValSizeResult = m_pDrawingScene->convert(sizeF, unitDest);
    }
    QString strResultValue = "{" + physValSizeResult.toString(false) + "} " + physValSizeResult.unit().symbol();
    i_pTestStep->setResultValue(strResultValue);
}

//------------------------------------------------------------------------------
void CTest::doTestStepDrawingSceneConvertToPhysValLine(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepDrawingSceneConvertToPhysValLine",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unitSource = Units.Length.px;
    CUnit unitDest = drawingSize.unit();
    if (i_pTestStep->hasConfigValue("Line.Unit")) {
        QString strUnitPoint = i_pTestStep->getConfigValue("Line.Unit").toString();
        unitSource = strUnitPoint;
    }
    if (i_pTestStep->hasConfigValue("UnitDest")) {
        QString strUnitDest = i_pTestStep->getConfigValue("UnitDest").toString();
        unitDest = strUnitDest;
    }
    QLineF lineF = i_pTestStep->getConfigValue("Line").toLineF();
    CPhysValLine physValLineResult(*m_pDrawingScene);
    if (Units.Length.isMetricUnit(unitSource)) {
        CPhysValLine physValLine(*m_pDrawingScene, lineF, unitSource);
        physValLineResult = m_pDrawingScene->convert(physValLine, unitDest);
    }
    else {
        physValLineResult = m_pDrawingScene->convert(lineF, unitDest);
    }
    QStringList strlstResultValues;
    strlstResultValues.append("P1 {" + physValLineResult.p1().toString(false) + "} " + physValLineResult.unit().symbol());
    strlstResultValues.append("P2 {" + physValLineResult.p2().toString(false) + "} " + physValLineResult.unit().symbol());
    strlstResultValues.append("Center {" + physValLineResult.center().toString(false) + "} " + physValLineResult.unit().symbol());
    strlstResultValues.append("dx: " + physValLineResult.dx().toString());
    strlstResultValues.append("dy: " + physValLineResult.dy().toString());
    strlstResultValues.append("Length: " + physValLineResult.length().toString());
    strlstResultValues.append("Angle: " + physValLineResult.angle().toString());
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepDrawingSceneConvertToPhysValRect(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepDrawingSceneConvertToPhysValRect",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unitSource = Units.Length.px;
    CUnit unitDest = drawingSize.unit();
    if (i_pTestStep->hasConfigValue("Rect.Unit")) {
        QString strUnitPoint = i_pTestStep->getConfigValue("Rect.Unit").toString();
        unitSource = strUnitPoint;
    }
    if (i_pTestStep->hasConfigValue("UnitDest")) {
        QString strUnitDest = i_pTestStep->getConfigValue("UnitDest").toString();
        unitDest = strUnitDest;
    }
    QPointF ptTL = i_pTestStep->getConfigValue("Rect.topLeft").toPointF();
    QSizeF size = i_pTestStep->getConfigValue("Rect.size").toSizeF();
    CPhysValRect physValRectResult(*m_pDrawingScene);
    if (Units.Length.isMetricUnit(unitSource)) {
        CPhysValRect physValRect(*m_pDrawingScene, ptTL, size, unitSource);
        physValRectResult = m_pDrawingScene->convert(physValRect, unitDest);
    }
    else {
        physValRectResult = m_pDrawingScene->convert(QRectF(ptTL, size), unitDest);
    }
    QStringList strlstResultValues;
    strlstResultValues.append("TopLeft {" + physValRectResult.topLeft().toString(false) + "} " + physValRectResult.unit().symbol());
    strlstResultValues.append("TopRight {" + physValRectResult.topRight().toString(false) + "} " + physValRectResult.unit().symbol());
    strlstResultValues.append("BottomRight {" + physValRectResult.bottomRight().toString(false) + "} " + physValRectResult.unit().symbol());
    strlstResultValues.append("BottomLeft {" + physValRectResult.bottomLeft().toString(false) + "} " + physValRectResult.unit().symbol());
    strlstResultValues.append("Center {" + physValRectResult.center().toString(false) + "} " + physValRectResult.unit().symbol());
    strlstResultValues.append("Width: " + physValRectResult.width().toString());
    strlstResultValues.append("Height: " + physValRectResult.height().toString());
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepSetDrawSettings(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepSetDrawSettings",
        /* strAddInfo   */ strMthInArgs );

    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();
    bool bImmediatelyApplySetting = i_pTestStep->getConfigValue("ImmediatelyApplySettings").toBool();
    CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strGraphObjKeyInTree);
    if (pGraphObj != nullptr) {
        for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
            QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
            QString strMethod = dataRow["Method"].toString();
            if (strMethod == "setPaintBoundingRect") {
                bool bPaintRect = dataRow["PaintRect"].toBool();
                pGraphObj->setPaintBoundingRect(bPaintRect);
            }
            else if (strMethod == "setPaintShapePath") {
                bool bPaintPath = dataRow["PaintPath"].toBool();
                pGraphObj->setPaintShapePath(bPaintPath);
            }
            else if (strMethod == "setPenColor") {
                QString strColor = dataRow["PenColor"].toString();
                QColor penColor = strColor;
                if (penColor.isValid()) {
                    pGraphObj->setPenColor(penColor, bImmediatelyApplySetting);
                }
            }
            else if (strMethod == "setPenWidth") {
                int iPenWidth = dataRow["PenWidth"].toInt();
                pGraphObj->setPenWidth(iPenWidth, bImmediatelyApplySetting);
            }
            else if (strMethod == "setLineStyle") {
                CEnumLineStyle lineStyle = dataRow["LineStyle"].toString();
                pGraphObj->setLineStyle(lineStyle, bImmediatelyApplySetting);
            }
            else if (strMethod == "setFillColor") {
                QColor fillColor = dataRow["FillColor"].toString();
                pGraphObj->setFillColor(fillColor, bImmediatelyApplySetting);
            }
            else if (strMethod == "setFillStyle") {
                CEnumFillStyle fillStyle = dataRow["FillStyle"].toString();
                pGraphObj->setFillStyle(fillStyle, bImmediatelyApplySetting);
            }
            else if (strMethod == "setLineRecordType") {
                CEnumLineRecordType lineRecordType = dataRow["LineRecordType"].toString();
                pGraphObj->setLineRecordType(lineRecordType, bImmediatelyApplySetting);
            }
            else if (strMethod == "setLineExtent") {
                int iLineExtent = dataRow["LineExtent"].toInt();
                pGraphObj->setLineExtent(iLineExtent, bImmediatelyApplySetting);
            }
            else if (strMethod == "setLineEndStyle") {
                CEnumLinePoint linePoint = dataRow["LinePoint"].toString();
                CEnumLineEndStyle lineEndStyle = dataRow["LineEndStyle"].toString();
                pGraphObj->setLineEndStyle(linePoint, lineEndStyle, bImmediatelyApplySetting);
            }
            else if (strMethod == "setArrowHeadBaseLineType") {
                CEnumLinePoint linePoint = dataRow["LinePoint"].toString();
                CEnumArrowHeadBaseLineType arrowHeadBaseLineType = dataRow["ArrowHeadBaseLineType"].toString();
                pGraphObj->setArrowHeadBaseLineType(linePoint, arrowHeadBaseLineType, bImmediatelyApplySetting);
            }
            else if (strMethod == "setArrowHeadFillStyle") {
                CEnumLinePoint linePoint = dataRow["LinePoint"].toString();
                CEnumArrowHeadFillStyle arrowHeadFillStyle = dataRow["ArrowHeadFillStyle"].toString();
                pGraphObj->setArrowHeadFillStyle(linePoint, arrowHeadFillStyle, bImmediatelyApplySetting);
            }
            else if (strMethod == "setArrowHeadWidth") {
                CEnumLinePoint linePoint = dataRow["LinePoint"].toString();
                CEnumArrowHeadWidth arrowHeadWidth = dataRow["ArrowHeadWidth"].toString();
                pGraphObj->setArrowHeadWidth(linePoint, arrowHeadWidth, bImmediatelyApplySetting);
            }
            else if (strMethod == "setArrowHeadLength") {
                CEnumLinePoint linePoint = dataRow["LinePoint"].toString();
                CEnumArrowHeadLength arrowHeadLength = dataRow["ArrowHeadLength"].toString();
                pGraphObj->setArrowHeadLength(linePoint, arrowHeadLength, bImmediatelyApplySetting);
            }
            else if (strMethod == "setTextColor") {
                QColor textColor = dataRow["TextColor"].toString();
                pGraphObj->setTextColor(textColor, bImmediatelyApplySetting);
            }
            else if (strMethod == "setFont") {
                QFont font = dataRow["Font"].toString();
                pGraphObj->setFont(font, bImmediatelyApplySetting);
            }
            else if (strMethod == "setTextSize") {
                ETextSize textSize = str2TextSize(dataRow["TextSize"].toString());
                pGraphObj->setTextSize(textSize, bImmediatelyApplySetting);
            }
            else if (strMethod == "setTextStyle") {
                CEnumTextStyle textStyle = dataRow["TextStyle"].toString();
                pGraphObj->setTextStyle(textStyle, bImmediatelyApplySetting);
            }
            else if (strMethod == "setTextEffect") {
                CEnumTextEffect textEffect = dataRow["TextEffect"].toString();
                pGraphObj->setTextEffect(textEffect, bImmediatelyApplySetting);
            }
        }
        if (!bImmediatelyApplySetting) {
            pGraphObj->updateDrawSettings();
        }
    }
    i_pTestStep->setExpectedValues(QStringList());
    i_pTestStep->setResultValues(QStringList());
}

//------------------------------------------------------------------------------
void CTest::doTestStepShowTextLabels(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepShowTextLabels",
        /* strAddInfo   */ strMthInArgs );

    QString strGraphObjName; // may be set as config value or at data rows
    if (i_pTestStep->hasConfigValue("GraphObjName")) {
        strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    }
    QString strGraphObjKeyInTree = "B:" + strGraphObjName;
    if (i_pTestStep->hasConfigValue("GraphObjKeyInTree")) {
        strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();
    }
    QString strLabelName; // may be set as config value or at data rows
    if (i_pTestStep->hasConfigValue("LabelName")) {
        strGraphObjName = i_pTestStep->getConfigValue("LabelName").toString();
    }

    QStringList strlstExpectedValues;
    QStringList strlstResultValues;
    int iResultValuesPrecision = -1;
    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow)
    {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        if (dataRow.contains("GraphObjName")) {
            strGraphObjName = dataRow["GraphObjName"].toString();
        }
        if (dataRow.contains("GraphObjKeyInTree")) {
            strGraphObjKeyInTree = dataRow["GraphObjKeyInTree"].toString();
        }
        if (dataRow.contains("LabelName")) {
            strLabelName = dataRow["LabelName"].toString();
        }
        CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strGraphObjKeyInTree);
        if (pGraphObj != nullptr) {
            pGraphObj->showTextLabel(strLabelName);
            pGraphObj->showTextLabelAnchorLine(strLabelName);
        }
        QPointF posToSet;
        if (dataRow.contains("setPos")) {
            posToSet = dataRow["setPos"].toPointF();
        }
        SGraphObjSelectionPoint selPt;
        if (dataRow.contains("AnchorPoint")) {
            selPt = SGraphObjSelectionPoint::fromString(dataRow["AnchorPoint"].toString());
        }
        QString strExpectedText = dataRow["ExpectedText"].toString();
        QPointF posExpected = posToSet;
        if (dataRow.contains("ExpectedPos")) {
            posExpected = dataRow["ExpectedPos"].toPointF();
        }
        int iResultValuesPrecision = -1;
        if (dataRow.contains("ResultValuesPrecision")) {
            iResultValuesPrecision = dataRow["ResultValuesPrecision"].toInt();
        }
        strlstExpectedValues.append(resultValuesForLabel(
            strGraphObjName + "." + strLabelName, posExpected,
            strExpectedText, iResultValuesPrecision));
        #if TEST_LABELS_CHECK_POLARCOORS == 1
        if (dataRow.contains("ExpectedPolarCoors")) {
            strlstExpectedValues.append(
                strGraphObjName + "." + strLabelName + ".polarCoors {" +
                dataRow["ExpectedPolarCoors"].toString() + "}");
        }
        #endif
        if (pGraphObj != nullptr) {
            CGraphObjLabel* pGraphObjLabel = pGraphObj->getTextLabel(strLabelName);
            QGraphicsSimpleTextItem* pGraphicsItemLabel = dynamic_cast<QGraphicsSimpleTextItem*>(pGraphObjLabel);
            if (pGraphicsItemLabel != nullptr) {
                if (selPt.isValid()) {
                    if (selPt.m_selPtType == ESelectionPointType::BoundingRectangle) {
                        pGraphObj->setTextLabelAnchorPoint(strLabelName, selPt.m_selPtType, selPt.m_selPt);
                    }
                    else {
                        pGraphObj->setTextLabelAnchorPoint(strLabelName, selPt.m_selPtType, selPt.m_idxPtOrLine);
                    }
                }
                if (!posToSet.isNull()) {
                    pGraphicsItemLabel->setPos(posToSet);
                }
                QString strText = pGraphicsItemLabel->text();
                strlstResultValues.append(resultValuesForLabel(
                    pGraphObj->name() + "." + pGraphObjLabel->name(), pGraphicsItemLabel->pos(),
                    strText, iResultValuesPrecision));
                #if TEST_LABELS_CHECK_POLARCOORS == 1
                if (dataRow.contains("ExpectedPolarCoors")) {
                    strlstResultValues.append(
                        pGraphObj->name() + "." + pGraphObjLabel->name() + ".polarCoors {" +
                        pGraphObjLabel->polarCoorsToLinkedSelectionPoint().toString() + "}");
                }
                #endif
            }
            else {
                strlstResultValues.append(strGraphObjName + "." + strLabelName + " not found");
            }
        }
        else {
            strlstResultValues.append(strGraphObjName + " not found");
        }
    }
    i_pTestStep->setExpectedValues(strlstExpectedValues);
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepHideTextLabels(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepHideTextLabels",
        /* strAddInfo   */ strMthInArgs );

    QStringList strlstExpectedValues;
    QStringList strlstResultValues;
    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow)
    {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        QString strGraphObjName = dataRow["GraphObjName"].toString();
        QString strGraphObjKeyInTree = dataRow["GraphObjKeyInTree"].toString();
        QString strLabelName = dataRow["LabelName"].toString();
        strlstExpectedValues.append(dataRow["ExpectedValue"].toString());
        CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strGraphObjKeyInTree);
        if (pGraphObj != nullptr) {
            pGraphObj->hideTextLabel(strLabelName);
            pGraphObj->hideTextLabelAnchorLine(strLabelName);
            CGraphObjLabel* pGraphObjLabel = pGraphObj->getTextLabel(strLabelName);
            QGraphicsSimpleTextItem* pGraphicsItemLabel = dynamic_cast<QGraphicsSimpleTextItem*>(pGraphObjLabel);
            if (pGraphicsItemLabel != nullptr) {
                QString strText = pGraphicsItemLabel->text();
                strlstResultValues.append(resultValuesForLabel(
                    pGraphObj->name() + "." + pGraphObjLabel->name(), pGraphicsItemLabel->pos(), strText));
            }
            else {
                strlstResultValues.append(strGraphObjName + "." + strLabelName + " not found");
            }
        }
        else {
            strlstResultValues.append(strGraphObjName + " not found");
        }
    }
    i_pTestStep->setExpectedValues(strlstExpectedValues);
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepShowGeometryLabels(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepShowGeometryLabels",
        /* strAddInfo   */ strMthInArgs );

    QStringList strlstExpectedValues;
    QStringList strlstResultValues;
    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow)
    {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        QString strGraphObjName = dataRow["GraphObjName"].toString();
        QString strGraphObjKeyInTree = dataRow["GraphObjKeyInTree"].toString();
        QString strLabelName = dataRow["LabelName"].toString();
        QPointF posToSet;
        if (dataRow.contains("setPos")) {
            posToSet = dataRow["setPos"].toPointF();
        }
        QString strExpectedText = dataRow["ExpectedText"].toString();
        QPointF posExpected = posToSet;
        if (dataRow.contains("ExpectedPos")) {
            posExpected = dataRow["ExpectedPos"].toPointF();
        }
        int iResultValuesPrecision = -1;
        if (dataRow.contains("ResultValuesPrecision")) {
            iResultValuesPrecision = dataRow["ResultValuesPrecision"].toInt();
        }
        strlstExpectedValues.append(resultValuesForLabel(
            strGraphObjName + "." + strLabelName, posExpected,
            strExpectedText, iResultValuesPrecision));
        #if TEST_LABELS_CHECK_POLARCOORS == 1
        if (dataRow.contains("ExpectedPolarCoors")) {
            strlstExpectedValues.append(
                strGraphObjName + "." + strLabelName + ".polarCoors {" +
                dataRow["ExpectedPolarCoors"].toString() + "}");
        }
        #endif
        CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strGraphObjKeyInTree);
        if (pGraphObj != nullptr) {
            pGraphObj->showGeometryLabel(strLabelName);
            pGraphObj->showGeometryLabelAnchorLine(strLabelName);
            CGraphObjLabel* pGraphObjLabel = pGraphObj->getGeometryLabel(strLabelName);
            QGraphicsSimpleTextItem* pGraphicsItemLabel = dynamic_cast<QGraphicsSimpleTextItem*>(pGraphObjLabel);
            if (pGraphicsItemLabel != nullptr) {
                if (!posToSet.isNull()) {
                    pGraphicsItemLabel->setPos(posToSet);
                }
                QString strText = pGraphicsItemLabel->text();
                strlstResultValues.append(resultValuesForLabel(
                    pGraphObj->name() + "." + pGraphObjLabel->name(), pGraphicsItemLabel->pos(),
                    strText, iResultValuesPrecision));
                #if TEST_LABELS_CHECK_POLARCOORS == 1
                if (dataRow.contains("ExpectedPolarCoors")) {
                    strlstResultValues.append(
                        pGraphObj->name() + "." + pGraphObjLabel->name() + ".polarCoors {" +
                        pGraphObjLabel->polarCoorsToLinkedSelectionPoint().toString() + "}");
                }
                #endif
            }
            else {
                strlstResultValues.append(strGraphObjName + "." + strLabelName + " not found");
            }
        }
        else {
            strlstResultValues.append(strGraphObjName + " not found");
        }
    }
    i_pTestStep->setExpectedValues(strlstExpectedValues);
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepHideGeometryLabels(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepHideGeometryLabels",
        /* strAddInfo   */ strMthInArgs );

    QStringList strlstExpectedValues;
    QStringList strlstResultValues;
    for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow)
    {
        QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
        QString strGraphObjName = dataRow["GraphObjName"].toString();
        QString strGraphObjKeyInTree = dataRow["GraphObjKeyInTree"].toString();
        QString strLabelName = dataRow["LabelName"].toString();
        strlstExpectedValues.append(dataRow["ExpectedValue"].toString());
        CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strGraphObjKeyInTree);
        if (pGraphObj != nullptr) {
            pGraphObj->hideGeometryLabel(strLabelName);
            pGraphObj->hideGeometryLabelAnchorLine(strLabelName);
            CGraphObjLabel* pGraphObjLabel = pGraphObj->getGeometryLabel(strLabelName);
            QGraphicsSimpleTextItem* pGraphicsItemLabel = dynamic_cast<QGraphicsSimpleTextItem*>(pGraphObjLabel);
            if (pGraphicsItemLabel != nullptr) {
                QString strText = pGraphicsItemLabel->text();
                strlstResultValues.append(resultValuesForLabel(
                    pGraphObj->name() + "." + pGraphObjLabel->name(), pGraphicsItemLabel->pos(), strText));
            }
            else {
                strlstResultValues.append(strGraphObjName + "." + strLabelName + " not found");
            }
        }
        else {
            strlstResultValues.append(strGraphObjName + " not found");
        }
    }
    i_pTestStep->setExpectedValues(strlstExpectedValues);
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObj(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObj",
        /* strAddInfo   */ strMthInArgs);

    //CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
    //const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    if (i_pTestStep->hasConfigValue("GraphObjFactoryGroup")) {
        strFactoryGroupName = i_pTestStep->getConfigValue("GraphObjFactoryGroup").toString();
    }
    QString strGraphObjType = i_pTestStep->getConfigValue("GraphObjType").toString();
    //QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    //QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    //QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        if (pObjFactory->graphObjType() == EGraphObjTypeLine) {
            doTestStepAddGraphObjLine(i_pTestStep);
        }
        else if (pObjFactory->graphObjType() == EGraphObjTypeRect) {
            doTestStepAddGraphObjRect(i_pTestStep);
        }
        else if (pObjFactory->graphObjType() == EGraphObjTypeEllipse) {
            doTestStepAddGraphObjEllipse(i_pTestStep);
        }
        else if (pObjFactory->graphObjType() == EGraphObjTypePolygon) {
            doTestStepAddGraphObjPolygon(i_pTestStep);
        }
        else if (pObjFactory->graphObjType() == EGraphObjTypePolyline) {
            doTestStepAddGraphObjPolygon(i_pTestStep);
        }
        else if (pObjFactory->graphObjType() == EGraphObjTypeText) {
            doTestStepAddGraphObjText(i_pTestStep);
        }
        else if (pObjFactory->graphObjType() == EGraphObjTypePixmap) {
            doTestStepAddGraphObjPixmap(i_pTestStep);
        }
        else if (pObjFactory->graphObjType() == EGraphObjTypeConnectionPoint) {
            doTestStepAddGraphObjConnectionPoint(i_pTestStep);
        }
        else if (pObjFactory->graphObjType() == EGraphObjTypeConnectionLine) {
            doTestStepAddGraphObjConnectionLine(i_pTestStep);
        }
        else if (pObjFactory->graphObjType() == EGraphObjTypeGroup) {
            doTestStepAddGraphObjGroup(i_pTestStep);
        }
        else if (pObjFactory->graphObjType() == EGraphObjTypeUserDefined) {
            doTestStepAddGraphObjUserDefined(i_pTestStep);
        }
        else if (strFactoryGroupName == CObjFactoryWdgt::GroupName()) {
            doTestStepAddGraphObjPluginQtWidget(i_pTestStep);
        }
    }

    //int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
    //    i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    //QStringList strlstResultValues;
    //CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strKeyInTree);
    //if (pGraphObj != nullptr) {
    //    strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    //}
    //i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjByDropEvent",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    if (i_pTestStep->hasConfigValue("GraphObjFactoryGroup")) {
        strFactoryGroupName = i_pTestStep->getConfigValue("GraphObjFactoryGroup").toString();
    }
    QString strGraphObjType = i_pTestStep->getConfigValue("GraphObjType").toString();
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        QPointF pt1 = i_pTestStep->getConfigValue("P1").toPointF();
        Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
        if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
            keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
        }
        QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(pt1);
        QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
        ptMousePosGlobal.setX(ptMousePosGlobal.x() + 1); // Maybe graphics view or graphics scene bug on calculating the screen position.
        ptMousePosGlobal.setY(ptMousePosGlobal.y() + 1); // Without adding 1 pixel the newly created object will not be selected by the scene.
        QString strMimeData = "ObjFactory::" + strFactoryGroupName + "::" + strGraphObjType;
        QMimeData* pMimeData = new QMimeData();
        pMimeData->setText(strMimeData);
        QGraphicsSceneDragDropEvent* pDragDropEv = new QGraphicsSceneDragDropEvent(QEvent::Drop);
        pDragDropEv->setModifiers(keyboardModifiers);
        pDragDropEv->setPos(ptDrawingViewMousePos);
        pDragDropEv->setScenePos(pt1);
        pDragDropEv->setScreenPos(ptMousePosGlobal);
        pDragDropEv->setMimeData(pMimeData);
        m_pDrawingScene->dropEvent(pDragDropEv);
        delete pDragDropEv;
        pDragDropEv = nullptr;
        delete pMimeData;
        pMimeData = nullptr;
        QString strInitialGraphObjNamePrefix = pObjFactory->graphObjNamePrefix();
        int iInstCountPrev = pObjFactory->getNumberOfCreatedGraphObjects() - 1;
        QString strGraphObjNameOfCreatedObject = strInitialGraphObjNamePrefix + QString::number(iInstCountPrev);
        QString strKeyInTreeCreated = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjNameOfCreatedObject);
        CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(m_pDrawingScene->getGraphObj(strKeyInTreeCreated));
        if (pGraphObj != nullptr) {
            pGraphObj->rename(strGraphObjName);
        }
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strKeyInTree);
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjLine(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjLine",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = graphObjType2Str(EGraphObjTypeLine);

    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        CDrawSettings drawSettings(EGraphObjTypeLine);
        CGraphObj* pGraphObj = pObjFactory->createGraphObj(m_pDrawingScene, drawSettings);
        m_pDrawingScene->addGraphObj(pGraphObj);
        CGraphObjLine* pGraphObjLine = dynamic_cast<CGraphObjLine*>(pGraphObj);
        if (pGraphObjLine != nullptr) {
            if (i_pTestStep->hasConfigValue("P1") && i_pTestStep->hasConfigValue("P2")) {
                CPhysValPoint physValPoint1(*m_pDrawingScene);
                physValPoint1 = i_pTestStep->getConfigValue("P1").toPointF();
                CPhysValPoint physValPoint2(*m_pDrawingScene);
                physValPoint2 = i_pTestStep->getConfigValue("P2").toPointF();
                pGraphObjLine->setP1(physValPoint1);
                pGraphObjLine->setP2(physValPoint2);
            }
            else if (i_pTestStep->hasConfigValue("Line")) {
                QLineF line = i_pTestStep->getConfigValue("Line").value<QLineF>();
                CUnit unit = drawingSize.unit();
                if (i_pTestStep->hasConfigValue("Line.Unit")) {
                    QString strUnit = i_pTestStep->getConfigValue("Line.Unit").toString();
                    unit = strUnit;
                }
                pGraphObjLine->setLine(CPhysValLine(*m_pDrawingScene, line, unit));
            }
        }
        pGraphObj->rename(strGraphObjName);
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strKeyInTree);
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjRect(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjRect",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;

    EGraphObjType graphObjType = EGraphObjTypeRect;
    QString strGraphObjType = graphObjType2Str(graphObjType);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        QRectF rect = i_pTestStep->getConfigValue("Rect").value<QRectF>();
        CUnit unit = drawingSize.unit();
        CDrawSettings drawSettings(graphObjType);
        CGraphObj* pGraphObj = pObjFactory->createGraphObj(m_pDrawingScene, drawSettings);
        m_pDrawingScene->addGraphObj(pGraphObj);
        CGraphObjRect* pGraphObjRect = dynamic_cast<CGraphObjRect*>(pGraphObj);
        if (i_pTestStep->hasConfigValue("Rect.Unit")) {
            QString strUnit = i_pTestStep->getConfigValue("Rect.Unit").toString();
            unit = strUnit;
        }
        if (pGraphObjRect != nullptr) {
            pGraphObjRect->setRect(CPhysValRect(*m_pDrawingScene, rect, unit));
        }
        pGraphObj->rename(strGraphObjName);
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strKeyInTree);
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjEllipse(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjEllipse",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;

    EGraphObjType graphObjType = EGraphObjTypeEllipse;
    QString strGraphObjType = graphObjType2Str(graphObjType);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        QRectF rect = i_pTestStep->getConfigValue("Rect").value<QRectF>();
        CUnit unit = drawingSize.unit();
        if (i_pTestStep->hasConfigValue("Rect.Unit")) {
            QString strUnit = i_pTestStep->getConfigValue("Rect.Unit").toString();
            unit = strUnit;
        }
        CDrawSettings drawSettings(graphObjType);
        CGraphObj* pGraphObj = pObjFactory->createGraphObj(m_pDrawingScene, drawSettings);
        m_pDrawingScene->addGraphObj(pGraphObj);
        CGraphObjEllipse* pGraphObjEllipse = dynamic_cast<CGraphObjEllipse*>(pGraphObj);
        if (pGraphObjEllipse != nullptr) {
            pGraphObjEllipse->setRect(CPhysValRect(*m_pDrawingScene, rect, unit));
        }
        pGraphObj->rename(strGraphObjName);
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strKeyInTree);
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjText(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjText",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;

    EGraphObjType graphObjType = EGraphObjTypeText;
    QString strGraphObjType = graphObjType2Str(graphObjType);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        QRectF rect = i_pTestStep->getConfigValue("Rect").value<QRectF>();
        CUnit unit = drawingSize.unit();
        if (i_pTestStep->hasConfigValue("Rect.Unit")) {
            QString strUnit = i_pTestStep->getConfigValue("Rect.Unit").toString();
            unit = strUnit;
        }
        QString strText = i_pTestStep->getConfigValue("Text").toString();
        CDrawSettings drawSettings(graphObjType);
        CGraphObj* pGraphObj = pObjFactory->createGraphObj(m_pDrawingScene, drawSettings);
        m_pDrawingScene->addGraphObj(pGraphObj);
        CGraphObjText* pGraphObjText = dynamic_cast<CGraphObjText*>(pGraphObj);
        if (pGraphObjText != nullptr) {
            pGraphObjText->setPlainText(strText);
            pGraphObjText->setRect(CPhysValRect(*m_pDrawingScene, rect, unit));
            QMargins margins = CGraphObjText::defaultMarginsInPx();
            if (i_pTestStep->hasConfigValue("Margins.Left")) {
                int iMarginLeft = i_pTestStep->getConfigValue("Margins.Left").toInt();
                int iMarginTop = i_pTestStep->getConfigValue("Margins.Top").toInt();
                int iMarginRight = i_pTestStep->getConfigValue("Margins.Right").toInt();
                int iMarginBottom = i_pTestStep->getConfigValue("Margins.Bottom").toInt();
                margins = QMargins(iMarginLeft, iMarginTop, iMarginRight, iMarginBottom);
                pGraphObjText->setMargins(margins);
            }
            if (i_pTestStep->hasConfigValue("TextWidth")) {
                double fTextWidth = i_pTestStep->getConfigValue("TextWidth").toDouble();
                pGraphObjText->setTextWidth(fTextWidth);
            }
            if (i_pTestStep->hasConfigValue("AdjustSize")) {
                bool bAdjustSize = i_pTestStep->getConfigValue("AdjustSize").toBool();
                if (bAdjustSize) {
                    pGraphObjText->adjustSize();
                }
            }
        }
        pGraphObj->rename(strGraphObjName);
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strKeyInTree);
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjPolygon(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjPolygon",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;

    EGraphObjType graphObjType = EGraphObjTypePolygon;
    QString strGraphObjType = graphObjType2Str(graphObjType);

    // Could also be Polyline
    if (i_pTestStep->hasConfigValue("GraphObjType")) {
        strGraphObjType = i_pTestStep->getConfigValue("GraphObjType").toString();
        graphObjType = str2GraphObjType(strGraphObjType);
    }
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    QPolygonF polygon = i_pTestStep->getConfigValue("Points").value<QPolygonF>();

    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        CDrawSettings drawSettings(graphObjType);
        CGraphObj* pGraphObj = pObjFactory->createGraphObj(m_pDrawingScene, drawSettings);
        m_pDrawingScene->addGraphObj(pGraphObj);
        CGraphObjPolygon* pGraphObjPolygon = dynamic_cast<CGraphObjPolygon*>(pGraphObj);
        if (pGraphObjPolygon != nullptr) {
            pGraphObjPolygon->setPolygon(polygon, drawingSize.unit());
        }
        pGraphObj->rename(strGraphObjName);
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strKeyInTree);
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjPixmap(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjPixmap",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;

    EGraphObjType graphObjType = EGraphObjTypePixmap;
    QString strGraphObjType = graphObjType2Str(graphObjType);

    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    QString strImageFilePath = i_pTestStep->getConfigValue("ImageFilePath").toString();
    QPointF pos = i_pTestStep->getConfigValue("setPos").toPointF();

    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        CDrawSettings drawSettings(graphObjType);
        CGraphObj* pGraphObj = pObjFactory->createGraphObj(m_pDrawingScene, drawSettings);
        m_pDrawingScene->addGraphObj(pGraphObj);
        CGraphObjPixmap* pGraphObjImage = dynamic_cast<CGraphObjPixmap*>(pGraphObj);
        if (pGraphObjImage != nullptr) {
            pGraphObjImage->setImageFilePath(strImageFilePath);
            pGraphObjImage->setPos(pos);
        }
        pGraphObj->rename(strGraphObjName);
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strKeyInTree);
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjConnectionPoint(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjConnectionPoint",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameConnections;

    EGraphObjType graphObjType = EGraphObjTypeConnectionPoint;
    QString strGraphObjType = graphObjType2Str(graphObjType);
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strGraphObjName;
    QString strKeyInTree;
    QString strKeyInTreeParent;
    CGraphObj* pGraphObjParent = nullptr;
    if (i_pTestStep->hasConfigValue("GraphObjKeyInTreeParent")) {
        strKeyInTreeParent = i_pTestStep->getConfigValue("GraphObjKeyInTreeParent").toString();
        pGraphObjParent = m_pDrawingScene->getGraphObj(strKeyInTreeParent);
    }
    if (pGraphObjParent == nullptr) {
        CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
        if (pObjFactory != nullptr) {
            QPointF ptPos = i_pTestStep->getConfigValue("Point").value<QPointF>();
            CUnit unit = drawingSize.unit();
            if (i_pTestStep->hasConfigValue("Point.Unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Point.Unit").toString();
                unit = strUnit;
            }
            CDrawSettings drawSettings(graphObjType);
            CGraphObj* pGraphObj = pObjFactory->createGraphObj(m_pDrawingScene, drawSettings);
            m_pDrawingScene->addGraphObj(pGraphObj);
            CGraphObjConnectionPoint* pGraphObjConnectionPoint = dynamic_cast<CGraphObjConnectionPoint*>(pGraphObj);
            if (pGraphObjConnectionPoint != nullptr) {
                pGraphObjConnectionPoint->setPosition(CPhysValPoint(*m_pDrawingScene, ptPos, unit));
            }
            strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
            pGraphObj->rename(strGraphObjName);
            strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);
        }
    }
    else {
        QString strSelectionPointType = i_pTestStep->getConfigValue("SelectionPointType").toString();
        CEnumSelectionPointType selectionPointType(strSelectionPointType);
        if (selectionPointType.enumerator() == ESelectionPointType::BoundingRectangle) {
            QString strSelectionPoint = i_pTestStep->getConfigValue("SelectionPoint").toString();
            CEnumSelectionPoint selectionPoint(strSelectionPoint);
            strGraphObjName = pGraphObjParent->addConnectionPoint(selectionPointType.enumerator(), selectionPoint.enumerator());
        }
        else if (selectionPointType.enumerator() == ESelectionPointType::PolygonPoint) {
            int idxPt = i_pTestStep->getConfigValue("Point").toInt();
            strGraphObjName = pGraphObjParent->addConnectionPoint(selectionPointType.enumerator(), idxPt);
        }
        else if (selectionPointType.enumerator() == ESelectionPointType::LineCenterPoint) {
            int idxLine = i_pTestStep->getConfigValue("Line").toInt();
            strGraphObjName = pGraphObjParent->addConnectionPoint(selectionPointType.enumerator(), idxLine);
        }
        strKeyInTree = strKeyInTreeParent + pIdxTree->nodeSeparator() + strGraphObjName;
    }


    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strKeyInTree);
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjConnectionLine(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjConnectionLine",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameConnections;

    EGraphObjType graphObjType = EGraphObjTypeConnectionLine;
    QString strGraphObjType = graphObjType2Str(graphObjType);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    QPolygonF polygon = i_pTestStep->getConfigValue("Points").value<QPolygonF>();
    QString strKeyInTreeCnctPt1 = i_pTestStep->getConfigValue("GraphObjKeyInTreeCnctPt1").toString();
    QString strKeyInTreeCnctPt2 = i_pTestStep->getConfigValue("GraphObjKeyInTreeCnctPt2").toString();
    CGraphObjConnectionPoint* pCnctPt1 = dynamic_cast<CGraphObjConnectionPoint*>(m_pDrawingScene->getGraphObj(strKeyInTreeCnctPt1));
    CGraphObjConnectionPoint* pCnctPt2 = dynamic_cast<CGraphObjConnectionPoint*>(m_pDrawingScene->getGraphObj(strKeyInTreeCnctPt2));

    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);

    if (pObjFactory != nullptr) {
        CDrawSettings drawSettings(EGraphObjTypeConnectionLine);
        CGraphObj* pGraphObj = pObjFactory->createGraphObj(m_pDrawingScene, drawSettings);
        m_pDrawingScene->addGraphObj(pGraphObj);
        CGraphObjConnectionLine* pGraphObjConnectionLine = dynamic_cast<CGraphObjConnectionLine*>(pGraphObj);
        if (pGraphObjConnectionLine != nullptr) {
            pGraphObjConnectionLine->setConnectionPoint(ELinePoint::Start, pCnctPt1);
            pGraphObjConnectionLine->setConnectionPoint(ELinePoint::End, pCnctPt2);
            if (!polygon.isEmpty()) {
                pGraphObjConnectionLine->setPolygon(polygon, drawingSize.unit());
            }
        }
        pGraphObj->rename(strGraphObjName);
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strKeyInTree);
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjGroup(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjGroup",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = graphObjType2Str(EGraphObjTypeGroup);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    if (strGraphObjName.isEmpty() && i_pTestStep->hasConfigValue("GroupName")) {
        strGraphObjName = i_pTestStep->getConfigValue("GroupName").toString();
    }
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    QStringList strlstGraphObjsAddToGroup = i_pTestStep->getConfigValue("AddToGroup").toStringList();

    QStringList strlstGraphObjsKeyInTreeGetResultValues;
    if (i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues")) {
        strlstGraphObjsKeyInTreeGetResultValues = i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList();
    }

    CGraphObjGroup* pGraphObjGroup = nullptr;
    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        CDrawSettings drawSettings(EGraphObjTypeGroup);
        pGraphObjGroup = dynamic_cast<CGraphObjGroup*>(pObjFactory->createGraphObj(m_pDrawingScene, drawSettings));
        if (pGraphObjGroup != nullptr) {
            m_pDrawingScene->addGraphObj(pGraphObjGroup);
            pGraphObjGroup->rename(strGraphObjName);
            if (i_pTestStep->hasConfigValue("Rect")) {
                QRectF rect = i_pTestStep->getConfigValue("Rect").toRectF();
                CUnit unit = m_pDrawingScene->drawingSize().unit();
                if (i_pTestStep->hasConfigValue("Rect.Unit")) {
                    QString strUnit = i_pTestStep->getConfigValue("Rect.Unit").toString();
                    unit = strUnit;
                }
                CPhysValRect physValRect(*m_pDrawingScene, rect, unit);
                pGraphObjGroup->setRect(physValRect);
            }
            for (const QString& strGraphObjNameChild : strlstGraphObjsAddToGroup) {
                strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjNameChild);
                CGraphObj* pGraphObjChild = m_pDrawingScene->getGraphObj(strKeyInTree);
                if (pGraphObjChild != nullptr) {
                    pGraphObjGroup->addToGroup(pGraphObjChild);
                }
            }
        }
    }
    if (pGraphObjGroup != nullptr && strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
        strlstGraphObjsKeyInTreeGetResultValues.append(pGraphObjGroup->keyInTree());
        for (CGraphObj* pGraphObjChild : pGraphObjGroup->childs()) {
            strlstGraphObjsKeyInTreeGetResultValues.append(pGraphObjChild->keyInTree());
        }
    }
    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    for (const QString& strGraphObjKeyInTree : strlstGraphObjsKeyInTreeGetResultValues) {
        CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strGraphObjKeyInTree);
        if (pGraphObj != nullptr) {
            strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
        }
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjUserDefined(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjUserDefined",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = i_pTestStep->getConfigValue("GraphObjFactoryGroup").toString();
    QString strGraphObjType = i_pTestStep->getConfigValue("GraphObjType").toString();
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();

    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    CGraphObj* pGraphObj = nullptr;
    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        CDrawSettings drawSettings(EGraphObjTypeGroup);
        pGraphObj = pObjFactory->createGraphObj(m_pDrawingScene, drawSettings);
        if (pGraphObj != nullptr) {
            m_pDrawingScene->addGraphObj(pGraphObj);
            pGraphObj->rename(strGraphObjName);
        }
    }
    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepAddGraphObjPluginQtWidget(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepAddGraphObjPluginQtWidget",
        /* strAddInfo   */ strMthInArgs);

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();

    QString strFactoryGroupName = i_pTestStep->getConfigValue("GraphObjFactoryGroup").toString();
    QString strGraphObjType = i_pTestStep->getConfigValue("GraphObjType").toString();
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();

    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    CGraphObj* pGraphObj = nullptr;
    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        CDrawSettings drawSettings(EGraphObjTypeGroup);
        pGraphObj = pObjFactory->createGraphObj(m_pDrawingScene, drawSettings);
        if (pGraphObj != nullptr) {
            m_pDrawingScene->addGraphObj(pGraphObj);
            pGraphObj->rename(strGraphObjName);
            if (i_pTestStep->hasConfigValue("Pos")) {
                QPointF ptPos = i_pTestStep->getConfigValue("Pos").toPointF();
                CUnit unit = drawingSize.unit();
                if (i_pTestStep->hasConfigValue("Pos.Unit")) {
                    QString strUnit = i_pTestStep->getConfigValue("Pos.Unit").toString();
                    unit = strUnit;
                }
                CPhysValPoint physValPoint(*m_pDrawingScene, ptPos, unit);
                pGraphObj->setPosition(physValPoint);
            }
        }
    }
    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepDrawGraphObj(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepDrawGraphObj",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    if (i_pTestStep->hasConfigValue("GraphObjFactoryGroup")) {
        strFactoryGroupName = i_pTestStep->getConfigValue("GraphObjFactoryGroup").toString();
    }

    QString strGraphObjType = i_pTestStep->getConfigValue("GraphObjType").toString();
    EGraphObjType graphObjType = str2GraphObjType(strGraphObjType);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    QPolygon points;
    QString strMethod = "setCurrentDrawingTool";
    if (i_pTestStep->hasConfigValue("Method")) {
        strMethod = i_pTestStep->getConfigValue("Method").toString();
    }

    if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        QString strRuntimeInfo = "-+ Method: " + strMethod;
        mthTracer.trace(strRuntimeInfo);
        strRuntimeInfo = "-+ GraphObj {Type";
        if (i_pTestStep->hasConfigValue("GraphObjType")) {
            strRuntimeInfo += i_pTestStep->getConfigValue("GraphObjType").toString();
        }
        strRuntimeInfo += ", Name: ";
        if (i_pTestStep->hasConfigValue("GraphObjName")) {
            strRuntimeInfo += i_pTestStep->getConfigValue("GraphObjName").toString();
        }
        strRuntimeInfo += "}";
        if (i_pTestStep->hasConfigValue("P1")) {
            strRuntimeInfo += ", P1 {" + qPoint2Str(i_pTestStep->getConfigValue("P1").toPoint()) + "}";
        }
        if (i_pTestStep->hasConfigValue("P2")) {
            strRuntimeInfo += ", P2 {" + qPoint2Str(i_pTestStep->getConfigValue("P2").toPoint()) + "}";
        }
        mthTracer.trace(strRuntimeInfo);
        strRuntimeInfo = "-+ DataRows [" + QString::number(i_pTestStep->getDataRowCount()) + "]";
        mthTracer.trace(strRuntimeInfo);
        if (i_pTestStep->getDataRowCount() > 0) {
            for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
                QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
                strRuntimeInfo = " . {";
                if (dataRow.keys().contains("Method")) {
                    strRuntimeInfo += "Method: " + qVariant2Str(dataRow["Method"]);
                }
                for (const QString& strKey : dataRow.keys()) {
                    if (strKey != "Method") {
                        strRuntimeInfo += ", " + strKey + ": " + qVariant2Str(dataRow[strKey]);
                    }
                }
                strRuntimeInfo += "}";
                mthTracer.trace(strRuntimeInfo);
            }
        }
    }

    CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
    if (pObjFactory != nullptr) {
        QPointF pt1 = i_pTestStep->getConfigValue("P1").toPointF();
        QPointF pt2 = pt1;
        if (i_pTestStep->hasConfigValue("P2")) {
            pt2 = i_pTestStep->getConfigValue("P2").toPointF();
        }

        if (strMethod == "setCurrentDrawingTool") {
            m_pDrawingScene->setCurrentDrawingTool(strFactoryGroupName, strGraphObjType);
            i_pTestStep->setConfigValue("Method", "mousePressEvent");
            triggerDoTestStep();
        }
        else if (strMethod == "mousePressEvent") {
            QPoint ptMousePosStart = pt1.toPoint();
            QPoint ptMousePosStop = pt2.toPoint();
            Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
            if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
                keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
            }
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePosStart);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
            ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseButtonPress,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ Qt::LeftButton,
                /* button    */ Qt::LeftButton,
                /* modifiers */ keyboardModifiers );
            m_pDrawingView->mousePressEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
            if (pt1 == pt2) {
                i_pTestStep->setConfigValue("Method", "mouseReleaseEvent");
            }
            else {
                int iMovesCount = 0;
                if (i_pTestStep->hasConfigValue("MouseMovesCount")) {
                    iMovesCount = i_pTestStep->getConfigValue("MouseMovesCount").toInt();
                }
                addMouseMoveEventDataRows(i_pTestStep, ptMousePosStart, ptMousePosStop, iMovesCount);
                i_pTestStep->setConfigValue("Method", "mouseMoveEvent");
            }
            triggerDoTestStep();
        }
        else if (strMethod == "mouseMoveEvent") {
            int iMouseMovesRemaining = i_pTestStep->getDataRowCount();
            if (iMouseMovesRemaining > 0) {
                Qt::MouseButton mouseBtn = Qt::LeftButton;
                if (i_pTestStep->hasConfigValue("MouseButtons")) {
                    mouseBtn = static_cast<Qt::MouseButton>(i_pTestStep->getConfigValue("MouseButtons").toInt());
                }
                QHash<QString, QVariant> dataRow = i_pTestStep->takeDataRow(0);
                QPoint ptMouseMovePos = dataRow["MousePos"].toPoint();
                QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMouseMovePos);
                QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
                QMouseEvent* pMouseEv = new QMouseEvent(
                    /* type      */ QEvent::MouseMove,
                    /* pos       */ ptDrawingViewMousePos,
                    /* globalPos */ ptMousePosGlobal,
                    /* button    */ Qt::NoButton,
                    /* buttons   */ mouseBtn,
                    /* modifiers */ Qt::NoModifier );
                m_pDrawingView->mouseMoveEvent(pMouseEv);
                delete pMouseEv;
                pMouseEv = nullptr;
            }
            else {
                i_pTestStep->setConfigValue("Method", "mouseReleaseEvent");
            }
            triggerDoTestStep();
        }
        else if (strMethod == "mouseReleaseEvent") {
            QPoint ptMousePos = pt2.toPoint();
            Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
            if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
                keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
            }
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
            ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseButtonRelease,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ Qt::LeftButton,
                /* buttons   */ Qt::NoButton,
                /* modifiers */ keyboardModifiers );
            m_pDrawingView->mouseReleaseEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
            if (graphObjType == EGraphObjTypeText) {
                i_pTestStep->setConfigValue("Method", "setPlainText");
            }
            else {
                i_pTestStep->setConfigValue("Method", "setResultValues");
            }
            triggerDoTestStep();
        }
        else if (strMethod == "setPlainText") {
            int iInstCount = pObjFactory->getNumberOfCreatedGraphObjects();
            QString strKeyInTreeCreated = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjType + QString::number(iInstCount-1));
            QStringList strlstResultValues;
            CGraphObjText* pGraphObjText = dynamic_cast<CGraphObjText*>(m_pDrawingScene->getGraphObj(strKeyInTreeCreated));
            if (pGraphObjText != nullptr) {
                QString strText = i_pTestStep->getConfigValue("Text").toString();
                pGraphObjText->setPlainText(strText);
                // When adjustin the size, the resulting size depends on the applied theme style.
                //pGraphObjText->adjustSize();
            }
            i_pTestStep->setConfigValue("Method", "setResultValues");
            triggerDoTestStep();
        }
        else if (strMethod == "setResultValues") {
            int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
                i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
            QString strInitialGraphObjNamePrefix = pObjFactory->graphObjNamePrefix();
            int iInstCountPrev = pObjFactory->getNumberOfCreatedGraphObjects() - 1;
            QString strGraphObjNameOfCreatedObject = strInitialGraphObjNamePrefix + QString::number(iInstCountPrev);
            QString strKeyInTreeCreated = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjNameOfCreatedObject);
            QStringList strlstResultValues;
            CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(m_pDrawingScene->getGraphObj(strKeyInTreeCreated));
            if (pGraphObj != nullptr) {
                pGraphObj->rename(strGraphObjName);
                strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
            }
            i_pTestStep->setResultValues(strlstResultValues);
            i_pTestStep->removeConfigValue("Method"); // to allow that the test may be called several times
        }
    }
}

//------------------------------------------------------------------------------
void CTest::doTestStepDrawGraphObjPolygon(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepDrawGraphObjPolygon",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;

    EGraphObjType graphObjType = EGraphObjTypePolygon;
    QString strGraphObjType = graphObjType2Str(graphObjType);

    // Could also be Polyline
    if (i_pTestStep->hasConfigValue("GraphObjType")) {
        strGraphObjType = i_pTestStep->getConfigValue("GraphObjType").toString();
        graphObjType = str2GraphObjType(strGraphObjType);
    }
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    QPolygon points = i_pTestStep->getConfigValue("Points").value<QPolygon>();
    QString strMethod = "setCurrentDrawingTool";
    if (i_pTestStep->hasConfigValue("Method")) {
        strMethod = i_pTestStep->getConfigValue("Method").toString();
    }

    if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        QString strRuntimeInfo = "-+ Method: " + strMethod;
        strRuntimeInfo += ", Points {Idx: ";
        if (i_pTestStep->hasConfigValue("Points.Idx")) {
            strRuntimeInfo += QString::number(i_pTestStep->getConfigValue("Points.Idx").toInt());
        }
        else {
            strRuntimeInfo += "n.d.";
        }
        strRuntimeInfo += ", [" + QString::number(points.size()) + "]";
        if (!points.isEmpty()) {
            strRuntimeInfo += "(";
            for (const QPoint& pt : points) {
                if (!strRuntimeInfo.endsWith("(")) strRuntimeInfo += ", ";
                strRuntimeInfo += "{" + qPoint2Str(pt) + "}";
            }
            strRuntimeInfo += ")";
        }
        strRuntimeInfo += "}";
        mthTracer.trace(strRuntimeInfo);
    }

    if (strMethod == "setCurrentDrawingTool") {
        m_pDrawingScene->setCurrentDrawingTool(strFactoryGroupName, strGraphObjType);
        i_pTestStep->setConfigValue("Method", "mousePressEvent");
        if (points.size() >= 1) {
            i_pTestStep->setConfigValue("Points.Idx", 0);
        }
        else {
            i_pTestStep->setConfigValue("Method", "setResultValues");
        }
        triggerDoTestStep();
    }
    else if (strMethod == "mousePressEvent") {
        int idxPt = i_pTestStep->getConfigValue("Points.Idx").toInt();
        if (idxPt < points.size()) {
            QPoint ptMousePos = points.at(idxPt);
            Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
            if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
                keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
            }
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
            ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseButtonPress,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ Qt::LeftButton,
                /* button    */ Qt::LeftButton,
                /* modifiers */ keyboardModifiers );
            m_pDrawingView->mousePressEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
            i_pTestStep->setConfigValue("Method", "mouseReleaseEvent");
        }
        else {
            i_pTestStep->setConfigValue("Method", "setResultValues");
        }
        triggerDoTestStep();
    }
    else if (strMethod == "mouseReleaseEvent") {
        int idxPt = i_pTestStep->getConfigValue("Points.Idx").toInt();
        if (idxPt < points.size()) {
            QPoint ptMousePos = points.at(idxPt);
            Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
            if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
                keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
            }
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
            ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseButtonRelease,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ Qt::LeftButton,
                /* buttons   */ Qt::NoButton,
                /* modifiers */ keyboardModifiers );
            m_pDrawingView->mouseReleaseEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
            if (idxPt < points.size() - 1) {
                QPoint ptMousePosStop = points.at(idxPt+1);
                int iMovesCount = 0;
                if (i_pTestStep->hasConfigValue("MouseMovesCount")) {
                    iMovesCount = i_pTestStep->getConfigValue("MouseMovesCount").toInt();
                }
                addMouseMoveEventDataRows(i_pTestStep, ptMousePos, ptMousePosStop, iMovesCount);
                i_pTestStep->setConfigValue("Method", "mouseMoveEvent");
            }
            else {
                i_pTestStep->setConfigValue("Method", "setResultValues");
            }
        }
        else {
            i_pTestStep->setConfigValue("Method", "setResultValues");
        }
        triggerDoTestStep();
    }
    else if (strMethod == "mouseMoveEvent") {
        int iMouseMovesRemaining = i_pTestStep->getDataRowCount();
        if (iMouseMovesRemaining > 0) {
            Qt::MouseButton mouseBtn = Qt::LeftButton;
            if (i_pTestStep->hasConfigValue("MouseButtons")) {
                mouseBtn = static_cast<Qt::MouseButton>(i_pTestStep->getConfigValue("MouseButtons").toInt());
            }
            QHash<QString, QVariant> dataRow = i_pTestStep->takeDataRow(0);
            QPoint ptMouseMovePos = dataRow["MousePos"].toPoint();
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMouseMovePos);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseMove,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ Qt::NoButton,
                /* buttons   */ mouseBtn,
                /* modifiers */ Qt::NoModifier );
            m_pDrawingView->mouseMoveEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
        }
        else {
            int idxPt = i_pTestStep->getConfigValue("Points.Idx").toInt();
            if (idxPt < points.size() - 2) {
                i_pTestStep->setConfigValue("Method", "mousePressEvent");
                i_pTestStep->setConfigValue("Points.Idx", idxPt + 1);
            }
            else if (idxPt == points.size() - 2) {
                i_pTestStep->setConfigValue("Method", "mouseDoubleClickEvent");
                i_pTestStep->setConfigValue("Points.Idx", idxPt + 1);
            }
            else {
                i_pTestStep->setConfigValue("Method", "setResultValues");
            }
        }
        triggerDoTestStep();
    }
    else if (strMethod == "mouseDoubleClickEvent") {
        int idxPt = i_pTestStep->getConfigValue("Points.Idx").toInt();
        if (idxPt < points.size()) {
            QPoint ptMousePos = points.at(idxPt);
            Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
            if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
                keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
            }
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
            ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseButtonDblClick,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ Qt::LeftButton,
                /* button    */ Qt::LeftButton,
                /* modifiers */ keyboardModifiers );
            m_pDrawingView->mouseDoubleClickEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
        }
        i_pTestStep->setConfigValue("Method", "setResultValues");
        i_pTestStep->removeConfigValue("Points.Idx");
        triggerDoTestStep();
    }
    else if (strMethod == "setResultValues") {
        int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
            i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
        QStringList strlstResultValues;
        // Also for EGraphObjTypePolyline a CGraphObjPolygon object is created (the type can be changed during runtime).
        QString strKeyInTreeCreated = pIdxTree->buildKeyInTreeStr(
            strEntryType, strGraphObjType + QString::number(CGraphObjPolygon::s_iInstCount-1));
        CGraphObjPolygon* pGraphObjPolygon = dynamic_cast<CGraphObjPolygon*>(m_pDrawingScene->getGraphObj(strKeyInTreeCreated));
        if (pGraphObjPolygon != nullptr) {
            pGraphObjPolygon->rename(strGraphObjName);
            strlstResultValues.append(resultValuesForGraphObj(pGraphObjPolygon, false, false, iResultValuesPrecision));
        }
        i_pTestStep->setResultValues(strlstResultValues);
        i_pTestStep->removeConfigValue("Method"); // to allow that the test may be called several times
        i_pTestStep->removeConfigValue("Points.Idx");
    }

    if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        QString strRuntimeInfo = "+- Method: ";
        if (i_pTestStep->hasConfigValue("Method")) {
            strRuntimeInfo += i_pTestStep->getConfigValue("Method").toString();
        }
        if (i_pTestStep->hasConfigValue("Points.Idx")) {
            strRuntimeInfo += ", PointsIdx: " + QString::number(i_pTestStep->getConfigValue("Points.Idx").toInt());
        }
        mthTracer.trace(strRuntimeInfo);
    }
}

//------------------------------------------------------------------------------
void CTest::doTestStepDrawGraphObjConnectionLine(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepDrawGraphObjConnectionLine",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameConnections;

    EGraphObjType graphObjType = EGraphObjTypeConnectionLine;
    QString strGraphObjType = graphObjType2Str(graphObjType);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    QPolygon points = i_pTestStep->getConfigValue("Points").value<QPolygon>();
    QString strMethod = "setCurrentDrawingTool";
    if (i_pTestStep->hasConfigValue("Method")) {
        strMethod = i_pTestStep->getConfigValue("Method").toString();
    }

    if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        QString strRuntimeInfo = "-+ Method: " + strMethod;
        mthTracer.trace(strRuntimeInfo);
        strRuntimeInfo = "-+ Points {Idx: ";
        if (i_pTestStep->hasConfigValue("Points.Idx")) {
            strRuntimeInfo += QString::number(i_pTestStep->getConfigValue("Points.Idx").toInt());
        }
        else {
            strRuntimeInfo += "n.d.";
        }
        strRuntimeInfo += ", [" + QString::number(points.size()) + "]";
        if (!points.isEmpty()) {
            strRuntimeInfo += "(";
            for (const QPoint& pt : points) {
                if (!strRuntimeInfo.endsWith("(")) strRuntimeInfo += ", ";
                strRuntimeInfo += "{" + qPoint2Str(pt) + "}";
            }
            strRuntimeInfo += ")";
        }
        strRuntimeInfo += "}";
        mthTracer.trace(strRuntimeInfo);
        strRuntimeInfo = "-+ DataRows [" + QString::number(i_pTestStep->getDataRowCount()) + "]";
        mthTracer.trace(strRuntimeInfo);
        if (i_pTestStep->getDataRowCount() > 0) {
            for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
                QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
                strRuntimeInfo = " {";
                if (dataRow.keys().contains("Method")) {
                    strRuntimeInfo += "Method: " + qVariant2Str(dataRow["Method"]);
                }
                for (const QString& strKey : dataRow.keys()) {
                    if (strKey != "Method") {
                        strRuntimeInfo += ", " + strKey + ": " + qVariant2Str(dataRow[strKey]);
                    }
                }
                strRuntimeInfo += "}";
                mthTracer.trace(strRuntimeInfo);
            }
        }
    }

    if (strMethod == "setCurrentDrawingTool") {
        m_pDrawingScene->setCurrentDrawingTool(strFactoryGroupName, strGraphObjType);
        i_pTestStep->setConfigValue("Method", "mouseMoveEvent");
        // We need at least 3 points. The start position (from which we move to the first connection point)
        // and the position of the two connection points. If more than 3 points are defined,
        // the points from index 2 to the penultimate index are additional polygon points.
        if (points.size() > 2) {
            i_pTestStep->setConfigValue("Points.Idx", 1);
            addMouseMoveEventDataRows(i_pTestStep, points[0], points[1]);
        }
        else {
            i_pTestStep->setConfigValue("Method", "setResultValues");
        }
        triggerDoTestStep();
    }
    else if (strMethod == "mousePressEvent") {
        int idxPt = i_pTestStep->getConfigValue("Points.Idx").toInt();
        QPoint ptMousePos = points.at(idxPt);
        Qt::MouseButton mouseBtn = static_cast<Qt::MouseButton>(i_pTestStep->getConfigValue("MouseButtons").toInt());
        Qt::KeyboardModifiers keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
        QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
        QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
        ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
        ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
        QMouseEvent* pMouseEv = new QMouseEvent(
            /* type      */ QEvent::MouseButtonPress,
            /* pos       */ ptDrawingViewMousePos,
            /* globalPos */ ptMousePosGlobal,
            /* button    */ mouseBtn,
            /* buttons   */ mouseBtn,
            /* modifiers */ keyboardModifiers );
            m_pDrawingView->mousePressEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
        i_pTestStep->setConfigValue("Method", "mouseReleaseEvent");
        triggerDoTestStep();
    }
    else if (strMethod == "mouseReleaseEvent") {
        int idxPt = i_pTestStep->getConfigValue("Points.Idx").toInt();
        QPoint ptMousePos = points.at(idxPt);
        Qt::MouseButton mouseBtn = static_cast<Qt::MouseButton>(i_pTestStep->getConfigValue("MouseButtons").toInt());
        Qt::KeyboardModifiers keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
        QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
        QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
        ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
        ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
        QMouseEvent* pMouseEv = new QMouseEvent(
            /* type      */ QEvent::MouseButtonRelease,
            /* pos       */ ptDrawingViewMousePos,
            /* globalPos */ ptMousePosGlobal,
            /* button    */ mouseBtn,
            /* buttons   */ Qt::NoButton,
            /* modifiers */ keyboardModifiers );
        m_pDrawingView->mouseReleaseEvent(pMouseEv);
        delete pMouseEv;
        pMouseEv = nullptr;
        if (idxPt > 0 && idxPt < (points.size()-1)) {
            i_pTestStep->setConfigValue("Method", "mouseMoveEvent");
            addMouseMoveEventDataRows(i_pTestStep, points[idxPt], points[idxPt+1]);
            i_pTestStep->setConfigValue("Points.Idx", idxPt + 1);
        }
        else if (idxPt == (points.size()-1)) {
            i_pTestStep->setConfigValue("Method", "setResultValues");
            i_pTestStep->removeConfigValue("Points.Idx");
        }
        triggerDoTestStep();
    }
    else if (strMethod == "mouseMoveEvent") {
        int iMouseMovesRemaining = i_pTestStep->getDataRowCount();
        if (iMouseMovesRemaining > 0) {
            QHash<QString, QVariant> dataRow = i_pTestStep->takeDataRow(0);
            QPoint ptMouseMovePos = dataRow["MousePos"].toPoint();
            Qt::MouseButton mouseBtn = static_cast<Qt::MouseButton>(dataRow["MouseButtons"].toInt());
            Qt::KeyboardModifiers modifiers = static_cast<Qt::KeyboardModifiers>(dataRow["KeyboardModifiers"].toInt());
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMouseMovePos);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseMove,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ Qt::NoButton,
                /* buttons   */ mouseBtn,
                /* modifiers */ modifiers );
            m_pDrawingView->mouseMoveEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
        }
        else {
            int idxPt = i_pTestStep->getConfigValue("Points.Idx").toInt();
            if (idxPt >= points.size()) {
                i_pTestStep->setConfigValue("Method", "mousePressEvent");
                i_pTestStep->setConfigValue("Points.Idx", points.size()-1);
                i_pTestStep->setConfigValue("MouseButtons", static_cast<int>(Qt::LeftButton));
                i_pTestStep->setConfigValue("KeyboardModifiers", static_cast<int>(Qt::NoModifier));
            }
            //else if (idxPt == (points.size()-1)) {
            //    // Last point. Move a bit around the last point to check whether the bitmap cursor is set.
            //    i_pTestStep->setConfigValue("Method", "mouseMoveEvent");
            //    QList<QPoint> addPoints({
            //        points.last(),
            //        QPoint(points.last().x()-1, points.last().y()-1),
            //        points.last(),
            //        QPoint(points.last().x()+1, points.last().y()+1),
            //        points.last(),
            //        QPoint(points.last().x()-1, points.last().y()-1),
            //        points.last(),
            //        QPoint(points.last().x()+1, points.last().y()+1),
            //        points.last(),
            //        QPoint(points.last().x()-1, points.last().y()-1),
            //        points.last()});
            //    for (int idxAddPt = 0; idxAddPt < (addPoints.size()-1); idxAddPt++) {
            //        addMouseMoveEventDataRows(i_pTestStep, addPoints[idxAddPt], addPoints[idxAddPt+1]);
            //    }
            //    i_pTestStep->setConfigValue("Points.Idx", idxPt + 1);
            //}
            else if (idxPt >= 1) {
                i_pTestStep->setConfigValue("Method", "mousePressEvent");
                i_pTestStep->setConfigValue("Points.Idx", idxPt);
                i_pTestStep->setConfigValue("MouseButtons", static_cast<int>(Qt::LeftButton));
                i_pTestStep->setConfigValue("KeyboardModifiers", static_cast<int>(Qt::NoModifier));
            }
            else {
                i_pTestStep->setConfigValue("Method", "mouseMoveEvent");
                addMouseMoveEventDataRows(i_pTestStep, points[idxPt], points[idxPt+1]);
                i_pTestStep->setConfigValue("Points.Idx", idxPt + 1);
            }
        }
        triggerDoTestStep();
    }
    else if (strMethod == "setResultValues") {
        int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
            i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
        QStringList strlstResultValues;
        QString strKeyInTreeCreated = pIdxTree->buildKeyInTreeStr(
            strEntryType, strGraphObjType + QString::number(CGraphObjConnectionLine::s_iInstCount-1));
        CGraphObjConnectionLine* pGraphObjConnectionLine = dynamic_cast<CGraphObjConnectionLine*>(m_pDrawingScene->getGraphObj(strKeyInTreeCreated));
        if (pGraphObjConnectionLine != nullptr) {
            pGraphObjConnectionLine->rename(strGraphObjName);
            strlstResultValues.append(resultValuesForGraphObj(pGraphObjConnectionLine, false, false, iResultValuesPrecision));
        }
        i_pTestStep->setResultValues(strlstResultValues);
        i_pTestStep->removeConfigValue("Method"); // to allow that the test may be called several times
        i_pTestStep->removeConfigValue("Points.Idx");
    }

    if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        strMethod = "?";
        if (i_pTestStep->hasConfigValue("Method")) {
            strMethod = i_pTestStep->getConfigValue("Method").toString();
        }
        QString strRuntimeInfo = "+- Method: " + strMethod;
        mthTracer.trace(strRuntimeInfo);
    }
}

//------------------------------------------------------------------------------
void CTest::doTestStepDrawGraphObjGroup(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepDrawGraphObjGroup",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = graphObjType2Str(EGraphObjTypeGroup);

    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    if (strGraphObjName.isEmpty() && i_pTestStep->hasConfigValue("GroupName")) {
        strGraphObjName = i_pTestStep->getConfigValue("GroupName").toString();
    }
    QString strEntryType = CIdxTreeEntry::entryType2Str(CIdxTreeEntry::EEntryType::Branch, EEnumEntryAliasStrSymbol);
    QString strKeyInTree = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjName);

    QPointF pt1 = i_pTestStep->getConfigValue("P1").toPointF();
    QPointF pt2 = i_pTestStep->getConfigValue("P2").toPointF();
    QString strMethod = "unsetCurrentDrawingTool";
    if (i_pTestStep->hasConfigValue("Method")) {
        strMethod = i_pTestStep->getConfigValue("Method").toString();
    }

    if (strMethod == "unsetCurrentDrawingTool") {
        m_pDrawingScene->setCurrentDrawingTool(nullptr);
        i_pTestStep->setConfigValue("Method", "mousePressEvent");
        triggerDoTestStep();
    }
    else if (strMethod == "mousePressEvent") {
        QPoint ptMousePosStart = pt1.toPoint();
        QPoint ptMousePosStop = pt2.toPoint();
        Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
        if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
            keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
        }
        QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePosStart);
        QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
        ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
        ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
        QMouseEvent* pMouseEv = new QMouseEvent(
            /* type      */ QEvent::MouseButtonPress,
            /* pos       */ ptDrawingViewMousePos,
            /* globalPos */ ptMousePosGlobal,
            /* button    */ Qt::LeftButton,
            /* button    */ Qt::LeftButton,
            /* modifiers */ keyboardModifiers );
        m_pDrawingView->mousePressEvent(pMouseEv);
        delete pMouseEv;
        pMouseEv = nullptr;
        int iMovesCount = 0;
        if (i_pTestStep->hasConfigValue("MouseMovesCount")) {
            iMovesCount = i_pTestStep->getConfigValue("MouseMovesCount").toInt();
        }
        addMouseMoveEventDataRows(i_pTestStep, ptMousePosStart, ptMousePosStop, iMovesCount);
        i_pTestStep->setConfigValue("Method", "mouseMoveEvent");
        triggerDoTestStep();
    }
    else if (strMethod == "mouseMoveEvent") {
        int iMouseMovesRemaining = i_pTestStep->getDataRowCount();
        if (iMouseMovesRemaining > 0) {
            Qt::MouseButton mouseBtn = Qt::LeftButton;
            if (i_pTestStep->hasConfigValue("MouseButtons")) {
                mouseBtn = static_cast<Qt::MouseButton>(i_pTestStep->getConfigValue("MouseButtons").toInt());
            }
            QHash<QString, QVariant> dataRow = i_pTestStep->takeDataRow(0);
            QPoint ptMouseMovePos = dataRow["MousePos"].toPoint();
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMouseMovePos);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseMove,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ Qt::NoButton,
                /* buttons   */ mouseBtn,
                /* modifiers */ Qt::NoModifier );
            m_pDrawingView->mouseMoveEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
        }
        else {
            i_pTestStep->setConfigValue("Method", "mouseReleaseEvent");
        }
        triggerDoTestStep();
    }
    else if (strMethod == "mouseReleaseEvent") {
        QPoint ptMousePos = pt2.toPoint();
        Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
        if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
            keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
        }
        QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
        QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
        ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
        ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
        QMouseEvent* pMouseEv = new QMouseEvent(
            /* type      */ QEvent::MouseButtonRelease,
            /* pos       */ ptDrawingViewMousePos,
            /* globalPos */ ptMousePosGlobal,
            /* button    */ Qt::LeftButton,
            /* buttons   */ Qt::NoButton,
            /* modifiers */ keyboardModifiers );
        m_pDrawingView->mouseReleaseEvent(pMouseEv);
        delete pMouseEv;
        pMouseEv = nullptr;
        i_pTestStep->setConfigValue("Method", "groupGraphObjsSelected");
        triggerDoTestStep();
    }
    else if (strMethod == "groupGraphObjsSelected") {
        m_pDrawingScene->groupGraphObjsSelected();
        i_pTestStep->setConfigValue("Method", "setResultValues");
        triggerDoTestStep();
    }
    else if (strMethod == "setResultValues") {
        QStringList strlstResultValues;
        QString strKeyInTreeCreated = pIdxTree->buildKeyInTreeStr(strEntryType, strGraphObjType + QString::number(CGraphObjGroup::s_iInstCount-1));
        QStringList strlstGraphObjsKeyInTreeGetResultValues;
        if (i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues")) {
            strlstGraphObjsKeyInTreeGetResultValues = i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList();
        }
        CGraphObjGroup* pGraphObjGroup = dynamic_cast<CGraphObjGroup*>(m_pDrawingScene->getGraphObj(strKeyInTreeCreated));
        if (pGraphObjGroup != nullptr) {
            // Deselect the object before changing the name. Otherwise the selection points keep their current names.
            // This would not be a problem. But this might be confusing when reading the log file.
            pGraphObjGroup->setSelected(false);
            pGraphObjGroup->rename(strGraphObjName);
        }
        if (pGraphObjGroup != nullptr && strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
            strlstGraphObjsKeyInTreeGetResultValues.append(pGraphObjGroup->keyInTree());
            for (CGraphObj* pGraphObjChild : pGraphObjGroup->childs()) {
                strlstGraphObjsKeyInTreeGetResultValues.append(pGraphObjChild->keyInTree());
            }
        }
        int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
            i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
        for (const QString& strGraphObjKeyInTree : strlstGraphObjsKeyInTreeGetResultValues) {
            CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strGraphObjKeyInTree);
            if (pGraphObj != nullptr) {
                strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
            }
        }
        i_pTestStep->setResultValues(strlstResultValues);
        i_pTestStep->removeConfigValue("Method"); // to allow that the test may be called several times
    }
}

//------------------------------------------------------------------------------
void CTest::doTestStepModifyGraphObjLineByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepModifyGraphObjLineByDirectMethodCalls",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unit = drawingSize.unit();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = graphObjType2Str(EGraphObjTypeLine);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();
    QString strMethod = i_pTestStep->getConfigValue("Method").toString();

    CGraphObjLine* pGraphObj = dynamic_cast<CGraphObjLine*>(m_pDrawingScene->getGraphObj(strGraphObjKeyInTree));
    if (pGraphObj != nullptr) {
        if (strMethod.compare("setLine", Qt::CaseInsensitive) == 0) {
            if (i_pTestStep->hasConfigValue("P1")) {
                QPointF pt = i_pTestStep->getConfigValue("P1").toPointF();
                if (i_pTestStep->hasConfigValue("P1.unit")) {
                    QString strUnit = i_pTestStep->getConfigValue("P1.unit").toString();
                    unit = strUnit;
                }
                CPhysValPoint physValPoint1(*m_pDrawingScene, pt, unit);
                pGraphObj->setP1(physValPoint1);
            }
            if (i_pTestStep->hasConfigValue("P2")) {
                QPointF pt = i_pTestStep->getConfigValue("P2").toPointF();
                if (i_pTestStep->hasConfigValue("P2.unit")) {
                    QString strUnit = i_pTestStep->getConfigValue("P2.unit").toString();
                    unit = strUnit;
                }
                CPhysValPoint physValPoint2(*m_pDrawingScene, pt, unit);
                pGraphObj->setP2(physValPoint2);
            }
        }
        else if (strMethod.compare("setPosition", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Pos").toPointF();
            if (i_pTestStep->hasConfigValue("Pos.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Pos.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setPosition(physValPoint);
        }
        else if (strMethod.compare("setLength", Qt::CaseInsensitive) == 0) {
            double fLength = i_pTestStep->getConfigValue("Length").toDouble();
            if (i_pTestStep->hasConfigValue("Length.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Length.unit").toString();
                unit = strUnit;
            }
            CPhysVal physValLength(fLength, unit);
            pGraphObj->setLength(physValLength);
        }
        else if (strMethod.compare("setRotationAngle", Qt::CaseInsensitive) == 0) {
            CPhysVal physValAngle(0.0, Units.Angle.Degree, 0.1);
            QString strAngle = i_pTestStep->getConfigValue("Angle").toString();
            physValAngle = strAngle;
            pGraphObj->setRotationAngle(physValAngle);
        }
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstGraphObjsKeyInTreeGetResultValues = i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues") ?
        i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList() : QStringList();
    QStringList strlstResultValues;
    if (pGraphObj != nullptr) {
        if (!strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
            for (const QString& strGraphObjKeyEntry : strlstGraphObjsKeyInTreeGetResultValues) {
                CGraphObj* pGraphObjAddResultValues = m_pDrawingScene->getGraphObj(strGraphObjKeyEntry);
                if (pGraphObjAddResultValues != nullptr) {
                    strlstResultValues.append(resultValuesForGraphObj(pGraphObjAddResultValues, false, false, iResultValuesPrecision));
                }
            }
        }
        else {
            strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
        }
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepModifyGraphObjRectByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepModifyGraphObjRectByDirectMethodCalls",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unit = drawingSize.unit();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = graphObjType2Str(EGraphObjTypeRect);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();
    QString strMethod = i_pTestStep->getConfigValue("Method").toString();

    CGraphObjRect* pGraphObj= dynamic_cast<CGraphObjRect*>(m_pDrawingScene->getGraphObj(strGraphObjKeyInTree));
    if (pGraphObj != nullptr) {
        if (strMethod.compare("setRotationAngle", Qt::CaseInsensitive) == 0) {
            CPhysVal physValAngle(0.0, Units.Angle.Degree, 0.1);
            QString strAngle = i_pTestStep->getConfigValue("Angle").toString();
            physValAngle = strAngle;
            pGraphObj->setRotationAngle(physValAngle);
        }
        else if (strMethod.compare("setPosition", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Pos").toPointF();
            if (i_pTestStep->hasConfigValue("Pos.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Pos.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setPosition(physValPoint);
        }
        else if (strMethod.compare("setCenter", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Center").toPointF();
            if (i_pTestStep->hasConfigValue("Center.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Center.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setCenter(physValPoint);
        }
        else if (strMethod.compare("setTopLeft", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("TopLeft").toPointF();
            if (i_pTestStep->hasConfigValue("TopLeft.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("TopLeft.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setTopLeft(physValPoint);
        }
        else if (strMethod.compare("setTopRight", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("TopRight").toPointF();
            if (i_pTestStep->hasConfigValue("TopRight.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("TopRight.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setTopRight(physValPoint);
        }
        else if (strMethod.compare("setBottomRight", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("BottomRight").toPointF();
            if (i_pTestStep->hasConfigValue("BottomRight.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("BottomRight.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setBottomRight(physValPoint);
        }
        else if (strMethod.compare("setBottomLeft", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("BottomLeft").toPointF();
            if (i_pTestStep->hasConfigValue("BottomLeft.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("BottomLeft.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setBottomLeft(physValPoint);
        }
        else if (strMethod.compare("setSize", Qt::CaseInsensitive) == 0) {
            QSizeF size = i_pTestStep->getConfigValue("Size").toSizeF();
            if (i_pTestStep->hasConfigValue("Size.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Size.unit").toString();
                unit = strUnit;
            }
            CPhysValSize physValSize(*m_pDrawingScene, size, unit);
            pGraphObj->setSize(physValSize);
        }
        else if (strMethod.compare("setWidth", Qt::CaseInsensitive) == 0) {
            CPhysVal physVal(unit);
            if (i_pTestStep->hasConfigValue("Width.unit")) {
                double fVal = i_pTestStep->getConfigValue("Width").toDouble();
                QString strUnit = i_pTestStep->getConfigValue("Width.unit").toString();
                unit = strUnit;
                physVal = CPhysVal(fVal, unit);
            }
            else {
                QString strVal = i_pTestStep->getConfigValue("Width").toString();
                physVal = strVal;
            }
            pGraphObj->setWidth(physVal);
        }
        else if (strMethod.compare("setHeight", Qt::CaseInsensitive) == 0) {
            CPhysVal physVal(unit);
            if (i_pTestStep->hasConfigValue("Height.unit")) {
                double fVal = i_pTestStep->getConfigValue("Height").toDouble();
                QString strUnit = i_pTestStep->getConfigValue("Height.unit").toString();
                unit = strUnit;
                physVal = CPhysVal(fVal, unit);
            }
            else {
                QString strVal = i_pTestStep->getConfigValue("Height").toString();
                physVal = strVal;
            }
            pGraphObj->setHeight(physVal);
        }
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstGraphObjsKeyInTreeGetResultValues = i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues") ?
        i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList() : QStringList();
    QStringList strlstResultValues;
    if (pGraphObj != nullptr) {
        if (!strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
            for (const QString& strGraphObjKeyEntry : strlstGraphObjsKeyInTreeGetResultValues) {
                CGraphObj* pGraphObjAddResultValues = m_pDrawingScene->getGraphObj(strGraphObjKeyEntry);
                if (pGraphObjAddResultValues != nullptr) {
                    strlstResultValues.append(resultValuesForGraphObj(pGraphObjAddResultValues, false, false, iResultValuesPrecision));
                }
            }
        }
        else {
            strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
        }
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepModifyGraphObjEllipseByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepModifyGraphObjEllipseByDirectMethodCalls",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unit = drawingSize.unit();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = graphObjType2Str(EGraphObjTypeEllipse);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();
    QString strMethod = i_pTestStep->getConfigValue("Method").toString();

    CGraphObjEllipse* pGraphObj= dynamic_cast<CGraphObjEllipse*>(m_pDrawingScene->getGraphObj(strGraphObjKeyInTree));
    if (pGraphObj != nullptr) {
        if (strMethod.compare("setRotationAngle", Qt::CaseInsensitive) == 0) {
            CPhysVal physValAngle(0.0, Units.Angle.Degree, 0.1);
            QString strAngle = i_pTestStep->getConfigValue("Angle").toString();
            physValAngle = strAngle;
            pGraphObj->setRotationAngle(physValAngle);
        }
        else if (strMethod.compare("setPosition", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Pos").toPointF();
            if (i_pTestStep->hasConfigValue("Pos.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Pos.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setPosition(physValPoint);
        }
        else if (strMethod.compare("setCenter", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Center").toPointF();
            if (i_pTestStep->hasConfigValue("Center.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Center.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setCenter(physValPoint);
        }
        else if (strMethod.compare("setTopLeft", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("TopLeft").toPointF();
            if (i_pTestStep->hasConfigValue("TopLeft.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("TopLeft.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setTopLeft(physValPoint);
        }
        else if (strMethod.compare("setTopRight", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("TopRight").toPointF();
            if (i_pTestStep->hasConfigValue("TopRight.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("TopRight.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setTopRight(physValPoint);
        }
        else if (strMethod.compare("setBottomRight", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("BottomRight").toPointF();
            if (i_pTestStep->hasConfigValue("BottomRight.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("BottomRight.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setBottomRight(physValPoint);
        }
        else if (strMethod.compare("setBottomLeft", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("BottomLeft").toPointF();
            if (i_pTestStep->hasConfigValue("BottomLeft.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("BottomLeft.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setBottomLeft(physValPoint);
        }
        else if (strMethod.compare("setSize", Qt::CaseInsensitive) == 0) {
            QSizeF size = i_pTestStep->getConfigValue("Size").toSizeF();
            if (i_pTestStep->hasConfigValue("Size.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Size.unit").toString();
                unit = strUnit;
            }
            CPhysValSize physValSize(*m_pDrawingScene, size, unit);
            pGraphObj->setSize(physValSize);
        }
        else if (strMethod.compare("setWidth", Qt::CaseInsensitive) == 0) {
            CPhysVal physVal(unit);
            if (i_pTestStep->hasConfigValue("Width.unit")) {
                double fVal = i_pTestStep->getConfigValue("Width").toDouble();
                QString strUnit = i_pTestStep->getConfigValue("Width.unit").toString();
                unit = strUnit;
                physVal = CPhysVal(fVal, unit);
            }
            else {
                QString strVal = i_pTestStep->getConfigValue("Width").toString();
                physVal = strVal;
            }
            pGraphObj->setWidth(physVal);
        }
        else if (strMethod.compare("setHeight", Qt::CaseInsensitive) == 0) {
            CPhysVal physVal(unit);
            if (i_pTestStep->hasConfigValue("Height.unit")) {
                double fVal = i_pTestStep->getConfigValue("Height").toDouble();
                QString strUnit = i_pTestStep->getConfigValue("Height.unit").toString();
                unit = strUnit;
                physVal = CPhysVal(fVal, unit);
            }
            else {
                QString strVal = i_pTestStep->getConfigValue("Height").toString();
                physVal = strVal;
            }
            pGraphObj->setHeight(physVal);
        }
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstGraphObjsKeyInTreeGetResultValues = i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues") ?
        i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList() : QStringList();
    QStringList strlstResultValues;
    if (pGraphObj != nullptr) {
        if (!strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
            for (const QString& strGraphObjKeyEntry : strlstGraphObjsKeyInTreeGetResultValues) {
                CGraphObj* pGraphObjAddResultValues = m_pDrawingScene->getGraphObj(strGraphObjKeyEntry);
                if (pGraphObjAddResultValues != nullptr) {
                    strlstResultValues.append(resultValuesForGraphObj(pGraphObjAddResultValues, false, false, iResultValuesPrecision));
                }
            }
        }
        else {
            strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
        }
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepModifyGraphObjTextByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepModifyGraphObjTextByDirectMethodCalls",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unit = drawingSize.unit();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = graphObjType2Str(EGraphObjTypeText);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();
    QString strMethod = i_pTestStep->getConfigValue("Method").toString();

    CGraphObjText* pGraphObj= dynamic_cast<CGraphObjText*>(m_pDrawingScene->getGraphObj(strGraphObjKeyInTree));
    if (pGraphObj != nullptr) {
        if (strMethod.compare("setRotationAngle", Qt::CaseInsensitive) == 0) {
            CPhysVal physValAngle(0.0, Units.Angle.Degree, 0.1);
            QString strAngle = i_pTestStep->getConfigValue("Angle").toString();
            physValAngle = strAngle;
            pGraphObj->setRotationAngle(physValAngle);
        }
        else if (strMethod.compare("setPosition", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Pos").toPointF();
            if (i_pTestStep->hasConfigValue("Pos.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Pos.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setPosition(physValPoint);
        }
        else if (strMethod.compare("setCenter", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Center").toPointF();
            if (i_pTestStep->hasConfigValue("Center.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Center.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setCenter(physValPoint);
        }
        else if (strMethod.compare("setTopLeft", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("TopLeft").toPointF();
            if (i_pTestStep->hasConfigValue("TopLeft.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("TopLeft.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setTopLeft(physValPoint);
        }
        else if (strMethod.compare("setTopRight", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("TopRight").toPointF();
            if (i_pTestStep->hasConfigValue("TopRight.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("TopRight.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setTopRight(physValPoint);
        }
        else if (strMethod.compare("setBottomRight", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("BottomRight").toPointF();
            if (i_pTestStep->hasConfigValue("BottomRight.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("BottomRight.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setBottomRight(physValPoint);
        }
        else if (strMethod.compare("setBottomLeft", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("BottomLeft").toPointF();
            if (i_pTestStep->hasConfigValue("BottomLeft.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("BottomLeft.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setBottomLeft(physValPoint);
        }
        else if (strMethod.compare("setSize", Qt::CaseInsensitive) == 0) {
            QSizeF size = i_pTestStep->getConfigValue("Size").toSizeF();
            if (i_pTestStep->hasConfigValue("Size.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Size.unit").toString();
                unit = strUnit;
            }
            CPhysValSize physValSize(*m_pDrawingScene, size, unit);
            pGraphObj->setSize(physValSize);
        }
        else if (strMethod.compare("setWidth", Qt::CaseInsensitive) == 0) {
            CPhysVal physVal(unit);
            if (i_pTestStep->hasConfigValue("Width.unit")) {
                double fVal = i_pTestStep->getConfigValue("Width").toDouble();
                QString strUnit = i_pTestStep->getConfigValue("Width.unit").toString();
                unit = strUnit;
                physVal = CPhysVal(fVal, unit);
            }
            else {
                QString strVal = i_pTestStep->getConfigValue("Width").toString();
                physVal = strVal;
            }
            pGraphObj->setWidth(physVal);
        }
        else if (strMethod.compare("setHeight", Qt::CaseInsensitive) == 0) {
            CPhysVal physVal(unit);
            if (i_pTestStep->hasConfigValue("Height.unit")) {
                double fVal = i_pTestStep->getConfigValue("Height").toDouble();
                QString strUnit = i_pTestStep->getConfigValue("Height.unit").toString();
                unit = strUnit;
                physVal = CPhysVal(fVal, unit);
            }
            else {
                QString strVal = i_pTestStep->getConfigValue("Height").toString();
                physVal = strVal;
            }
            pGraphObj->setHeight(physVal);
        }
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstGraphObjsKeyInTreeGetResultValues = i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues") ?
        i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList() : QStringList();
    QStringList strlstResultValues;
    if (pGraphObj != nullptr) {
        if (!strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
            for (const QString& strGraphObjKeyEntry : strlstGraphObjsKeyInTreeGetResultValues) {
                CGraphObj* pGraphObjAddResultValues = m_pDrawingScene->getGraphObj(strGraphObjKeyEntry);
                if (pGraphObjAddResultValues != nullptr) {
                    strlstResultValues.append(resultValuesForGraphObj(pGraphObjAddResultValues, false, false, iResultValuesPrecision));
                }
            }
        }
        else {
            strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
        }
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepModifyGraphObjPolylineByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepModifyGraphObjPolylineByDirectMethodCalls",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unit = drawingSize.unit();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = graphObjType2Str(EGraphObjTypePolygon);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();
    QString strMethod = i_pTestStep->getConfigValue("Method").toString();
    CPhysValPoint physValPointTaken(*m_pDrawingScene);

    if (i_pTestStep->hasConfigValue("GraphObjType")) {
        strGraphObjType = i_pTestStep->getConfigValue("GraphObjType").toString();
    }

    CGraphObjPolygon* pGraphObj = dynamic_cast<CGraphObjPolygon*>(m_pDrawingScene->getGraphObj(strGraphObjKeyInTree));
    if (pGraphObj != nullptr) {
        if (strGraphObjType.compare(graphObjType2Str(EGraphObjTypePolyline), Qt::CaseInsensitive) == 0) {
            pGraphObj->setType(EGraphObjTypePolyline);
        }
        if (strMethod.compare("setPolygon", Qt::CaseInsensitive) == 0) {
            if (i_pTestStep->hasConfigValue("Points")) {
                QPolygonF polygon = i_pTestStep->getConfigValue("Points").value<QPolygonF>();
                if (i_pTestStep->hasConfigValue("Points.Unit")) {
                    QString strUnit = i_pTestStep->getConfigValue("Points.Unit").toString();
                    unit = strUnit;
                }
                CPhysValPolygon physValPolygon(*m_pDrawingScene, polygon, unit);
                pGraphObj->setPolygon(physValPolygon);
            }
        }
        else if (strMethod.compare("setPosition", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Pos").toPointF();
            if (i_pTestStep->hasConfigValue("Pos.Unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Pos.Unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setPosition(physValPoint);
        }
        else if (strMethod.compare("setRotationAngle", Qt::CaseInsensitive) == 0) {
            CPhysVal physValAngle(0.0, Units.Angle.Degree, 0.1);
            QString strAngle = i_pTestStep->getConfigValue("Angle").toString();
            physValAngle = strAngle;
            pGraphObj->setRotationAngle(physValAngle);
        }
        else if (strMethod.compare("setWidth", Qt::CaseInsensitive) == 0) {
            double fWidth = i_pTestStep->getConfigValue("Width").toDouble();
            if (i_pTestStep->hasConfigValue("Width.Unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Width.Unit").toString();
                unit = strUnit;
            }
            CPhysVal physValWidth(fWidth, unit);
            pGraphObj->setWidth(physValWidth);
        }
        else if (strMethod.compare("setHeight", Qt::CaseInsensitive) == 0) {
            double fHeight = i_pTestStep->getConfigValue("Height").toDouble();
            if (i_pTestStep->hasConfigValue("Height.Unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Height.Unit").toString();
                unit = strUnit;
            }
            CPhysVal physValHeight(fHeight, unit);
            pGraphObj->setHeight(physValHeight);
        }
        else if (strMethod.compare("replace", Qt::CaseInsensitive) == 0) {
            int idxPt = i_pTestStep->getConfigValue("IdxPt").toInt();
            QPointF pt = i_pTestStep->getConfigValue("Point").toPointF();
            CUnit unit = m_pDrawingScene->drawingSize().unit();
            if (i_pTestStep->hasConfigValue("Point.Unit")) {
                unit = i_pTestStep->getConfigValue("Point.Unit").toString();
            }
            pGraphObj->replace(idxPt, CPhysValPoint(*m_pDrawingScene, pt, unit));
        }
        else if (strMethod.compare("append", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Point").toPointF();
            CUnit unit = m_pDrawingScene->drawingSize().unit();
            if (i_pTestStep->hasConfigValue("Point.Unit")) {
                unit = i_pTestStep->getConfigValue("Point.Unit").toString();
            }
            pGraphObj->append(CPhysValPoint(*m_pDrawingScene, pt, unit));
        }
        else if (strMethod.compare("insert", Qt::CaseInsensitive) == 0) {
            int idxPt = i_pTestStep->getConfigValue("IdxPt").toInt();
            QPointF pt = i_pTestStep->getConfigValue("Point").toPointF();
            CUnit unit = m_pDrawingScene->drawingSize().unit();
            if (i_pTestStep->hasConfigValue("Point.Unit")) {
                unit = i_pTestStep->getConfigValue("Point.Unit").toString();
            }
            pGraphObj->insert(idxPt, CPhysValPoint(*m_pDrawingScene, pt, unit));
        }
        else if (strMethod.compare("remove", Qt::CaseInsensitive) == 0) {
            int idxPt = i_pTestStep->getConfigValue("IdxPt").toInt();
            int iCount = i_pTestStep->getConfigValue("Count").toInt();
            pGraphObj->remove(idxPt, iCount);
        }
        else if (strMethod.compare("removeAt", Qt::CaseInsensitive) == 0) {
            int idxPt = i_pTestStep->getConfigValue("IdxPt").toInt();
            pGraphObj->removeAt(idxPt);
        }
        else if (strMethod.compare("removeFirst", Qt::CaseInsensitive) == 0) {
            pGraphObj->removeFirst();
        }
        else if (strMethod.compare("removeLast", Qt::CaseInsensitive) == 0) {
            pGraphObj->removeLast();
        }
        else if (strMethod.compare("takeAt", Qt::CaseInsensitive) == 0) {
            int idxPt = i_pTestStep->getConfigValue("IdxPt").toInt();
            physValPointTaken = pGraphObj->takeAt(idxPt);
        }
        else if (strMethod.compare("takeFirst", Qt::CaseInsensitive) == 0) {
            physValPointTaken = pGraphObj->takeFirst();
        }
        else if (strMethod.compare("takeLast", Qt::CaseInsensitive) == 0) {
            physValPointTaken = pGraphObj->takeLast();
        }
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstGraphObjsKeyInTreeGetResultValues = i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues") ?
        i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList() : QStringList();
    QStringList strlstResultValues;
    if (!physValPointTaken.isNull()) {
        strlstResultValues.append(
            "Taken: {" +
            physValPointTaken.toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPointTaken.unit().symbol());
    }
    if (pGraphObj != nullptr) {
        if (!strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
            for (const QString& strGraphObjKeyEntry : strlstGraphObjsKeyInTreeGetResultValues) {
                CGraphObj* pGraphObjAddResultValues = m_pDrawingScene->getGraphObj(strGraphObjKeyEntry);
                if (pGraphObjAddResultValues != nullptr) {
                    strlstResultValues.append(resultValuesForGraphObj(pGraphObjAddResultValues, false, false, iResultValuesPrecision));
                }
            }
        }
        else {
            strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
        }
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepModifyGraphObjConnectionPointByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepModifyGraphObjConnectionPointByDirectMethodCalls",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unit = drawingSize.unit();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = graphObjType2Str(EGraphObjTypeConnectionPoint);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();
    QString strMethod = i_pTestStep->getConfigValue("Method").toString();

    CGraphObjConnectionPoint* pGraphObj = dynamic_cast<CGraphObjConnectionPoint*>(m_pDrawingScene->getGraphObj(strGraphObjKeyInTree));
    if (pGraphObj != nullptr) {
        if (strMethod.compare("setPosition", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Pos").toPointF();
            if (i_pTestStep->hasConfigValue("Pos.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Pos.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObj->setPosition(physValPoint);
        }
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstGraphObjConnectionLinesKeyEntry = i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues") ?
        i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList() : QStringList();
    QStringList strlstResultValues;
    if (pGraphObj != nullptr) {
        if (!strlstGraphObjConnectionLinesKeyEntry.isEmpty()) {
            for (const QString& strGraphObjKeyEntry : strlstGraphObjConnectionLinesKeyEntry) {
                CGraphObjConnectionLine* pGraphObjConnectionLine =
                    dynamic_cast<CGraphObjConnectionLine*>(m_pDrawingScene->getGraphObj(strGraphObjKeyEntry));
                if (pGraphObjConnectionLine != nullptr) {
                    strlstResultValues.append(resultValuesForGraphObj(pGraphObjConnectionLine, false, false, iResultValuesPrecision));
                }
            }
        }
        else {
            strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
        }
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepModifyGraphObjConnectionLineByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepModifyGraphObjConnectionLineByDirectMethodCalls",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unit = drawingSize.unit();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = graphObjType2Str(EGraphObjTypeConnectionLine);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();
    QString strMethod = i_pTestStep->getConfigValue("Method").toString();
    CPhysValPoint physValPointTaken(*m_pDrawingScene);

    CGraphObjConnectionLine* pGraphObj = dynamic_cast<CGraphObjConnectionLine*>(m_pDrawingScene->getGraphObj(strGraphObjKeyInTree));
    if (pGraphObj != nullptr) {
        if (strMethod.compare("replace", Qt::CaseInsensitive) == 0) {
            int idxPt = i_pTestStep->getConfigValue("idxPt").toInt();
            QPointF pt = i_pTestStep->getConfigValue("point").toPointF();
            CUnit unit = m_pDrawingScene->drawingSize().unit();
            if (i_pTestStep->hasConfigValue("point.unit")) {
                unit = i_pTestStep->getConfigValue("point.unit").toString();
            }
            pGraphObj->replace(idxPt, CPhysValPoint(*m_pDrawingScene, pt, unit));
        }
        else if (strMethod.compare("append", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("point").toPointF();
            CUnit unit = m_pDrawingScene->drawingSize().unit();
            if (i_pTestStep->hasConfigValue("point.unit")) {
                unit = i_pTestStep->getConfigValue("point.unit").toString();
            }
            pGraphObj->append(CPhysValPoint(*m_pDrawingScene, pt, unit));
        }
        else if (strMethod.compare("insert", Qt::CaseInsensitive) == 0) {
            int idxPt = i_pTestStep->getConfigValue("idxPt").toInt();
            QPointF pt = i_pTestStep->getConfigValue("point").toPointF();
            CUnit unit = m_pDrawingScene->drawingSize().unit();
            if (i_pTestStep->hasConfigValue("point.unit")) {
                unit = i_pTestStep->getConfigValue("point.unit").toString();
            }
            pGraphObj->insert(idxPt, CPhysValPoint(*m_pDrawingScene, pt, unit));
        }
        else if (strMethod.compare("remove", Qt::CaseInsensitive) == 0) {
            int idxPt = i_pTestStep->getConfigValue("idxPt").toInt();
            int iCount = i_pTestStep->getConfigValue("count").toInt();
            pGraphObj->remove(idxPt, iCount);
        }
        else if (strMethod.compare("removeAt", Qt::CaseInsensitive) == 0) {
            int idxPt = i_pTestStep->getConfigValue("idxPt").toInt();
            pGraphObj->removeAt(idxPt);
        }
        else if (strMethod.compare("removeFirst", Qt::CaseInsensitive) == 0) {
            pGraphObj->removeFirst();
        }
        else if (strMethod.compare("removeLast", Qt::CaseInsensitive) == 0) {
            pGraphObj->removeLast();
        }
        else if (strMethod.compare("takeAt", Qt::CaseInsensitive) == 0) {
            int idxPt = i_pTestStep->getConfigValue("idxPt").toInt();
            physValPointTaken = pGraphObj->takeAt(idxPt);
        }
        else if (strMethod.compare("takeFirst", Qt::CaseInsensitive) == 0) {
            physValPointTaken = pGraphObj->takeFirst();
        }
        else if (strMethod.compare("takeLast", Qt::CaseInsensitive) == 0) {
            physValPointTaken = pGraphObj->takeLast();
        }
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    if (!physValPointTaken.isNull()) {
        strlstResultValues.append(
            "Taken: {" +
            physValPointTaken.toString(false, ", ", iResultValuesPrecision) + "} " +
            physValPointTaken.unit().symbol());
    }
    if (pGraphObj != nullptr) {
        strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepModifyGraphObjGroupByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepModifyGraphObjGroupByDirectMethodCalls",
        /* strAddInfo   */ strMthInArgs );

    const CDrawingSize& drawingSize = m_pDrawingScene->drawingSize();
    CUnit unit = drawingSize.unit();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = graphObjType2Str(EGraphObjTypeGroup);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    if (strGraphObjName.isEmpty() && i_pTestStep->hasConfigValue("GroupName")) {
        strGraphObjName = i_pTestStep->getConfigValue("GroupName").toString();
    }
    QString strGroupKeyInTree = i_pTestStep->getConfigValue("GroupKeyInTree").toString();
    QString strGraphObjChildName;
    if (i_pTestStep->hasConfigValue("GraphObjChildName")) {
        strGraphObjChildName = i_pTestStep->getConfigValue("GraphObjChildName").toString();
    }
    QString strGraphObjChildKeyInTree;
    if (i_pTestStep->hasConfigValue("GraphObjChildKeyInTree")) {
        strGraphObjChildKeyInTree = i_pTestStep->getConfigValue("GraphObjChildKeyInTree").toString();
    }
    QString strMethod = i_pTestStep->getConfigValue("Method").toString();

    QStringList strlstGraphObjsKeyInTreeGetResultValues;
    if (i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues")) {
        strlstGraphObjsKeyInTreeGetResultValues = i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList();
    }

    CGraphObjGroup* pGraphObjGroup = dynamic_cast<CGraphObjGroup*>(m_pDrawingScene->getGraphObj(strGroupKeyInTree));
    CGraphObj* pGraphObjChild = nullptr;
    if (!strGraphObjChildKeyInTree.isEmpty()) {
        pGraphObjChild = m_pDrawingScene->getGraphObj(strGraphObjChildKeyInTree);
    }
    if (pGraphObjGroup != nullptr) {
        if (strMethod.compare("ungroup", Qt::CaseInsensitive) == 0) {
            m_pDrawingScene->ungroup(pGraphObjGroup);
            pGraphObjGroup = nullptr;
        }
        else if (strMethod.compare("addToGroup", Qt::CaseInsensitive) == 0) {
            if (pGraphObjChild != nullptr) {
                pGraphObjGroup->addToGroup(pGraphObjChild);
            }
        }
        else if (strMethod.compare("removeFromGroup", Qt::CaseInsensitive) == 0) {
            if (pGraphObjChild != nullptr) {
                pGraphObjGroup->removeFromGroup(pGraphObjChild);
                if (strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
                    strlstGraphObjsKeyInTreeGetResultValues.append(pGraphObjChild->keyInTree());
                    if (pGraphObjChild->isGroup()) {
                        CGraphObjGroup* pGraphObjGroupChild = dynamic_cast<CGraphObjGroup*>(pGraphObjChild);
                        for (CGraphObj* pGraphObjChildTmp : pGraphObjGroupChild->childs()) {
                            strlstGraphObjsKeyInTreeGetResultValues.append(pGraphObjChildTmp->keyInTree());
                        }
                    }
                }
            }
        }
        else if (strMethod.compare("setRotationAngle", Qt::CaseInsensitive) == 0) {
            CPhysVal physValAngle(0.0, Units.Angle.Degree, 0.1);
            QString strAngle = i_pTestStep->getConfigValue("Angle").toString();
            physValAngle = strAngle;
            pGraphObjGroup->setRotationAngle(physValAngle);
        }
        else if (strMethod.compare("resizeToContent", Qt::CaseInsensitive) == 0) {
            pGraphObjGroup->resizeToContent();
        }
        else if (strMethod.compare("setPosition", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Pos").toPointF();
            if (i_pTestStep->hasConfigValue("Pos.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Pos.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObjGroup->setPosition(physValPoint);
        }
        else if (strMethod.compare("setCenter", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("Center").toPointF();
            if (i_pTestStep->hasConfigValue("Center.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Center.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObjGroup->setCenter(physValPoint);
        }
        else if (strMethod.compare("setTopLeft", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("TopLeft").toPointF();
            if (i_pTestStep->hasConfigValue("TopLeft.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("TopLeft.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObjGroup->setTopLeft(physValPoint);
        }
        else if (strMethod.compare("setTopRight", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("TopRight").toPointF();
            if (i_pTestStep->hasConfigValue("TopRight.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("TopRight.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObjGroup->setTopRight(physValPoint);
        }
        else if (strMethod.compare("setBottomRight", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("BottomRight").toPointF();
            if (i_pTestStep->hasConfigValue("BottomRight.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("BottomRight.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObjGroup->setBottomRight(physValPoint);
        }
        else if (strMethod.compare("setBottomLeft", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("BottomLeft").toPointF();
            if (i_pTestStep->hasConfigValue("BottomLeft.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("BottomLeft.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObjGroup->setBottomLeft(physValPoint);
        }
        else if (strMethod.compare("setSize", Qt::CaseInsensitive) == 0) {
            QSizeF size = i_pTestStep->getConfigValue("Size").toSizeF();
            if (i_pTestStep->hasConfigValue("Size.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("Size.unit").toString();
                unit = strUnit;
            }
            CPhysValSize physValSize(*m_pDrawingScene, size, unit);
            pGraphObjGroup->setSize(physValSize);
        }
        else if (strMethod.compare("setWidth", Qt::CaseInsensitive) == 0) {
            CPhysVal physVal(unit);
            if (i_pTestStep->hasConfigValue("Width.unit")) {
                double fVal = i_pTestStep->getConfigValue("Width").toDouble();
                QString strUnit = i_pTestStep->getConfigValue("Width.unit").toString();
                unit = strUnit;
                physVal = CPhysVal(fVal, unit);
            }
            else {
                QString strVal = i_pTestStep->getConfigValue("Width").toString();
                physVal = strVal;
            }
            pGraphObjGroup->setWidth(physVal);
        }
        else if (strMethod.compare("setWidthByMovingLeftCenter", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("LeftCenter").toPointF();
            if (i_pTestStep->hasConfigValue("LeftCenter.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("LeftCenter.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObjGroup->setWidthByMovingLeftCenter(physValPoint);
        }
        else if (strMethod.compare("setWidthByMovingRightCenter", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("RightCenter").toPointF();
            if (i_pTestStep->hasConfigValue("RightCenter.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("RightCenter.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObjGroup->setWidthByMovingRightCenter(physValPoint);
        }
        else if (strMethod.compare("setHeight", Qt::CaseInsensitive) == 0) {
            CPhysVal physVal(unit);
            if (i_pTestStep->hasConfigValue("Height.unit")) {
                double fVal = i_pTestStep->getConfigValue("Height").toDouble();
                QString strUnit = i_pTestStep->getConfigValue("Height.unit").toString();
                unit = strUnit;
                physVal = CPhysVal(fVal, unit);
            }
            else {
                QString strVal = i_pTestStep->getConfigValue("Height").toString();
                physVal = strVal;
            }
            pGraphObjGroup->setHeight(physVal);
        }
        else if (strMethod.compare("setHeightByMovingTopCenter", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("TopCenter").toPointF();
            if (i_pTestStep->hasConfigValue("TopCenter.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("TopCenter.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObjGroup->setHeightByMovingTopCenter(physValPoint);
        }
        else if (strMethod.compare("setHeightByMovingBottomCenter", Qt::CaseInsensitive) == 0) {
            QPointF pt = i_pTestStep->getConfigValue("BottomCenter").toPointF();
            if (i_pTestStep->hasConfigValue("BottomCenter.unit")) {
                QString strUnit = i_pTestStep->getConfigValue("BottomCenter.unit").toString();
                unit = strUnit;
            }
            CPhysValPoint physValPoint(*m_pDrawingScene, pt, unit);
            pGraphObjGroup->setHeightByMovingBottomCenter(physValPoint);
        }

        if (pGraphObjGroup != nullptr && strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
            strlstGraphObjsKeyInTreeGetResultValues.append(pGraphObjGroup->keyInTree());
            for (CGraphObj* pGraphObjChild : pGraphObjGroup->childs()) {
                strlstGraphObjsKeyInTreeGetResultValues.append(pGraphObjChild->keyInTree());
            }
        }
    }

    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
    QStringList strlstResultValues;
    for (const QString& strGraphObjKeyInTree : strlstGraphObjsKeyInTreeGetResultValues) {
        CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strGraphObjKeyInTree);
        if (pGraphObj != nullptr) {
            strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
        }
    }
    i_pTestStep->setResultValues(strlstResultValues);
}

//------------------------------------------------------------------------------
void CTest::doTestStepModifyGraphObjByMovingSelectionPoints(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepModifyGraphObjByMovingSelectionPoints",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = i_pTestStep->getConfigValue("GraphObjType").toString();
    EGraphObjType graphObjType = str2GraphObjType(strGraphObjType);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();

    // P0 got to be set if the object need to be selected before clicking on and moving the selection point.
    QPointF pt0 = i_pTestStep->getConfigValue("P0").toPointF();
    QPointF pt1 = i_pTestStep->getConfigValue("P1").toPointF();
    QPointF pt2 = i_pTestStep->getConfigValue("P2").toPointF();
    QString strMethod = "mousePressEventToSelectObject";
    if (i_pTestStep->hasConfigValue("Method")) {
        strMethod = i_pTestStep->getConfigValue("Method").toString();
    }

    if (strMethod == "mousePressEventToSelectObject") {
        m_pDrawingScene->setCurrentDrawingTool(nullptr);
        Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
        if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
            keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
        }
        QPoint ptMousePos = pt0.toPoint();
        QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
        QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
        ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
        ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
        QMouseEvent* pMouseEv = new QMouseEvent(
            /* type      */ QEvent::MouseButtonPress,
            /* pos       */ ptDrawingViewMousePos,
            /* globalPos */ ptMousePosGlobal,
            /* button    */ Qt::LeftButton,
            /* button    */ Qt::LeftButton,
            /* modifiers */ keyboardModifiers );
        m_pDrawingView->mousePressEvent(pMouseEv);
        delete pMouseEv;
        pMouseEv = nullptr;
        // Mouse press event used to to select the object before clicking on the selection point?
        i_pTestStep->setConfigValue("Method", "mouseReleaseEventToSelectObject");
        triggerDoTestStep();
    }
    else if (strMethod == "mouseReleaseEventToSelectObject") {
        Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
        if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
            keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
        }
        QPoint ptMousePos = pt0.toPoint();
        QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
        QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
        ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
        ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
        QMouseEvent* pMouseEv = new QMouseEvent(
            /* type      */ QEvent::MouseButtonRelease,
            /* pos       */ ptDrawingViewMousePos,
            /* globalPos */ ptMousePosGlobal,
            /* button    */ Qt::LeftButton,
            /* buttons   */ Qt::NoButton,
            /* modifiers */ keyboardModifiers );
        m_pDrawingView->mouseReleaseEvent(pMouseEv);
        delete pMouseEv;
        pMouseEv = nullptr;
        i_pTestStep->setConfigValue("Method", "mousePressEventOnSelectionPoint");
        triggerDoTestStep();
    }
    else if (strMethod == "mousePressEventOnSelectionPoint") {
        Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
        if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
            keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
        }
        QPoint ptMousePos = pt1.toPoint();
        QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
        QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
        ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
        ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
        QMouseEvent* pMouseEv = new QMouseEvent(
            /* type      */ QEvent::MouseButtonPress,
            /* pos       */ ptDrawingViewMousePos,
            /* globalPos */ ptMousePosGlobal,
            /* button    */ Qt::LeftButton,
            /* button    */ Qt::LeftButton,
            /* modifiers */ keyboardModifiers );
        m_pDrawingView->mousePressEvent(pMouseEv);
        delete pMouseEv;
        pMouseEv = nullptr;
        int iMovesCount = 0;
        if (i_pTestStep->hasConfigValue("MouseMovesCount")) {
            iMovesCount = i_pTestStep->getConfigValue("MouseMovesCount").toInt();
        }
        addMouseMoveEventDataRows(i_pTestStep, pt1.toPoint(), pt2.toPoint(), iMovesCount);
        i_pTestStep->setConfigValue("Method", "mouseMoveEventOnSelectionPoint");
        triggerDoTestStep();
    }
    else if (strMethod == "mouseMoveEventOnSelectionPoint") {
        int iMouseMovesRemaining = i_pTestStep->getDataRowCount();
        if (iMouseMovesRemaining > 0) {
            Qt::MouseButton mouseBtn = Qt::LeftButton;
            if (i_pTestStep->hasConfigValue("MouseButtons")) {
                mouseBtn = static_cast<Qt::MouseButton>(i_pTestStep->getConfigValue("MouseButtons").toInt());
            }
            QHash<QString, QVariant> dataRow = i_pTestStep->takeDataRow(0);
            QPoint ptMousePos = dataRow["MousePos"].toPoint();
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseMove,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ Qt::NoButton,
                /* buttons   */ mouseBtn,
                /* modifiers */ Qt::NoModifier );
            m_pDrawingView->mouseMoveEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
        }
        else {
            i_pTestStep->setConfigValue("Method", "mouseReleaseEventOnSelectionPoint");
        }
        triggerDoTestStep();
    }
    else if (strMethod == "mouseReleaseEventOnSelectionPoint") {
        Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
        if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
            keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
        }
        QPoint ptMousePos = pt2.toPoint();
        QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
        QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
        ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
        ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
        QMouseEvent* pMouseEv = new QMouseEvent(
            /* type      */ QEvent::MouseButtonRelease,
            /* pos       */ ptDrawingViewMousePos,
            /* globalPos */ ptMousePosGlobal,
            /* button    */ Qt::LeftButton,
            /* buttons   */ Qt::NoButton,
            /* modifiers */ keyboardModifiers );
        m_pDrawingView->mouseReleaseEvent(pMouseEv);
        delete pMouseEv;
        pMouseEv = nullptr;
        i_pTestStep->setConfigValue("Method", "setResultValues");
        triggerDoTestStep();
    }
    else if (strMethod == "setResultValues") {
        QStringList strlstResultValues;
        QStringList strlstGraphObjsKeyInTreeGetResultValues;
        if (i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues")) {
            strlstGraphObjsKeyInTreeGetResultValues = i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList();
        }
        if (strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
            strlstGraphObjsKeyInTreeGetResultValues.append(strGraphObjKeyInTree);
            if (graphObjType == EGraphObjTypeGroup) {
                CGraphObjGroup* pGraphObjGroup = dynamic_cast<CGraphObjGroup*>(m_pDrawingScene->getGraphObj(strGraphObjKeyInTree));
                if (pGraphObjGroup != nullptr) {
                    for (CGraphObj* pGraphObjChild : pGraphObjGroup->childs()) {
                        strlstGraphObjsKeyInTreeGetResultValues.append(pGraphObjChild->keyInTree());
                    }
                }
            }
        }
        int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
            i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
        for (const QString& strGraphObjKeyInTree : strlstGraphObjsKeyInTreeGetResultValues) {
            CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strGraphObjKeyInTree);
            if (pGraphObj != nullptr) {
                strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
            }
        }
        i_pTestStep->setResultValues(strlstResultValues);
        i_pTestStep->removeConfigValue("Method"); // to allow that the test may be called several times
    }
}

//------------------------------------------------------------------------------
void CTest::doTestStepModifyGraphObjByMouseEvents(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepModifyGraphObjByMouseEvents",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = i_pTestStep->getConfigValue("GraphObjType").toString();
    EGraphObjType graphObjType = str2GraphObjType(strGraphObjType);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();

    if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        QString strRuntimeInfo = "DataRows [" + QString::number(i_pTestStep->getDataRowCount()) + "]";
        mthTracer.trace(strRuntimeInfo);
        for (int idxRow = 0; idxRow < i_pTestStep->getDataRowCount(); ++idxRow) {
            QHash<QString, QVariant> dataRow = i_pTestStep->getDataRow(idxRow);
            QString strRuntimeInfo = " {";
            if (dataRow.keys().contains("Method")) {
                strRuntimeInfo += "Method: " + qVariant2Str(dataRow["Method"]);
            }
            for (const QString& strKey : dataRow.keys()) {
                if (strKey != "Method") {
                    strRuntimeInfo += ", " + strKey + ": " + qVariant2Str(dataRow[strKey]);
                }
            }
            strRuntimeInfo += "}";
            mthTracer.trace(strRuntimeInfo);
        }
    }

    if (i_pTestStep->getDataRowCount() > 0) {
        QHash<QString, QVariant> dataRow = i_pTestStep->takeDataRow(0);
        QString strMethod = dataRow["Method"].toString();
        QString strRuntimeInfo = "Executed {Method: " + strMethod;
        for (const QString& strKey : dataRow.keys()) {
            if (strKey != "Method") {
                strRuntimeInfo += ", " + strKey + ": " + qVariant2Str(dataRow[strKey]);
            }
        }
        strRuntimeInfo += "}";
        mthTracer.trace(strRuntimeInfo);
        if (strMethod == "setCurrentDrawingTool") {
            QString strFactoryGroupName = dataRow["FactoryGroupName"].toString();
            if (strFactoryGroupName.isEmpty()) {
                m_pDrawingScene->setCurrentDrawingTool(nullptr);
            }
            else {
                QString strFactoryGraphObjType = dataRow["FactoryGraphObjType"].toString();
                m_pDrawingScene->setCurrentDrawingTool(strFactoryGroupName, strFactoryGraphObjType);
            }
            triggerDoTestStep();
        }
        else if (strMethod == "mousePressEvent") {
            Qt::MouseButton mouseButton = Qt::LeftButton;
            if (dataRow.contains("MouseButton")) {
                mouseButton = static_cast<Qt::MouseButton>(dataRow["MouseButton"].toInt());
            }
            Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
            if (dataRow.contains("KeyboardModifiers")) {
                keyboardModifiers = static_cast<Qt::KeyboardModifiers>(dataRow["KeyboardModifiers"].toInt());
            }
            QPoint ptMousePos = dataRow["MousePos"].toPoint();
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            //ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
            //ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
            ptMousePosGlobal.setX(ptMousePosGlobal.x());
            ptMousePosGlobal.setY(ptMousePosGlobal.y());
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseButtonPress,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ mouseButton,
                /* button    */ mouseButton,
                /* modifiers */ keyboardModifiers );
            m_pDrawingView->mousePressEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
            triggerDoTestStep();
        }
        else if (strMethod == "mouseReleaseEvent") {
            Qt::MouseButton mouseButton = Qt::LeftButton;
            if (dataRow.contains("MouseButton")) {
                mouseButton = static_cast<Qt::MouseButton>(dataRow["MouseButton"].toInt());
            }
            Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
            if (dataRow.contains("KeyboardModifiers")) {
                keyboardModifiers = static_cast<Qt::KeyboardModifiers>(dataRow["KeyboardModifiers"].toInt());
            }
            QPoint ptMousePos = dataRow["MousePos"].toPoint();
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
            ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseButtonRelease,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ mouseButton,
                /* buttons   */ Qt::NoButton,
                /* modifiers */ keyboardModifiers );
            m_pDrawingView->mouseReleaseEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
            triggerDoTestStep();
        }
        else if (strMethod == "mouseMoveEvent") {
            Qt::MouseButton mouseBtns = Qt::NoButton;
            if (dataRow.contains("MouseButtons")) {
                mouseBtns = static_cast<Qt::MouseButton>(dataRow["MouseButtons"].toInt());
            }
            Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
            if (dataRow.contains("KeyboardModifiers")) {
                keyboardModifiers = static_cast<Qt::KeyboardModifiers>(dataRow["KeyboardModifiers"].toInt());
            }
            QPoint ptMousePos = dataRow["MousePos"].toPoint();
            QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
            QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
            QMouseEvent* pMouseEv = new QMouseEvent(
                /* type      */ QEvent::MouseMove,
                /* pos       */ ptDrawingViewMousePos,
                /* globalPos */ ptMousePosGlobal,
                /* button    */ Qt::NoButton,
                /* buttons   */ mouseBtns,
                /* modifiers */ keyboardModifiers );
            m_pDrawingView->mouseMoveEvent(pMouseEv);
            delete pMouseEv;
            pMouseEv = nullptr;
            triggerDoTestStep();
        }
        else if (strMethod == "activePopupWidget.keyPressEvent") {
            QWidget* pWdgtReceiver = QApplication::activePopupWidget();
            if (pWdgtReceiver != nullptr) {
                Qt::Key key = Qt::Key_Escape;
                if (dataRow.contains("Key")) {
                    key = static_cast<Qt::Key>(dataRow["Key"].toInt());
                }
                Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
                if (dataRow.contains("KeyboardModifiers")) {
                    keyboardModifiers = static_cast<Qt::KeyboardModifiers>(dataRow["KeyboardModifiers"].toInt());
                }
                QKeyEvent* pKeyEvent = new QKeyEvent(
                    /* type      */ QEvent::KeyPress,
                    /* iKey      */ key,
                    /* modifiers */ keyboardModifiers,
                    /* strText   */ "",
                    /* bAutoRep  */ false,
                    /* uCount    */ 1 );
                QApplication::postEvent(pWdgtReceiver, pKeyEvent);
                pKeyEvent = nullptr;
            }
            triggerDoTestStep();
        }
        else if (strMethod == "activePopupWidget.keyReleaseEvent") {
            QWidget* pWdgtReceiver = QApplication::activePopupWidget();
            if (pWdgtReceiver != nullptr) {
                Qt::Key key = Qt::Key_Escape;
                if (dataRow.contains("Key")) {
                    key = static_cast<Qt::Key>(dataRow["Key"].toInt());
                }
                Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
                if (dataRow.contains("KeyboardModifiers")) {
                    keyboardModifiers = static_cast<Qt::KeyboardModifiers>(dataRow["KeyboardModifiers"].toInt());
                }
                QKeyEvent* pKeyEvent = new QKeyEvent(
                    /* type      */ QEvent::KeyRelease,
                    /* iKey      */ key,
                    /* modifiers */ keyboardModifiers,
                    /* strText   */ "",
                    /* bAutoRep  */ false,
                    /* uCount    */ 1 );
                QApplication::postEvent(pWdgtReceiver, pKeyEvent);
                pKeyEvent = nullptr;
            }
            triggerDoTestStep();
        }
    }
    else {
        QStringList strlstResultValues;
        QStringList strlstGraphObjsKeyInTreeGetResultValues;
        if (i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues")) {
            strlstGraphObjsKeyInTreeGetResultValues = i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList();
        }
        if (strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
            strlstGraphObjsKeyInTreeGetResultValues.append(strGraphObjKeyInTree);
            if (graphObjType == EGraphObjTypeGroup) {
                CGraphObjGroup* pGraphObjGroup = dynamic_cast<CGraphObjGroup*>(m_pDrawingScene->getGraphObj(strGraphObjKeyInTree));
                if (pGraphObjGroup != nullptr) {
                    for (CGraphObj* pGraphObjChild : pGraphObjGroup->childs()) {
                        strlstGraphObjsKeyInTreeGetResultValues.append(pGraphObjChild->keyInTree());
                    }
                }
            }
        }
        int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
            i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
        for (const QString& strGraphObjKeyInTree : strlstGraphObjsKeyInTreeGetResultValues) {
            CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strGraphObjKeyInTree);
            QGraphicsItem* pGraphicsItem = dynamic_cast<QGraphicsItem*>(pGraphObj);
            if (pGraphObj != nullptr && pGraphicsItem != nullptr) {
                strlstResultValues.append(resultValuesForGraphObj(pGraphObj, pGraphicsItem->isSelected(), false, iResultValuesPrecision));
            }
        }
        i_pTestStep->setResultValues(strlstResultValues);
        i_pTestStep->removeConfigValue("Method"); // to allow that the test may be called several times
    }
}

//------------------------------------------------------------------------------
void CTest::doTestStepSelectAndUngroup(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepSelectAndUngroup",
        /* strAddInfo   */ strMthInArgs );

    CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();

    QString strFactoryGroupName = CObjFactory::c_strGroupNameStandardShapes;
    QString strGraphObjType = i_pTestStep->getConfigValue("GraphObjType").toString();
    EGraphObjType graphObjType = str2GraphObjType(strGraphObjType);
    QString strGraphObjName = i_pTestStep->getConfigValue("GraphObjName").toString();
    QString strGraphObjKeyInTree = i_pTestStep->getConfigValue("GraphObjKeyInTree").toString();

    // P0 got to be set if the object need to be selected before clicking on and moving the selection point.
    QPointF pt0 = i_pTestStep->getConfigValue("P0").toPointF();
    QString strMethod = "mousePressEvent";
    if (i_pTestStep->hasConfigValue("Method")) {
        strMethod = i_pTestStep->getConfigValue("Method").toString();
    }

    if (strMethod == "mousePressEvent") {
        Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
        if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
            keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
        }
        QPoint ptMousePos = pt0.toPoint();
        QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
        QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
        ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
        ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
        QMouseEvent* pMouseEv = new QMouseEvent(
            /* type      */ QEvent::MouseButtonPress,
            /* pos       */ ptDrawingViewMousePos,
            /* globalPos */ ptMousePosGlobal,
            /* button    */ Qt::LeftButton,
            /* button    */ Qt::LeftButton,
            /* modifiers */ keyboardModifiers );
        m_pDrawingView->mousePressEvent(pMouseEv);
        delete pMouseEv;
        pMouseEv = nullptr;
        i_pTestStep->setConfigValue("Method", "mouseReleaseEvent");
        triggerDoTestStep();
    }
    else if (strMethod == "mouseReleaseEvent") {
        Qt::KeyboardModifiers keyboardModifiers = Qt::NoModifier;
        if (i_pTestStep->hasConfigValue("KeyboardModifiers")) {
            keyboardModifiers = static_cast<Qt::KeyboardModifiers>(i_pTestStep->getConfigValue("KeyboardModifiers").toInt());
        }
        QPoint ptMousePos = pt0.toPoint();
        QPoint ptDrawingViewMousePos = m_pDrawingView->mapFromScene(ptMousePos);
        QPoint ptMousePosGlobal = m_pDrawingView->mapToGlobal(ptDrawingViewMousePos);
        ptMousePosGlobal.setX(ptMousePosGlobal.x()+1); // Maybe graphics view or graphics scene bug on calculating the screen position.
        ptMousePosGlobal.setY(ptMousePosGlobal.y()+1); // Without adding 1 pixel the newly created object will not be selected by the scene.
        QMouseEvent* pMouseEv = new QMouseEvent(
            /* type      */ QEvent::MouseButtonRelease,
            /* pos       */ ptDrawingViewMousePos,
            /* globalPos */ ptMousePosGlobal,
            /* button    */ Qt::LeftButton,
            /* buttons   */ Qt::NoButton,
            /* modifiers */ keyboardModifiers );
        m_pDrawingView->mouseReleaseEvent(pMouseEv);
        delete pMouseEv;
        pMouseEv = nullptr;
        i_pTestStep->setConfigValue("Method", "ungroup");
        triggerDoTestStep();
    }
    else if (strMethod == "ungroup") {
        m_pDrawingScene->ungroupGraphObjsSelected();
        i_pTestStep->setConfigValue("Method", "setResultValues");
        triggerDoTestStep();
    }
    else if (strMethod == "setResultValues") {
        QStringList strlstResultValues;
        QStringList strlstGraphObjsKeyInTreeGetResultValues;
        if (i_pTestStep->hasConfigValue("GraphObjsKeyInTreeGetResultValues")) {
            strlstGraphObjsKeyInTreeGetResultValues = i_pTestStep->getConfigValue("GraphObjsKeyInTreeGetResultValues").toStringList();
        }
        if (strlstGraphObjsKeyInTreeGetResultValues.isEmpty()) {
            strlstGraphObjsKeyInTreeGetResultValues.append(strGraphObjKeyInTree);
            if (graphObjType == EGraphObjTypeGroup) {
                CGraphObjGroup* pGraphObjGroup = dynamic_cast<CGraphObjGroup*>(m_pDrawingScene->getGraphObj(strGraphObjKeyInTree));
                if (pGraphObjGroup != nullptr) {
                    for (CGraphObj* pGraphObjChild : pGraphObjGroup->childs()) {
                        strlstGraphObjsKeyInTreeGetResultValues.append(pGraphObjChild->keyInTree());
                    }
                }
            }
        }
        int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
            i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;
        for (const QString& strGraphObjKeyInTree : strlstGraphObjsKeyInTreeGetResultValues) {
            CGraphObj* pGraphObj = m_pDrawingScene->getGraphObj(strGraphObjKeyInTree);
            if (pGraphObj != nullptr) {
                strlstResultValues.append(resultValuesForGraphObj(pGraphObj, false, false, iResultValuesPrecision));
            }
        }
        i_pTestStep->setResultValues(strlstResultValues);
        i_pTestStep->removeConfigValue("Method"); // to allow that the test may be called several times
    }
}

//------------------------------------------------------------------------------
void CTest::doTestStepSaveLoadFile(ZS::Test::CTestStep* i_pTestStep)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjDrawTestSteps, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pTestStep->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjDrawTestSteps,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "doTestStepSaveLoadFile",
        /* strAddInfo   */ strMthInArgs );

    QString strAbsDirPath = i_pTestStep->getConfigValue("AbsDirPath").toString();
    QString strFileName = i_pTestStep->getConfigValue("FileName").toString();
    QString strAbsFilePath = strAbsDirPath + QDir::separator() + strFileName;
    int iResultValuesPrecision = i_pTestStep->hasConfigValue("ResultValuesPrecision") ?
        i_pTestStep->getConfigValue("ResultValuesPrecision").toInt() : -1;

    QFileInfo fileInfo(strAbsFilePath);
    QDir dir = fileInfo.absoluteDir();
    if (!dir.exists()) {
        dir.mkpath(dir.absolutePath());
    }

    SErrResultInfo errResultInfoSave = m_pDrawingScene->save(strAbsFilePath);
    if (errResultInfoSave.isErrorResult()) {
        CErrLog::GetInstance()->addEntry(errResultInfoSave);
        i_pTestStep->setExpectedValue(SErrResultInfo().toString());
        i_pTestStep->setResultValue(errResultInfoSave.toString());
    }
    else {
        QMap<QString, CGraphObj*> mapGraphObjsByKeys;
        QStringList strlstExpectedValues;
        CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
        CIdxTree::iterator itIdxTree = pIdxTree->begin(CIdxTree::iterator::ETraversalOrder::PreOrder);
        // Connection lines will be saved at the end of the XML file.
        while (itIdxTree != pIdxTree->end()) {
            CIdxTreeEntry* pTreeEntry = *itIdxTree;
            CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pTreeEntry);
            if (pGraphObj != nullptr && !pGraphObj->isConnectionLine()) {
                mapGraphObjsByKeys.insert(pGraphObj->keyInTree(), pGraphObj);
            }
            ++itIdxTree;
        }
        for (const std::pair<QString, CGraphObj*> elem : mapGraphObjsByKeys.asKeyValueRange()) {
            strlstExpectedValues.append(resultValuesForGraphObj(elem.second, false, true, iResultValuesPrecision));
        }
        mapGraphObjsByKeys.clear();
        itIdxTree = pIdxTree->begin(CIdxTree::iterator::ETraversalOrder::PreOrder);
        while (itIdxTree != pIdxTree->end()) {
            CIdxTreeEntry* pTreeEntry = *itIdxTree;
            CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pTreeEntry);
            if (pGraphObj != nullptr && pGraphObj->isConnectionLine()) {
                mapGraphObjsByKeys.insert(pGraphObj->keyInTree(), pGraphObj);
            }
            ++itIdxTree;
        }
        for (const std::pair<QString, CGraphObj*> elem : mapGraphObjsByKeys.asKeyValueRange()) {
            strlstExpectedValues.append(resultValuesForGraphObj(elem.second, false, true, iResultValuesPrecision));
        }
        i_pTestStep->setExpectedValues(strlstExpectedValues);
    }
    if (!errResultInfoSave.isErrorResult()) {
        SErrResultInfo errResultInfoLoad = m_pDrawingScene->load(strAbsFilePath);
        if (errResultInfoLoad.isErrorResult()) {
            CErrLog::GetInstance()->addEntry(errResultInfoLoad);
            i_pTestStep->setExpectedValue(SErrResultInfo().toString());
            i_pTestStep->setResultValue(errResultInfoLoad.toString());
        }
        else {
            QMap<QString, CGraphObj*> mapGraphObjsByKeys;
            QStringList strlstResultValues;
            CIdxTree* pIdxTree = m_pDrawingScene->getGraphObjsIdxTree();
            CIdxTree::iterator itIdxTree = pIdxTree->begin(CIdxTree::iterator::ETraversalOrder::PreOrder);
            while (itIdxTree != pIdxTree->end()) {
                CIdxTreeEntry* pTreeEntry = *itIdxTree;
                CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pTreeEntry);
                if (pGraphObj != nullptr && !pGraphObj->isConnectionLine()) {
                    mapGraphObjsByKeys.insert(pGraphObj->keyInTree(), pGraphObj);
                }
                ++itIdxTree;
            }
            for (const std::pair<QString, CGraphObj*> elem : mapGraphObjsByKeys.asKeyValueRange()) {
                strlstResultValues.append(resultValuesForGraphObj(elem.second, false, true, iResultValuesPrecision));
            }
            mapGraphObjsByKeys.clear();
            itIdxTree = pIdxTree->begin(CIdxTree::iterator::ETraversalOrder::PreOrder);
            while (itIdxTree != pIdxTree->end()) {
                CIdxTreeEntry* pTreeEntry = *itIdxTree;
                CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pTreeEntry);
                if (pGraphObj != nullptr && pGraphObj->isConnectionLine()) {
                    mapGraphObjsByKeys.insert(pGraphObj->keyInTree(), pGraphObj);
                }
                ++itIdxTree;
            }
            for (const std::pair<QString, CGraphObj*> elem : mapGraphObjsByKeys.asKeyValueRange()) {
                strlstResultValues.append(resultValuesForGraphObj(elem.second, false, true, iResultValuesPrecision));
            }
            i_pTestStep->setResultValues(strlstResultValues);
        }
    }
}

/*==============================================================================
protected: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTest::initInstCounts()
//------------------------------------------------------------------------------
{
    CGraphObjLine::s_iInstCount = 0;
    CGraphObjRect::s_iInstCount = 0;
    CGraphObjEllipse::s_iInstCount = 0;
    CGraphObjPolygon::s_iInstCount = 0;
    CGraphObjText::s_iInstCount = 0;
    CGraphObjPixmap::s_iInstCount = 0;
    CGraphObjConnectionPoint::s_iInstCount = 0;
    CGraphObjConnectionLine::s_iInstCount = 0;
    CGraphObjGroup::s_iInstCount = 0;

    m_hshGraphObjNameToKeys.clear();
}

//------------------------------------------------------------------------------
void CTest::initObjectCoors()
//------------------------------------------------------------------------------
{
    // StandardShapes
    //===============

    // Lines
    //------

    m_ptPosLine1 = QPointF();
    m_lineLine1 = QLineF();
    if (m_pPhysValLine1 == nullptr) {
        m_pPhysValLine1 = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLine1 = CPhysValLine(*m_pDrawingScene);

    m_ptPosLine2 = QPointF();
    m_lineLine2 = QLineF();
    if (m_pPhysValLine2 == nullptr) {
        m_pPhysValLine2 = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLine2 = CPhysValLine(*m_pDrawingScene);

    m_ptPosLine3 = QPointF();
    m_lineLine3 = QLineF();
    if (m_pPhysValLine3 == nullptr) {
        m_pPhysValLine3 = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLine3 = CPhysValLine(*m_pDrawingScene);

    m_ptPosLine4 = QPointF();
    m_lineLine4 = QLineF();
    if (m_pPhysValLine4 == nullptr) {
        m_pPhysValLine4 = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLine4 = CPhysValLine(*m_pDrawingScene);

    m_ptPosSmallPlusSignVerticalLine = QPointF();
    m_lineSmallPlusSignVerticalLine = QLineF();
    if (m_pPhysValLineSmallPlusSignVerticalLine == nullptr) {
        m_pPhysValLineSmallPlusSignVerticalLine = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLineSmallPlusSignVerticalLine = CPhysValLine(*m_pDrawingScene);

    m_ptPosSmallPlusSignHorizontalLine = QPointF();
    m_lineSmallPlusSignHorizontalLine = QLineF();
    if (m_pPhysValLineSmallPlusSignHorizontalLine == nullptr) {
        m_pPhysValLineSmallPlusSignHorizontalLine = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLineSmallPlusSignHorizontalLine = CPhysValLine(*m_pDrawingScene);

    m_ptPosBigPlusSignVerticalLine = QPointF();
    m_lineBigPlusSignVerticalLine = QLineF();
    if (m_pPhysValLineBigPlusSignVerticalLine == nullptr) {
        m_pPhysValLineBigPlusSignVerticalLine = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLineBigPlusSignVerticalLine = CPhysValLine(*m_pDrawingScene);

    m_ptPosBigPlusSignHorizontalLine = QPointF();
    m_lineBigPlusSignHorizontalLine = QLineF();
    if (m_pPhysValLineBigPlusSignHorizontalLine == nullptr) {
        m_pPhysValLineBigPlusSignHorizontalLine = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLineBigPlusSignHorizontalLine = CPhysValLine(*m_pDrawingScene);

    m_ptPosCheckmarkLeftLine = QPointF();
    m_lineCheckmarkLeftLine = QLineF();
    if (m_pPhysValLineCheckmarkLeftLine == nullptr) {
        m_pPhysValLineCheckmarkLeftLine = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLineCheckmarkLeftLine = CPhysValLine(*m_pDrawingScene);

    m_ptPosCheckmarkRightLine = QPointF();
    m_lineCheckmarkRightLine = QLineF();
    if (m_pPhysValLineCheckmarkRightLine == nullptr) {
        m_pPhysValLineCheckmarkRightLine = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLineCheckmarkRightLine = CPhysValLine(*m_pDrawingScene);

    m_ptPosSmallRectTopLine = QPointF();
    m_lineSmallRectTopLine = QLineF();
    if (m_pPhysValLineSmallRectTopLine == nullptr) {
        m_pPhysValLineSmallRectTopLine = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLineSmallRectTopLine = CPhysValLine(*m_pDrawingScene);

    m_ptPosSmallRectRightLine = QPointF();
    m_lineSmallRectRightLine = QLineF();
    if (m_pPhysValLineSmallRectRightLine == nullptr) {
        m_pPhysValLineSmallRectRightLine = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLineSmallRectRightLine = CPhysValLine(*m_pDrawingScene);

    m_ptPosSmallRectBottomLine = QPointF();
    m_lineSmallRectBottomLine = QLineF();
    if (m_pPhysValLineSmallRectBottomLine == nullptr) {
        m_pPhysValLineSmallRectBottomLine = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLineSmallRectBottomLine = CPhysValLine(*m_pDrawingScene);

    m_ptPosSmallRectLeftLine = QPointF();
    m_lineSmallRectLeftLine = QLineF();
    if (m_pPhysValLineSmallRectLeftLine == nullptr) {
        m_pPhysValLineSmallRectLeftLine = new CPhysValLine(*m_pDrawingScene);
    }
    *m_pPhysValLineSmallRectLeftLine = CPhysValLine(*m_pDrawingScene);

    // Rectangles
    //-----------

    m_ptPosRect1 = QPointF();
    m_rectRect1 = QRectF();
    if (m_pPhysValRect1 == nullptr) {
        m_pPhysValRect1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRect1 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleRect1 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosRect2 = QPointF();
    m_rectRect2 = QRectF();
    if (m_pPhysValRect2 == nullptr) {
        m_pPhysValRect2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRect2 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleRect2 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosRect3 = QPointF();
    m_rectRect3 = QRectF();
    if (m_pPhysValRect3 == nullptr) {
        m_pPhysValRect3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRect3 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleRect3 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosRect4 = QPointF();
    m_rectRect4 = QRectF();
    if (m_pPhysValRect4 == nullptr) {
        m_pPhysValRect4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRect4 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleRect4 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosRectBigCrossVerticalBar = QPointF();
    m_rectRectBigCrossVerticalBar = QRectF();
    if (m_pPhysValRectBigCrossVerticalBar == nullptr) {
        m_pPhysValRectBigCrossVerticalBar = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectBigCrossVerticalBar = CPhysValRect(*m_pDrawingScene);
    m_physValAngleBigCrossVerticalBar = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosRectBigCrossHorizontalBar = QPointF();
    m_rectRectBigCrossHorizontalBar = QRectF();
    if (m_pPhysValRectBigCrossHorizontalBar == nullptr) {
        m_pPhysValRectBigCrossHorizontalBar = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectBigCrossHorizontalBar = CPhysValRect(*m_pDrawingScene);
    m_physValAngleBigCrossHorizontalBar = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosRectSmallCross1VerticalBar = QPointF();
    m_rectRectSmallCross1VerticalBar = QRectF();
    if (m_pPhysValRectSmallCross1VerticalBar == nullptr) {
        m_pPhysValRectSmallCross1VerticalBar = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectSmallCross1VerticalBar = CPhysValRect(*m_pDrawingScene);
    m_physValAngleSmallCross1VerticalBar = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosRectSmallCross1HorizontalBar = QPointF();
    m_rectRectSmallCross1HorizontalBar = QRectF();
    if (m_pPhysValRectSmallCross1HorizontalBar == nullptr) {
        m_pPhysValRectSmallCross1HorizontalBar = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectSmallCross1HorizontalBar = CPhysValRect(*m_pDrawingScene);
    m_physValAngleSmallCross1HorizontalBar = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosRectSmallCross2VerticalBar = QPointF();
    m_rectRectSmallCross2VerticalBar = QRectF();
    if (m_pPhysValRectSmallCross2VerticalBar == nullptr) {
        m_pPhysValRectSmallCross2VerticalBar = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectSmallCross2VerticalBar = CPhysValRect(*m_pDrawingScene);
    m_physValAngleSmallCross2VerticalBar = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosRectSmallCross2HorizontalBar = QPointF();
    m_rectRectSmallCross2HorizontalBar = QRectF();
    if (m_pPhysValRectSmallCross2HorizontalBar == nullptr) {
        m_pPhysValRectSmallCross2HorizontalBar = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectSmallCross2HorizontalBar = CPhysValRect(*m_pDrawingScene);
    m_physValAngleSmallCross2HorizontalBar = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    // Ellipses
    //----------

    m_ptPosEllipse1 = QPointF();
    m_rectEllipse1 = QRectF();
    if (m_pPhysValRectEllipse1 == nullptr) {
        m_pPhysValRectEllipse1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectEllipse1 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleEllipse1 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosEllipse2 = QPointF();
    m_rectEllipse2 = QRectF();
    if (m_pPhysValRectEllipse2 == nullptr) {
        m_pPhysValRectEllipse2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectEllipse2 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleEllipse2 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosEllipse3 = QPointF();
    m_rectEllipse3 = QRectF();
    if (m_pPhysValRectEllipse3 == nullptr) {
        m_pPhysValRectEllipse3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectEllipse3 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleEllipse3 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosEllipse4 = QPointF();
    m_rectEllipse4 = QRectF();
    if (m_pPhysValRectEllipse4 == nullptr) {
        m_pPhysValRectEllipse4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectEllipse4 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleEllipse4 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    // Texts
    //----------

    m_ptPosText1 = QPointF();
    if (m_pPhysValRectText1 == nullptr) {
        m_pPhysValRectText1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectText1 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleText1 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosText2 = QPointF();
    if (m_pPhysValRectText2 == nullptr) {
        m_pPhysValRectText2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectText2 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleText2 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosText3 = QPointF();
    if (m_pPhysValRectText3 == nullptr) {
        m_pPhysValRectText3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectText3 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleText3 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosText4 = QPointF();
    if (m_pPhysValRectText4 == nullptr) {
        m_pPhysValRectText4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectText4 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleText4 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    // Polygons
    //----------

    m_ptPosOpenArrow = QPointF();
    m_polygonOpenArrow = QPolygonF();
    if (m_pPhysValPolygonOpenArrow == nullptr) {
        m_pPhysValPolygonOpenArrow = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonOpenArrow = CPhysValPolygon(*m_pDrawingScene);
    m_physValAngleOpenArrow = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosTriangle = QPointF();
    m_polygonTriangle = QPolygonF();
    if (m_pPhysValPolygonTriangle == nullptr) {
        m_pPhysValPolygonTriangle = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonTriangle = CPhysValPolygon(*m_pDrawingScene);
    m_physValAngleTriangle = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosStar1 = QPointF();
    m_polygonStar1 = QPolygonF();
    if (m_pPhysValPolygonStar1 == nullptr) {
        m_pPhysValPolygonStar1 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonStar1 = CPhysValPolygon(*m_pDrawingScene);
    m_physValAngleStar1 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosStar2 = QPointF();
    m_polygonStar2 = QPolygonF();
    if (m_pPhysValPolygonStar2 == nullptr) {
        m_pPhysValPolygonStar2 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonStar2 = CPhysValPolygon(*m_pDrawingScene);
    m_physValAngleStar2 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosStar3 = QPointF();
    m_polygonStar3 = QPolygonF();
    if (m_pPhysValPolygonStar3 == nullptr) {
        m_pPhysValPolygonStar3 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonStar3 = CPhysValPolygon(*m_pDrawingScene);
    m_physValAngleStar3 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosStar4 = QPointF();
    m_polygonStar4 = QPolygonF();
    if (m_pPhysValPolygonStar4 == nullptr) {
        m_pPhysValPolygonStar4 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonStar4 = CPhysValPolygon(*m_pDrawingScene);
    m_physValAngleStar4 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    // Images
    //------------------

    m_ptPosPixmap1 = QPointF();
    m_sizePixmap1 = QSizeF();
    if (m_pPhysValRectPixmap1 == nullptr) {
        m_pPhysValRectPixmap1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectPixmap1 = CPhysValRect(*m_pDrawingScene);
    m_physValAnglePixmap1 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    // Groups
    //-------

    m_ptPosGroup1 = QPointF();
    m_sizeGroup1 = QSizeF();
    if (m_pPhysValRectGroup1 == nullptr) {
        m_pPhysValRectGroup1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectGroup1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosGroup2 = QPointF();
    m_sizeGroup2 = QSizeF();
    if (m_pPhysValRectGroup2 == nullptr) {
        m_pPhysValRectGroup2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectGroup2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosSmallPlusSign = QPointF();
    m_sizeSmallPlusSign = QSizeF();
    if (m_pPhysValRectSmallPlusSign == nullptr) {
        m_pPhysValRectSmallPlusSign = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectSmallPlusSign = CPhysValRect(*m_pDrawingScene);
    m_physValAngleSmallPlusSign = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosBigPlusSign = QPointF();
    m_sizeBigPlusSign = QSizeF();
    if (m_pPhysValRectBigPlusSign == nullptr) {
        m_pPhysValRectBigPlusSign = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectBigPlusSign = CPhysValRect(*m_pDrawingScene);
    m_physValAngleBigPlusSign = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosCheckmark = QPointF();
    m_sizeCheckmark = QSizeF();
    if (m_pPhysValRectCheckmark == nullptr) {
        m_pPhysValRectCheckmark = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectCheckmark = CPhysValRect(*m_pDrawingScene);
    m_physValAngleCheckmark = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosSmallRect = QPointF();
    m_sizeSmallRect = QSizeF();
    if (m_pPhysValRectSmallRect == nullptr) {
        m_pPhysValRectSmallRect = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectSmallRect = CPhysValRect(*m_pDrawingScene);
    m_physValAngleSmallRect = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosCrosses = QPointF();
    m_sizeCrosses = QSizeF();
    if (m_pPhysValRectCrosses == nullptr) {
        m_pPhysValRectCrosses = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectCrosses = CPhysValRect(*m_pDrawingScene);
    m_physValAngleCrosses = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosBigCross = QPointF();
    m_sizeBigCross = QSizeF();
    if (m_pPhysValRectBigCross == nullptr) {
        m_pPhysValRectBigCross = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectBigCross = CPhysValRect(*m_pDrawingScene);
    m_physValAngleBigCross = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosSmallCross1 = QPointF();
    m_sizeSmallCross1 = QSizeF();
    if (m_pPhysValRectSmallCross1 == nullptr) {
        m_pPhysValRectSmallCross1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectSmallCross1 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleSmallCross1 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosSmallCross2 = QPointF();
    m_sizeSmallCross2 = QSizeF();
    if (m_pPhysValRectSmallCross2 == nullptr) {
        m_pPhysValRectSmallCross2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectSmallCross2 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleSmallCross2 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosPolygons = QPointF();
    m_sizePolygons = QSizeF();
    if (m_pPhysValRectPolygons == nullptr) {
        m_pPhysValRectPolygons = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectPolygons = CPhysValRect(*m_pDrawingScene);
    m_physValAnglePolygons = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosConnectionPoints = QPointF();
    m_sizeConnectionPoints = QSizeF();
    if (m_pPhysValRectConnectionPoints == nullptr) {
        m_pPhysValRectConnectionPoints = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectConnectionPoints = CPhysValRect(*m_pDrawingScene);
    m_physValAngleConnectionPoints = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosRect1Rect2 = QPointF();
    m_sizeRect1Rect2 = QSizeF();
    if (m_pPhysValRect1Rect2 == nullptr) {
        m_pPhysValRect1Rect2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRect1Rect2 = CPhysValRect(*m_pDrawingScene);
    m_physValAngleRect1Rect2 = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    m_ptPosTopGroup = QPointF();
    m_sizeTopGroup = QSizeF();
    if (m_pPhysValRectTopGroup == nullptr) {
        m_pPhysValRectTopGroup = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectTopGroup = CPhysValRect(*m_pDrawingScene);
    m_physValAngleTopGroup = CPhysVal(0.0, Units.Angle.Degree, 0.1);

    // Connections
    //============

    // Connection Points
    //------------------

    m_ptPosConnectionPoint1 = QPointF();
    if (m_pPhysValConnectionPoint1 == nullptr) {
        m_pPhysValConnectionPoint1 = new CPhysValPoint(*m_pDrawingScene);
    }
    *m_pPhysValConnectionPoint1 = CPhysValPoint(*m_pDrawingScene);

    m_ptPosConnectionPoint2 = QPointF();
    if (m_pPhysValConnectionPoint2 == nullptr) {
        m_pPhysValConnectionPoint2 = new CPhysValPoint(*m_pDrawingScene);
    }
    *m_pPhysValConnectionPoint2 = CPhysValPoint(*m_pDrawingScene);

    m_ptPosConnectionPoint3 = QPointF();
    if (m_pPhysValConnectionPoint3 == nullptr) {
        m_pPhysValConnectionPoint3 = new CPhysValPoint(*m_pDrawingScene);
    }
    *m_pPhysValConnectionPoint3 = CPhysValPoint(*m_pDrawingScene);

    m_ptPosConnectionPoint4 = QPointF();
    if (m_pPhysValConnectionPoint4 == nullptr) {
        m_pPhysValConnectionPoint4 = new CPhysValPoint(*m_pDrawingScene);
    }
    *m_pPhysValConnectionPoint4 = CPhysValPoint(*m_pDrawingScene);

    // Connection Lines
    //-----------------

    m_polygonConnectionLineCnctPt1CnctPt2 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineCnctPt1CnctPt2 == nullptr) {
        m_pPhysValPolygonConnectionLineCnctPt1CnctPt2 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineCnctPt1CnctPt2 = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineCnctPt3CnctPt4 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineCnctPt3CnctPt4 == nullptr) {
        m_pPhysValPolygonConnectionLineCnctPt3CnctPt4 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineCnctPt3CnctPt4 = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineCnctPt1CnctPt4 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineCnctPt1CnctPt4 == nullptr) {
        m_pPhysValPolygonConnectionLineCnctPt1CnctPt4 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineCnctPt1CnctPt4 = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineCnctPt3CnctPt2 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineCnctPt3CnctPt2 == nullptr) {
        m_pPhysValPolygonConnectionLineCnctPt3CnctPt2 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineCnctPt3CnctPt2 = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineLine1P2Line2P2 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineLine1P2Line2P2 == nullptr) {
        m_pPhysValPolygonConnectionLineLine1P2Line2P2 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineLine1P2Line2P2 = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineLine2P1Line4P2 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineLine2P1Line4P2 == nullptr) {
        m_pPhysValPolygonConnectionLineLine2P1Line4P2 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineLine2P1Line4P2 = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineLine4P1Line3P1 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineLine4P1Line3P1 == nullptr) {
        m_pPhysValPolygonConnectionLineLine4P1Line3P1 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineLine4P1Line3P1 = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineLine3P2Line1P1 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineLine3P2Line1P1 == nullptr) {
        m_pPhysValPolygonConnectionLineLine3P2Line1P1 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineLine3P2Line1P1 = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineRect1BottomCenterRect2TopCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineRect1BottomCenterRect2TopCenter == nullptr) {
        m_pPhysValPolygonConnectionLineRect1BottomCenterRect2TopCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineRect1BottomCenterRect2TopCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineRect1RightCenterRect4LeftCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineRect1RightCenterRect4LeftCenter == nullptr) {
        m_pPhysValPolygonConnectionLineRect1RightCenterRect4LeftCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineRect1RightCenterRect4LeftCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineRect3BottomCenterRect4TopCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineRect3BottomCenterRect4TopCenter == nullptr) {
        m_pPhysValPolygonConnectionLineRect3BottomCenterRect4TopCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineRect3BottomCenterRect4TopCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineRect3LeftCenterRect2RightCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineRect3LeftCenterRect2RightCenter == nullptr) {
        m_pPhysValPolygonConnectionLineRect3LeftCenterRect2RightCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineRect3LeftCenterRect2RightCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineEllipse1BottomCenterEllipse2TopCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineEllipse1BottomCenterEllipse2TopCenter == nullptr) {
        m_pPhysValPolygonConnectionLineEllipse1BottomCenterEllipse2TopCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineEllipse1BottomCenterEllipse2TopCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineEllipse1RightCenterEllipse4LeftCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineEllipse1RightCenterEllipse4LeftCenter == nullptr) {
        m_pPhysValPolygonConnectionLineEllipse1RightCenterEllipse4LeftCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineEllipse1RightCenterEllipse4LeftCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineEllipse3BottomCenterEllipse4TopCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineEllipse3BottomCenterEllipse4TopCenter == nullptr) {
        m_pPhysValPolygonConnectionLineEllipse3BottomCenterEllipse4TopCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineEllipse3BottomCenterEllipse4TopCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineEllipse3LeftCenterEllipse2RightCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineEllipse3LeftCenterEllipse2RightCenter == nullptr) {
        m_pPhysValPolygonConnectionLineEllipse3LeftCenterEllipse2RightCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineEllipse3LeftCenterEllipse2RightCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineStar1BottomCenterStar2TopCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineStar1BottomCenterStar2TopCenter == nullptr) {
        m_pPhysValPolygonConnectionLineStar1BottomCenterStar2TopCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineStar1BottomCenterStar2TopCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineStar2RightCenterStar4LeftCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineStar2RightCenterStar4LeftCenter == nullptr) {
        m_pPhysValPolygonConnectionLineStar2RightCenterStar4LeftCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineStar2RightCenterStar4LeftCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineStar4TopCenterStar3BottomCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineStar4TopCenterStar3BottomCenter == nullptr) {
        m_pPhysValPolygonConnectionLineStar4TopCenterStar3BottomCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineStar4TopCenterStar3BottomCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineStar3LeftCenterStar1RightCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineStar3LeftCenterStar1RightCenter == nullptr) {
        m_pPhysValPolygonConnectionLineStar3LeftCenterStar1RightCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineStar3LeftCenterStar1RightCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineStar1LineCenterPt1Pt2Star3LineCenterPt8Pt0 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineStar1LineCenterPt1Pt2Star3LineCenterPt8Pt0 == nullptr) {
        m_pPhysValPolygonConnectionLineStar1LineCenterPt1Pt2Star3LineCenterPt8Pt0 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineStar1LineCenterPt1Pt2Star3LineCenterPt8Pt0 = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineStar2LineCenterPt4Pt5Star4LineCenterPt5Pt6 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineStar2LineCenterPt4Pt5Star4LineCenterPt5Pt6 == nullptr) {
        m_pPhysValPolygonConnectionLineStar2LineCenterPt4Pt5Star4LineCenterPt5Pt6 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineStar2LineCenterPt4Pt5Star4LineCenterPt5Pt6 = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineText1BottomCenterText2TopCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineText1BottomCenterText2TopCenter == nullptr) {
        m_pPhysValPolygonConnectionLineText1BottomCenterText2TopCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineText1BottomCenterText2TopCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineText1RightCenterText4LeftCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineText1RightCenterText4LeftCenter == nullptr) {
        m_pPhysValPolygonConnectionLineText1RightCenterText4LeftCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineText1RightCenterText4LeftCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineText3BottomCenterText4TopCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineText3BottomCenterText4TopCenter == nullptr) {
        m_pPhysValPolygonConnectionLineText3BottomCenterText4TopCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineText3BottomCenterText4TopCenter = CPhysValPolygon(*m_pDrawingScene);

    m_polygonConnectionLineText3LeftCenterText2RightCenter = QPolygonF();
    if (m_pPhysValPolygonConnectionLineText3LeftCenterText2RightCenter == nullptr) {
        m_pPhysValPolygonConnectionLineText3LeftCenterText2RightCenter = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineText3LeftCenterText2RightCenter = CPhysValPolygon(*m_pDrawingScene);

    // Plugins
    //========

    // Electricity
    //------------

    // Capacitors
    m_ptPosElectricityCapacitor1 = QPointF();
    if (m_pPhysValRectElectricityCapacitor1 == nullptr) {
        m_pPhysValRectElectricityCapacitor1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityCapacitor1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityCapacitor2 = QPointF();
    if (m_pPhysValRectElectricityCapacitor2 == nullptr) {
        m_pPhysValRectElectricityCapacitor2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityCapacitor2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityCapacitor3 = QPointF();
    if (m_pPhysValRectElectricityCapacitor3 == nullptr) {
        m_pPhysValRectElectricityCapacitor3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityCapacitor3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityCapacitor4 = QPointF();
    if (m_pPhysValRectElectricityCapacitor4 == nullptr) {
        m_pPhysValRectElectricityCapacitor4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityCapacitor4 = CPhysValRect(*m_pDrawingScene);

    m_polygonConnectionLineC1P2C2P1 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineC1P2C2P1 == nullptr) {
        m_pPhysValPolygonConnectionLineC1P2C2P1 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineC1P2C2P1 = CPhysValPolygon(*m_pDrawingScene);

    // Diodes
    m_ptPosElectricityDiode1 = QPointF();
    if (m_pPhysValRectElectricityDiode1 == nullptr) {
        m_pPhysValRectElectricityDiode1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityDiode1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityDiode2 = QPointF();
    if (m_pPhysValRectElectricityDiode2 == nullptr) {
        m_pPhysValRectElectricityDiode2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityDiode2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityDiode3 = QPointF();
    if (m_pPhysValRectElectricityDiode3 == nullptr) {
        m_pPhysValRectElectricityDiode3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityDiode3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityDiode4 = QPointF();
    if (m_pPhysValRectElectricityDiode4 == nullptr) {
        m_pPhysValRectElectricityDiode4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityDiode4 = CPhysValRect(*m_pDrawingScene);

    m_polygonConnectionLineD1P2D2P1 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineD1P2D2P1 == nullptr) {
        m_pPhysValPolygonConnectionLineD1P2D2P1 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineD1P2D2P1 = CPhysValPolygon(*m_pDrawingScene);

    // Inductors
    m_ptPosElectricityInductor1 = QPointF();
    if (m_pPhysValRectElectricityInductor1 == nullptr) {
        m_pPhysValRectElectricityInductor1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityInductor1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityInductor2 = QPointF();
    if (m_pPhysValRectElectricityInductor2 == nullptr) {
        m_pPhysValRectElectricityInductor2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityInductor2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityInductor3 = QPointF();
    if (m_pPhysValRectElectricityInductor3 == nullptr) {
        m_pPhysValRectElectricityInductor3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityInductor3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityInductor4 = QPointF();
    if (m_pPhysValRectElectricityInductor4 == nullptr) {
        m_pPhysValRectElectricityInductor4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityInductor4 = CPhysValRect(*m_pDrawingScene);

    m_polygonConnectionLineL1P2L2P1 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineL1P2L2P1 == nullptr) {
        m_pPhysValPolygonConnectionLineL1P2L2P1 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineL1P2L2P1 = CPhysValPolygon(*m_pDrawingScene);

    // Resistors
    m_ptPosElectricityResistor1 = QPointF();
    if (m_pPhysValRectElectricityResistor1 == nullptr) {
        m_pPhysValRectElectricityResistor1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityResistor1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityResistor2 = QPointF();
    if (m_pPhysValRectElectricityResistor2 == nullptr) {
        m_pPhysValRectElectricityResistor2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityResistor2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityResistor3 = QPointF();
    if (m_pPhysValRectElectricityResistor3 == nullptr) {
        m_pPhysValRectElectricityResistor3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityResistor3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityResistor4 = QPointF();
    if (m_pPhysValRectElectricityResistor4 == nullptr) {
        m_pPhysValRectElectricityResistor4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityResistor4 = CPhysValRect(*m_pDrawingScene);

    m_polygonConnectionLineR1P2R2P1 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineR1P2R2P1 == nullptr) {
        m_pPhysValPolygonConnectionLineR1P2R2P1 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineR1P2R2P1 = CPhysValPolygon(*m_pDrawingScene);

    // Switches
    m_ptPosElectricitySwitch1 = QPointF();
    if (m_pPhysValRectElectricitySwitch1 == nullptr) {
        m_pPhysValRectElectricitySwitch1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricitySwitch1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricitySwitch2 = QPointF();
    if (m_pPhysValRectElectricitySwitch2 == nullptr) {
        m_pPhysValRectElectricitySwitch2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricitySwitch2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricitySwitch3 = QPointF();
    if (m_pPhysValRectElectricitySwitch3 == nullptr) {
        m_pPhysValRectElectricitySwitch3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricitySwitch3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricitySwitch4 = QPointF();
    if (m_pPhysValRectElectricitySwitch4 == nullptr) {
        m_pPhysValRectElectricitySwitch4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricitySwitch4 = CPhysValRect(*m_pDrawingScene);

    m_polygonConnectionLineS1P2S2P1 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineS1P2S2P1 == nullptr) {
        m_pPhysValPolygonConnectionLineS1P2S2P1 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineS1P2S2P1 = CPhysValPolygon(*m_pDrawingScene);

    // Transistors
    m_ptPosElectricityTransistor1 = QPointF();
    if (m_pPhysValRectElectricityTransistor1 == nullptr) {
        m_pPhysValRectElectricityTransistor1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityTransistor1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityTransistor2 = QPointF();
    if (m_pPhysValRectElectricityTransistor2 == nullptr) {
        m_pPhysValRectElectricityTransistor2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityTransistor2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityTransistor3 = QPointF();
    if (m_pPhysValRectElectricityTransistor3 == nullptr) {
        m_pPhysValRectElectricityTransistor3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityTransistor3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityTransistor4 = QPointF();
    if (m_pPhysValRectElectricityTransistor4 == nullptr) {
        m_pPhysValRectElectricityTransistor4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityTransistor4 = CPhysValRect(*m_pDrawingScene);

    m_polygonConnectionLineT1P2T2P1 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineT1P2T2P1 == nullptr) {
        m_pPhysValPolygonConnectionLineT1P2T2P1 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineT1P2T2P1 = CPhysValPolygon(*m_pDrawingScene);

    // VoltageSources
    m_ptPosElectricityVoltageSource1 = QPointF();
    if (m_pPhysValRectElectricityVoltageSource1 == nullptr) {
        m_pPhysValRectElectricityVoltageSource1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityVoltageSource1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityVoltageSource2 = QPointF();
    if (m_pPhysValRectElectricityVoltageSource2 == nullptr) {
        m_pPhysValRectElectricityVoltageSource2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityVoltageSource2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityVoltageSource3 = QPointF();
    if (m_pPhysValRectElectricityVoltageSource3 == nullptr) {
        m_pPhysValRectElectricityVoltageSource3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityVoltageSource3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosElectricityVoltageSource4 = QPointF();
    if (m_pPhysValRectElectricityVoltageSource4 == nullptr) {
        m_pPhysValRectElectricityVoltageSource4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectElectricityVoltageSource4 = CPhysValRect(*m_pDrawingScene);

    m_polygonConnectionLineV1P2V2P1 = QPolygonF();
    if (m_pPhysValPolygonConnectionLineV1P2V2P1 == nullptr) {
        m_pPhysValPolygonConnectionLineV1P2V2P1 = new CPhysValPolygon(*m_pDrawingScene);
    }
    *m_pPhysValPolygonConnectionLineV1P2V2P1 = CPhysValPolygon(*m_pDrawingScene);

    // QtWidgets
    //------------

    // CheckBoxes
    m_ptPosQtWidgetsCheckBox1 = QPointF();
    if (m_pPhysValRectQtWidgetsCheckBox1 == nullptr) {
        m_pPhysValRectQtWidgetsCheckBox1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsCheckBox1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsCheckBox2 = QPointF();
    if (m_pPhysValRectQtWidgetsCheckBox2 == nullptr) {
        m_pPhysValRectQtWidgetsCheckBox2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsCheckBox2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsCheckBox3 = QPointF();
    if (m_pPhysValRectQtWidgetsCheckBox3 == nullptr) {
        m_pPhysValRectQtWidgetsCheckBox3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsCheckBox3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsCheckBox4 = QPointF();
    if (m_pPhysValRectQtWidgetsCheckBox4 == nullptr) {
        m_pPhysValRectQtWidgetsCheckBox4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsCheckBox4 = CPhysValRect(*m_pDrawingScene);

    // ComboBoxes
    m_ptPosQtWidgetsComboBox1 = QPointF();
    if (m_pPhysValRectQtWidgetsComboBox1 == nullptr) {
        m_pPhysValRectQtWidgetsComboBox1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsComboBox1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsComboBox2 = QPointF();
    if (m_pPhysValRectQtWidgetsComboBox2 == nullptr) {
        m_pPhysValRectQtWidgetsComboBox2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsComboBox2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsComboBox3 = QPointF();
    if (m_pPhysValRectQtWidgetsComboBox3 == nullptr) {
        m_pPhysValRectQtWidgetsComboBox3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsComboBox3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsComboBox4 = QPointF();
    if (m_pPhysValRectQtWidgetsComboBox4 == nullptr) {
        m_pPhysValRectQtWidgetsComboBox4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsComboBox4 = CPhysValRect(*m_pDrawingScene);

    // GroupBoxes
    m_ptPosQtWidgetsGroupBox1 = QPointF();
    if (m_pPhysValRectQtWidgetsGroupBox1 == nullptr) {
        m_pPhysValRectQtWidgetsGroupBox1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsGroupBox1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsGroupBox2 = QPointF();
    if (m_pPhysValRectQtWidgetsGroupBox2 == nullptr) {
        m_pPhysValRectQtWidgetsGroupBox2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsGroupBox2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsGroupBox3 = QPointF();
    if (m_pPhysValRectQtWidgetsGroupBox3 == nullptr) {
        m_pPhysValRectQtWidgetsGroupBox3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsGroupBox3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsGroupBox4 = QPointF();
    if (m_pPhysValRectQtWidgetsGroupBox4 == nullptr) {
        m_pPhysValRectQtWidgetsGroupBox4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsGroupBox4 = CPhysValRect(*m_pDrawingScene);

    // Labels
    m_ptPosQtWidgetsLabel1 = QPointF();
    if (m_pPhysValRectQtWidgetsLabel1 == nullptr) {
        m_pPhysValRectQtWidgetsLabel1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsLabel1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsLabel2 = QPointF();
    if (m_pPhysValRectQtWidgetsLabel2 == nullptr) {
        m_pPhysValRectQtWidgetsLabel2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsLabel2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsLabel3 = QPointF();
    if (m_pPhysValRectQtWidgetsLabel3 == nullptr) {
        m_pPhysValRectQtWidgetsLabel3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsLabel3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsLabel4 = QPointF();
    if (m_pPhysValRectQtWidgetsLabel4 == nullptr) {
        m_pPhysValRectQtWidgetsLabel4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsLabel4 = CPhysValRect(*m_pDrawingScene);

    // LineEdits
    m_ptPosQtWidgetsLineEdit1 = QPointF();
    if (m_pPhysValRectQtWidgetsLineEdit1 == nullptr) {
        m_pPhysValRectQtWidgetsLineEdit1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsLineEdit1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsLineEdit2 = QPointF();
    if (m_pPhysValRectQtWidgetsLineEdit2 == nullptr) {
        m_pPhysValRectQtWidgetsLineEdit2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsLineEdit2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsLineEdit3 = QPointF();
    if (m_pPhysValRectQtWidgetsLineEdit3 == nullptr) {
        m_pPhysValRectQtWidgetsLineEdit3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsLineEdit3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsLineEdit4 = QPointF();
    if (m_pPhysValRectQtWidgetsLineEdit4 == nullptr) {
        m_pPhysValRectQtWidgetsLineEdit4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsLineEdit4 = CPhysValRect(*m_pDrawingScene);

    // PushButtons
    m_ptPosQtWidgetsPushButton1 = QPointF();
    if (m_pPhysValRectQtWidgetsPushButton1 == nullptr) {
        m_pPhysValRectQtWidgetsPushButton1 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsPushButton1 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsPushButton2 = QPointF();
    if (m_pPhysValRectQtWidgetsPushButton2 == nullptr) {
        m_pPhysValRectQtWidgetsPushButton2 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsPushButton2 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsPushButton3 = QPointF();
    if (m_pPhysValRectQtWidgetsPushButton3 == nullptr) {
        m_pPhysValRectQtWidgetsPushButton3 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsPushButton3 = CPhysValRect(*m_pDrawingScene);

    m_ptPosQtWidgetsPushButton4 = QPointF();
    if (m_pPhysValRectQtWidgetsPushButton4 == nullptr) {
        m_pPhysValRectQtWidgetsPushButton4 = new CPhysValRect(*m_pDrawingScene);
    }
    *m_pPhysValRectQtWidgetsPushButton4 = CPhysValRect(*m_pDrawingScene);
}

//------------------------------------------------------------------------------
/*! @brief Adds data rows to simulate mouse events and returns the final mouse position.
*/
QPoint CTest::addMouseMoveEventDataRows(
    ZS::Test::CTestStep* i_pTestStep,
    const QPoint& i_ptMousePosStart, const QPoint& i_ptMousePosStop,
    int i_iMovesCount,
    Qt::MouseButton i_mouseBtns, Qt::KeyboardModifiers i_modifiers)
//------------------------------------------------------------------------------
{
    int iMovesCount = i_iMovesCount;
    bool bMoveRight = i_ptMousePosStop.x() > i_ptMousePosStart.x();
    bool bMoveLeft = i_ptMousePosStop.x() < i_ptMousePosStart.x();
    bool bMoveDown = i_ptMousePosStop.y() > i_ptMousePosStart.y();
    bool bMoveUp = i_ptMousePosStop.y() < i_ptMousePosStart.y();
    int xDist_px = i_ptMousePosStop.x() - i_ptMousePosStart.x(); // might be negative
    int yDist_px = i_ptMousePosStop.y() - i_ptMousePosStart.y(); // might be negative
    if (iMovesCount <= 0) {
        if (abs(xDist_px) >= abs(yDist_px)) {
            iMovesCount = abs(xDist_px) / 10;
            if (abs(xDist_px) % 10 != 0) {
                ++iMovesCount;
            }
        }
        else {
            iMovesCount = abs(yDist_px) / 10;
            if (abs(yDist_px) % 10 != 0) {
                ++iMovesCount;
            }
        }
    }
    double fXStep_px = (static_cast<double>(xDist_px) / static_cast<double>(iMovesCount));
    double fYStep_px = (static_cast<double>(yDist_px) / static_cast<double>(iMovesCount));
    QPointF ptMouseMovePos = i_ptMousePosStart;
    for (int iMoves = 0; iMoves < iMovesCount; ++iMoves) {
        ptMouseMovePos.setX(ptMouseMovePos.x() + fXStep_px);
        ptMouseMovePos.setY(ptMouseMovePos.y() + fYStep_px);
        if (bMoveRight && ptMouseMovePos.x() > i_ptMousePosStop.x()) {
            ptMouseMovePos.setX(i_ptMousePosStop.x());
        }
        else if (bMoveLeft && ptMouseMovePos.x() < i_ptMousePosStop.x()) {
            ptMouseMovePos.setX(i_ptMousePosStop.x());
        }
        if (bMoveDown && ptMouseMovePos.y() > i_ptMousePosStop.y()) {
            ptMouseMovePos.setY(i_ptMousePosStop.y());
        }
        else if (bMoveUp && ptMouseMovePos.y() < i_ptMousePosStop.y()) {
            ptMouseMovePos.setY(i_ptMousePosStop.y());
        }
        i_pTestStep->addDataRow({
            {"Method", "mouseMoveEvent"},
            {"MousePos", ptMouseMovePos.toPoint()},
            {"MouseButtons", static_cast<int>(i_mouseBtns)},
            {"KeyboardModifiers", static_cast<int>(i_modifiers)}
        });
        if (bMoveRight && ptMouseMovePos.x() >= i_ptMousePosStop.x()) {
            break;
        }
        else if (bMoveLeft && ptMouseMovePos.x() <= i_ptMousePosStop.x()) {
            break;
        }
        if (bMoveDown && ptMouseMovePos.y() >= i_ptMousePosStop.y()) {
            break;
        }
        else if (bMoveUp && ptMouseMovePos.y() <= i_ptMousePosStop.y()) {
            break;
        }
    }
    return i_ptMousePosStop;
}

//------------------------------------------------------------------------------
QPointF CTest::getSelectionPointCoors(
    const CPhysValPolygon& i_physValPolygon,
    const SGraphObjSelectionPoint& i_selPt,
    EScaleDimensionUnit i_dimensionUnit) const
//------------------------------------------------------------------------------
{
    QPointF pt;
    if (i_selPt.m_selPtType == ESelectionPointType::BoundingRectangle) {
        pt = getSelectionPointCoors(i_physValPolygon.physValBoundingRect(), i_selPt.m_selPt, i_dimensionUnit);
    }
    else if (i_selPt.m_selPtType == ESelectionPointType::PolygonPoint) {
        CPhysValPoint physValPoint = i_physValPolygon.at(i_selPt.m_idxPtOrLine);
        if (i_dimensionUnit == EScaleDimensionUnit::Pixels) {
            pt = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
        }
        else {
            pt = physValPoint.toQPointF();
        }
    }
    else if (i_selPt.m_selPtType == ESelectionPointType::LineCenterPoint) {
        CPhysValPoint physValPointLineStart = i_physValPolygon.at(i_selPt.m_idxPtOrLine);
        CPhysValPoint physValPointLineEnd = i_selPt.m_idxPtOrLine +1 >= i_physValPolygon.count() ?
            i_physValPolygon.at(0) : i_physValPolygon.at(i_selPt.m_idxPtOrLine +1);
        CPhysValLine physValLine(physValPointLineStart, physValPointLineEnd);
        if (i_dimensionUnit == EScaleDimensionUnit::Pixels) {
            physValLine = m_pDrawingScene->convert(physValLine, Units.Length.px);
        }
        pt = physValLine.center().toQPointF();
    }
    return pt;
}

//------------------------------------------------------------------------------
QPointF CTest::getSelectionPointCoors(
    const CPhysValRect& i_physValRect,
    ESelectionPoint i_selPt,
    EScaleDimensionUnit i_dimensionUnit) const
//------------------------------------------------------------------------------
{
    QPointF pt;
    if (i_selPt == ESelectionPoint::RotateTop || i_selPt == ESelectionPoint::RotateBottom) {
        // ESelectionPoint::RotateTop: 270° (clockwise counted)
        // ESelectionPoint::RotateBottom: 90° (clockwise counted)
        // Original position
        double fAngle_degree = i_physValRect.angle().getVal(Units.Angle.Degree);
        fAngle_degree += i_selPt == ESelectionPoint::RotateTop ? 270.0 : 90.0;
        fAngle_degree = ZS::System::Math::toCounterClockWiseAngleDegree(fAngle_degree);
        double fAngle_rad = ZS::System::Math::degree2Rad(fAngle_degree);
        double dxSelPt = ZS::Draw::getSelectionPointRotateDistance() * cos(fAngle_rad);
        double dySelPt = ZS::Draw::getSelectionPointRotateDistance() * sin(fAngle_rad);
        CPhysValPoint physValPoint = i_selPt == ESelectionPoint::RotateTop ?
            i_physValRect.topCenter() : i_physValRect.bottomCenter();
        if (i_dimensionUnit == EScaleDimensionUnit::Pixels) {
            pt = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
        }
        else {
            pt = physValPoint.toQPointF();
        }
        pt.setX(pt.x() + dxSelPt);
        pt.setY(pt.y() - dySelPt);
    }
    else {
        CPhysValPoint physValPoint(i_physValRect.center());
        if (i_selPt == ESelectionPoint::TopLeft) {
            physValPoint = i_physValRect.topLeft();
        }
        else if (i_selPt == ESelectionPoint::TopCenter) {
            physValPoint = i_physValRect.topCenter();
        }
        else if (i_selPt == ESelectionPoint::TopRight) {
            physValPoint = i_physValRect.topRight();
        }
        else if (i_selPt == ESelectionPoint::RightCenter) {
            physValPoint = i_physValRect.rightCenter();
        }
        else if (i_selPt == ESelectionPoint::BottomRight) {
            physValPoint = i_physValRect.bottomRight();
        }
        else if (i_selPt == ESelectionPoint::BottomCenter) {
            physValPoint = i_physValRect.bottomCenter();
        }
        else if (i_selPt == ESelectionPoint::BottomLeft) {
            physValPoint = i_physValRect.bottomLeft();
        }
        else if (i_selPt == ESelectionPoint::LeftCenter) {
            physValPoint = i_physValRect.leftCenter();
        }
        else if (i_selPt == ESelectionPoint::Center) {
            physValPoint = i_physValRect.center();
        }
        if (i_dimensionUnit == EScaleDimensionUnit::Pixels) {
            pt = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
        }
        else {
            pt = physValPoint.toQPointF();
        }
    }
    return pt;
}

////------------------------------------------------------------------------------
//void CTest::getSelectionPointCoors(
//    const ZS::Draw::SGraphObjSelectionPoint& i_selPt,
//    const ZS::Draw::CPhysValPolygon& i_physValPolygonCurr, const ZS::Draw::CPhysValPolygon& i_physValPolygonNew,
//    QPointF& o_ptSelPtRectCurr, QPointF& o_ptSelPtRectNew)
////------------------------------------------------------------------------------
//{
//    if (i_selPt.m_selPtType == ESelectionPointType::BoundingRectangle) {
//        getSelectionPointCoors(
//            i_selPt.m_selPt, i_physValPolygonCurr.physValBoundingRect(), i_physValPolygonNew.physValBoundingRect(),
//            o_ptSelPtRectCurr, o_ptSelPtRectNew);
//    }
//    else if (i_selPt.m_selPtType == ESelectionPointType::PolygonPoint) {
//        CPhysValPoint physValPoint = i_physValPolygonCurr.at(i_selPt.m_idxPt);
//        o_ptSelPtRectCurr = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        physValPoint = i_physValPolygonNew.at(i_selPt.m_idxPt);
//        o_ptSelPtRectNew = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//    }
//    else if (i_selPt.m_selPtType == ESelectionPointType::LineCenterPoint) {
//        CPhysValPoint physValPointLineStart = i_physValPolygonCurr.at(i_selPt.m_idxPt);
//        CPhysValPoint physValPointLineEnd = i_selPt.m_idxPt+1 >= i_physValPolygonCurr.count() ? i_physValPolygonCurr.at(0) : i_physValPolygonCurr.at(i_selPt.m_idxPt+1);
//        CPhysValLine physValLine(physValPointLineStart, physValPointLineEnd);
//        physValLine = m_pDrawingScene->convert(physValLine, Units.Length.px);
//        o_ptSelPtRectCurr = physValLine.center().toQPointF();
//        physValPointLineStart = i_physValPolygonNew.at(i_selPt.m_idxPt);
//        physValPointLineEnd = i_selPt.m_idxPt+1 >= i_physValPolygonNew.count() ? i_physValPolygonNew.at(0) : i_physValPolygonNew.at(i_selPt.m_idxPt+1);
//        physValLine = CPhysValLine(physValPointLineStart, physValPointLineEnd);
//        physValLine = m_pDrawingScene->convert(physValLine, Units.Length.px);
//        o_ptSelPtRectNew = physValLine.center().toQPointF();
//    }
//}

////------------------------------------------------------------------------------
//void CTest::getSelectionPointCoors(
//    ESelectionPoint i_selPt, const CPhysValRect& i_physValRectCurr, const CPhysValRect& i_physValRectNew,
//    QPointF& o_ptSelPtRectCurr, QPointF& o_ptSelPtRectNew)
////------------------------------------------------------------------------------
//{
//    if (i_selPt == ESelectionPoint::TopLeft) {
//        CPhysValPoint physValPoint = i_physValRectCurr.topLeft();
//        o_ptSelPtRectCurr = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        physValPoint = i_physValRectNew.topLeft();
//        o_ptSelPtRectNew = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//    }
//    else if (i_selPt == ESelectionPoint::TopCenter) {
//        CPhysValPoint physValPoint = i_physValRectCurr.topCenter();
//        o_ptSelPtRectCurr = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        physValPoint = i_physValRectNew.topCenter();
//        o_ptSelPtRectNew = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//    }
//    else if (i_selPt == ESelectionPoint::TopRight) {
//        CPhysValPoint physValPoint = i_physValRectCurr.topRight();
//        o_ptSelPtRectCurr = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        physValPoint = i_physValRectNew.topRight();
//        o_ptSelPtRectNew = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//    }
//    else if (i_selPt == ESelectionPoint::RightCenter) {
//        CPhysValPoint physValPoint = i_physValRectCurr.rightCenter();
//        o_ptSelPtRectCurr = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        physValPoint = i_physValRectNew.rightCenter();
//        o_ptSelPtRectNew = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//    }
//    else if (i_selPt == ESelectionPoint::BottomRight) {
//        CPhysValPoint physValPoint = i_physValRectCurr.bottomRight();
//        o_ptSelPtRectCurr = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        physValPoint = i_physValRectNew.bottomRight();
//        o_ptSelPtRectNew = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//    }
//    else if (i_selPt == ESelectionPoint::BottomCenter) {
//        CPhysValPoint physValPoint = i_physValRectCurr.bottomCenter();
//        o_ptSelPtRectCurr = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        physValPoint = i_physValRectNew.bottomCenter();
//        o_ptSelPtRectNew = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//    }
//    else if (i_selPt == ESelectionPoint::BottomLeft) {
//        CPhysValPoint physValPoint = i_physValRectCurr.bottomLeft();
//        o_ptSelPtRectCurr = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        physValPoint = i_physValRectNew.bottomLeft();
//        o_ptSelPtRectNew = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//    }
//    else if (i_selPt == ESelectionPoint::LeftCenter) {
//        CPhysValPoint physValPoint = i_physValRectCurr.leftCenter();
//        o_ptSelPtRectCurr = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        physValPoint = i_physValRectNew.leftCenter();
//        o_ptSelPtRectNew = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//    }
//    else if (i_selPt == ESelectionPoint::Center) {
//        CPhysValPoint physValPoint = i_physValRectCurr.center();
//        o_ptSelPtRectCurr = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        physValPoint = i_physValRectNew.center();
//        o_ptSelPtRectNew = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//    }
//    else if (i_selPt == ESelectionPoint::RotateTop || i_selPt == ESelectionPoint::RotateBottom) {
//        // ESelectionPoint::RotateTop: 270° (clockwise counted)
//        // ESelectionPoint::RotateBottom: 90° (clockwise counted)
//        // Original position
//        double fAngle_degree = i_physValRectCurr.angle().getVal(Units.Angle.Degree);
//        fAngle_degree += i_selPt == ESelectionPoint::RotateTop ? 270.0 : 90.0;
//        fAngle_degree = ZS::System::Math::toCounterClockWiseAngleDegree(fAngle_degree);
//        double fAngle_rad = ZS::System::Math::degree2Rad(fAngle_degree);
//        double dxSelPt = ZS::Draw::getSelectionPointRotateDistance() * cos(fAngle_rad);
//        double dySelPt = ZS::Draw::getSelectionPointRotateDistance() * sin(fAngle_rad);
//        CPhysValPoint physValPoint = i_selPt == ESelectionPoint::RotateTop ?
//            i_physValRectCurr.topCenter() : i_physValRectCurr.bottomCenter();
//        o_ptSelPtRectCurr = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        o_ptSelPtRectCurr.setX(o_ptSelPtRectCurr.x() + dxSelPt);
//        o_ptSelPtRectCurr.setY(o_ptSelPtRectCurr.y() - dySelPt);
//        // New position
//        fAngle_degree = i_physValRectNew.angle().getVal(Units.Angle.Degree);
//        fAngle_degree += i_selPt == ESelectionPoint::RotateTop ? 270.0 : 90.0;
//        fAngle_degree = ZS::System::Math::toCounterClockWiseAngleDegree(fAngle_degree);
//        fAngle_rad = ZS::System::Math::degree2Rad(fAngle_degree);
//        dxSelPt = ZS::Draw::getSelectionPointRotateDistance() * cos(fAngle_rad);
//        dySelPt = ZS::Draw::getSelectionPointRotateDistance() * sin(fAngle_rad);
//        physValPoint = i_selPt == ESelectionPoint::RotateTop ?
//            i_physValRectNew.topCenter() : i_physValRectNew.bottomCenter();
//        o_ptSelPtRectNew = m_pDrawingScene->convert(physValPoint, Units.Length.px).toQPointF();
//        o_ptSelPtRectNew.setX(o_ptSelPtRectNew.x() + dxSelPt);
//        o_ptSelPtRectNew.setY(o_ptSelPtRectNew.y() - dySelPt);
//    }
//}

//------------------------------------------------------------------------------
SErrResultInfo CTest::readFile(const QString& i_strAbsFilePath, QStringList& o_strlstLines) const
//------------------------------------------------------------------------------
{
    SErrResultInfo errResultInfo(NameSpace(), ClassName(), objectName(), "readFile(" + i_strAbsFilePath + ")");
    QFile file;
    if (i_strAbsFilePath.isEmpty()) {
        errResultInfo.setSeverity(EResultSeverityError);
        errResultInfo.setResult(EResultInvalidFileName);
    }
    else {
        QFileInfo fileInfo(i_strAbsFilePath);
        file.setFileName(i_strAbsFilePath);
        if (!file.open(QIODevice::ReadOnly)) {
            errResultInfo.setSeverity(EResultSeverityError);
            errResultInfo.setResult(EResultFileOpenForRead);
            errResultInfo.setAddErrInfoDscr(i_strAbsFilePath);
        }
    }
    if (!errResultInfo.isErrorResult()) {
        QTextStream in(&file);
        QString line;
        while (in.readLineInto(&line)) {
            o_strlstLines << line;
        }
    }
    return errResultInfo;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForGraphObj(
    const CGraphObj* i_pGraphObj, bool i_bIsSelected, bool i_bAddLabelResultValues, int i_iPrecision) const
//------------------------------------------------------------------------------
{
    QStringList strlstResultValues;
    if (i_pGraphObj != nullptr) {
        const QGraphicsItem* pGraphicsItem = dynamic_cast<const QGraphicsItem*>(i_pGraphObj);
        if (i_pGraphObj->isLine()) {
            const CGraphObjLine* pGraphObjLine = dynamic_cast<const CGraphObjLine*>(i_pGraphObj);
            if (pGraphObjLine != nullptr) {
                strlstResultValues = resultValuesForLine(
                    i_pGraphObj->name(), pGraphicsItem->pos(),
                    pGraphObjLine->line(), pGraphObjLine->getLine(), i_bIsSelected, i_iPrecision);
            }
        }
        else if (i_pGraphObj->isRect()) {
            const CGraphObjRect* pGraphObjRect = dynamic_cast<const CGraphObjRect*>(i_pGraphObj);
            if (pGraphObjRect != nullptr) {
                strlstResultValues = resultValuesForRect(
                    i_pGraphObj->name(), pGraphicsItem->pos(),
                    pGraphObjRect->rect(), pGraphObjRect->getRect(), i_bIsSelected, i_iPrecision);
            }
        }
        else if (i_pGraphObj->isEllipse()) {
            const CGraphObjEllipse* pGraphObjEllipse = dynamic_cast<const CGraphObjEllipse*>(i_pGraphObj);
            if (pGraphObjEllipse != nullptr) {
                strlstResultValues = resultValuesForEllipse(
                    i_pGraphObj->name(), pGraphicsItem->pos(),
                    pGraphObjEllipse->rect(), pGraphObjEllipse->getRect(), i_bIsSelected, i_iPrecision);
            }
        }
        else if (i_pGraphObj->isText()) {
            const CGraphObjText* pGraphObjText = dynamic_cast<const CGraphObjText*>(i_pGraphObj);
            if (pGraphObjText != nullptr) {
                strlstResultValues = resultValuesForText(
                    i_pGraphObj->name(), pGraphicsItem->pos(),
                    pGraphObjText->getRect(), pGraphObjText->toPlainText(), i_bIsSelected, i_iPrecision);
            }
        }
        else if (i_pGraphObj->isPolyline() || i_pGraphObj->isPolygon()) {
            const CGraphObjPolygon* pGraphObjPolygon = dynamic_cast<const CGraphObjPolygon*>(i_pGraphObj);
            if (pGraphObjPolygon != nullptr) {
                strlstResultValues = resultValuesForPolygon(
                    i_pGraphObj->name(), pGraphicsItem->pos(),
                    pGraphObjPolygon->polygon(), pGraphObjPolygon->getPolygon(), i_bIsSelected, i_iPrecision);
            }
        }
        else if (i_pGraphObj->isPixmap()) {
            const CGraphObjPixmap* pGraphObjPixmap = dynamic_cast<const CGraphObjPixmap*>(i_pGraphObj);
            if (pGraphObjPixmap != nullptr) {
                strlstResultValues = resultValuesForPixmap(
                    i_pGraphObj->name(), pGraphicsItem->pos(),
                    pGraphObjPixmap->getRect(), i_bIsSelected, i_iPrecision);
            }
        }
        else if (i_pGraphObj->isConnectionPoint()) {
            const CGraphObjConnectionPoint* pGraphObjConnectionPoint = dynamic_cast<const CGraphObjConnectionPoint*>(i_pGraphObj);
            if (pGraphObjConnectionPoint != nullptr) {
                strlstResultValues = resultValuesForConnectionPoint(
                    i_pGraphObj->name(), pGraphicsItem->pos(),
                    pGraphObjConnectionPoint->position(), i_bIsSelected, i_iPrecision);
            }
        }
        else if (i_pGraphObj->isConnectionLine()) {
            const CGraphObjConnectionLine* pGraphObjConnectionLine = dynamic_cast<const CGraphObjConnectionLine*>(i_pGraphObj);
            if (pGraphObjConnectionLine != nullptr) {
                CGraphObjConnectionPoint* pGraphObjConnectionPointP1 = pGraphObjConnectionLine->getConnectionPoint(ELinePoint::Start);
                CGraphObjConnectionPoint* pGraphObjConnectionPointP2 = pGraphObjConnectionLine->getConnectionPoint(ELinePoint::End);
                QString strNameCntPt1 = pGraphObjConnectionPointP1 == nullptr ? "" : pGraphObjConnectionPointP1->name();
                QString strNameCntPt2 = pGraphObjConnectionPointP2 == nullptr ? "" : pGraphObjConnectionPointP2->name();
                strlstResultValues = resultValuesForConnectionLine(
                    i_pGraphObj->name(), strNameCntPt1, strNameCntPt2,
                    pGraphObjConnectionLine->polygon(), pGraphObjConnectionLine->getPolygon(),
                    i_bIsSelected, i_iPrecision);
            }
        }
        else if (i_pGraphObj->isGroup()) {
            const CGraphObjGroup* pGraphObjGroup = dynamic_cast<const CGraphObjGroup*>(i_pGraphObj);
            if (pGraphObjGroup != nullptr) {
                strlstResultValues = resultValuesForGroup(
                    i_pGraphObj->name(), pGraphicsItem->pos(), pGraphObjGroup->getRect(),
                    i_bIsSelected, i_iPrecision);
            }
        }
        else if (i_pGraphObj->type() == EGraphObjTypeUserDefined) {
            if (i_pGraphObj->typeAsString() == CGraphObjWdgtCheckBox::TypeName()) {
                const CGraphObjWdgtCheckBox* pGraphObjWdgtCheckBox = dynamic_cast<const CGraphObjWdgtCheckBox*>(i_pGraphObj);
                if (pGraphObjWdgtCheckBox != nullptr) {
                    strlstResultValues = resultValuesForPluginQtWidgetCheckBox(
                        i_pGraphObj->name(), pGraphicsItem->pos(),
                        i_bIsSelected, i_iPrecision);
                }
            }
            else if (i_pGraphObj->typeAsString() == CGraphObjWdgtComboBox::TypeName()) {
                const CGraphObjWdgtComboBox* pGraphObjWdgtComboBox = dynamic_cast<const CGraphObjWdgtComboBox*>(i_pGraphObj);
                if (pGraphObjWdgtComboBox != nullptr) {
                    strlstResultValues = resultValuesForPluginQtWidgetComboBox(
                        i_pGraphObj->name(), pGraphicsItem->pos(),
                        i_bIsSelected, i_iPrecision);
                }
            }
            else if (i_pGraphObj->typeAsString() == CGraphObjWdgtGroupBox::TypeName()) {
                const CGraphObjWdgtGroupBox* pGraphObjWdgtGroupBox = dynamic_cast<const CGraphObjWdgtGroupBox*>(i_pGraphObj);
                if (pGraphObjWdgtGroupBox != nullptr) {
                    strlstResultValues = resultValuesForPluginQtWidgetGroupBox(
                        i_pGraphObj->name(), pGraphicsItem->pos(),
                        i_bIsSelected, i_iPrecision);
                }
            }
            else if (i_pGraphObj->typeAsString() == CGraphObjWdgtLabel::TypeName()) {
                const CGraphObjWdgtLabel* pGraphObjWdgtLabel = dynamic_cast<const CGraphObjWdgtLabel*>(i_pGraphObj);
                if (pGraphObjWdgtLabel != nullptr) {
                    strlstResultValues = resultValuesForPluginQtWidgetLabel(
                        i_pGraphObj->name(), pGraphicsItem->pos(),
                        i_bIsSelected, i_iPrecision);
                }
            }
            else if (i_pGraphObj->typeAsString() == CGraphObjWdgtLineEdit::TypeName()) {
                const CGraphObjWdgtLineEdit* pGraphObjWdgtLineEdit = dynamic_cast<const CGraphObjWdgtLineEdit*>(i_pGraphObj);
                if (pGraphObjWdgtLineEdit != nullptr) {
                    strlstResultValues = resultValuesForPluginQtWidgetLineEdit(
                        i_pGraphObj->name(), pGraphicsItem->pos(),
                        i_bIsSelected, i_iPrecision);
                }
            }
            else if (i_pGraphObj->typeAsString() == CGraphObjWdgtPushButton::TypeName()) {
                const CGraphObjWdgtPushButton* pGraphObjWdgtPushButton = dynamic_cast<const CGraphObjWdgtPushButton*>(i_pGraphObj);
                if (pGraphObjWdgtPushButton != nullptr) {
                    strlstResultValues = resultValuesForPluginQtWidgetPushButton(
                        i_pGraphObj->name(), pGraphicsItem->pos(),
                        i_bIsSelected, i_iPrecision);
                }
            }
        }
        if (i_bAddLabelResultValues) {
            QStringList strlstLabelNames = i_pGraphObj->getTextLabelNames();
            for (const QString& strLabelName : strlstLabelNames) {
                CGraphObjLabel* pGraphObjLabel = i_pGraphObj->getTextLabel(strLabelName);
                if (pGraphObjLabel != nullptr) {
                    pGraphicsItem = dynamic_cast<const QGraphicsItem*>(pGraphObjLabel);
                    strlstResultValues += resultValuesForLabel(
                        i_pGraphObj->name() + "." + pGraphObjLabel->name(),
                        pGraphicsItem->pos(), pGraphObjLabel->text(), i_iPrecision);
                    strlstResultValues.append(
                        i_pGraphObj->name() + "." + pGraphObjLabel->name() + ".polarCoors {" +
                        pGraphObjLabel->polarCoorsToLinkedSelectionPoint().toString() + "}");
                }
            }
            strlstLabelNames = i_pGraphObj->getGeometryLabelNames();
            for (const QString& strLabelName : strlstLabelNames) {
                CGraphObjLabel* pGraphObjLabel = i_pGraphObj->getGeometryLabel(strLabelName);
                if (pGraphObjLabel != nullptr) {
                    pGraphicsItem = dynamic_cast<const QGraphicsItem*>(pGraphObjLabel);
                    strlstResultValues += resultValuesForLabel(
                        i_pGraphObj->name() + "." + pGraphObjLabel->name(),
                        pGraphicsItem->pos(), pGraphObjLabel->text(), i_iPrecision);
                    strlstResultValues.append(
                        i_pGraphObj->name() + "." + pGraphObjLabel->name() + ".polarCoors {" +
                        pGraphObjLabel->polarCoorsToLinkedSelectionPoint().toString() + "}");
                }
            }
        }
    }
    return strlstResultValues;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForLine(
    const QString& strGraphObjName, const QPointF& i_pos,
    const QLineF& i_lineItemCoors, const CPhysValLine& i_physValLine,
    bool i_bIsSelected, int i_iPrecision) const
//------------------------------------------------------------------------------
{
    QRectF rctBounding(i_lineItemCoors.p1(), i_lineItemCoors.p2());
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(rctBounding) + "} px",
            strGraphObjName + ".line {" + qLine2Str(i_lineItemCoors) + "} px",
            strGraphObjName + ".center {" + i_physValLine.center().toString(false) + "} " + i_physValLine.unit().symbol(),
            strGraphObjName + ".getLine {" + i_physValLine.toString(false) + "} " + i_physValLine.unit().symbol(),
            strGraphObjName + ".getLength {" + i_physValLine.length().toString() + "}",
            strGraphObjName + ".rotationAngle: " + i_physValLine.angle().toString()
        });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(rctBounding, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".line {" + qLine2Str(i_lineItemCoors, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".center {" + i_physValLine.center().toString(false, ", ", i_iPrecision) + "} " + i_physValLine.unit().symbol(),
            strGraphObjName + ".getLine {" + i_physValLine.toString(false, ", ", i_iPrecision) + "} " + i_physValLine.unit().symbol(),
            strGraphObjName + ".getLength {" + i_physValLine.length().toString() + "}",
            //strGraphObjName + ".rotationAngle: " + i_physValLine.angle().toString()
            strGraphObjName + ".rotationAngle: " + QString::number(i_physValLine.angle().getVal(), 'f', i_iPrecision) + " " + QString(Math::c_chSymbolDegree)
        });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForRect(
    const QString& strGraphObjName, const QPointF& i_pos,
    const QRectF& i_rectItemCoors, const CPhysValRect& i_physValRect,
    bool i_bIsSelected, int i_iPrecision) const
//------------------------------------------------------------------------------
{
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(i_rectItemCoors) + "} px",
            strGraphObjName + ".rect {" + qRect2Str(i_rectItemCoors) + "} px",
            strGraphObjName + ".center {" + i_physValRect.center().toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getRect {" + i_physValRect.toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getSize {" + i_physValRect.size().toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".rotationAngle: " + i_physValRect.angle().toString()
        });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(i_rectItemCoors, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".rect {" + qRect2Str(i_rectItemCoors, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".center {" + i_physValRect.center().toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getRect {" + i_physValRect.toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getSize {" + i_physValRect.size().toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            //strGraphObjName + ".rotationAngle: " + i_physValRect.angle().toString()
            strGraphObjName + ".rotationAngle: " + QString::number(i_physValRect.angle().getVal(), 'f', i_iPrecision) + " " + QString(Math::c_chSymbolDegree)
        });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForEllipse(
    const QString& strGraphObjName, const QPointF& i_pos,
    const QRectF& i_rectItemCoors, const CPhysValRect& i_physValRect,
    bool i_bIsSelected, int i_iPrecision) const
//------------------------------------------------------------------------------
{
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(i_rectItemCoors) + "} px",
            strGraphObjName + ".rect {" + qRect2Str(i_rectItemCoors) + "} px",
            strGraphObjName + ".center {" + i_physValRect.center().toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getRect {" + i_physValRect.toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getSize {" + i_physValRect.size().toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".rotationAngle: " + i_physValRect.angle().toString()
        });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(i_rectItemCoors, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".rect {" + qRect2Str(i_rectItemCoors, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".center {" + i_physValRect.center().toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getRect {" + i_physValRect.toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getSize {" + i_physValRect.size().toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            //strGraphObjName + ".rotationAngle: " + i_physValRect.angle().toString()
            strGraphObjName + ".rotationAngle: " + QString::number(i_physValRect.angle().getVal(), 'f', i_iPrecision) + " " + QString(Math::c_chSymbolDegree)
        });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForText(
    const QString& strGraphObjName, const QPointF& i_pos,
    const CPhysValRect& i_physValRect, const QString& i_strText,
    bool i_bIsSelected, int i_iPrecision) const
//------------------------------------------------------------------------------
{
    QSizeF size = m_pDrawingScene->convert(i_physValRect.size(), Units.Length.px).toQSizeF();
    QRectF rctBounding(QPointF(-size.width()/2.0, -size.height()/2.0), size);
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(rctBounding) + "} px",
            strGraphObjName + ".center {" + i_physValRect.center().toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getRect {" + i_physValRect.toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getSize {" + i_physValRect.size().toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".rotationAngle: " + i_physValRect.angle().toString(),
            strGraphObjName + ".text: " + i_strText
        });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(rctBounding, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".center {" + i_physValRect.center().toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getRect {" + i_physValRect.toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getSize {" + i_physValRect.size().toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            //strGraphObjName + ".rotationAngle: " + i_physValRect.angle().toString(),
            strGraphObjName + ".rotationAngle: " + QString::number(i_physValRect.angle().getVal(), 'f', i_iPrecision) + " " + QString(Math::c_chSymbolDegree),
            strGraphObjName + ".text: " + i_strText
        });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForPolygon(
    const QString& strGraphObjName, const QPointF& i_pos,
    const QPolygonF& i_polygonItemCoors, const CPhysValPolygon& i_physValPolygon,
    bool i_bIsSelected, int i_iPrecision) const
//------------------------------------------------------------------------------
{
    QRectF rctBounding(i_polygonItemCoors.boundingRect());
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(rctBounding) + "} px",
            strGraphObjName + ".polygon {" + qPolygon2Str(i_polygonItemCoors) + "} px",
            strGraphObjName + ".center {" + i_physValPolygon.center().toString(false) + "} " + i_physValPolygon.unit().symbol(),
            strGraphObjName + ".getPolygon {" + i_physValPolygon.toString(false) + "} " + i_physValPolygon.unit().symbol(),
            strGraphObjName + ".rotationAngle: " + i_physValPolygon.angle().toString()
        });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(rctBounding, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".polygon {" + qPolygon2Str(i_polygonItemCoors, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".center {" + i_physValPolygon.center().toString(false, ", ", i_iPrecision) + "} " + i_physValPolygon.unit().symbol(),
            strGraphObjName + ".getPolygon {" + i_physValPolygon.toString(false, ", ", i_iPrecision) + "} " + i_physValPolygon.unit().symbol(),
            //strGraphObjName + ".rotationAngle: " + i_physValPolygon.angle().toString()
            strGraphObjName + ".rotationAngle: " + QString::number(i_physValPolygon.angle().getVal(), 'f', i_iPrecision) + " " + QString(Math::c_chSymbolDegree)
        });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForPixmap(
    const QString& strGraphObjName, const QPointF& i_pos,
    const CPhysValRect& i_physValRect,
    bool i_bIsSelected, int i_iPrecision) const
//------------------------------------------------------------------------------
{
    QSizeF size = m_pDrawingScene->convert(i_physValRect.size(), Units.Length.px).toQSizeF();
    QRectF rctBounding(QPointF(-size.width()/2.0, -size.height()/2.0), size);
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(rctBounding) + "} px",
            strGraphObjName + ".center {" + i_physValRect.center().toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getRect {" + i_physValRect.toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getSize {" + i_physValRect.size().toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".rotationAngle: " + i_physValRect.angle().toString()
        });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(rctBounding, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".center {" + i_physValRect.center().toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getRect {" + i_physValRect.toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getSize {" + i_physValRect.size().toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            //strGraphObjName + ".rotationAngle: " + i_physValRect.angle().toString()
            strGraphObjName + ".rotationAngle: " + QString::number(i_physValRect.angle().getVal(), 'f', i_iPrecision) + " " + QString(Math::c_chSymbolDegree)
        });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForConnectionPoint(
    const QString& strGraphObjName, const QPointF& i_pos,
    const ZS::Draw::CPhysValPoint& i_physValPoint,
    bool i_bIsSelected, int i_iPrecision) const
//------------------------------------------------------------------------------
{
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            strGraphObjName + ".position {" + i_physValPoint.toString(false) + "} " + i_physValPoint.unit().symbol(),
        });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".position {" + i_physValPoint.toString(false, ", ", i_iPrecision) + "} " + i_physValPoint.unit().symbol(),
        });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForConnectionLine(
    const QString& strGraphObjName, const QString& i_strGraphObjNameCntPt1, const QString& i_strGraphObjNameCntPt2,
    const QPolygonF& i_polygonItemCoors, const ZS::Draw::CPhysValPolygon& i_physValPolygon,
    bool i_bIsSelected, int i_iPrecision) const
//------------------------------------------------------------------------------
{
    QRectF rctBounding(i_polygonItemCoors.boundingRect());
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".P1: " + i_strGraphObjNameCntPt1,
            strGraphObjName + ".P2: " + i_strGraphObjNameCntPt2,
            strGraphObjName + ".polygon {" + qPolygon2Str(i_polygonItemCoors) + "} px",
            strGraphObjName + ".getPolygon {" + i_physValPolygon.toString(false) + "} " + i_physValPolygon.unit().symbol(),
        });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".P1: " + i_strGraphObjNameCntPt1,
            strGraphObjName + ".P2: " + i_strGraphObjNameCntPt2,
            strGraphObjName + ".polygon {" + qPolygon2Str(i_polygonItemCoors, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".getPolygon {" + i_physValPolygon.toString(false, ", ", i_iPrecision) + "} " + i_physValPolygon.unit().symbol(),
        });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForGroup(
    const QString& strGraphObjName, const QPointF& i_pos,
    const CPhysValRect& i_physValRect,
    bool i_bIsSelected, int i_iPrecision) const
//------------------------------------------------------------------------------
{
    QSizeF size = m_pDrawingScene->convert(i_physValRect.size(), Units.Length.px).toQSizeF();
    QRectF rctBounding(QPointF(-size.width()/2.0, -size.height()/2.0), size);
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(rctBounding) + "} px",
            strGraphObjName + ".center {" + i_physValRect.center().toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getRect {" + i_physValRect.toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getSize {" + i_physValRect.size().toString(false) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".rotationAngle: " + i_physValRect.angle().toString()
        });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".boundingRect {" + qRect2Str(rctBounding, ", ", 'f', i_iPrecision) + "} px",
            strGraphObjName + ".center {" + i_physValRect.center().toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getRect {" + i_physValRect.toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            strGraphObjName + ".getSize {" + i_physValRect.size().toString(false, ", ", i_iPrecision) + "} " + i_physValRect.unit().symbol(),
            //strGraphObjName + ".rotationAngle: " + i_physValRect.angle().toString()
            strGraphObjName + ".rotationAngle: " + QString::number(i_physValRect.angle().getVal(), 'f', i_iPrecision) + " " + QString(Math::c_chSymbolDegree)
        });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForLabel(
    const QString& strGraphObjName, const QPointF& i_pos, const QString& i_strText, int i_iPrecision) const
//------------------------------------------------------------------------------
{
    QStringList strlstResultValues;
    #if TEST_LABELS_CHECK_POS == 1
    if (!i_pos.isNull()) {
        if (i_iPrecision < 0) {
            strlstResultValues = QStringList({
                strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px"});
        }
        else {
            strlstResultValues = QStringList({
                strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px"});
        }
    }
    #endif
    strlstResultValues.append(strGraphObjName + ".text: " + i_strText);
    return strlstResultValues;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForPluginQtWidgetCheckBox(
    const QString& strGraphObjName, const QPointF& i_pos,
    bool i_bIsSelected, int i_iPrecision) const
    //------------------------------------------------------------------------------
{
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForPluginQtWidgetComboBox(
    const QString& strGraphObjName, const QPointF& i_pos,
    bool i_bIsSelected, int i_iPrecision) const
    //------------------------------------------------------------------------------
{
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForPluginQtWidgetGroupBox(
    const QString& strGraphObjName, const QPointF& i_pos,
    bool i_bIsSelected, int i_iPrecision) const
    //------------------------------------------------------------------------------
{
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForPluginQtWidgetLabel(
    const QString& strGraphObjName, const QPointF& i_pos,
    bool i_bIsSelected, int i_iPrecision) const
    //------------------------------------------------------------------------------
{
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForPluginQtWidgetLineEdit(
    const QString& strGraphObjName, const QPointF& i_pos,
    bool i_bIsSelected, int i_iPrecision) const
    //------------------------------------------------------------------------------
{
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
QStringList CTest::resultValuesForPluginQtWidgetPushButton(
    const QString& strGraphObjName, const QPointF& i_pos,
    bool i_bIsSelected, int i_iPrecision) const
    //------------------------------------------------------------------------------
{
    QStringList strlst;
    if (i_iPrecision < 0) {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos) + "} px",
            });
    }
    else {
        strlst = QStringList({
            strGraphObjName + ".pos {" + qPoint2Str(i_pos, ", ", 'f', i_iPrecision) + "} px",
            });
    }
    strlst.append(strGraphObjName + ".isSelected: " + bool2Str(i_bIsSelected));
    return strlst;
}

//------------------------------------------------------------------------------
void CTest::triggerDoTestStep(int i_iInterval_ms)
//------------------------------------------------------------------------------
{
    ZS::Test::CTest::triggerDoTestStep(i_iInterval_ms);
}
