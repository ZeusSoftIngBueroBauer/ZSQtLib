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

#include "Electricity/ZSDrawGraphObjElectricitySwitch.h"
#include "Electricity/ZSDrawWdgtFormatGraphObjsElectricitySwitch.h"

#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLine.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjConnectionPoint.h"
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
class CGraphObjSwitch : public CGraphObjElectricity
*******************************************************************************/

/* EState
==============================================================================*/

static const SEnumEntry s_arEnumStrSwitchStates[CGraphObjSwitch::EStateCount] =
{
    SEnumEntry(CGraphObjSwitch::EStateOpened, "Opened"),
    SEnumEntry(CGraphObjSwitch::EStateClosed, "Closed")
};

//------------------------------------------------------------------------------
QString CGraphObjSwitch::state2Str( int i_state )
//------------------------------------------------------------------------------
{
    return SEnumEntry::enumerator2Str( s_arEnumStrSwitchStates, _ZSArrLen(s_arEnumStrSwitchStates), i_state );
}

//------------------------------------------------------------------------------
CGraphObjSwitch::EState CGraphObjSwitch::str2State( const QString& i_str )
//------------------------------------------------------------------------------
{
    CGraphObjSwitch::EState state = CGraphObjSwitch::EStateUndefined;
    int iVal = SEnumEntry::str2Enumerator( s_arEnumStrSwitchStates, _ZSArrLen(s_arEnumStrSwitchStates), i_str );
    if (iVal >= 0 && iVal < CGraphObjSwitch::EStateCount) {
        state = static_cast<CGraphObjSwitch::EState>(iVal);
    }
    return state;
}

/*==============================================================================
protected: // class members
==============================================================================*/

qint64 CGraphObjSwitch::s_iInstCount = 0;

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CGraphObjSwitch::CGraphObjSwitch(
    CDrawingScene* i_pDrawingScene,
    EState i_state,
    const QString& i_strObjName ) :
//------------------------------------------------------------------------------
    CGraphObjElectricity(
        /* pDrawingScene */ i_pDrawingScene,
        /* strType       */ TypeName(),
        /* strObjName    */ i_strObjName.isEmpty() ? NamePrefix() + QString::number(s_iInstCount) : i_strObjName),
    m_state(i_state)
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
               Closed                          Open
               LineSwitch                      LineSwitch
                                                       ===
                                                    ===
                                                ===
    CnctPt1 X============X CnctPt2   CnctPt1 X==          X CnctPt2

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

    CObjFactory* pObjFactoryLine =
        CObjFactory::findObjFactory(CObjFactory::c_strGroupNameStandardShapes, EGraphObjTypeLine);

    CPhysValPoint physValPointLineStart(physValRectGroup.leftCenter());
    CPhysValPoint physValPointLineEnd(
        m_state == EStateOpened ? physValRectGroup.topRight() : physValRectGroup.rightCenter());

    m_pGraphObjLineSwitch = dynamic_cast<CGraphObjLine*>(pObjFactoryLine->createGraphObj(m_pDrawingScene));
    m_pDrawingScene->addGraphObj(m_pGraphObjLineSwitch, this);
    m_pGraphObjLineSwitch->setLine(CPhysValLine(physValPointLineStart, physValPointLineEnd));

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
CGraphObjSwitch::~CGraphObjSwitch()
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
CIdxTreeEntry* CGraphObjSwitch::clone() const
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjCtorsAndDtor,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ m_strName,
        /* strMethod    */ "clone",
        /* strAddInfo   */ "" );

    CGraphObjSwitch* pGraphObj = nullptr;
    throw CException(__FILE__, __LINE__, EResultInvalidMethodCall);
    return pGraphObj;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjSwitch::setState( EState i_state )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjItemChange, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "State:" + state2Str(i_state);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ m_strName,
        /* strMethod    */ "setState",
        /* strAddInfo   */ strMthInArgs);

    if (m_state != i_state) {
        m_state = i_state;
        m_pGraphObjLineSwitch->setP2(m_state == EStateOpened ? getTopRight() : getRightCenter());
    }
}

//------------------------------------------------------------------------------
void CGraphObjSwitch::toggleState()
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjItemChange, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "StateCurr:" + state2Str(m_state);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ m_strName,
        /* strMethod    */ "toggleState",
        /* strAddInfo   */ strMthInArgs);

    setState(m_state == EStateOpened ? EStateClosed : EStateOpened);
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjSwitch::showState( ESelectionPoint i_selPtPos )
//------------------------------------------------------------------------------
{
    //showDescriptionLabel(i_selPtPos);
}

//------------------------------------------------------------------------------
void CGraphObjSwitch::hideState()
//------------------------------------------------------------------------------
{
    //hideDescriptionLabel();
}

//------------------------------------------------------------------------------
bool CGraphObjSwitch::isStateVisible( ESelectionPoint i_selPtPos ) const
//------------------------------------------------------------------------------
{
    return false; //isDescriptionLabelVisible(i_selPtPos);
}

/*==============================================================================
public: // overridables of base class CGraphObj
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjSwitch::openFormatGraphObjsDialog()
//------------------------------------------------------------------------------
{
    CDlgFormatGraphObjs* pDlgFormatGraphObjs = new CDlgFormatGraphObjs(m_pDrawingScene,this);

    QIcon icon;
    QPixmap pxm(":/ZS/Draw/Electricity/Switch16x16.bmp");
    pxm.setMask(pxm.createHeuristicMask());
    icon.addPixmap(pxm);

    CWdgtFormatGraphObjsSwitch* pWdgt = new CWdgtFormatGraphObjsSwitch(m_pDrawingScene,this);
    pDlgFormatGraphObjs->addWidget(icon, "Switch", pWdgt);
    pDlgFormatGraphObjs->setCurrentWidget("Switch");
    pDlgFormatGraphObjs->exec();
    delete pDlgFormatGraphObjs;
    pDlgFormatGraphObjs = nullptr;
}

/*==============================================================================
public: // overridables of base class CGraphObj
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjSwitch::onDrawSettingsChanged(const CDrawSettings& i_drawSettingsOld)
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

/*==============================================================================
protected: // overridables of base class CGraphObjGroup
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjSwitch::mousePressEvent( QGraphicsSceneMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    //CMethodTracer mthTracer(
    //    /* pAdminObj    */ m_pTrcAdminObjMouseClickEvents,
    //    /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
    //    /* strObjName   */ m_strName,
    //    /* strMethod    */ "mousePressEvent",
    //    /* strAddInfo   */ strAddTrcInfo );

    //CGraphObjGroup::mousePressEvent(i_pEv);

    //CEnumMode modeDrawing = m_pDrawingScene->getMode();
}

//------------------------------------------------------------------------------
void CGraphObjSwitch::mouseReleaseEvent( QGraphicsSceneMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    //CMethodTracer mthTracer(
    //    /* pAdminObj    */ m_pTrcAdminObjMouseClickEvents,
    //    /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
    //    /* strObjName   */ m_strName,
    //    /* strMethod    */ "mouseReleaseEvent",
    //    /* strAddInfo   */ strAddTrcInfo );

    //CGraphObjGroup::mouseReleaseEvent(i_pEv);

    //CEnumMode modeDrawing = m_pDrawingScene->getMode();

    //if( modeDrawing == EMode::View )
    //{
    //    toggleState();
    //}
}

//------------------------------------------------------------------------------
void CGraphObjSwitch::mouseDoubleClickEvent( QGraphicsSceneMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    //CMethodTracer mthTracer(
    //    /* pAdminObj    */ m_pTrcAdminObjMouseClickEvents,
    //    /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
    //    /* strObjName   */ m_strName,
    //    /* strMethod    */ "mouseDoubleClickEvent",
    //    /* strAddInfo   */ strAddTrcInfo );

    //// When double clicking an item, the item will first receive a mouse
    //// press event, followed by a release event (i.e., a click), then a
    //// double click event, and finally a release event.
    //// The default implementation of "mouseDoubleClickEvent" calls "mousePressEvent".

    //CGraphObjGroup::mouseDoubleClickEvent(i_pEv);
}

/*==============================================================================
protected: // overridables of base class CGraphObjGroup
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjSwitch::keyPressEvent( QKeyEvent* i_pEv )
//------------------------------------------------------------------------------
{
    //CMethodTracer mthTracer(
    //    /* pAdminObj    */ m_pTrcAdminObjKeyEvents,
    //    /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
    //    /* strObjName   */ m_strName,
    //    /* strMethod    */ "keyPressEvent",
    //    /* strAddInfo   */ strAddTrcInfo );

    //CGraphObjGroup::keyPressEvent(i_pEv);

    //CEnumMode modeDrawing = m_pDrawingScene->getMode();

    //if( modeDrawing == EMode::View )
    //{
    //}
}

//------------------------------------------------------------------------------
void CGraphObjSwitch::keyReleaseEvent( QKeyEvent* i_pEv )
//------------------------------------------------------------------------------
{
    //CMethodTracer mthTracer(
    //    /* pAdminObj    */ m_pTrcAdminObjKeyEvents,
    //    /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
    //    /* strObjName   */ m_strName,
    //    /* strMethod    */ "keyReleaseEvent",
    //    /* strAddInfo   */ strAddTrcInfo );

    //CGraphObjGroup::keyReleaseEvent(i_pEv);

    //CEnumMode modeDrawing = m_pDrawingScene->getMode();

    //if( modeDrawing == EMode::View )
    //{
    //}
}
