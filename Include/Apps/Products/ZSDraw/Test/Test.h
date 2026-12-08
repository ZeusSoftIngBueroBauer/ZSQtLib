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

#ifndef ZSApps_Draw_Test_h
#define ZSApps_Draw_Test_h

#include "ZSTest/ZSTest.h"
#include "ZSDraw/Common/ZSDrawCommon.h"
#include "ZSDraw/Common/ZSDrawUnits.h"

#include <QtCore/qstring.h>
#include <QtCore/qpoint.h>
#include <QtCore/qrect.h>
#include <QtCore/qsize.h>
#include <QtGui/qpainter.h>
#include <QtGui/qpolygon.h>


class QGraphicsItem;
class QPainterPath;

// The position of labels and their polar coordinates depend on the used font
// and may sligtly be different on different computers and OS versions.
// To avoid this problem, comparing the position and polar coordinates can be suppressed.
#define TEST_LABELS_CHECK_POS 1
#define TEST_LABELS_CHECK_POLARCOORS 1

#define TEST_ALL 1

#if TEST_ALL == 0

#define TEST_PIXELS_DRAWINGS 1
#define TEST_METRICS_DRAWINGS 0
#define TEST_YSCALE_TOPDOWN 0
#define TEST_YSCALE_BOTTOMUP 0
#define TEST_DRAWINGSIZE_100x100 0
#define TEST_DRAWINGSIZE_101x101 0
#define TEST_DRAWINGSIZE_800x600 1

#define TEST_AUX_METHODS 0
#define TEST_DRAWINGSIZE 0

#define TEST_OBJECTCOORDINATES 0
#define TEST_OBJECTCOORDINATES_PHYSVALRECT 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_0 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_90 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_180 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_270 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_30 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_120 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_210 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_300 1
#define TEST_OBJECTCOORDINATES_PHYSVALPOLYGON 1

#define TEST_ADD_OBJECTS 0
#define TEST_DRAW_OBJECTS 1

#define TEST_STANDARDSHAPES 1
#define TEST_STANDARDSHAPES_LINES 0
#define TEST_STANDARDSHAPES_LINES_SINGLELINE 0
#define TEST_STANDARDSHAPES_LINES_SMALLPLUSSIGN 0
#define TEST_STANDARDSHAPES_LINES_BIGPLUSSIGN 0
#define TEST_STANDARDSHAPES_LINES_CHECKMARK 0
#define TEST_STANDARDSHAPES_LINES_SMALLRECT 0
#define TEST_STANDARDSHAPES_RECTANGLES 0
#define TEST_STANDARDSHAPES_RECTANGLES_SINGLERECTANGLE 0
#define TEST_STANDARDSHAPES_ELLIPSES 0
#define TEST_STANDARDSHAPES_ELLIPSES_SINGLEELLIPSE 0
#define TEST_STANDARDSHAPES_TEXTS 0
#define TEST_STANDARDSHAPES_TEXTS_SINGLETEXT 0
#define TEST_STANDARDSHAPES_POLYGONS 0
#define TEST_STANDARDSHAPES_POLYGONS_TRIANGLE 0
#define TEST_STANDARDSHAPES_POLYGONS_STAR 0
#define TEST_STANDARDSHAPES_POLYGONS_OPEN_ARROW 0
#define TEST_STANDARDSHAPES_PIXMAPS 0
#define TEST_STANDARDSHAPES_PIXMAPS_SINGLEPIXMAP 0
#define TEST_STANDARDSHAPES_GROUPS 1
#define TEST_STANDARDSHAPES_GROUPS_LINES 1
#define TEST_STANDARDSHAPES_GROUPS_LINES_CROSSES 0
#define TEST_STANDARDSHAPES_GROUPS_LINES_SMALLPLUSSIGN 0
#define TEST_STANDARDSHAPES_GROUPS_LINES_BIGPLUSSIGN 1
#define TEST_STANDARDSHAPES_GROUPS_LINES_PLUSSIGNS 0
#define TEST_STANDARDSHAPES_GROUPS_LINES_CHECKMARK 0
#define TEST_STANDARDSHAPES_GROUPS_RECTANGLES 0
#define TEST_STANDARDSHAPES_GROUPS_RECTANGLES_CROSSES 0
#define TEST_STANDARDSHAPES_GROUPS_ELLIPSES 0
#define TEST_STANDARDSHAPES_GROUPS_TEXTS 0
#define TEST_STANDARDSHAPES_GROUPS_POLYGONS 0
#define TEST_STANDARDSHAPES_GROUPS_CONNECTIONPOINTS 0
#define TEST_STANDARDSHAPES_GROUPS_ALL 0

#define TEST_CONNECTIONS 0
#define TEST_CONNECTIONS_CONNECTIONPOINTS_NOT_ANCHORED 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOLINES 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TORECTS 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOELLIPSES 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOPOLYGONS 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOTEXTS 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOBITMAPS 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOGROUPS 1

#define TEST_PLUGINS 0
#define TEST_PLUGINS_ELECTRICITY 0
#define TEST_PLUGINS_ELECTRICITY_CAPACITORS 1
#define TEST_PLUGINS_ELECTRICITY_DIODES 1
#define TEST_PLUGINS_ELECTRICITY_INDUCTORS 1
#define TEST_PLUGINS_ELECTRICITY_RESISTORS 1
#define TEST_PLUGINS_ELECTRICITY_SWITCHES 1
#define TEST_PLUGINS_ELECTRICITY_TRANSISTORS 1
#define TEST_PLUGINS_ELECTRICITY_VOLTAGESOURCES 1
#define TEST_PLUGINS_QTWIDGETS 1
#define TEST_PLUGINS_QTWIDGETS_CHECKBOS 1
#define TEST_PLUGINS_QTWIDGETS_COMBOBOX 1
#define TEST_PLUGINS_QTWIDGETS_GROUPBOX 1
#define TEST_PLUGINS_QTWIDGETS_LABEL 1
#define TEST_PLUGINS_QTWIDGETS_LINEEDIT 1
#define TEST_PLUGINS_QTWIDGETS_PUSHBUTTON 1

#else // TEST_ALL

#define TEST_PIXELS_DRAWINGS 1
#define TEST_METRICS_DRAWINGS 1
#define TEST_YSCALE_TOPDOWN 1
#define TEST_YSCALE_BOTTOMUP 1
#define TEST_DRAWINGSIZE_100x100 1
#define TEST_DRAWINGSIZE_101x101 1
#define TEST_DRAWINGSIZE_800x600 1

#define TEST_AUX_METHODS 1
#define TEST_DRAWINGSIZE 1

#define TEST_OBJECTCOORDINATES 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_0 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_90 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_180 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_270 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_30 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_120 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_210 1
#define TEST_OBJECTCOORDINATES_PHYSVALRECT_ANGLE_300 1
#define TEST_OBJECTCOORDINATES_PHYSVALPOLYGON 1

#define TEST_ADD_OBJECTS 1
#define TEST_DRAW_OBJECTS 1

#define TEST_STANDARDSHAPES 1
#define TEST_STANDARDSHAPES_LINES 1
#define TEST_STANDARDSHAPES_LINES_SINGLELINE 1
#define TEST_STANDARDSHAPES_LINES_SMALLPLUSSIGN 1
#define TEST_STANDARDSHAPES_LINES_BIGPLUSSIGN 1
#define TEST_STANDARDSHAPES_LINES_CHECKMARK 1
#define TEST_STANDARDSHAPES_LINES_SMALLRECT 1
#define TEST_STANDARDSHAPES_RECTANGLES 1
#define TEST_STANDARDSHAPES_RECTANGLES_SINGLERECTANGLE 1
#define TEST_STANDARDSHAPES_ELLIPSES 1
#define TEST_STANDARDSHAPES_ELLIPSES_SINGLEELLIPSE 1
#define TEST_STANDARDSHAPES_TEXTS 1
#define TEST_STANDARDSHAPES_TEXTS_SINGLETEXT 1
#define TEST_STANDARDSHAPES_POLYGONS 1
#define TEST_STANDARDSHAPES_POLYGONS_TRIANGLE 1
#define TEST_STANDARDSHAPES_POLYGONS_STAR 1
#define TEST_STANDARDSHAPES_POLYGONS_OPEN_ARROW 1
#define TEST_STANDARDSHAPES_PIXMAPS 1
#define TEST_STANDARDSHAPES_PIXMAPS_SINGLEPIXMAP 1
#define TEST_STANDARDSHAPES_GROUPS 1
#define TEST_STANDARDSHAPES_GROUPS_LINES 1
#define TEST_STANDARDSHAPES_GROUPS_LINES_CROSSES 1
#define TEST_STANDARDSHAPES_GROUPS_LINES_SMALLPLUSSIGN 1
#define TEST_STANDARDSHAPES_GROUPS_LINES_BIGPLUSSIGN 1
#define TEST_STANDARDSHAPES_GROUPS_LINES_PLUSSIGNS 1
#define TEST_STANDARDSHAPES_GROUPS_LINES_CHECKMARK 1
#define TEST_STANDARDSHAPES_GROUPS_RECTANGLES 1
#define TEST_STANDARDSHAPES_GROUPS_RECTANGLES_CROSSES 1
#define TEST_STANDARDSHAPES_GROUPS_ELLIPSES 1
#define TEST_STANDARDSHAPES_GROUPS_TEXTS 1
#define TEST_STANDARDSHAPES_GROUPS_POLYGONS 1
#define TEST_STANDARDSHAPES_GROUPS_CONNECTIONPOINTS 1
#define TEST_STANDARDSHAPES_GROUPS_ALL 1

#define TEST_CONNECTIONS 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_NOT_ANCHORED 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOLINES 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TORECTS 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOELLIPSES 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOPOLYGONS 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOTEXTS 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOBITMAPS 1
#define TEST_CONNECTIONS_CONNECTIONPOINTS_ANCHORED_TOGROUPS 1

#define TEST_PLUGINS 1
#define TEST_PLUGINS_ELECTRICITY 1
#define TEST_PLUGINS_ELECTRICITY_CAPACITORS 1
#define TEST_PLUGINS_ELECTRICITY_DIODES 1
#define TEST_PLUGINS_ELECTRICITY_INDUCTORS 1
#define TEST_PLUGINS_ELECTRICITY_RESISTORS 1
#define TEST_PLUGINS_ELECTRICITY_SWITCHES 1
#define TEST_PLUGINS_ELECTRICITY_TRANSISTORS 1
#define TEST_PLUGINS_ELECTRICITY_VOLTAGESOURCES 1
#define TEST_PLUGINS_QTWIDGETS 1
#define TEST_PLUGINS_QTWIDGETS_CHECKBOS 1
#define TEST_PLUGINS_QTWIDGETS_COMBOBOX 1
#define TEST_PLUGINS_QTWIDGETS_GROUPBOX 1
#define TEST_PLUGINS_QTWIDGETS_LABEL 1
#define TEST_PLUGINS_QTWIDGETS_LINEEDIT 1
#define TEST_PLUGINS_QTWIDGETS_PUSHBUTTON 1

#endif // TEST_ALL

namespace ZS
{
namespace System
{
class CTrcAdminObj;
}
namespace PhysVal
{
class CPhysVal;
}
namespace Draw
{
class CDrawingScene;
class CDrawingView;
class CDrawingSize;
class CDrawGridSettings;
class CGraphObj;
class CPhysValLine;
class CPhysValPoint;
class CPhysValPolygon;
class CPhysValPolyline;
class CPhysValRect;
class CPhysValSize;
}

namespace Apps
{
namespace Products
{
namespace Draw
{
class CMainWindow;

//******************************************************************************
class CTest : public ZS::Test::CTest
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Apps::Products::Draw"; }
public: // type definition and constants
    // StandardShapes
    //===============
    // Lines
    //------
    const QString c_strGraphObjNameLine1 = "Line-1";
    const QString c_strGraphObjNameLine2 = "Line-2";
    const QString c_strGraphObjNameLine3 = "Line-3";
    const QString c_strGraphObjNameLine4 = "Line-4";
    const QString c_strGraphObjNameSmallPlusSignVerticalLine = "SmallPlusSign-VerticalLine";
    const QString c_strGraphObjNameSmallPlusSignHorizontalLine = "SmallPlusSign-HorizontalLine";
    const QString c_strGraphObjNameBigPlusSignVerticalLine = "BigPlusSign-VerticalLine";
    const QString c_strGraphObjNameBigPlusSignHorizontalLine = "BigPlusSign-HorizontalLine";
    const QString c_strGraphObjNameCheckmarkLeftLine = "Checkmark-LeftLine";
    const QString c_strGraphObjNameCheckmarkRightLine = "Checkmark-RightLine";
    const QString c_strGraphObjNameSmallRectTopLine = "SmallRect-TopLine";
    const QString c_strGraphObjNameSmallRectRightLine = "SmallRect-RightLine";
    const QString c_strGraphObjNameSmallRectBottomLine = "SmallRect-BottomLine";
    const QString c_strGraphObjNameSmallRectLeftLine = "SmallRect-LeftLine";
    // Rectangles
    //-----------
    const QString c_strGraphObjNameRect1 = "Rect-1";
    const QString c_strGraphObjNameRect2 = "Rect-2";
    const QString c_strGraphObjNameRect3 = "Rect-3";
    const QString c_strGraphObjNameRect4 = "Rect-4";
    const QString c_strGraphObjNameBigCrossVerticalBar = "BigCross-VerticalBar";
    const QString c_strGraphObjNameBigCrossHorizontalBar = "BigCross-HorizontalBar";
    const QString c_strGraphObjNameSmallCross1VerticalBar = "SmallCross1-VerticalBar";
    const QString c_strGraphObjNameSmallCross1HorizontalBar = "SmallCross1-HorizontalBar";
    const QString c_strGraphObjNameSmallCross2VerticalBar = "SmallCross2-VerticalBar";
    const QString c_strGraphObjNameSmallCross2HorizontalBar = "SmallCross2-HorizontalBar";
    // Ellipses
    //-----------
    const QString c_strGraphObjNameEllipse1 = "Ellipse-1";
    const QString c_strGraphObjNameEllipse2 = "Ellipse-2";
    const QString c_strGraphObjNameEllipse3 = "Ellipse-3";
    const QString c_strGraphObjNameEllipse4 = "Ellipse-4";
    // Texts
    //-----------
    const QString c_strGraphObjNameText1 = "Text-1";
    const QString c_strGraphObjNameText2 = "Text-2";
    const QString c_strGraphObjNameText3 = "Text-3";
    const QString c_strGraphObjNameText4 = "Text-4";
    // Polylines
    //----------
    const QString c_strGraphObjNameOpenArrow = "OpenArrow";
    // Polygons
    //---------
    const QString c_strGraphObjNameTriangle = "Triangle";
    const QString c_strGraphObjNameStar1 = "Star-1";
    const QString c_strGraphObjNameStar2 = "Star-2";
    const QString c_strGraphObjNameStar3 = "Star-3";
    const QString c_strGraphObjNameStar4 = "Star-4";
    // Pixmaps
    //-----------
    const QString c_strGraphObjNamePixmap1 = "Pixmap-1";
    // Groups
    //-------
    const QString c_strGraphObjNameGroup1 = "Group-1";
    const QString c_strGraphObjNameGroup2 = "Group-2";
    const QString c_strGraphObjNameTopGroup = "Top";
    const QString c_strGraphObjNameSmallPlusSign = "SmallPlusSign";
    const QString c_strGraphObjNameBigPlusSign = "BigPlusSign";
    const QString c_strGraphObjNameCheckmark = "Checkmark";
    const QString c_strGraphObjNameSmallRect = "SmallRect";
    const QString c_strGraphObjNameCrosses = "Crosses";
    const QString c_strGraphObjNameBigCross = "BigCross";
    const QString c_strGraphObjNameSmallCross1 = "SmallCross1";
    const QString c_strGraphObjNameSmallCross2 = "SmallCross2";
    const QString c_strGraphObjNamePolygons = "Polygons";
    const QString c_strGraphObjNameGroupConnectionPointsPt1Pt2 = "ConnectionPointsPt1Pt2";
    const QString c_strGraphObjNameGroupRect1Rect2 = "Rect1Rect2";

    // Connections
    //============
    // Connection Points
    //------------------
    const QString c_strGraphObjNameConnectionPoint1 = "CnctPt-1";
    const QString c_strGraphObjNameConnectionPoint2 = "CnctPt-2";
    const QString c_strGraphObjNameConnectionPoint3 = "CnctPt-3";
    const QString c_strGraphObjNameConnectionPoint4 = "CnctPt-4";
    // Connection Lines
    //-----------------
    const QString c_strGraphObjNameConnectionLineCnctPt1CnctPt2 = "CnctLine-CnctPt1-CnctPt2";
    const QString c_strGraphObjNameConnectionLineCnctPt3CnctPt4 = "CnctLine-CnctPt3-CnctPt4";
    const QString c_strGraphObjNameConnectionLineCnctPt1CnctPt4 = "CnctLine-CnctPt1-CnctPt4";
    const QString c_strGraphObjNameConnectionLineCnctPt3CnctPt2 = "CnctLine-CnctPt3-CnctPt2";
    const QString c_strGraphObjNameConnectionLineLine1Pt2Line2Pt2 = "CnctLine-Line-1-P2-Line-2-P2";
    const QString c_strGraphObjNameConnectionLineLine2Pt1Line4Pt2 = "CnctLine-Line-2-P1-Line-4-P2";
    const QString c_strGraphObjNameConnectionLineLine4Pt1Line3Pt1 = "CnctLine-Line-4-P1-Line-3-P1";
    const QString c_strGraphObjNameConnectionLineLine3Pt2Line1Pt1 = "CnctLine-Line-3-P2-Line-1-P1";
    const QString c_strGraphObjNameConnectionLineRect1BottomCenterRect2TopCenter = "CnctLine-Rect-1-BottomCenter-1-Rect-2-TopCenter-1";
    const QString c_strGraphObjNameConnectionLineRect3BottomCenterRect4TopCenter = "CnctLine-Rect-3-BottomCenter-1-Rect-4-TopCenter-1";
    const QString c_strGraphObjNameConnectionLineRect1RightCenterRect4LeftCenter = "CnctLine-Rect-1-RightCenter-1-Rect-4-LefCtenter-1";
    const QString c_strGraphObjNameConnectionLineRect3LeftCenterRect2RightCenter = "CnctLine-Rect-3-LeftCenter-1-Rect-2-RightCenter-1";
    const QString c_strGraphObjNameConnectionLineEllipse1BottomCenterEllipse2TopCenter = "CnctLine-Ellipse-1-BottomCenter-1-Ellipse-2-TopCenter-1";
    const QString c_strGraphObjNameConnectionLineEllipse3BottomCenterEllipse4TopCenter = "CnctLine-Ellipse-3-BottomCenter-1-Ellipse-4-TopCenter-1";
    const QString c_strGraphObjNameConnectionLineEllipse1RightCenterEllipse4LeftCenter = "CnctLine-Ellipse-1-RightCenter-1-Ellipse-4-LefCtenter-1";
    const QString c_strGraphObjNameConnectionLineEllipse3LeftCenterEllipse2RightCenter = "CnctLine-Ellipse-3-LeftCenter-1-Ellipse-2-RightCenter-1";
    const QString c_strGraphObjNameConnectionLineStar1BottomCenterStar2TopCenter = "CnctLine-Star-1-BottomCenter-1-Star-2-TopCenter-1";
    const QString c_strGraphObjNameConnectionLineStar2RightCenterStar4LeftCenter = "CnctLine-Star-2-RightCenter-1-Star-4-LeftCenter-1";
    const QString c_strGraphObjNameConnectionLineStar4TopCenterStar3BottomCenter = "CnctLine-Star-4-TopCenter-1-Star-3-BottomCenter-1";
    const QString c_strGraphObjNameConnectionLineStar3LeftCenterStar1RightCenter = "CnctLine-Star-3-LeftCenter-1-Star-1-RightCenter-1";
    const QString c_strGraphObjNameConnectionLineStar1LineCenterPt1Pt2Star3LineCenterPt8Pt0 = "CnctLine-Star-1-LineCenterPt1Pt2-1-Star-3-LineCenterPt8Pt0-1";
    const QString c_strGraphObjNameConnectionLineStar2LineCenterPt4Pt5Star4LineCenterPt5Pt6 = "CnctLine-Star-2-LineCenterPt4Pt5-1-Star-4-LineCenterPt5Pt6-1";
    const QString c_strGraphObjNameConnectionLineText1BottomCenterText2TopCenter = "CnctLine-Text-1-BottomCenter-1-Text-2-TopCenter-1";
    const QString c_strGraphObjNameConnectionLineText3BottomCenterText4TopCenter = "CnctLine-Text-3-BottomCenter-1-Text-4-TopCenter-1";
    const QString c_strGraphObjNameConnectionLineText1RightCenterText4LeftCenter = "CnctLine-Text-1-RightCenter-1-Text-4-LefCtenter-1";
    const QString c_strGraphObjNameConnectionLineText3LeftCenterText2RightCenter = "CnctLine-Text-3-LeftCenter-1-Text-2-RightCenter-1";

    // Plugins
    //========
    // Electricity
    //---------------------
    // Electricity::Capacitors
    const QString c_strGraphObjNameElectricityCapacitor1 = "C-1";
    const QString c_strGraphObjNameElectricityCapacitor2 = "C-2";
    const QString c_strGraphObjNameElectricityCapacitor3 = "C-3";
    const QString c_strGraphObjNameElectricityCapacitor4 = "C-4";
    const QString c_strGraphObjNameConnectionLineC1P2C2P1 = "CnctLine-C1.P2-C2.P1";
    // Electricity::Diodes
    const QString c_strGraphObjNameElectricityDiode1 = "D-1";
    const QString c_strGraphObjNameElectricityDiode2 = "D-2";
    const QString c_strGraphObjNameElectricityDiode3 = "D-3";
    const QString c_strGraphObjNameElectricityDiode4 = "D-4";
    const QString c_strGraphObjNameConnectionLineD1P2D2P1 = "CnctLine-D1.P2-D2.P1";
    // Electricity::Inductors
    const QString c_strGraphObjNameElectricityInductor1 = "L-1";
    const QString c_strGraphObjNameElectricityInductor2 = "L-2";
    const QString c_strGraphObjNameElectricityInductor3 = "L-3";
    const QString c_strGraphObjNameElectricityInductor4 = "L-4";
    const QString c_strGraphObjNameConnectionLineL1P2L2P1 = "CnctLine-L1.P2-L2.P1";
    // Electricity::Resistors
    const QString c_strGraphObjNameElectricityResistor1 = "R-1";
    const QString c_strGraphObjNameElectricityResistor2 = "R-2";
    const QString c_strGraphObjNameElectricityResistor3 = "R-3";
    const QString c_strGraphObjNameElectricityResistor4 = "R-4";
    const QString c_strGraphObjNameConnectionLineR1P2R2P1 = "CnctLine-R1.P2-R2.P1";
    // Electricity::Switches
    const QString c_strGraphObjNameElectricitySwitch1 = "S-1";
    const QString c_strGraphObjNameElectricitySwitch2 = "S-2";
    const QString c_strGraphObjNameElectricitySwitch3 = "S-3";
    const QString c_strGraphObjNameElectricitySwitch4 = "S-4";
    const QString c_strGraphObjNameConnectionLineS1P2S2P1 = "CnctLine-S1.P2-S2.P1";
    // Electricity::Transistors
    const QString c_strGraphObjNameElectricityTransistor1 = "T-1";
    const QString c_strGraphObjNameElectricityTransistor2 = "T-2";
    const QString c_strGraphObjNameElectricityTransistor3 = "T-3";
    const QString c_strGraphObjNameElectricityTransistor4 = "T-4";
    const QString c_strGraphObjNameConnectionLineT1P2T2P1 = "CnctLine-T1.P2-T2.P1";
    // Electricity::VoltageSources
    const QString c_strGraphObjNameElectricityVoltageSource1 = "V-1";
    const QString c_strGraphObjNameElectricityVoltageSource2 = "V-2";
    const QString c_strGraphObjNameElectricityVoltageSource3 = "V-3";
    const QString c_strGraphObjNameElectricityVoltageSource4 = "V-4";
    const QString c_strGraphObjNameConnectionLineV1P2V2P1 = "CnctLine-V1.P2-V2.P1";
    // QtWidgets
    //---------------------
    // QtWidgets::CheckBoxes
    const QString c_strGraphObjNameQtWidgetsCheckBox1 = "Chk-1";
    const QString c_strGraphObjNameQtWidgetsCheckBox2 = "Chk-2";
    const QString c_strGraphObjNameQtWidgetsCheckBox3 = "Chk-3";
    const QString c_strGraphObjNameQtWidgetsCheckBox4 = "Chk-4";
    // QtWidgets::ComboBoxes
    const QString c_strGraphObjNameQtWidgetsComboBox1 = "Cmb-1";
    const QString c_strGraphObjNameQtWidgetsComboBox2 = "Cmb-2";
    const QString c_strGraphObjNameQtWidgetsComboBox3 = "Cmb-3";
    const QString c_strGraphObjNameQtWidgetsComboBox4 = "Cmb-4";
    // QtWidgets::GroupBoxes
    const QString c_strGraphObjNameQtWidgetsGroupBox1 = "Grp-1";
    const QString c_strGraphObjNameQtWidgetsGroupBox2 = "Grp-2";
    const QString c_strGraphObjNameQtWidgetsGroupBox3 = "Grp-3";
    const QString c_strGraphObjNameQtWidgetsGroupBox4 = "Grp-4";
    // QtWidgets::Labels
    const QString c_strGraphObjNameQtWidgetsLabel1 = "Lbl-1";
    const QString c_strGraphObjNameQtWidgetsLabel2 = "Lbl-2";
    const QString c_strGraphObjNameQtWidgetsLabel3 = "Lbl-3";
    const QString c_strGraphObjNameQtWidgetsLabel4 = "Lbl-4";
    // QtWidgets::LineEdits
    const QString c_strGraphObjNameQtWidgetsLineEdit1 = "Edt-1";
    const QString c_strGraphObjNameQtWidgetsLineEdit2 = "Edt-2";
    const QString c_strGraphObjNameQtWidgetsLineEdit3 = "Edt-3";
    const QString c_strGraphObjNameQtWidgetsLineEdit4 = "Edt-4";
    // QtWidgets::PushButtons
    const QString c_strGraphObjNameQtWidgetsPushButton1 = "Btn-1";
    const QString c_strGraphObjNameQtWidgetsPushButton2 = "Btn-2";
    const QString c_strGraphObjNameQtWidgetsPushButton3 = "Btn-3";
    const QString c_strGraphObjNameQtWidgetsPushButton4 = "Btn-4";
public: // ctors and dtor
    CTest();
    ~CTest();
public: // instance methods
    void setMainWindow( CMainWindow* i_pMainWindow );
protected: // instance methods
    void createTestGroups();
    void createTestGroupAuxMethods(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawingSize(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupObjectCoordinates(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddObjects(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddConnections(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPlugins(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawObjects(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawConnections(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPlugins(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupObjectCoordinatesTransformPhysValShapes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupObjectCoordinatesTransformPhysValRect(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupObjectCoordinatesTransformPhysValPolygon(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupObjectCoordinatesAddLines(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupObjectCoordinatesMetricsDrawingConversionFunctions(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupObjectCoordinatesMetricsDrawingConvertToPhysValPoint(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupObjectCoordinatesMetricsDrawingConvertToPhysValSize(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupObjectCoordinatesMetricsDrawingConvertToPhysValLine(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupObjectCoordinatesMetricsDrawingConvertToPhysValRect(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesLinesSingleLineModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesLinesSmallPlusSign(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesLinesBigPlusSign(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesLinesCheckmark(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesLinesSmallRect(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesRectanglesSingleRectModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesEllipsesSingleEllipseModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesTextsSingleTextModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesPolygonOpenArrow(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesPolygonTriangle(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesPolygonTriangleModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesPolygonStar(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesPixmapsSinglePixmapModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsNotAnchored(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsNotAnchoredModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToLines(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToLinesModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToRects(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToRectsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToEllipses(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToEllipsesModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToPolygons(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToPolygonsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToTexts(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToTextsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToBitmaps(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToBitmapsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToGroups(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesConnectionPointsAnchoredToGroupsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupLinesCrosses(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupLinesSmallPlusSign(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupLinesSmallPlusSignModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupLinesBigPlusSign(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupLinesBigPlusSignModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupLinesPlusSigns(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupLinesPlusSignsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupLinesCheckmark(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupLinesCheckmarkModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupRects(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupRectsCrosses(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupRectsCrossesModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupEllipsesCrosses(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupEllipsesCrossesModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupTextsCrosses(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupTextsCrossesModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupPolygons(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupPolygonsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupConnectionPointsNotAnchored(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesGroupConnectionPointsAnchored(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesAllGroups(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddStandardShapesAllGroupsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginElectricityShapes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginElectricityShapesCapacitors(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginElectricityShapesDiodes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginElectricityShapesInductors(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginElectricityShapesResistors(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginElectricityShapesSwitches(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginElectricityShapesTransistors(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginElectricityShapesVoltageSources(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginQtWidgets(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginQtWidgetsCheckBoxes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginQtWidgetsComboBoxes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginQtWidgetsGroupBoxes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginQtWidgetsLabels(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginQtWidgetsLineEdits(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupAddPluginQtWidgetsPushButtons(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesLinesSmallPlusSign(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesLinesBigPlusSign(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesLinesCheckmark(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesLinesSmallRect(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesRect(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesRectModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesEllipse(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesEllipseModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesText(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesTextModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesPolygonOpenArrow(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesPolygonTriangle(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesPolygonTriangleModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesPolygonStar(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsNotAnchored(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsNotAnchoredModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToLines(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToLinesModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToRects(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToRectsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToEllipses(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToEllipsesModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToPolygons(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToPolygonsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToTexts(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToTextsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToBitmaps(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToBitmapsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToGroups(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesConnectionPointsAnchoredToGroupsModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesGroupLines(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesGroupLinesSmallPlusSign(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesGroupLinesSmallPlusSignModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesGroupLinesBigPlusSign(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawStandardShapesGroupLinesBigPlusSignModifications(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginElectricityShapes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginElectricityShapesCapacitors(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginElectricityShapesDiodes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginElectricityShapesInductors(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginElectricityShapesResistors(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginElectricityShapesSwitches(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginElectricityShapesTransistors(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginElectricityShapesVoltageSources(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginQtWidgets(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginQtWidgetsCheckBoxes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginQtWidgetsComboBoxes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginQtWidgetsGroupBoxes(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginQtWidgetsLabels(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginQtWidgetsLineEdits(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
    void createTestGroupDrawPluginQtWidgetsPushButtons(ZS::Test::CTestStepGroup* i_pTestStepGroupParent);
protected: // instance methods
    void createTestGroupPrepareScene(
        ZS::Test::CTestStepGroup* i_pTestStepGroupParent,
        const ZS::Draw::CDrawingSize& i_drawingSize,
        const ZS::Draw::CDrawGridSettings& i_gridSettings,
        const QMap<ZS::Draw::EGraphObjType, QPainter::RenderHints> i_mapGraphObjTypeRenderHints = QMap<ZS::Draw::EGraphObjType, QPainter::RenderHints>());
    void createTestStepSaveLoadFile(ZS::Test::CTestStepGroup* i_pTestStepGroupParent, int i_iResultValuesPrecision = 3);
protected slots:
    void doTestStepGetLineEndArrowPolygons(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepGetLineFromPolar(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepGetPolarCoors(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepGetPerpendicularLine(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepIsLineHit(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepIsRectHit(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepIsEllipseHit(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepIsPolylineHit(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepIsPolygonHit(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepDrawingSize(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepMainWindowSetGeometry(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepClearDrawingScene(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepSetDrawingSize(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepSetGridSettings(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepSetPainterRenderHints(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepTransformPhysValRect(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepTransformPhysValPolygon(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepDrawingSceneConvertToPhysValPoint(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepDrawingSceneConvertToPhysValSize(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepDrawingSceneConvertToPhysValLine(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepDrawingSceneConvertToPhysValRect(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepSetDrawSettings(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepShowTextLabels(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepHideTextLabels(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepShowGeometryLabels(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepHideGeometryLabels(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObj(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjByDropEvent(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjLine(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjRect(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjEllipse(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjText(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjPolygon(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjPixmap(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjConnectionPoint(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjConnectionLine(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjGroup(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjUserDefined(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepAddGraphObjPluginQtWidget(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepDrawGraphObj(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepDrawGraphObjPolygon(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepDrawGraphObjConnectionLine(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepDrawGraphObjGroup(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepModifyGraphObjLineByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepModifyGraphObjRectByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepModifyGraphObjEllipseByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepModifyGraphObjTextByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepModifyGraphObjPolylineByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepModifyGraphObjConnectionPointByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepModifyGraphObjConnectionLineByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepModifyGraphObjGroupByDirectMethodCalls(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepModifyGraphObjByMovingSelectionPoints(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepModifyGraphObjByMouseEvents(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepSelectAndUngroup(ZS::Test::CTestStep* i_pTestStep);
    void doTestStepSaveLoadFile(ZS::Test::CTestStep* i_pTestStep);
protected: // auxiliary instance methods
    void initInstCounts();
    void initObjectCoors();
    QPoint addMouseMoveEventDataRows(ZS::Test::CTestStep* i_pTestStep, const QPoint& i_ptMousePosStart, const QPoint& i_ptMousePosStop, int i_iMovesCount = 0, Qt::MouseButton mouseBtns = Qt::NoButton, Qt::KeyboardModifiers i_modifiers = Qt::NoModifier);
    QPointF getSelectionPointCoors(const ZS::Draw::CPhysValPolygon& i_physValPolygon, const ZS::Draw::SGraphObjSelectionPoint& i_selPt, ZS::Draw::EScaleDimensionUnit i_dimensionUnit = ZS::Draw::EScaleDimensionUnit::Pixels) const;
    QPointF getSelectionPointCoors(const ZS::Draw::CPhysValRect& i_physValRect, ZS::Draw::ESelectionPoint i_selPt, ZS::Draw::EScaleDimensionUnit i_dimensionUnit = ZS::Draw::EScaleDimensionUnit::Pixels) const;
    //void getSelectionPointCoors(const ZS::Draw::SGraphObjSelectionPoint& i_selPt, const ZS::Draw::CPhysValPolygon& i_physValPolygonCurr, const ZS::Draw::CPhysValPolygon& i_physValPolygonNew, QPointF& o_ptSelPtRectCurr, QPointF& o_ptSelPtRectNew);
    //void getSelectionPointCoors(ZS::Draw::ESelectionPoint i_selPt, const ZS::Draw::CPhysValRect& i_physValRectCurr, const ZS::Draw::CPhysValRect& i_physValRectNew, QPointF& o_ptSelPtRectCurr, QPointF& o_ptSelPtRectNew);
    ZS::System::SErrResultInfo readFile(const QString& i_strAbsFilePath, QStringList& o_strlstLines) const;
    QStringList resultValuesForGraphObj(const ZS::Draw::CGraphObj* i_pGraphObj, bool i_bIsSelected, bool i_bAddLabelResultValues = false, int i_iPrecision = -1) const;
    QStringList resultValuesForLine(
        const QString& strGraphObjName, const QPointF& i_pos,
        const QLineF& i_lineItemCoors, const ZS::Draw::CPhysValLine& i_physValLine, bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForRect(
        const QString& strGraphObjName, const QPointF& i_pos,
        const QRectF& i_rectItemCoors, const ZS::Draw::CPhysValRect& i_physValRect, bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForEllipse(
        const QString& strGraphObjName, const QPointF& i_pos,
        const QRectF& i_rectItemCoors, const ZS::Draw::CPhysValRect& i_physValRect, bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForText(
        const QString& strGraphObjName, const QPointF& i_pos,
        const ZS::Draw::CPhysValRect& i_physValRect, const QString& i_srText, bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForPolygon(
        const QString& strGraphObjName, const QPointF& i_pos,
        const QPolygonF& i_polygonItemCoors, const ZS::Draw::CPhysValPolygon& i_physValPolygon, bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForPixmap(
        const QString& strGraphObjName, const QPointF& i_pos,
        const ZS::Draw::CPhysValRect& i_physValRect, bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForConnectionPoint(
        const QString& strGraphObjName, const QPointF& i_pos,
        const ZS::Draw::CPhysValPoint& i_physValPoint, bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForConnectionLine(
        const QString& strGraphObjName, const QString& i_strGraphObjNameCntPt1, const QString& i_strGraphObjNameCntPt2,
        const QPolygonF& i_polygonItemCoors, const ZS::Draw::CPhysValPolygon& i_physValPolygon, bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForGroup(
        const QString& strGraphObjName, const QPointF& i_pos,
        const ZS::Draw::CPhysValRect& i_physValRect, bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForLabel(
        const QString& strGraphObjName, const QPointF& i_pos, const QString& i_strText, int i_iPrecision = -1) const;
    QStringList resultValuesForPluginQtWidgetCheckBox(
        const QString& strGraphObjName, const QPointF& i_pos,
        bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForPluginQtWidgetComboBox(
        const QString& strGraphObjName, const QPointF& i_pos,
        bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForPluginQtWidgetGroupBox(
        const QString& strGraphObjName, const QPointF& i_pos,
        bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForPluginQtWidgetLabel(
        const QString& strGraphObjName, const QPointF& i_pos,
        bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForPluginQtWidgetLineEdit(
        const QString& strGraphObjName, const QPointF& i_pos,
        bool i_bIsSelected, int i_iPrecision = -1) const;
    QStringList resultValuesForPluginQtWidgetPushButton(
        const QString& strGraphObjName, const QPointF& i_pos,
        bool i_bIsSelected, int i_iPrecision = -1) const;
public: // overridables of base class CTest (make protected method public)
    void triggerDoTestStep(int i_iInterval_ms = -1) override;
protected: // class members
    static QHash<QString, int> s_hshGraphObjsInstCounts;
protected: // instance members
    CMainWindow* m_pMainWindow = nullptr;
    ZS::Draw::CDrawingView* m_pDrawingView = nullptr;
    ZS::Draw::CDrawingScene* m_pDrawingScene = nullptr;
    // Map with created objects. Key is name, value is current key in tree.
    // Key in hash is not existing if the object has not been created or has been removed during the test run.
    QMap<QString, QString> m_hshGraphObjNameToKeys;
    // Current mouse position for drawing and modifying objects by mouse events.
    QPoint m_ptMousePos;

protected: // object coordinates

    // StandardShapes
    //===============

    // Lines
    //------
    // Line 1
    QPointF m_ptPosLine1;
    QLineF m_lineLine1;
    ZS::Draw::CPhysValLine* m_pPhysValLine1 = nullptr;
    // Line 2
    QPointF m_ptPosLine2;
    QLineF m_lineLine2;
    ZS::Draw::CPhysValLine* m_pPhysValLine2 = nullptr;
    // Line 3
    QPointF m_ptPosLine3;
    QLineF m_lineLine3;
    ZS::Draw::CPhysValLine* m_pPhysValLine3 = nullptr;
    // Line 4
    QPointF m_ptPosLine4;
    QLineF m_lineLine4;
    ZS::Draw::CPhysValLine* m_pPhysValLine4 = nullptr;
    // SmallPlusSign
    QPointF m_ptPosSmallPlusSignVerticalLine;
    QLineF m_lineSmallPlusSignVerticalLine;
    ZS::Draw::CPhysValLine* m_pPhysValLineSmallPlusSignVerticalLine = nullptr;
    QPointF m_ptPosSmallPlusSignHorizontalLine;
    QLineF m_lineSmallPlusSignHorizontalLine;
    ZS::Draw::CPhysValLine* m_pPhysValLineSmallPlusSignHorizontalLine = nullptr;
    // BigPlusSign
    QPointF m_ptPosBigPlusSignVerticalLine;
    QLineF m_lineBigPlusSignVerticalLine;
    ZS::Draw::CPhysValLine* m_pPhysValLineBigPlusSignVerticalLine = nullptr;
    QPointF m_ptPosBigPlusSignHorizontalLine;
    QLineF m_lineBigPlusSignHorizontalLine;
    ZS::Draw::CPhysValLine* m_pPhysValLineBigPlusSignHorizontalLine = nullptr;
    // Checkmark
    QPointF m_ptPosCheckmarkLeftLine;
    QLineF m_lineCheckmarkLeftLine;
    ZS::Draw::CPhysValLine* m_pPhysValLineCheckmarkLeftLine = nullptr;
    QPointF m_ptPosCheckmarkRightLine;
    QLineF m_lineCheckmarkRightLine;
    ZS::Draw::CPhysValLine* m_pPhysValLineCheckmarkRightLine = nullptr;
    // SmallRect
    QPointF m_ptPosSmallRectTopLine;
    QLineF m_lineSmallRectTopLine;
    ZS::Draw::CPhysValLine* m_pPhysValLineSmallRectTopLine = nullptr;
    QPointF m_ptPosSmallRectRightLine;
    QLineF m_lineSmallRectRightLine;
    ZS::Draw::CPhysValLine* m_pPhysValLineSmallRectRightLine = nullptr;
    QPointF m_ptPosSmallRectBottomLine;
    QLineF m_lineSmallRectBottomLine;
    ZS::Draw::CPhysValLine* m_pPhysValLineSmallRectBottomLine = nullptr;
    QPointF m_ptPosSmallRectLeftLine;
    QLineF m_lineSmallRectLeftLine;
    ZS::Draw::CPhysValLine* m_pPhysValLineSmallRectLeftLine = nullptr;

    // Rectangles
    //-----------
    // Rectangle 1
    QPointF m_ptPosRect1;
    QRectF m_rectRect1;
    ZS::Draw::CPhysValRect* m_pPhysValRect1 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleRect1;
    // Rectangle 2
    QPointF m_ptPosRect2;
    QRectF m_rectRect2;
    ZS::Draw::CPhysValRect* m_pPhysValRect2 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleRect2;
    // Rectangle 3
    QPointF m_ptPosRect3;
    QRectF m_rectRect3;
    ZS::Draw::CPhysValRect* m_pPhysValRect3 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleRect3;
    // Rectangle 4
    QPointF m_ptPosRect4;
    QRectF m_rectRect4;
    ZS::Draw::CPhysValRect* m_pPhysValRect4 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleRect4;
    // Rect-BigCross-VerticalBar
    QPointF m_ptPosRectBigCrossVerticalBar;
    QRectF m_rectRectBigCrossVerticalBar;
    ZS::Draw::CPhysValRect* m_pPhysValRectBigCrossVerticalBar = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleBigCrossVerticalBar;
    // Rect-BigCross-HorizontalBar
    QPointF m_ptPosRectBigCrossHorizontalBar;
    QRectF m_rectRectBigCrossHorizontalBar;
    ZS::Draw::CPhysValRect* m_pPhysValRectBigCrossHorizontalBar = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleBigCrossHorizontalBar;
    // Rect-SmallCross1-VerticalBar
    QPointF m_ptPosRectSmallCross1VerticalBar;
    QRectF m_rectRectSmallCross1VerticalBar;
    ZS::Draw::CPhysValRect* m_pPhysValRectSmallCross1VerticalBar = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleSmallCross1VerticalBar;
    // Rect-SmallCross1-HorizontalBar
    QPointF m_ptPosRectSmallCross1HorizontalBar;
    QRectF m_rectRectSmallCross1HorizontalBar;
    ZS::Draw::CPhysValRect* m_pPhysValRectSmallCross1HorizontalBar = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleSmallCross1HorizontalBar;
    // Rect-SmallCross2-VerticalBar
    QPointF m_ptPosRectSmallCross2VerticalBar;
    QRectF m_rectRectSmallCross2VerticalBar;
    ZS::Draw::CPhysValRect* m_pPhysValRectSmallCross2VerticalBar = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleSmallCross2VerticalBar;
    // Rect-SmallCross2-HorizontalBar
    QPointF m_ptPosRectSmallCross2HorizontalBar;
    QRectF m_rectRectSmallCross2HorizontalBar;
    ZS::Draw::CPhysValRect* m_pPhysValRectSmallCross2HorizontalBar = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleSmallCross2HorizontalBar;

    // Ellipses
    //-----------
    // Ellipse 1
    QPointF m_ptPosEllipse1;
    QRectF m_rectEllipse1;
    ZS::Draw::CPhysValRect* m_pPhysValRectEllipse1 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleEllipse1;
    // Ellipse 2
    QPointF m_ptPosEllipse2;
    QRectF m_rectEllipse2;
    ZS::Draw::CPhysValRect* m_pPhysValRectEllipse2 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleEllipse2;
    // Ellipse 3
    QPointF m_ptPosEllipse3;
    QRectF m_rectEllipse3;
    ZS::Draw::CPhysValRect* m_pPhysValRectEllipse3 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleEllipse3;
    // Ellipse 4
    QPointF m_ptPosEllipse4;
    QRectF m_rectEllipse4;
    ZS::Draw::CPhysValRect* m_pPhysValRectEllipse4 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleEllipse4;

    // Texts
    //-----------
    // Text 1
    QPointF m_ptPosText1;
    ZS::Draw::CPhysValRect* m_pPhysValRectText1 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleText1;
    // Text 1
    QPointF m_ptPosText2;
    ZS::Draw::CPhysValRect* m_pPhysValRectText2 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleText2;
    // Text 1
    QPointF m_ptPosText3;
    ZS::Draw::CPhysValRect* m_pPhysValRectText3 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleText3;
    // Text 1
    QPointF m_ptPosText4;
    ZS::Draw::CPhysValRect* m_pPhysValRectText4 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleText4;
    // Crosses
    QString m_strTextBigCrossVerticalBar;
    QString m_strTextBigCrossHorizontalBar;
    QString m_strTextSmallCross1VerticalBar;
    QString m_strTextSmallCross1HorizontalBar;
    QString m_strTextSmallCross2VerticalBar;
    QString m_strTextSmallCross2HorizontalBar;

    // Polygons
    //----------
    // Open Arrow
    QPointF m_ptPosOpenArrow;
    QPolygonF m_polygonOpenArrow;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonOpenArrow = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleOpenArrow;
    // Triangle
    QPointF m_ptPosTriangle;
    QPolygonF m_polygonTriangle;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonTriangle = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleTriangle;
    // Stars
    QPointF m_ptPosStar1;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonStar1 = nullptr;
    QPolygonF m_polygonStar1;
    ZS::PhysVal::CPhysVal m_physValAngleStar1;
    QPointF m_ptPosStar2;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonStar2 = nullptr;
    QPolygonF m_polygonStar2;
    ZS::PhysVal::CPhysVal m_physValAngleStar2;
    QPointF m_ptPosStar3;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonStar3 = nullptr;
    QPolygonF m_polygonStar3;
    ZS::PhysVal::CPhysVal m_physValAngleStar3;
    QPointF m_ptPosStar4;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonStar4 = nullptr;
    QPolygonF m_polygonStar4;
    ZS::PhysVal::CPhysVal m_physValAngleStar4;

    // Pixmaps
    //------------------
    QPointF m_ptPosPixmap1;
    QSizeF m_sizePixmap1;
    ZS::Draw::CPhysValRect* m_pPhysValRectPixmap1 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAnglePixmap1;

    // Groups
    //-------
    // Group-1
    QPointF m_ptPosGroup1;
    QSizeF m_sizeGroup1;
    ZS::Draw::CPhysValRect* m_pPhysValRectGroup1 = nullptr;
    // Group-2
    QPointF m_ptPosGroup2;
    QSizeF m_sizeGroup2;
    ZS::Draw::CPhysValRect* m_pPhysValRectGroup2 = nullptr;
    // Lines-SmallPlusSign
    QPointF m_ptPosSmallPlusSign;
    QSizeF m_sizeSmallPlusSign;
    ZS::Draw::CPhysValRect* m_pPhysValRectSmallPlusSign = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleSmallPlusSign;
    // Lines-BigPlusSign
    QPointF m_ptPosBigPlusSign;
    QSizeF m_sizeBigPlusSign;
    ZS::Draw::CPhysValRect* m_pPhysValRectBigPlusSign = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleBigPlusSign;
    // Lines-Checkmark
    QPointF m_ptPosCheckmark;
    QSizeF m_sizeCheckmark;
    ZS::Draw::CPhysValRect* m_pPhysValRectCheckmark = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleCheckmark;
    // Lines-SmallRect
    QPointF m_ptPosSmallRect;
    QSizeF m_sizeSmallRect;
    ZS::Draw::CPhysValRect* m_pPhysValRectSmallRect = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleSmallRect;
    // TopGroup Crosses
    QPointF m_ptPosCrosses;
    QSizeF m_sizeCrosses;
    ZS::Draw::CPhysValRect* m_pPhysValRectCrosses = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleCrosses;
    // Rects-BigCross
    QPointF m_ptPosBigCross;
    QSizeF m_sizeBigCross;
    ZS::Draw::CPhysValRect* m_pPhysValRectBigCross = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleBigCross;
    // Rects-SmallCross1
    QPointF m_ptPosSmallCross1;
    QSizeF m_sizeSmallCross1;
    ZS::Draw::CPhysValRect* m_pPhysValRectSmallCross1 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleSmallCross1;
    // Rects-SmallCross2
    QPointF m_ptPosSmallCross2;
    QSizeF m_sizeSmallCross2;
    ZS::Draw::CPhysValRect* m_pPhysValRectSmallCross2 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleSmallCross2;
    // Polygons
    QPointF m_ptPosPolygons;
    QSizeF m_sizePolygons;
    ZS::Draw::CPhysValRect* m_pPhysValRectPolygons = nullptr;
    ZS::PhysVal::CPhysVal m_physValAnglePolygons;
    // Groups
    QPointF m_ptPosConnectionPoints;
    QSizeF m_sizeConnectionPoints;
    ZS::Draw::CPhysValRect* m_pPhysValRectConnectionPoints = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleConnectionPoints;
    QPointF m_ptPosRect1Rect2;
    QSizeF m_sizeRect1Rect2;
    ZS::Draw::CPhysValRect* m_pPhysValRect1Rect2 = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleRect1Rect2;
    // TopGroup
    QPointF m_ptPosTopGroup;
    QSizeF m_sizeTopGroup;
    ZS::Draw::CPhysValRect* m_pPhysValRectTopGroup = nullptr;
    ZS::PhysVal::CPhysVal m_physValAngleTopGroup;

    // Connections
    //===============

    // Connection Points
    //------------------
    QPointF m_ptPosConnectionPoint1;
    ZS::Draw::CPhysValPoint* m_pPhysValConnectionPoint1 = nullptr;
    QPointF m_ptPosConnectionPoint2;
    ZS::Draw::CPhysValPoint* m_pPhysValConnectionPoint2 = nullptr;
    QPointF m_ptPosConnectionPoint3;
    ZS::Draw::CPhysValPoint* m_pPhysValConnectionPoint3 = nullptr;
    QPointF m_ptPosConnectionPoint4;
    ZS::Draw::CPhysValPoint* m_pPhysValConnectionPoint4 = nullptr;

    // Connection Lines
    //-----------------
    QPolygonF m_polygonConnectionLineCnctPt1CnctPt2;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineCnctPt1CnctPt2 = nullptr;
    QPolygonF m_polygonConnectionLineCnctPt3CnctPt4;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineCnctPt3CnctPt4 = nullptr;
    QPolygonF m_polygonConnectionLineCnctPt1CnctPt4;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineCnctPt1CnctPt4 = nullptr;
    QPolygonF m_polygonConnectionLineCnctPt3CnctPt2;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineCnctPt3CnctPt2 = nullptr;
    QPolygonF m_polygonConnectionLineLine1P2Line2P2;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineLine1P2Line2P2 = nullptr;
    QPolygonF m_polygonConnectionLineLine2P1Line4P2;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineLine2P1Line4P2 = nullptr;
    QPolygonF m_polygonConnectionLineLine4P1Line3P1;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineLine4P1Line3P1 = nullptr;
    QPolygonF m_polygonConnectionLineLine3P2Line1P1;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineLine3P2Line1P1 = nullptr;

    QPolygonF m_polygonConnectionLineRect1BottomCenterRect2TopCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineRect1BottomCenterRect2TopCenter = nullptr;
    QPolygonF m_polygonConnectionLineRect1RightCenterRect4LeftCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineRect1RightCenterRect4LeftCenter = nullptr;
    QPolygonF m_polygonConnectionLineRect3BottomCenterRect4TopCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineRect3BottomCenterRect4TopCenter = nullptr;
    QPolygonF m_polygonConnectionLineRect3LeftCenterRect2RightCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineRect3LeftCenterRect2RightCenter = nullptr;

    QPolygonF m_polygonConnectionLineEllipse1BottomCenterEllipse2TopCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineEllipse1BottomCenterEllipse2TopCenter = nullptr;
    QPolygonF m_polygonConnectionLineEllipse1RightCenterEllipse4LeftCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineEllipse1RightCenterEllipse4LeftCenter = nullptr;
    QPolygonF m_polygonConnectionLineEllipse3BottomCenterEllipse4TopCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineEllipse3BottomCenterEllipse4TopCenter = nullptr;
    QPolygonF m_polygonConnectionLineEllipse3LeftCenterEllipse2RightCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineEllipse3LeftCenterEllipse2RightCenter = nullptr;
    QPolygonF m_polygonConnectionLineStar1BottomCenterStar2TopCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineStar1BottomCenterStar2TopCenter = nullptr;
    QPolygonF m_polygonConnectionLineStar2RightCenterStar4LeftCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineStar2RightCenterStar4LeftCenter = nullptr;
    QPolygonF m_polygonConnectionLineStar4TopCenterStar3BottomCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineStar4TopCenterStar3BottomCenter = nullptr;
    QPolygonF m_polygonConnectionLineStar3LeftCenterStar1RightCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineStar3LeftCenterStar1RightCenter = nullptr;
    QPolygonF m_polygonConnectionLineStar1LineCenterPt1Pt2Star3LineCenterPt8Pt0;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineStar1LineCenterPt1Pt2Star3LineCenterPt8Pt0 = nullptr;
    QPolygonF m_polygonConnectionLineStar2LineCenterPt4Pt5Star4LineCenterPt5Pt6;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineStar2LineCenterPt4Pt5Star4LineCenterPt5Pt6 = nullptr;

    QPolygonF m_polygonConnectionLineText1BottomCenterText2TopCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineText1BottomCenterText2TopCenter = nullptr;
    QPolygonF m_polygonConnectionLineText1RightCenterText4LeftCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineText1RightCenterText4LeftCenter = nullptr;
    QPolygonF m_polygonConnectionLineText3BottomCenterText4TopCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineText3BottomCenterText4TopCenter = nullptr;
    QPolygonF m_polygonConnectionLineText3LeftCenterText2RightCenter;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineText3LeftCenterText2RightCenter = nullptr;

    // Plugins
    //========

    // Electricity
    //------------
    // Electricity::Capacitor
    QPointF m_ptPosElectricityCapacitor1;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityCapacitor1 = nullptr;
    QPointF m_ptPosElectricityCapacitor2;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityCapacitor2 = nullptr;
    QPointF m_ptPosElectricityCapacitor3;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityCapacitor3 = nullptr;
    QPointF m_ptPosElectricityCapacitor4;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityCapacitor4 = nullptr;
    QPolygonF m_polygonConnectionLineC1P2C2P1;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineC1P2C2P1 = nullptr;

    // Electricity::Diode
    QPointF m_ptPosElectricityDiode1;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityDiode1 = nullptr;
    QPointF m_ptPosElectricityDiode2;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityDiode2 = nullptr;
    QPointF m_ptPosElectricityDiode3;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityDiode3 = nullptr;
    QPointF m_ptPosElectricityDiode4;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityDiode4 = nullptr;
    QPolygonF m_polygonConnectionLineD1P2D2P1;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineD1P2D2P1 = nullptr;

    // Electricity::Inductor
    QPointF m_ptPosElectricityInductor1;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityInductor1 = nullptr;
    QPointF m_ptPosElectricityInductor2;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityInductor2 = nullptr;
    QPointF m_ptPosElectricityInductor3;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityInductor3 = nullptr;
    QPointF m_ptPosElectricityInductor4;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityInductor4 = nullptr;
    QPolygonF m_polygonConnectionLineL1P2L2P1;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineL1P2L2P1 = nullptr;

    // Electricity::Resistor
    QPointF m_ptPosElectricityResistor1;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityResistor1 = nullptr;
    QPointF m_ptPosElectricityResistor2;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityResistor2 = nullptr;
    QPointF m_ptPosElectricityResistor3;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityResistor3 = nullptr;
    QPointF m_ptPosElectricityResistor4;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityResistor4 = nullptr;
    QPolygonF m_polygonConnectionLineR1P2R2P1;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineR1P2R2P1 = nullptr;

    // Electricity::Switch
    QPointF m_ptPosElectricitySwitch1;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricitySwitch1 = nullptr;
    QPointF m_ptPosElectricitySwitch2;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricitySwitch2 = nullptr;
    QPointF m_ptPosElectricitySwitch3;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricitySwitch3 = nullptr;
    QPointF m_ptPosElectricitySwitch4;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricitySwitch4 = nullptr;
    QPolygonF m_polygonConnectionLineS1P2S2P1;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineS1P2S2P1 = nullptr;

    // Electricity::Transistor
    QPointF m_ptPosElectricityTransistor1;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityTransistor1 = nullptr;
    QPointF m_ptPosElectricityTransistor2;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityTransistor2 = nullptr;
    QPointF m_ptPosElectricityTransistor3;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityTransistor3 = nullptr;
    QPointF m_ptPosElectricityTransistor4;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityTransistor4 = nullptr;
    QPolygonF m_polygonConnectionLineT1P2T2P1;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineT1P2T2P1 = nullptr;

    // Electricity::VoltageSource
    QPointF m_ptPosElectricityVoltageSource1;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityVoltageSource1 = nullptr;
    QPointF m_ptPosElectricityVoltageSource2;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityVoltageSource2 = nullptr;
    QPointF m_ptPosElectricityVoltageSource3;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityVoltageSource3 = nullptr;
    QPointF m_ptPosElectricityVoltageSource4;
    ZS::Draw::CPhysValRect* m_pPhysValRectElectricityVoltageSource4 = nullptr;
    QPolygonF m_polygonConnectionLineV1P2V2P1;
    ZS::Draw::CPhysValPolygon* m_pPhysValPolygonConnectionLineV1P2V2P1 = nullptr;

    // QtWidgets
    //------------
    // QtWidgets::CheckBox
    QPointF m_ptPosQtWidgetsCheckBox1;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsCheckBox1 = nullptr;
    QPointF m_ptPosQtWidgetsCheckBox2;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsCheckBox2 = nullptr;
    QPointF m_ptPosQtWidgetsCheckBox3;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsCheckBox3 = nullptr;
    QPointF m_ptPosQtWidgetsCheckBox4;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsCheckBox4 = nullptr;
    // QtWidgets::ComboBox
    QPointF m_ptPosQtWidgetsComboBox1;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsComboBox1 = nullptr;
    QPointF m_ptPosQtWidgetsComboBox2;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsComboBox2 = nullptr;
    QPointF m_ptPosQtWidgetsComboBox3;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsComboBox3 = nullptr;
    QPointF m_ptPosQtWidgetsComboBox4;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsComboBox4 = nullptr;
    // QtWidgets::GroupBox
    QPointF m_ptPosQtWidgetsGroupBox1;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsGroupBox1 = nullptr;
    QPointF m_ptPosQtWidgetsGroupBox2;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsGroupBox2 = nullptr;
    QPointF m_ptPosQtWidgetsGroupBox3;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsGroupBox3 = nullptr;
    QPointF m_ptPosQtWidgetsGroupBox4;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsGroupBox4 = nullptr;
    // QtWidgets::Label
    QPointF m_ptPosQtWidgetsLabel1;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsLabel1 = nullptr;
    QPointF m_ptPosQtWidgetsLabel2;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsLabel2 = nullptr;
    QPointF m_ptPosQtWidgetsLabel3;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsLabel3 = nullptr;
    QPointF m_ptPosQtWidgetsLabel4;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsLabel4 = nullptr;
    // QtWidgets::LineEdit
    QPointF m_ptPosQtWidgetsLineEdit1;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsLineEdit1 = nullptr;
    QPointF m_ptPosQtWidgetsLineEdit2;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsLineEdit2 = nullptr;
    QPointF m_ptPosQtWidgetsLineEdit3;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsLineEdit3 = nullptr;
    QPointF m_ptPosQtWidgetsLineEdit4;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsLineEdit4 = nullptr;
    // QtWidgets::PushButton
    QPointF m_ptPosQtWidgetsPushButton1;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsPushButton1 = nullptr;
    QPointF m_ptPosQtWidgetsPushButton2;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsPushButton2 = nullptr;
    QPointF m_ptPosQtWidgetsPushButton3;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsPushButton3 = nullptr;
    QPointF m_ptPosQtWidgetsPushButton4;
    ZS::Draw::CPhysValRect* m_pPhysValRectQtWidgetsPushButton4 = nullptr;

protected: // tracing
    /*!< Pointer to trace admin object. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObjDrawTestSteps;

}; // class CTest

} // namespace Draw

} // namespace Products

} // namespace Apps

} // namespace ZS

#endif // #ifndef ZSApps_Draw_Test_h
