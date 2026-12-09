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

#include "QtWidgets/ZSDrawGraphObjWdgt.h"
#include "QtWidgets/ZSDrawObjFactoryWdgt.h"

#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjSelectionPoint.h"
#include "ZSDraw/Common/ZSDrawAux.h"
#include "ZSDraw/Widgets/GraphObjFormat/ZSDrawDlgFormatGraphObjs.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysErrCode.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysIdxTree.h"
#include "ZSSys/ZSSysMath.h"
#include "ZSSys/ZSSysTrcMethod.h"

#include <QtGui/QBitmap>
#include <QtGui/QPainter>
#include <QtWidgets/QGraphicsSceneEvent>
#include <QtWidgets/QStyleOption>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::PhysVal;
using namespace ZS::Draw;
using namespace ZS::Draw::Plugins::QtWidgets;


/*******************************************************************************
class CGraphObjWdgt : public CGraphObj, public QGraphicsProxyWidget
*******************************************************************************/

/*==============================================================================
protected: // ctor
==============================================================================*/

//------------------------------------------------------------------------------
CGraphObjWdgt::CGraphObjWdgt(
    CDrawingScene* i_pDrawingScene,
    const QString& i_strType,
    const QString& i_strObjName) :
//------------------------------------------------------------------------------
    CGraphObj(
        /* pDrawingScene       */ i_pDrawingScene,
        /* strFactoryGroupName */ CObjFactoryWdgt::GroupName(),
        /* type                */ EGraphObjTypeUserDefined,
        /* strType             */ i_strType,
        /* strObjName          */ i_strObjName),
    QGraphicsProxyWidget()
{
}

/*==============================================================================
public: // dtor
==============================================================================*/

//------------------------------------------------------------------------------
CGraphObjWdgt::~CGraphObjWdgt()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjCtorsAndDtor,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "CGraphObjElectricity::dtor",
        /* strAddInfo   */ "" );

    m_bDtorInProgress = true;
    emit_aboutToBeDestroyed();
}

/*==============================================================================
public: // must overridables of base class CGraphObj
==============================================================================*/

////------------------------------------------------------------------------------
//void CGraphObjWdgt::setWidth( const CPhysVal& i_physValWidth )
////------------------------------------------------------------------------------
//{
//    setSize( i_physValWidth, getHeight(i_physValWidth.unit()) );
//}

////------------------------------------------------------------------------------
//void CGraphObjWdgt::setHeight( const CPhysVal& i_physValHeight )
////------------------------------------------------------------------------------
//{
//    setSize( getWidth(i_physValHeight.unit()), i_physValHeight );
//}

////------------------------------------------------------------------------------
//void CGraphObjWdgt::setSize( const CPhysVal& i_physValWidth, const CPhysVal& i_physValHeight )
////------------------------------------------------------------------------------
//{
//#ifdef ZSDRAW_GRAPHOBJ_USE_OBSOLETE_INSTANCE_MEMBERS
//    double fWidth  = i_fWidth;
//    double fHeight = i_fHeight;
//
//    if( hasFixedWidth() && fWidth != getFixedWidth() )
//    {
//        fWidth = getFixedWidth();
//    }
//    else
//    {
//        if( hasMinimumWidth() && fWidth > getMinimumWidth() )
//        {
//            fWidth = getMinimumWidth();
//        }
//        if( hasMaximumWidth() && fWidth > getMaximumWidth() )
//        {
//            fWidth = getMaximumWidth();
//        }
//    }
//
//    if( hasFixedHeight() && fHeight != getFixedHeight() )
//    {
//        fHeight = getFixedHeight();
//    }
//    else
//    {
//        if( hasMinimumHeight() && fHeight > getMinimumHeight() )
//        {
//            fHeight = getMinimumHeight();
//        }
//        if( hasMaximumHeight() && fHeight > getMaximumHeight() )
//        {
//            fHeight = getMaximumHeight();
//        }
//    }
//
//    if( fWidth != m_rctCurr.width() || fHeight != m_rctCurr.height() )
//    {
//        m_rctCurr.setWidth(fWidth);
//        m_rctCurr.setHeight(fHeight);
//
//        m_ptRotOriginCurr = m_rctCurr.center();
//
//        setGeometry(m_rctCurr);
//
//        //updateSelectionPointsOfBoundingRect(m_rctCurr);
//    }
//#endif
//} // setSize

////------------------------------------------------------------------------------
//void CGraphObjWdgt::setSize( const CPhysValSize& i_physValSize )
////------------------------------------------------------------------------------
//{
//    setSize( i_physValSize.width(), i_physValSize.height() );
//}

//------------------------------------------------------------------------------
/*! @brief Reimplements the virtual method of base class CGraphObj.
*/
QRectF CGraphObjWdgt::getBoundingRect() const
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjBoundingRect,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "getBoundingRect",
        /* strAddInfo   */ "");
    QRectF rctBounding = getBoundingRectInternal();
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        const QGraphicsItem* pGraphicsItemThis = dynamic_cast<const QGraphicsItem*>(this);
        QRectF rctBoundingSceneCoors = pGraphicsItemThis->mapToScene(rctBounding).boundingRect();
        mthTracer.setMethodReturn("Item {" + qRect2Str(rctBounding) + "}, Scene {" + qRect2Str(rctBoundingSceneCoors) + "}");
    }
    return rctBounding;
}

/*==============================================================================
public: // overridables of base class QGraphicsProxyWidget
==============================================================================*/

//------------------------------------------------------------------------------
QRectF CGraphObjWdgt::boundingRect() const
//------------------------------------------------------------------------------
{
    return boundingRectInternal();
}

//------------------------------------------------------------------------------
void CGraphObjWdgt::paint(
    QPainter* i_pPainter,
    const QStyleOptionGraphicsItem* i_pStyleOption,
    QWidget* i_pWdgt )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjPaint, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ZValue: " + QString::number(zValue());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjPaint,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "paint",
        /* strAddInfo   */ strMthInArgs);
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceDrawSettings(mthTracer, EMethodDir::Enter);
        traceGraphObjStates(mthTracer, EMethodDir::Enter);
        if (mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed)) {
            tracePositionInfo(mthTracer, EMethodDir::Enter);
        }
    }

    QGraphicsProxyWidget::paint(i_pPainter,i_pStyleOption,i_pWdgt);

    i_pPainter->save();

    QPen pn;
    QBrush brush;
    QRectF rctBounding = getBoundingRect();
    if ((m_pDrawingScene->getMode() == EMode::Edit) && (m_bIsHighlighted || isSelected())) {
        if (isSelected()) {
            pn.setColor(s_selectionColor);
            pn.setWidth(3 + m_drawSettings.penWidth());
        }
        else {
            pn.setColor(s_highlightColor);
            pn.setWidth(3 + m_drawSettings.penWidth());
        }
        pn.setStyle(Qt::SolidLine);
        QPainterPath outline;
        outline.moveTo(rctBounding.topLeft());
        outline.lineTo(rctBounding.topRight());
        outline.lineTo(rctBounding.bottomRight());
        outline.lineTo(rctBounding.bottomLeft());
        outline.lineTo(rctBounding.topLeft());
        i_pPainter->strokePath(outline, pn);
    }
    i_pPainter->restore();
}

/*==============================================================================
protected: // must overridables of base class CGraphObj
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjWdgt::showSelectionPoints(TSelectionPointTypes i_selPts)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjItemChange, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "{" + selectionPointTypes2Str(i_selPts) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "showSelectionPoints",
        /* strAddInfo   */ strMthInArgs);

    if (parentItem() == nullptr) {
        QRectF rct = QGraphicsProxyWidget::boundingRect();
        showSelectionPointsOfBoundingRect(getBoundingRect());
    }
}

/*==============================================================================
public: // overridables
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjWdgt::updateTransformedCoorsOnItemPositionChanged()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "CGraphObj::updateTransformedCoorsOnItemPositionChanged",
        /* strAddInfo   */ "");
    traceThisPositionInfo(mthTracer, EMethodDir::Enter);

    traceThisPositionInfo(mthTracer, EMethodDir::Leave);
}

/*==============================================================================
protected: // overridables of base class QGraphicsItem
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjWdgt::hoverEnterEvent( QGraphicsSceneHoverEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjHoverEnterLeaveEvents, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Ev {" + qGraphicsSceneHoverEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjHoverEnterLeaveEvents,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "hoverEnterEvent",
        /* strAddInfo   */ strMthInArgs);

    // Ignore hover events if any object should be or is currently being created.
    if (m_pDrawingScene->getCurrentDrawingTool() == nullptr) {
        QGraphicsItem_setCursor(Qt::SizeAllCursor);
    }
    else {
        QGraphicsProxyWidget::hoverEnterEvent(i_pEv);
    }

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

//------------------------------------------------------------------------------
void CGraphObjWdgt::hoverMoveEvent( QGraphicsSceneHoverEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjHoverMoveEvents, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Ev {" + qGraphicsSceneHoverEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjHoverMoveEvents,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "hoverMoveEvent",
        /* strAddInfo   */ strMthInArgs);

    // Ignore hover events if any object should be or is currently being created.
    if (m_pDrawingScene->getCurrentDrawingTool() == nullptr) {
        QGraphicsItem_setCursor(Qt::SizeAllCursor);
    }
    else {
        QGraphicsProxyWidget::hoverMoveEvent(i_pEv);
    }

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

//------------------------------------------------------------------------------
void CGraphObjWdgt::hoverLeaveEvent( QGraphicsSceneHoverEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjHoverEnterLeaveEvents, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Ev {" + qGraphicsSceneHoverEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjHoverEnterLeaveEvents,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "hoverLeaveEvent",
        /* strAddInfo   */ strMthInArgs);

    //QGraphicsItem_unsetCursor();
    QGraphicsProxyWidget::hoverLeaveEvent(i_pEv);
}

/*==============================================================================
protected: // overridables of base class QGraphicsItem
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjWdgt::mousePressEvent( QGraphicsSceneMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjMouseClickEvents, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Ev {" + qGraphicsSceneMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjMouseClickEvents,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "mousePressEvent",
        /* strAddInfo   */ strMthInArgs);
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphicsItemStates(mthTracer, EMethodDir::Enter);
        traceGraphObjStates(mthTracer, EMethodDir::Enter);
    }
//    CEnumMode     modeDrawing     = m_pDrawingScene->getMode();
//    CEnumEditTool editToolDrawing = m_pDrawingScene->getEditTool();
//
//    if( modeDrawing == EMode::Edit )
//    {
//        if( m_editMode == EEditMode::Creating )
//        {
//            // Widgets are created by drop events.
//
//        } // if( m_editMode == EEditMode::Creating )
//
//        else if( m_editMode == EEditMode::None )
//        {
//            if( editToolDrawing == EEditTool::Select )
//            {
//                QGraphicsItem::mousePressEvent(i_pEv); // this will select the item (creating selection points)
//
//                //QPointF ptMousePos = i_pEv->pos();
//
//                CGraphObjSelectionPoint* pGraphObjSelPt;
//                CEnumSelectionPoint      selPt;
//
//                SGraphObjHitInfo hitInfo;
//
//                //bool bIsHit = isHit( ptMousePos, &hitInfo );
//
//                m_editMode = hitInfo.m_editMode;
//                m_editResizeMode = hitInfo.m_editResizeMode;
//
//#ifdef ZSDRAW_GRAPHOBJ_USE_OBSOLETE_INSTANCE_MEMBERS
//                m_ptRotOriginCurr = rect().center();
//#endif
//                for( selPt = 0; selPt < CEnumSelectionPoint::count(); selPt++ )
//                {
//                    pGraphObjSelPt = m_arpSelPtsBoundingRect[selPt.enumeratorAsInt()];
//
//                    if( pGraphObjSelPt != nullptr )
//                    {
//                        if( m_selPtSelectedBoundingRect == selPt )
//                        {
//                            pGraphObjSelPt->setSelected(true);
//                        }
//                        else
//                        {
//                            pGraphObjSelPt->setSelected(false);
//                        }
//                    }
//                }
//
//                m_pDrawingScene->setMode( EMode::Undefined, EEditTool::Undefined, m_editMode, m_editResizeMode, false );
//
//                //updateEditInfo();
//                //updateToolTip();
//            }
//        }
//    }
//
//    else // if( modeDrawing == EMode::View )
    {
        QGraphicsProxyWidget::mousePressEvent(i_pEv);
    }

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphicsItemStates(mthTracer, EMethodDir::Leave);
        traceGraphObjStates(mthTracer, EMethodDir::Leave);
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

//------------------------------------------------------------------------------
void CGraphObjWdgt::mouseMoveEvent( QGraphicsSceneMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjMouseMoveEvents, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Ev {" + qGraphicsSceneMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjMouseMoveEvents,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "mouseMoveEvent",
        /* strAddInfo   */ strMthInArgs);
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphicsItemStates(mthTracer, EMethodDir::Enter);
        traceGraphObjStates(mthTracer, EMethodDir::Enter);
    }

//    if( m_pDrawingScene->getMode() == EMode::Edit )
//    {
//        if( m_editMode == EEditMode::Creating )
//        {
//            // Widgets are created by drop events.
//        }
//        else if( m_editMode == EEditMode::Move )
//        {
//            QGraphicsItem::mouseMoveEvent(i_pEv);
//        }
//        else if( m_editMode == EEditMode::Resize )
//        {
//#ifdef ZSDRAW_GRAPHOBJ_USE_OBSOLETE_INSTANCE_MEMBERS
//            QRectF  rctItemOld = geometry();
//            QRectF  rctItemNew = rctItemOld;
//            QPointF ptPosOld = pos(); // relative to the parent (which might be the drawing scene)
//            QPointF ptPosNew = ptPosOld;
//            QPointF ptRotOriginOld = m_ptRotOriginCurr;
//            QPointF ptRotOriginNew = ptRotOriginOld;
//            QPointF ptMouseItemPos = i_pEv->pos();
//            double  fdx = 0.0;
//            double  fdy = 0.0;
//
//            rctItemNew = resizeRect( rctItemOld, m_selPtSelectedBoundingRect.enumerator(), ptMouseItemPos, &m_selPtSelectedBoundingRect );
//
//            if( rctItemNew.left() != 0.0 )
//            {
//                fdx = rctItemNew.left();
//                rctItemNew.translate(-fdx,0.0);
//                ptPosNew.setX( ptPosOld.x() + fdx );
//                ptRotOriginNew.setX( ptRotOriginOld.x() - fdx );
//            }
//
//            if( rctItemNew.top() != 0.0 )
//            {
//                fdy = rctItemNew.top();
//                rctItemNew.translate(0.0,-fdy);
//                ptPosNew.setY( ptPosOld.y() + fdy );
//                ptRotOriginNew.setY( ptRotOriginOld.y() - fdy );
//            }
//
//            setGeometry(rctItemNew); // does not lead to "itemChange" call even if flag ItemSendsGeometryChanges is set.
//
//            setPos(ptPosNew);    // does not lead to "itemChange" call even if flag ItemSendsGeometryChanges is set.
//
//            m_ptRotOriginCurr = ptRotOriginNew;
//
//            CGraphObjSelectionPoint* pGraphObjSelPt;
//            QPointF                  ptSel;
//            CEnumSelectionPoint      selPt;
//
//            for( selPt = 0; selPt < CEnumSelectionPoint::count(); selPt++ )
//            {
//                pGraphObjSelPt = m_arpSelPtsBoundingRect[selPt.enumeratorAsInt()];
//
//                if( pGraphObjSelPt != nullptr )
//                {
//                    ptSel = ZS::Draw::getSelectionPointCoors(rctItemNew,selPt.enumerator());
//                    ptSel = mapToScene(ptSel);
//                    pGraphObjSelPt->setPos(ptSel);
//                }
//            }
//
//            //updateEditInfo();
//            //updateToolTip();
//#endif
//        } // if( m_editMode == EEditMode::Resize )
//
//        else if( m_editMode == EEditMode::Rotate )
//        {
//            // Rotating a widget is not supported.
//        }
//    }
//
//    else // if( m_pDrawingScene->getMode() == EMode::View )
    {
        QGraphicsProxyWidget::mouseMoveEvent(i_pEv);
    }

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphicsItemStates(mthTracer, EMethodDir::Leave);
        traceGraphObjStates(mthTracer, EMethodDir::Leave);
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

//------------------------------------------------------------------------------
void CGraphObjWdgt::mouseReleaseEvent( QGraphicsSceneMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjMouseClickEvents, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Ev {" + qGraphicsSceneMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjMouseClickEvents,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "mouseReleaseEvent",
        /* strAddInfo   */ strMthInArgs);
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphicsItemStates(mthTracer, EMethodDir::Enter);
        traceGraphObjStates(mthTracer, EMethodDir::Enter);
    }

    //if( m_pDrawingScene->getMode() == EMode::Edit )
    //{
    //    //EEditMode editModePrev = m_editMode;

    //    m_editMode = EEditMode::None;
    //    m_editResizeMode = EEditResizeMode::None;

    //    // The mouse release event would select the object.
    //    // This is not wanted if the selection tool is not active.
    //    bool bIsSelectable = flags() & QGraphicsItem::ItemIsSelectable;
    //    bool bIsSelectableReset = false;

    //    if( bIsSelectable && m_pDrawingScene->getEditTool() != EEditTool::Select )
    //    {
    //        setFlag(QGraphicsItem::ItemIsSelectable,false);
    //        bIsSelectableReset = true;
    //    }

    //    QGraphicsItem::mouseReleaseEvent(i_pEv);

    //    if( bIsSelectableReset )
    //    {
    //        setFlag(QGraphicsItem::ItemIsSelectable,bIsSelectable);
    //    }

    //    //updateEditInfo();
    //    //updateToolTip();
    //}
    //else // if( m_pDrawingScene->getMode() == EMode::View )
    {
        QGraphicsProxyWidget::mouseReleaseEvent(i_pEv);
    }

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphicsItemStates(mthTracer, EMethodDir::Leave);
        traceGraphObjStates(mthTracer, EMethodDir::Leave);
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

//------------------------------------------------------------------------------
void CGraphObjWdgt::mouseDoubleClickEvent( QGraphicsSceneMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjMouseClickEvents, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Ev {" + qGraphicsSceneMouseEvent2Str(i_pEv) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjMouseClickEvents,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "mouseDoubleClickEvent",
        /* strAddInfo   */ strMthInArgs);
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphicsItemStates(mthTracer, EMethodDir::Enter);
        traceGraphObjStates(mthTracer, EMethodDir::Enter);
    }

    // When doubleclicking an item, the item will first receive a mouse
    // press event, followed by a release event (i.e., a click), then a
    // doubleclick event, and finally a release event.
    // The default implementation of "mouseDoubleClickEvent" calls "mousePressEvent".

    //CEnumMode modeDrawing = m_pDrawingScene->getMode();

    //if( modeDrawing == EMode::Edit )
    //{
    //    if( isSelected() )
    //    {
    //        openFormatGraphObjsDialog();
    //    }
    //}
    //else // if( modeDrawing == EMode::View )
    {
        QGraphicsProxyWidget::mouseDoubleClickEvent(i_pEv);
    }

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphicsItemStates(mthTracer, EMethodDir::Leave);
        traceGraphObjStates(mthTracer, EMethodDir::Leave);
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

/*==============================================================================
protected: // overridables of base class QGraphicsItem
==============================================================================*/

//------------------------------------------------------------------------------
QVariant CGraphObjWdgt::itemChange( GraphicsItemChange i_change, const QVariant& i_value )
//------------------------------------------------------------------------------
{
    if (m_bDtorInProgress) {
        return i_value;
    }
    if (m_iItemChangeBlockedCounter > 0) {
        return i_value;
    }

    CTrcAdminObj* pTrcAdminObj = selectTraceAdminObj(i_change);
    QString strMthInArgs;
    if (areMethodCallsActive(pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = qGraphicsItemChange2Str(i_change, i_value);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "itemChange",
        /* strAddInfo   */ strMthInArgs);
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphicsItemStates(mthTracer, EMethodDir::Enter, "Common");
        traceGraphObjStates(mthTracer, EMethodDir::Enter);
    }

    CGraphObj* pGraphObjThis = dynamic_cast<CGraphObj*>(this);
    QGraphicsItem* pGraphicsItemThis = dynamic_cast<QGraphicsItem*>(this);

    QVariant valChanged = i_value;

    bool bGeometryChanged = false;
    bool bSelectedChanged = false;
    bool bZValueChanged = false;
    bool bTreeEntryChanged = false;
    bool bTracePositionInfo = false;

    if (i_change == ItemSceneHasChanged) {
        // The item may have been removed from the scene.
        if (scene() != nullptr) {
            if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
                bTracePositionInfo = true;
                tracePositionInfo(mthTracer, EMethodDir::Enter);
            }
            bGeometryChanged = true;
            bTreeEntryChanged = true;
        }
    }
    else if (i_change == ItemParentHasChanged) {
        if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            bTracePositionInfo = true;
            tracePositionInfo(mthTracer, EMethodDir::Enter);
        }
        if (m_iItemChangeUpdatePhysValCoorsBlockedCounter == 0) {
        }
        bTreeEntryChanged = true;
    }
    else if (i_change == ItemPositionChange) {
        if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            QString strRuntimeInfo = "Current Pos {" + qPoint2Str(pGraphicsItemThis->pos()) + "}" +
                ", ScenePos {" + qPoint2Str(pGraphicsItemThis->scenePos()) + "}";
            mthTracer.trace(strRuntimeInfo, ELogDetailLevel::None, ELogDetailLevel::None);
        }
    }
    else if (i_change == ItemPositionHasChanged) {
        if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            bTracePositionInfo = true;
            tracePositionInfo(mthTracer, EMethodDir::Enter);
        }
        if (m_iItemChangeUpdatePhysValCoorsBlockedCounter == 0) {
            // Update the object shape point in parent coordinates kept in the unit of the drawing scene.
            // For groups the original coordinates are only updated when adding the group to
            // or removing the group from another group.
            updateTransformedCoorsOnItemPositionChanged();
            bGeometryChanged = true;
        }
        bTreeEntryChanged = true;
    }
    else if ((i_change == ItemRotationChange) || (i_change == ItemTransformChange)) {
        if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            QString strRuntimeInfo = "Current Transform {Scale: " + QString::number(pGraphicsItemThis->scale()) +
                ", Rotation: " + QString::number(pGraphicsItemThis->rotation()) + QString(Math::c_chSymbolDegree) +
                ", Origin {" + qPoint2Str(pGraphicsItemThis->transformOriginPoint()) + "}" +
                ", Matrix {" + qTransformation2StrList(pGraphicsItemThis->transform()).join(", ") + "}}";
            mthTracer.trace(strRuntimeInfo, ELogDetailLevel::None, ELogDetailLevel::None);
        }
    }
    else if ((i_change == ItemRotationHasChanged) || (i_change == ItemTransformHasChanged)) {
        if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
            bTracePositionInfo = true;
            tracePositionInfo(mthTracer, EMethodDir::Enter);
        }
        bGeometryChanged = true;
        bTreeEntryChanged = true;
    }
    else if (i_change == ItemSelectedHasChanged) {
        QGraphicsItem_prepareGeometryChange();
        if (m_pDrawingScene->getMode() == EMode::Edit && isSelected()) {
            bringToFrontByIncreasingZValue();
            if (m_editMode == EEditMode::CreatingByMouseEvents || m_editMode == EEditMode::ModifyingPolygonPoints) {
                showSelectionPoints(c_uSelectionPointsPolygonPoints);
                hideSelectionPoints(c_uSelectionPointsBoundingRectAll);
            }
            else if (m_editMode == EEditMode::ModifyingBoundingRect) {
                hideSelectionPoints(c_uSelectionPointsPolygonPoints);
                showSelectionPoints(c_uSelectionPointsBoundingRectAll);
            }
            else /*if (m_editMode == EEditMode::None)*/ {
                hideSelectionPoints();
            }
            // Not necessary as item has been brought to front and "showSelectionPoints"
            // sets zValue of selection points above item.
            //bringSelectionPointsToFront();
        }
        else {
            setEditMode(EEditMode::None);
            hideSelectionPoints();
            resetStackingOrderZValueToOriginalValue(); // restore ZValue as before selecting the object
        }
        bSelectedChanged = true;
        bTreeEntryChanged = true;
    }
    else if (i_change == ItemZValueHasChanged) {
        bZValueChanged = true;
        bTreeEntryChanged = true;
    }

    if (bZValueChanged) {
        emit_zValueChanged(zValue());
    }
    if (bTreeEntryChanged && m_pTree != nullptr) {
        m_pTree->onTreeEntryChanged(this);
    }

    valChanged = QGraphicsItem::itemChange(i_change,i_value);

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphicsItemStates(mthTracer, EMethodDir::Leave, "Common");
        traceGraphObjStates(mthTracer, EMethodDir::Leave);
        if (bTracePositionInfo) {
            tracePositionInfo(mthTracer, EMethodDir::Leave);
        }
    }

    if (bGeometryChanged) {
        emit_geometryOnSceneChanged();
    }
    if (bSelectedChanged) {
        emit_selectedChanged(isSelected());
    }
    if (bZValueChanged) {
        emit_zValueChanged(zValue());
    }
    if (bTreeEntryChanged && m_pTree != nullptr) {
        m_pTree->onTreeEntryChanged(this);
    }

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        QString strMthRet = qGraphicsItemChange2Str(i_change, valChanged, false);
        mthTracer.setMethodReturn(strMthRet);
    }
    return valChanged;
}

/*==============================================================================
protected: // must overridables of base class CGraphObj (method tracing)
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Internal method reimplementing the prepareGeometryChange method of
           graphics item to trace the method call.

    As the prepareGeometryChange method is a protected method of QGraphicsItem
    this method must be reimplemented by the derived classes.
*/
void CGraphObjWdgt::QGraphicsItem_prepareGeometryChange()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "QGraphicsItem_prepareGeometryChange",
        /* strAddInfo   */ "");

    prepareGeometryChange();
}

//------------------------------------------------------------------------------
QRectF CGraphObjWdgt::boundingRectInternal() const
//------------------------------------------------------------------------------
{
    QRectF rctBounding = getBoundingRectInternal();
    int iPenWidth = m_drawSettings.penWidth();
    if ((m_pDrawingScene->getMode() == EMode::Edit) && (m_bIsHighlighted || isSelected())) {
        iPenWidth += 3; // see paint method
    }
    rctBounding = QRectF(
        rctBounding.left() - static_cast<double>(iPenWidth) / 2.0,
        rctBounding.top() - static_cast<double>(iPenWidth) / 2.0,
        rctBounding.width() + static_cast<double>(iPenWidth),
        rctBounding.height() + static_cast<double>(iPenWidth));
    return rctBounding;
}

//------------------------------------------------------------------------------
QRectF CGraphObjWdgt::getBoundingRectInternal() const
//------------------------------------------------------------------------------
{
    QRectF rctBounding = QGraphicsProxyWidget::boundingRect();
    return rctBounding;
}
