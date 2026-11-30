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

#include "Electricity/ZSDrawGraphObjElectricityCapacitor.h"
#include "Electricity/ZSDrawWdgtFormatGraphObjsElectricityCapacitor.h"

#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLine.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjConnectionPoint.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjRect.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactory.h"
#include "ZSDraw/Widgets/GraphObjFormat/ZSDrawDlgFormatGraphObjs.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::Draw;
using namespace ZS::Draw::Plugins::Electricity;
using namespace ZS::PhysVal;


/*******************************************************************************
class CGraphObjCapacitor : public CGraphObjElectricity
*******************************************************************************/

/*==============================================================================
protected: // class members
==============================================================================*/

qint64 CGraphObjCapacitor::s_iInstCount = 0;

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CGraphObjCapacitor::CGraphObjCapacitor(
    CDrawingScene* i_pDrawingScene, const QString& i_strObjName) :
//------------------------------------------------------------------------------
    CGraphObjElectricity(
        /* pDrawingScene */ i_pDrawingScene,
        /* strType       */ "Capacitor",
        /* strObjName    */ i_strObjName.isEmpty() ? "C" + QString::number(s_iInstCount) : i_strObjName)
{
    // Just incremented by the ctor but not decremented by the dtor.
    // Used to create a unique name for newly created objects of this type.
    s_iInstCount++;

    createTraceAdminObjs(TrcAdminNameSpace(), ClassName());

    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjCtorsAndDtor, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "DrawingScene: " + pointer2Str(i_pDrawingScene) + ", ObjName: " + i_strObjName;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjCtorsAndDtor,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ m_strName,
        /* strMethod    */ "ctor",
        /* strAddInfo   */ strMthInArgs);

    setFlags(QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemIsSelectable
           | QGraphicsItem::ItemIsFocusable | QGraphicsItem::ItemSendsGeometryChanges);

    // A unique name must be assigned to the group.
    QString strEntryType = entryType2Str(EEnumEntryAliasStrSymbol);
    QString strObjKey = i_pDrawingScene->getGraphObjsIdxTree()->buildKeyInTreeStr(strEntryType, m_strName);
    CGraphObj* pGraphObjWithSameKey = i_pDrawingScene->getGraphObj(strObjKey);
    if ((pGraphObjWithSameKey != nullptr) && (pGraphObjWithSameKey != this)) {
        QString strObjName = i_pDrawingScene->findUniqueGraphObjName(this);
        setName(strObjName);
    }

    /*                Plates
                        |D|
                  Wire1 |i| Wire2
        CnctPt1 X-------|e|-------X CnctPt2
                        |l|
                        |e|

       Within the group the top border coordinates of child rectangles have
       either lower or higher values depending on the YAxis scale orientation.

       E.g. Initial Group Size: {60 * 20} px
            YAxisScale Group:   {Min: 0.0, Max: 40.0} mm, Resolution: 1 px = 2 mm
            ChildRect:          Pos (100, 20)
            Pos in px:          50, 50

             TopDown                             BottomUp
             px   mm |                           px   mm |
              0    0 |                            0   40 |
                     |                                   |
              4    4 |                            4   32 |
                     |                                   |
              8    8 +----------------+           8   24 +----------------+
                     |                |                  |                |
             12   12 |      Pos       |          12   16 |      Pos       |
                     |                |                  |                |
             16   16 +----------------+          16    8 +----------------+
                     |                                   |
             20   20 |                           20    0 |
    */
    bool bYAxisScaleTopDown = i_pDrawingScene->drawingSize().yScaleAxisOrientation() == EYScaleAxisOrientation::TopDown;

    // Before adding the items to the drawing scene they will be created in their
    // own coordinate system starting at (0.0/0.0). After adding the items to the
    // drawing scene they will be moved by "setPos" relative within the group.
    // The group itself will be positioned by the caller of the ctor relative to
    // the caller's coordinate system.

    CPhysValSize physValSizeGroup = initialSize(m_pDrawingScene);
    QPointF ptGroupTopLeft(0.0, bYAxisScaleTopDown ? 0.0 : physValSizeGroup.height().getVal());
    CPhysValPoint physValPointGroupTopLeft(*m_pDrawingScene, ptGroupTopLeft);
    CPhysValRect physValRectGroup(physValPointGroupTopLeft, physValSizeGroup);
    CPhysValPoint physValPointGroupCenter = physValRectGroup.center();

    //QRectF rctCnctPt1( rctBounding.left(), rctBounding.center().y()-fCnctPtWidth/2.0, fCnctPtWidth, fCnctPtWidth );
    //QRectF rctCnctPt2( rctBounding.right()-fCnctPtWidth, rctBounding.center().y()-fCnctPtWidth/2.0, fCnctPtWidth, fCnctPtWidth );

    // The group will be added to the drawing scene at position (0, 0) right after creating the group.
    // By adding child objects to the group the group will map the shape point coordinates of the child
    // to the group coordinates and will try to resize the group so that the newly added object fits into
    // the group. In order for the group to map the coordinates of the new child object, the group must
    // already have gotten its final size.
    setRect(physValRectGroup);

    m_pDrawingScene->addGraphObj(this);

    // Draw settings for the capacitor group.
    m_drawSettings.setLineStyle(ELineStyle::NoLine);
    //m_drawSettings.setPenColor(Qt::black);
    //m_drawSettings.setPenWidth(1);
    //m_drawSettings.setLineStyle(ELineStyle::SolidLine);
    //m_drawSettings.setFillColor(Qt::white);
    //m_drawSettings.setFillStyle(EFillStyle::SolidPattern);

    // Draw settings for elements
    CDrawSettings drawSettingsLine(EGraphObjTypeLine);
    CDrawSettings drawSettingsCnctPt(EGraphObjTypeConnectionPoint);

    CObjFactory* pObjFactoryRect =
        CObjFactory::findObjFactory(CObjFactory::c_strGroupNameStandardShapes, EGraphObjTypeRect);
    CObjFactory* pObjFactoryLine =
        CObjFactory::findObjFactory(CObjFactory::c_strGroupNameStandardShapes, EGraphObjTypeLine);

    CPhysValRect physValRectDielectric = physValRectGroup;
    physValRectDielectric.setWidth(physValRectGroup.width().getVal() / 8.0);
    physValRectDielectric.setCenter(physValPointGroupCenter);

    m_pGraphObjRectDielectric = dynamic_cast<CGraphObjRect*>(
        pObjFactoryRect->createGraphObj(m_pDrawingScene, physValRectDielectric.topLeft()));
    m_pGraphObjRectDielectric->setName("Body");
    m_pDrawingScene->addGraphObj(m_pGraphObjRectDielectric, this);
    m_pGraphObjRectDielectric->setRect(physValRectDielectric);

    CDrawSettings drawSettingsDielectric(EGraphObjTypeRect);
    drawSettingsDielectric.setFillStyle(EFillStyle::SolidPattern);
    drawSettingsDielectric.setFillColor(Qt::lightGray);
    drawSettingsDielectric.setLineStyle(ELineStyle::NoLine);
    m_pGraphObjRectDielectric->setDrawSettings(drawSettingsDielectric);

    m_pGraphObjLinePlate1 = dynamic_cast<CGraphObjLine*>(pObjFactoryLine->createGraphObj(m_pDrawingScene));
    m_pGraphObjLinePlate1->setName("Plate1");
    m_pDrawingScene->addGraphObj(m_pGraphObjLinePlate1, this);
    m_pGraphObjLinePlate1->setLine(CPhysValLine(physValRectDielectric.topLeft(), physValRectDielectric.bottomLeft()));

    m_pGraphObjLinePlate2 = dynamic_cast<CGraphObjLine*>(pObjFactoryLine->createGraphObj(m_pDrawingScene));
    m_pGraphObjLinePlate2->setName("Plate2");
    m_pDrawingScene->addGraphObj(m_pGraphObjLinePlate2, this);
    m_pGraphObjLinePlate2->setLine(CPhysValLine(physValRectDielectric.topRight(), physValRectDielectric.bottomRight()));

    m_pGraphObjLineWire1 = dynamic_cast<CGraphObjLine*>(pObjFactoryLine->createGraphObj(m_pDrawingScene));
    m_pGraphObjLineWire1->setName("WireP1");
    m_pDrawingScene->addGraphObj(m_pGraphObjLineWire1, this);
    m_pGraphObjLineWire1->setLine(CPhysValLine(physValRectGroup.leftCenter(), physValRectDielectric.leftCenter()));

    m_pGraphObjLineWire2 = dynamic_cast<CGraphObjLine*>(pObjFactoryLine->createGraphObj(m_pDrawingScene));
    m_pGraphObjLineWire2->setName("WireP2");
    m_pDrawingScene->addGraphObj(m_pGraphObjLineWire2, this);
    m_pGraphObjLineWire2->setLine(CPhysValLine(physValRectGroup.rightCenter(), physValRectDielectric.rightCenter()));

    QString strGraphObjNameCnctPt1 = addConnectionPoint(ESelectionPointType::BoundingRectangle, ESelectionPoint::LeftCenter);
    m_pGraphObjCnctPt1 = getConnectionPoint(strGraphObjNameCnctPt1);
    m_pGraphObjCnctPt1->setName("P1");
    m_pGraphObjCnctPt1->setFixedSize(CPhysValSize(*m_pDrawingScene, QSizeF(1.0, 1.0), Units.Length.px));

    QString strGraphObjNameCnctPt2 = addConnectionPoint(ESelectionPointType::BoundingRectangle, ESelectionPoint::RightCenter);
    m_pGraphObjCnctPt2 = getConnectionPoint(strGraphObjNameCnctPt2);
    m_pGraphObjCnctPt2->setName("P2");
    m_pGraphObjCnctPt2->setFixedSize(CPhysValSize(*m_pDrawingScene, QSizeF(1.0, 1.0), Units.Length.px));
}

//------------------------------------------------------------------------------
CGraphObjCapacitor::~CGraphObjCapacitor()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjCtorsAndDtor,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ m_strName,
        /* strMethod    */ "dtor",
        /* strAddInfo   */ "" );

    m_bDtorInProgress = true;
    emit_aboutToBeDestroyed();
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjCapacitor::setCapacitance( double i_fCapacitance_F )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjItemChange, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Capacitance:" + QString::number(i_fCapacitance_F) + " F";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ m_strName,
        /* strMethod    */ "setCapacitance",
        /* strAddInfo   */ strMthInArgs);
    if (m_fCapacitance_F != i_fCapacitance_F) {
        m_fCapacitance_F = i_fCapacitance_F;
        //setDescription(QString::number(m_fCapacitance_F) + " F");
    }
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjCapacitor::showCapacitance( ESelectionPoint i_selPtPos )
//------------------------------------------------------------------------------
{
    //showDescriptionLabel(i_selPtPos);
}

//------------------------------------------------------------------------------
void CGraphObjCapacitor::hideCapacitance()
//------------------------------------------------------------------------------
{
    //hideDescriptionLabel();
}

//------------------------------------------------------------------------------
bool CGraphObjCapacitor::isCapacitanceVisible( ESelectionPoint i_selPtPos ) const
//------------------------------------------------------------------------------
{
    return false; //isDescriptionLabelVisible(i_selPtPos);
}

/*==============================================================================
public: // must overridables of base class CGraphObj
==============================================================================*/

//------------------------------------------------------------------------------
CGraphObj* CGraphObjCapacitor::clone()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjCtorsAndDtor,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ m_strName,
        /* strMethod    */ "clone",
        /* strAddInfo   */ "" );

    CGraphObjCapacitor* pGraphObj = nullptr;
    return pGraphObj;
}

/*==============================================================================
public: // overridables of base class CGraphObj
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjCapacitor::openFormatGraphObjsDialog()
//------------------------------------------------------------------------------
{
    CDlgFormatGraphObjs* pDlgFormatGraphObjs = new CDlgFormatGraphObjs(m_pDrawingScene,this);

    QIcon icon;
    QPixmap pxm(":/ZS/Draw/Electricity/Capacitor16x16.bmp");
    pxm.setMask(pxm.createHeuristicMask());
    icon.addPixmap(pxm);

    CWdgtFormatGraphObjsCapacitor* pWdgt = new CWdgtFormatGraphObjsCapacitor(m_pDrawingScene,this);
    pDlgFormatGraphObjs->addWidget( icon, "Capacitor", pWdgt );
    pDlgFormatGraphObjs->setCurrentWidget("Capacitor");
    pDlgFormatGraphObjs->exec();
    delete pDlgFormatGraphObjs;
    pDlgFormatGraphObjs = nullptr;
}

/*==============================================================================
public: // overridables of base class CGraphObj
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjCapacitor::onDrawSettingsChanged(const CDrawSettings& i_drawSettingsOld)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjItemChange, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "OldSettings {" + i_drawSettingsOld.toString() + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ m_strName,
        /* strMethod    */ "onDrawSettingsChanged",
        /* strAddInfo   */ strMthInArgs );

    //CDrawSettings drawSettingsLine = m_pLinCnct->drawSettings();

    //drawSettingsLine.setPenColor(m_drawSettings.penColor());
    //drawSettingsLine.setPenWidth(m_drawSettings.penWidth());
    //drawSettingsLine.setLineStyle(m_drawSettings.lineStyle());

    //m_pLinCnct->setDrawSettings(drawSettingsLine);

    //CDrawSettings drawSettingsDielectric = m_pRctDielectric->drawSettings();

    //drawSettingsDielectric.setPenColor(m_drawSettings.penColor());
    //drawSettingsDielectric.setPenWidth(m_drawSettings.penWidth());
    //drawSettingsDielectric.setLineStyle(m_drawSettings.lineStyle());
    //drawSettingsDielectric.setFillColor(m_drawSettings.fillColor());
    ////drawSettingsDielectric.setFillStyle(m_drawSettings.fillStyle()); keep SolidPattern

    //m_pRctDielectric->setDrawSettings(drawSettingsDielectric);

    //m_pLinPlate1->setDrawSettings(drawSettingsLine);
    //m_pLinPlate2->setDrawSettings(drawSettingsLine);

    //CDrawSettings drawSettingsCnctPt = m_pCnctPt1->drawSettings();

    //drawSettingsCnctPt.setPenColor(m_drawSettings.penColor());
    //drawSettingsCnctPt.setPenWidth(m_drawSettings.penWidth());
    //drawSettingsCnctPt.setLineStyle(m_drawSettings.lineStyle());
    //drawSettingsCnctPt.setFillColor(m_drawSettings.fillColor()); keep black
    //drawSettingsCnctPt.setFillStyle(m_drawSettings.fillStyle()); keep SolidPattern

    //m_pCnctPt1->setDrawSettings(drawSettingsCnctPt);
    //m_pCnctPt2->setDrawSettings(drawSettingsCnctPt);
}
