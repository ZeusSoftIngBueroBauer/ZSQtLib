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

#include "Electricity/ZSDrawGraphObjElectricityTransistor.h"
#include "Electricity/ZSDrawWdgtFormatGraphObjsElectricityTransistor.h"

#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjConnectionPoint.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjEllipse.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLine.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjPolygon.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjRect.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjsIdxTree.h"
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
class CGraphObjTransistor : public CGraphObjElectricity
*******************************************************************************/

/* EType
==============================================================================*/

static const SEnumEntry s_arEnumStrDopingTypes[CGraphObjTransistor::EDopingTypeCount] =
{
    SEnumEntry(CGraphObjTransistor::EDopingTypeNPN, "NPN"),
    SEnumEntry(CGraphObjTransistor::EDopingTypePNP, "PNP")
};

//------------------------------------------------------------------------------
QString CGraphObjTransistor::dopingType2Str( int i_type )
//------------------------------------------------------------------------------
{
    return SEnumEntry::enumerator2Str( s_arEnumStrDopingTypes, _ZSArrLen(s_arEnumStrDopingTypes), i_type );
}

//------------------------------------------------------------------------------
CGraphObjTransistor::EDopingType CGraphObjTransistor::str2DopingType( const QString& i_str )
//------------------------------------------------------------------------------
{
    CGraphObjTransistor::EDopingType type = CGraphObjTransistor::EDopingTypeUndefined;
    int iVal = SEnumEntry::str2Enumerator( s_arEnumStrDopingTypes, _ZSArrLen(s_arEnumStrDopingTypes), i_str );
    if (iVal >= 0 && iVal < CGraphObjTransistor::EDopingTypeCount) {
        type = static_cast<CGraphObjTransistor::EDopingType>(iVal);
    }
    return type;
}

/*==============================================================================
protected: // class members
==============================================================================*/

qint64 CGraphObjTransistor::s_iInstCount = 0;

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CGraphObjTransistor::CGraphObjTransistor(
    CDrawingScene* i_pDrawingScene,
    EDopingType    i_dopingType,
    const QString& i_strObjName ) :
//------------------------------------------------------------------------------
    CGraphObjElectricity(
        /* pDrawingScene */ i_pDrawingScene,
        /* strType       */ TypeName(),
        /* strObjName    */ i_strObjName.isEmpty() ? NamePrefix() + QString::number(s_iInstCount) : i_strObjName),
    m_dopingType(i_dopingType)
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

    /*
          NPN Transistor          PNP Transistor
              CnctPt2 C                CnctPt2 C
                      X                        X
                     /                        / 
                   /                        /   
        CnctPt1  /               CnctPt1  /     
        B X----|                 B X----|       
                 \  |                     \ ____
               ____\|                      |\   
                     \                     |  \ 
                      X                        X
              CnctPt3 E                CnctPt3 E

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

    // The group will be added to the drawing scene at position (0, 0) right after creating the group.
    // By adding child objects to the group the group will map the shape point coordinates of the child
    // to the group coordinates and will try to resize the group so that the newly added object fits into
    // the group. In order for the group to map the coordinates of the new child object, the group must
    // already have gotten its final size.
    setRect(physValRectGroup);

    m_pDrawingScene->addGraphObj(this);

    // Draw settings for group item
    m_drawSettings.setLineStyle(ELineStyle::NoLine);

    CDrawSettings drawSettingsBody(EGraphObjTypeRect);
    drawSettingsBody.setFillStyle(EFillStyle::SolidPattern);

    CDrawSettings drawSettingsLine(EGraphObjTypeLine);
    //drawSettingsLine.setAttributesAreUsed(false, EDrawAttributeLineRecordTypeMin, EDrawAttributeLineRecordTypeCount);
    //drawSettingsLine.setAttributesAreUsed(false, EDrawAttributeLineEndStyleMin, EDrawAttributeLineEndStyleCount);

    CDrawSettings drawSettingsLineBaseUp = drawSettingsLine;
    //for (int idxAttr = EDrawAttributeLineEndStyleMin; idxAttr <= EDrawAttributeLineEndStyleMax; idxAttr++) {
    //    drawSettingsLineBaseUp.setAttributeIsUsed(idxAttr,true);
    //}
    CDrawSettings drawSettingsLineBaseDown = drawSettingsLine;
    //for (int idxAttr = EDrawAttributeLineEndStyleMin; idxAttr <= EDrawAttributeLineEndStyleMax; idxAttr++) {
    //    drawSettingsLineBaseDown.setAttributeIsUsed(idxAttr,true);
    //}

    if (m_dopingType == EDopingTypePNP) {
        drawSettingsLineBaseUp.setLineEndStyle(ELinePoint::End,ELineEndStyle::ArrowHead);
        drawSettingsLineBaseUp.setArrowHeadBaseLineType(ELinePoint::End,EArrowHeadBaseLineType::Normal);
        drawSettingsLineBaseUp.setArrowHeadFillStyle(ELinePoint::End,EArrowHeadFillStyle::SolidPattern);
        drawSettingsLineBaseUp.setArrowHeadWidth(ELinePoint::End,EArrowHeadWidth::Thin);
        drawSettingsLineBaseUp.setArrowHeadLength(ELinePoint::End,EArrowHeadLength::Short);
    }
    else {
        drawSettingsLineBaseDown.setLineEndStyle(ELinePoint::End,ELineEndStyle::ArrowHead);
        drawSettingsLineBaseDown.setArrowHeadBaseLineType(ELinePoint::End,EArrowHeadBaseLineType::Normal);
        drawSettingsLineBaseDown.setArrowHeadFillStyle(ELinePoint::End,EArrowHeadFillStyle::SolidPattern);
        drawSettingsLineBaseDown.setArrowHeadWidth(ELinePoint::End,EArrowHeadWidth::Thin);
        drawSettingsLineBaseDown.setArrowHeadLength(ELinePoint::End,EArrowHeadLength::Short);
    }

    CObjFactory* pObjFactoryEllipse =
        CObjFactory::findObjFactory(CObjFactory::c_strGroupNameStandardShapes, EGraphObjTypeEllipse);
    CObjFactory* pObjFactoryLine =
        CObjFactory::findObjFactory(CObjFactory::c_strGroupNameStandardShapes, EGraphObjTypeLine);

    double fBodyDiameter = physValRectGroup.width().getVal() - physValRectGroup.width().getVal()/4.0;
    CPhysValRect physValRectBody = physValRectGroup;
    physValRectBody.setWidth(fBodyDiameter);
    physValRectBody.setHeight(fBodyDiameter);
    physValRectBody.setCenter(physValRectGroup.center());

    m_pGraphObjEllipseBody = dynamic_cast<CGraphObjEllipse*>(pObjFactoryEllipse->createGraphObj(m_pDrawingScene));
    m_pGraphObjEllipseBody->setName("Body");
    m_pDrawingScene->addGraphObj(m_pGraphObjEllipseBody, this);
    m_pGraphObjEllipseBody->setDrawSettings(drawSettingsBody);
    m_pGraphObjEllipseBody->setRect(physValRectBody);

    CPhysValLine physValLineBase(physValRectGroup.leftCenter(), physValRectGroup.center());
    m_pGraphObjLineBase = dynamic_cast<CGraphObjLine*>(pObjFactoryLine->createGraphObj(m_pDrawingScene));
    m_pGraphObjLineBase->setName("BaseLine");
    m_pDrawingScene->addGraphObj(m_pGraphObjLineBase, this);
    m_pGraphObjLineBase->setLine(physValLineBase);

    CPhysValLine physValLineBaseUp(physValRectGroup.center(), physValRectGroup.topRight());
    m_pGraphObjLineBaseUp = dynamic_cast<CGraphObjLine*>(pObjFactoryLine->createGraphObj(m_pDrawingScene));
    m_pGraphObjLineBaseUp->setName("BaseLineUp");
    m_pDrawingScene->addGraphObj(m_pGraphObjLineBaseUp, this);
    m_pGraphObjLineBaseUp->setLine(physValLineBaseUp);

    CPhysValLine physValLineBaseDown(physValRectGroup.center(), physValRectGroup.bottomRight());
    m_pGraphObjLineBaseDown = dynamic_cast<CGraphObjLine*>(pObjFactoryLine->createGraphObj(m_pDrawingScene));
    m_pGraphObjLineBaseDown->setName("BaseLineDown");
    m_pDrawingScene->addGraphObj(m_pGraphObjLineBaseDown, this);
    m_pGraphObjLineBaseDown->setLine(physValLineBaseDown);

    QString strGraphObjNameCnctPt1 = addConnectionPoint(ESelectionPointType::BoundingRectangle, ESelectionPoint::LeftCenter);
    m_pGraphObjCnctPt1 = getConnectionPoint(strGraphObjNameCnctPt1);
    m_pGraphObjCnctPt1->setName("P1");
    m_pGraphObjCnctPt1->setFixedSize(CPhysValSize(*m_pDrawingScene, QSizeF(1.0, 1.0), Units.Length.px));

    QString strGraphObjNameCnctPt2 = addConnectionPoint(ESelectionPointType::BoundingRectangle, ESelectionPoint::TopRight);
    m_pGraphObjCnctPt2 = getConnectionPoint(strGraphObjNameCnctPt2);
    m_pGraphObjCnctPt2->setName("P2");
    m_pGraphObjCnctPt2->setFixedSize(CPhysValSize(*m_pDrawingScene, QSizeF(1.0, 1.0), Units.Length.px));

    QString strGraphObjNameCnctPt3 = addConnectionPoint(ESelectionPointType::BoundingRectangle, ESelectionPoint::BottomRight);
    m_pGraphObjCnctPt3 = getConnectionPoint(strGraphObjNameCnctPt3);
    m_pGraphObjCnctPt3->setName("P3");
    m_pGraphObjCnctPt3->setFixedSize(CPhysValSize(*m_pDrawingScene, QSizeF(1.0, 1.0), Units.Length.px));

    m_dopingType = EDopingTypeUndefined;
    setDopingType(i_dopingType);
}

//------------------------------------------------------------------------------
CGraphObjTransistor::~CGraphObjTransistor()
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
public: // must overridables of base class CIdxTreeEntry
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTreeEntry* CGraphObjTransistor::clone() const
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjCtorsAndDtor,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ m_strName,
        /* strMethod    */ "clone",
        /* strAddInfo   */ "" );

    CGraphObjTransistor* pGraphObj = nullptr;
    throw CException(__FILE__, __LINE__, EResultInvalidMethodCall);
    return pGraphObj;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjTransistor::setDopingType(EDopingType i_type)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjItemChange, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Type:" + dopingType2Str(i_type);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ m_strName,
        /* strMethod    */ "setDopingType",
        /* strAddInfo   */ strMthInArgs);

    if (m_dopingType != i_type) {
        m_dopingType = i_type;
        CDrawSettings drawSettingsLineBaseUp = m_pGraphObjLineBaseUp->drawSettings();
        CDrawSettings drawSettingsLineBaseDown = m_pGraphObjLineBaseDown->drawSettings();
        if (m_dopingType == EDopingTypeNPN) {
            drawSettingsLineBaseUp.setLineEndStyle(ELinePoint::End,ELineEndStyle::Normal);
            drawSettingsLineBaseDown.setLineEndStyle(ELinePoint::End,ELineEndStyle::ArrowHead);
            drawSettingsLineBaseDown.setArrowHeadBaseLineType(ELinePoint::End,EArrowHeadBaseLineType::Normal);
            drawSettingsLineBaseDown.setArrowHeadFillStyle(ELinePoint::End,EArrowHeadFillStyle::SolidPattern);
            drawSettingsLineBaseDown.setArrowHeadWidth(ELinePoint::End,EArrowHeadWidth::Thin);
            drawSettingsLineBaseDown.setArrowHeadLength(ELinePoint::End,EArrowHeadLength::Short);
        }
        else {
            drawSettingsLineBaseUp.setLineEndStyle(ELinePoint::End,ELineEndStyle::ArrowHead);
            drawSettingsLineBaseUp.setArrowHeadBaseLineType(ELinePoint::End,EArrowHeadBaseLineType::Normal);
            drawSettingsLineBaseUp.setArrowHeadFillStyle(ELinePoint::End,EArrowHeadFillStyle::SolidPattern);
            drawSettingsLineBaseUp.setArrowHeadWidth(ELinePoint::End,EArrowHeadWidth::Thin);
            drawSettingsLineBaseUp.setArrowHeadLength(ELinePoint::End,EArrowHeadLength::Short);
            drawSettingsLineBaseDown.setLineEndStyle(ELinePoint::End,ELineEndStyle::Normal);
        }
        m_pGraphObjLineBaseUp->setDrawSettings(drawSettingsLineBaseUp);
        m_pGraphObjLineBaseDown->setDrawSettings(drawSettingsLineBaseDown);
    }
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjTransistor::showDopingType( ESelectionPoint i_selPtPos )
//------------------------------------------------------------------------------
{
    //showDescriptionLabel(i_selPtPos);
}

//------------------------------------------------------------------------------
void CGraphObjTransistor::hideDopingType()
//------------------------------------------------------------------------------
{
    //hideDescriptionLabel();
}

//------------------------------------------------------------------------------
bool CGraphObjTransistor::isDopingTypeVisible( ESelectionPoint i_selPtPos ) const
//------------------------------------------------------------------------------
{
    return false; //isDescriptionLabelVisible(i_selPtPos);
}

/*==============================================================================
public: // overridables of base class CGraphObj
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjTransistor::openFormatGraphObjsDialog()
//------------------------------------------------------------------------------
{
    CDlgFormatGraphObjs* pDlgFormatGraphObjs = new CDlgFormatGraphObjs(m_pDrawingScene,this);

    QIcon icon;
    QPixmap pxm(":/ZS/Draw/Electricity/Transistor16x16.bmp");
    pxm.setMask(pxm.createHeuristicMask());
    icon.addPixmap(pxm);

    CWdgtFormatGraphObjsTransistor* pWdgt = new CWdgtFormatGraphObjsTransistor(m_pDrawingScene,this);
    pDlgFormatGraphObjs->addWidget(icon, "Transistor", pWdgt);
    pDlgFormatGraphObjs->setCurrentWidget("Transistor");
    pDlgFormatGraphObjs->exec();
    delete pDlgFormatGraphObjs;
    pDlgFormatGraphObjs = nullptr;
}

/*==============================================================================
public: // overridables of base class CGraphObj
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjTransistor::onDrawSettingsChanged(const CDrawSettings& i_drawSettingsOld)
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
}
