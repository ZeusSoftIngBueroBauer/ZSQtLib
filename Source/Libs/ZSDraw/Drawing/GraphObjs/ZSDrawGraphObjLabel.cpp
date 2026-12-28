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

#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLabel.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjGroup.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLine.h"
#include "ZSDraw/Common/ZSDrawAux.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactory.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysErrCode.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysIdxTree.h"
#include "ZSSys/ZSSysMath.h"
#include "ZSSys/ZSSysRefCountGuard.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtGui/QBitmap>
#include <QtGui/qevent.h>
#include <QtGui/QPainter>

#if QT_VERSION < 0x050000
#include <QtGui/QGraphicsSceneEvent>
#include <QtGui/QStyleOption>
#else
#include <QtWidgets/QGraphicsSceneEvent>
#include <QtWidgets/QStyleOption>
#endif

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::Draw;
using namespace ZS::PhysVal;


/*******************************************************************************
class CGraphObjLabel : public CGraphObj, public QGraphicsSimpleTextItem
*******************************************************************************/

/*==============================================================================
protected: // class members
==============================================================================*/

QPainter::RenderHints CGraphObjLabel::s_painterRenderHints = QPainter::Antialiasing;

/*==============================================================================
public: // class methods
==============================================================================*/

//------------------------------------------------------------------------------
QPainter::RenderHints CGraphObjLabel::painterRenderHints()
//------------------------------------------------------------------------------
{
    return s_painterRenderHints;
}

//------------------------------------------------------------------------------
void CGraphObjLabel::setPainterRenderHints(QPainter::RenderHints i_renderHints)
//------------------------------------------------------------------------------
{
    s_painterRenderHints = i_renderHints;
}

//------------------------------------------------------------------------------
void CGraphObjLabel::resetPainterRenderHints()
//------------------------------------------------------------------------------
{
    s_painterRenderHints = QPainter::Antialiasing;
}

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CGraphObjLabel::CGraphObjLabel(
    CDrawingScene* i_pDrawingScene,
    const QString& i_strKey,
    const QString& i_strText,
    const SGraphObjSelectionPoint& i_selPt) :
//------------------------------------------------------------------------------
    CGraphObj(
        /* pDrawingScene       */ i_pDrawingScene,
        /* strFactoryGroupName */ CObjFactory::c_strGroupNameStandardShapes,
        /* type                */ EGraphObjTypeLabel,
        /* strType             */ ZS::Draw::graphObjType2Str(EGraphObjTypeLabel),
        /* strObjName          */ i_strKey,
        /* idxTreeEntryType    */ EEntryType::Leave ),
    QGraphicsSimpleTextItem(i_strText),
    m_selPtLinkedObject(i_selPt),
    m_drawSettingsArrowHeads(EGraphObjTypeLine)
{
    createTraceAdminObjs("ZS::Draw::Drawing::GraphObjs::Labels", ClassName());

    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjCtorsAndDtor, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Key: " + i_strKey + ", Text: " + i_strText + ", SelPt {" + i_selPt.toString(true) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjCtorsAndDtor,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "ctor",
        /* strAddInfo   */ strMthInArgs );

    if (i_selPt.m_pGraphObj == nullptr) {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange);
    }

    setFlags(QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemSendsGeometryChanges
           | QGraphicsItem::ItemIsSelectable | QGraphicsItem::ItemIsFocusable);
    setAcceptedMouseButtons(Qt::LeftButton | Qt::RightButton | Qt::MiddleButton | Qt::XButton1 | Qt::XButton2);
    QGraphicsItem_setAcceptHoverEvents(true);

    double fZValueParent = i_selPt.m_pGraphObj->getStackingOrderValue(ERowVersion::Original);
    setStackingOrderValue(fZValueParent + c_fStackingOrderOffsetLabels, ERowVersion::Original);

    QObject::connect(
        m_selPtLinkedObject.m_pGraphObj, &CGraphObj::geometryOnSceneChanged,
        this, &CGraphObjLabel::onLinkedObjectGeometryOnSceneChanged);
    QObject::connect(
        m_selPtLinkedObject.m_pGraphObj, &CGraphObj::zValueChanged,
        this, &CGraphObjLabel::onLinkedObjectZValueChanged);
}

/*==============================================================================
protected: // ctor (used by derived classes, e.g. CGraphObjLabelGeometryPosition)
==============================================================================*/

//------------------------------------------------------------------------------
CGraphObjLabel::CGraphObjLabel(
    CDrawingScene* i_pDrawingScene,
    const QString& i_strKey,
    EGraphObjType i_labelType,
    const SGraphObjSelectionPoint& i_selPt) :
//------------------------------------------------------------------------------
    CGraphObj(
        /* pDrawingScene       */ i_pDrawingScene,
        /* strFactoryGroupName */ CObjFactory::c_strGroupNameStandardShapes,
        /* type                */ i_labelType,
        /* strType             */ ZS::Draw::graphObjType2Str(i_labelType),
        /* strObjName          */ i_strKey,
        /* idxTreeEntryType    */ EEntryType::Leave ),
    QGraphicsSimpleTextItem(),
    m_selPtLinkedObject(i_selPt)
{
    if (i_selPt.m_pGraphObj == nullptr) {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange);
    }

    setFlags(QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemSendsGeometryChanges
           | QGraphicsItem::ItemIsSelectable | QGraphicsItem::ItemIsFocusable);
    setAcceptedMouseButtons(Qt::LeftButton | Qt::RightButton | Qt::MiddleButton | Qt::XButton1 | Qt::XButton2);
    QGraphicsItem_setAcceptHoverEvents(true);

    double fZValueParent = i_selPt.m_pGraphObj->getStackingOrderValue(ERowVersion::Original);
    setStackingOrderValue(fZValueParent + c_fStackingOrderOffsetLabels, ERowVersion::Original);

    QObject::connect(
        m_selPtLinkedObject.m_pGraphObj, &CGraphObj::geometryOnSceneChanged,
        this, &CGraphObjLabel::onLinkedObjectGeometryOnSceneChanged);
    QObject::connect(
        m_selPtLinkedObject.m_pGraphObj, &CGraphObj::zValueChanged,
        this, &CGraphObjLabel::onLinkedObjectZValueChanged);
}

/*==============================================================================
public: // dtor
==============================================================================*/

//------------------------------------------------------------------------------
CGraphObjLabel::~CGraphObjLabel()
//------------------------------------------------------------------------------
{
    m_bDtorInProgress = true;

    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjCtorsAndDtor,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "dtor",
        /* strAddInfo   */ "" );

    emit_aboutToBeDestroyed();

    // Labels have been "directly" added to the graphics scene and not by invoking
    // CDrawingScene::addGraphObj. Therfore labels don't appear in the index tree
    // and must "directly" remove themselves from the graphics scene.
    if (m_pDrawingScene != nullptr) {
        QGraphicsItem_prepareGeometryChange();
        m_pDrawingScene->removeItem(this);
    }
}

/*==============================================================================
public: // overridables of base class QGraphicsItem
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Overrides the type method of QGraphicsItem.
*/
int CGraphObjLabel::type() const
//------------------------------------------------------------------------------
{
    return EGraphObjTypeLabel;
}

/*==============================================================================
public: // must overridables of base class CIdxTreeEntry
==============================================================================*/

//------------------------------------------------------------------------------
CIdxTreeEntry* CGraphObjLabel::clone() const
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjCtorsAndDtor,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "clone",
        /* strAddInfo   */ "" );

    throw CException(__FILE__, __LINE__, EResultInvalidMethodCall);
    return nullptr;
}

//------------------------------------------------------------------------------
void CGraphObjLabel::assign(const CIdxTreeEntry& i_other)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjCtorsAndDtor, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Other: " + i_other.keyInTree();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjCtorsAndDtor,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "assign",
        /* strAddInfo   */ strMthInArgs );

    throw CException(__FILE__, __LINE__, EResultInvalidMethodCall);
}

/*==============================================================================
public: // replacing methods of QGraphicsSimpleTextItem
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjLabel::setText( const QString& i_strText )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjItemChange, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_strText;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "setText",
        /* strAddInfo   */ strMthInArgs );

    QGraphicsSimpleTextItem::setText(i_strText);
    if (m_pIdxTree != nullptr) {
        m_pIdxTree->onTreeEntryChanged(this);
    }
}

////------------------------------------------------------------------------------
///*! @brief Virtual method returning the text to be shown by the label.
//
//    The default implementation returns the text which has been set by invoking setText.
//
//    In derived classes indicating geometry values (like angle, width, height, etc.)
//    this method must be overridden to calculate and return the corresponding values.
//*/
//QString CGraphObjLabel::text() const
////------------------------------------------------------------------------------
//{
//    return QGraphicsSimpleTextItem::text();
//}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjLabel::setLinkedObjectSelectionPoint(const SGraphObjSelectionPoint& i_selPt)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjCtorsAndDtor, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_selPt.toString(true);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjCtorsAndDtor,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "setLinkedObjectSelectionPoint",
        /* strAddInfo   */ strMthInArgs );

    if (m_selPtLinkedObject != i_selPt) {
        if (m_selPtLinkedObject.m_pGraphObj != nullptr) {
            QObject::disconnect(
                m_selPtLinkedObject.m_pGraphObj, &CGraphObj::geometryOnSceneChanged,
                this, &CGraphObjLabel::onLinkedObjectGeometryOnSceneChanged);
            QObject::disconnect(
                m_selPtLinkedObject.m_pGraphObj, &CGraphObj::zValueChanged,
                this, &CGraphObjLabel::onLinkedObjectZValueChanged);
        }

        if (i_selPt.m_pGraphObj == nullptr) {
            throw CException(__FILE__, __LINE__, EResultArgOutOfRange);
        }

        m_selPtLinkedObject = i_selPt;

        double fZValueParent = m_selPtLinkedObject.m_pGraphObj->getStackingOrderValue();
        setStackingOrderValue(fZValueParent + c_fStackingOrderOffsetLabels, ERowVersion::Original);

        QObject::connect(
            m_selPtLinkedObject.m_pGraphObj, &CGraphObj::geometryOnSceneChanged,
            this, &CGraphObjLabel::onLinkedObjectGeometryOnSceneChanged);
        QObject::connect(
            m_selPtLinkedObject.m_pGraphObj, &CGraphObj::zValueChanged,
            this, &CGraphObjLabel::onLinkedObjectZValueChanged);

        updateText();
        updatePosition();

        if (m_pIdxTree != nullptr) {
            m_pIdxTree->onTreeEntryChanged(this);
        }
    }
}

//------------------------------------------------------------------------------
SGraphObjSelectionPoint CGraphObjLabel::selectionPointAtLinkedObject() const
//------------------------------------------------------------------------------
{
    return m_selPtLinkedObject;
}

//------------------------------------------------------------------------------
CGraphObj* CGraphObjLabel::linkedObject() const
//------------------------------------------------------------------------------
{
    return m_selPtLinkedObject.m_pGraphObj;
}

//------------------------------------------------------------------------------
QString CGraphObjLabel::pathNameOfLinkedObject() const
//------------------------------------------------------------------------------
{
    QString strPath;
    if (m_selPtLinkedObject.m_pGraphObj != nullptr) {
        strPath = m_selPtLinkedObject.m_pGraphObj->path();
    }
    return strPath;
}

//------------------------------------------------------------------------------
QString CGraphObjLabel::path() const
//------------------------------------------------------------------------------
{
    QString strPath = pathNameOfLinkedObject();
    if (m_selPtLinkedObject.m_pGraphObj != nullptr) {
        strPath = m_selPtLinkedObject.m_pGraphObj->tree()->buildPathStr(strPath, m_strName);
    }
    return strPath;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjLabel::setPolarCoorsToLinkedSelectionPoint(const SPolarCoors& i_polarCoors)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjItemChange, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_polarCoors.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "setPolarCoorsToLinkedSelectionPoint",
        /* strAddInfo   */ strMthInArgs );

    if (m_polarCoorsToLinkedSelPt != i_polarCoors) {
        m_polarCoorsToLinkedSelPt = i_polarCoors;
        updatePosition();
        if (m_pIdxTree != nullptr) {
            m_pIdxTree->onTreeEntryChanged(this);
        }
    }
}

//------------------------------------------------------------------------------
SPolarCoors CGraphObjLabel::polarCoorsToLinkedSelectionPoint() const
//------------------------------------------------------------------------------
{
    return m_polarCoorsToLinkedSelPt;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjLabel::showAnchorLines()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "showAnchorLines",
        /* strAddInfo   */ "" );

    QGraphicsItem* pGraphicsItemThis = dynamic_cast<QGraphicsItem*>(this);
    if (!m_bShowAnchorLine) {
        m_bShowAnchorLine = true;
        if (scene() != nullptr) {
            QGraphicsItem_prepareGeometryChange();
            QRectF rctBounding = boundingRect();
            rctBounding = pGraphicsItemThis->mapToScene(rctBounding).boundingRect();
            scene()->update(rctBounding);
            updateAnchorLines();
        }
        if (m_pIdxTree != nullptr) {
            m_pIdxTree->onTreeEntryChanged(this);
        }
    }
}

//------------------------------------------------------------------------------
void CGraphObjLabel::hideAnchorLines()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "hideAnchorLines",
        /* strAddInfo   */ "" );

    QGraphicsItem* pGraphicsItemThis = dynamic_cast<QGraphicsItem*>(this);
    if (m_bShowAnchorLine) {
        if (scene() != nullptr) {
            QRectF rctBounding = boundingRect();
            rctBounding = pGraphicsItemThis->mapToScene(rctBounding).boundingRect();
            m_bShowAnchorLine = false;
            QGraphicsItem_prepareGeometryChange();
            scene()->update(rctBounding);
        }
        else {
            m_bShowAnchorLine = false;
        }
        if (m_pIdxTree != nullptr) {
            m_pIdxTree->onTreeEntryChanged(this);
        }
    }
}

//------------------------------------------------------------------------------
bool CGraphObjLabel::isAnchorLineVisible() const
//------------------------------------------------------------------------------
{
    return m_bShowAnchorLine;
}

/*==============================================================================
public: // overridables of base class CGraphObj
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjLabel::onDrawSettingsChanged(const CDrawSettings& i_drawSettingsOld)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjItemChange, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "OldSettings {" + i_drawSettingsOld.toString() + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "onDrawSettingsChanged",
        /* strAddInfo   */ strMthInArgs );

    if (m_drawSettings.isPenUsed()) {
        if (m_drawSettings.lineStyle() != ELineStyle::NoLine) {
            QPen pen;
            pen.setColor( m_drawSettings.penColor() );
            pen.setWidth( m_drawSettings.penWidth() );
            pen.setStyle( lineStyle2QtPenStyle(m_drawSettings.lineStyle()) );
            setPen(pen);
        }
        else {
            setPen(Qt::NoPen);
        }
    }
    else {
        setPen(Qt::NoPen);
    }

    if (m_drawSettings.isFillUsed()) {
        if (m_drawSettings.fillStyle() != EFillStyle::NoFill) {
            QBrush brsh;
            brsh.setColor( m_drawSettings.fillColor() );
            brsh.setStyle( fillStyle2QtBrushStyle(m_drawSettings.fillStyle()) );
            setBrush(brsh);
        }
        else {
            setBrush(Qt::NoBrush);
        }
    }
    else {
        setBrush(Qt::NoBrush);
    }

    if (m_drawSettings.isTextUsed()) {
        QFont fnt = m_drawSettings.textFont();
        CEnumTextEffect textEffect = m_drawSettings.textEffect();
        ETextSize textSize = m_drawSettings.textSize();
        CEnumTextStyle textStyle = m_drawSettings.textStyle();
        bool bItalic = (textStyle == ETextStyle::Italic || textStyle == ETextStyle::BoldItalic);
        bool bBold = (textStyle == ETextStyle::Bold || textStyle == ETextStyle::BoldItalic);
        bool bStrikeout = (textEffect == ETextEffect::Strikeout || textEffect == ETextEffect::StrikeoutUnderline);
        bool bUnderline = (textEffect == ETextEffect::Underline || textEffect == ETextEffect::StrikeoutUnderline);

        fnt.setPixelSize( textSize2SizeInPixels(textSize) );
        fnt.setItalic(bItalic);
        fnt.setBold(bBold);
        fnt.setStrikeOut(bStrikeout);
        fnt.setUnderline(bUnderline);

        QGraphicsSimpleTextItem::setFont(fnt);
    }
}

/*==============================================================================
public: // must overridables of base class CGraphObj
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns the bounding rectangle of the object.
*/
QRectF CGraphObjLabel::getBoundingRect() const
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjBoundingRect,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "getBoundingRect",
        /* strAddInfo   */ "" );
    QRectF rctBounding = getBoundingRectInternal();
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        const QGraphicsItem* pGraphicsItemThis = dynamic_cast<const QGraphicsItem*>(this);
        QRectF rctBoundingSceneCoors = pGraphicsItemThis->mapToScene(rctBounding).boundingRect();
        mthTracer.setMethodReturn("Item {" + qRect2Str(rctBounding) + "}, Scene {" + qRect2Str(rctBoundingSceneCoors) + "}");
    }
    return rctBounding;
}

/*==============================================================================
public: // must overridables of base class QGraphicsItem
==============================================================================*/

//------------------------------------------------------------------------------
/*! Returns the bounding rectangle for the label.

    This method is called by the graphics scene to detect the area to be updated
    and for some other reasons (dispatching mouse events, ...).

    If the label is hit, selected or if the anchor line to the linked grapical
    object is visible the area to be updated on changing the items graphical
    representation also includes the anchor line.

    To get the rectangle around the labels text the base implementation of
    QGraphicsSimpleTextItem need to be called directly.

    @return Bounding rectangle.
*/
QRectF CGraphObjLabel::boundingRect() const
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjBoundingRect,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "boundingRect",
        /* strAddInfo   */ "" );
    QRectF rctBounding = CGraphObjLabel::boundingRectInternal();
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        const QGraphicsItem* pGraphicsItemThis = dynamic_cast<const QGraphicsItem*>(this);
        QRectF rctBoundingSceneCoors = pGraphicsItemThis->mapToScene(rctBounding).boundingRect();
        mthTracer.setMethodReturn("Item {" + qRect2Str(rctBounding) + "}, Scene {" + qRect2Str(rctBoundingSceneCoors) + "}");
    }
    return rctBounding;
}

//------------------------------------------------------------------------------
/*! @brief Called internally by QGraphicsItem::boundingRect.
*/
QPainterPath CGraphObjLabel::shape() const
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjBoundingRect,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "shape",
        /* strAddInfo   */ "" );

    QPainterPath painterPath = QGraphicsSimpleTextItem::shape();
    //if (isSelected() || m_anchorLayoutDscr.m_bShowAnchorLine) {
    //    for (const QLineF& anchorLine : m_anchorLines) {
    //        painterPath.closeSubpath();
    //        painterPath.moveTo(0.0, 0.0);
    //        QPolygonF polygon({anchorLine.p1(), anchorLine.p2()});
    //        painterPath.addPolygon(polygon);
    //    }
    //}
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        const QGraphicsItem* pCThis = static_cast<const QGraphicsItem*>(this);
        QGraphicsItem* pVThis = const_cast<QGraphicsItem*>(pCThis);
        QString strMthRet = qPainterPath2Str(pVThis, painterPath);
        mthTracer.setMethodReturn(strMthRet);
    }
    return painterPath;
}

//------------------------------------------------------------------------------
void CGraphObjLabel::paint(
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
        /* strAddInfo   */ strMthInArgs );
    //if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
    //    traceDrawSettings(mthTracer, EMethodDir::Enter);
    //    traceGraphObjStates(mthTracer, EMethodDir::Enter);
    //    traceThisPositionInfo(mthTracer, EMethodDir::Enter);
    //}
    //CRefCountGuard refCountGuardTrace(&m_iTraceBlockedCounter);

    i_pPainter->save();
    i_pPainter->setRenderHint(QPainter::Antialiasing);

    QRectF rctBounding = getBoundingRect();

    // Draw bounding rectangle in dotted line style if the label is hit by
    // mouse move (hover) or if the label is selected or if no text is assigned.
    QPen pn(Qt::SolidLine);
    if (isSelected()) {
        pn.setColor(Qt::blue);
    }
    else if (text().isEmpty()) {
        pn.setColor(Qt::black);
    }
    pn.setStyle(Qt::DotLine);
    i_pPainter->setPen(pn);
    i_pPainter->setRenderHints(s_painterRenderHints);
    i_pPainter->drawRect(rctBounding);

    QColor color = /*m_bIsHit ||*/ isSelected() ? Qt::blue : Qt::lightGray;
    color.setAlpha(192);
    pn.setColor(color);
    pn.setStyle(Qt::SolidLine);
#if 0
    pn.setColor(Qt::red);
    pn.setWidth(2);
#endif
    i_pPainter->setPen(pn);

    // Draw anchor line to selection point of linked object if the label is hit,
    // hovered, selected or if the anchor line is set to be visible.
    // Use a different color if the line is hit, hovered or selected.
    if (/*m_bIsHit ||*/ isSelected() || m_bShowAnchorLine && !m_anchorLines.isEmpty()) {
        for (const QLineF& anchorLine : m_anchorLines) {
            if ((fabs(anchorLine.dx()) >= 5.0) || (fabs(anchorLine.dy()) >= 5.0)) {
                i_pPainter->drawLine(anchorLine);
            }
        }
        i_pPainter->setBrush(Qt::black);
        i_pPainter->setBrush(Qt::SolidPattern);
        for (const QPolygonF& arrowHead : m_arrowHeads) {
            i_pPainter->drawPolygon(arrowHead);
        }
    }
    i_pPainter->restore();

    QStyleOptionGraphicsItem styleOption = *i_pStyleOption;
    styleOption.state &= ~QStyle::State_Selected;
    styleOption.state &= ~QStyle::State_HasFocus;
    QGraphicsSimpleTextItem::paint(i_pPainter, &styleOption, i_pWdgt);
}

/*==============================================================================
protected: // overridables of base class QGraphicsItem
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjLabel::hoverEnterEvent( QGraphicsSceneHoverEvent* i_pEv )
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
        /* strAddInfo   */ strMthInArgs );

    // Ignore hover events if any object should be or is currently being created.
    if (m_pDrawingScene->getCurrentDrawingTool() == nullptr) {
        QGraphicsItem_setCursor(Qt::SizeAllCursor);
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

//------------------------------------------------------------------------------
void CGraphObjLabel::hoverMoveEvent( QGraphicsSceneHoverEvent* i_pEv )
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
        /* strAddInfo   */ strMthInArgs );

    // Ignore hover events if any object should be or is currently being created.
    if (m_pDrawingScene->getCurrentDrawingTool() == nullptr) {
        QGraphicsItem_setCursor(Qt::SizeAllCursor);
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

//------------------------------------------------------------------------------
void CGraphObjLabel::hoverLeaveEvent( QGraphicsSceneHoverEvent* i_pEv )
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
        /* strAddInfo   */ strMthInArgs );

    QGraphicsItem_unsetCursor();

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

/*==============================================================================
protected: // overridables of base class QGraphicsItem
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjLabel::mousePressEvent( QGraphicsSceneMouseEvent* i_pEv )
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
        /* strAddInfo   */ strMthInArgs );

    QGraphicsSimpleTextItem::mousePressEvent(i_pEv);

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

//------------------------------------------------------------------------------
void CGraphObjLabel::mouseReleaseEvent( QGraphicsSceneMouseEvent* i_pEv )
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
        /* strAddInfo   */ strMthInArgs );

    QGraphicsSimpleTextItem::mouseReleaseEvent(i_pEv);

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

//------------------------------------------------------------------------------
void CGraphObjLabel::mouseDoubleClickEvent( QGraphicsSceneMouseEvent* i_pEv )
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
        /* strAddInfo   */ strMthInArgs );

    // When doubleclicking an item, the item will first receive a mouse
    // press event, followed by a release event (i.e., a click), then a
    // doubleclick event, and finally a release event.
    // The default implementation of "mouseDoubleClickEvent" calls "mousePressEvent".
    // This is not necessary here.
    //QGraphicsSimpleTextItem::mouseDoubleClickEvent(i_pEv);

    i_pEv->accept();

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

//------------------------------------------------------------------------------
void CGraphObjLabel::mouseMoveEvent( QGraphicsSceneMouseEvent* i_pEv )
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
        /* strAddInfo   */ strMthInArgs );

    // Forward the mouse event to the items base implementation.
    // This will move the item resulting in an itemChange call with PositionHasChanged.
    QGraphicsSimpleTextItem::mouseMoveEvent(i_pEv);

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs("Ev {Accepted: " + bool2Str(i_pEv->isAccepted()) + "}");
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjLabel::onLinkedObjectGeometryOnSceneChanged(CGraphObj* i_pGraphObjLinked)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjItemChange, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pGraphObjLinked->keyInTree();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "onLinkedObjectGeometryOnSceneChanged",
        /* strAddInfo   */ strMthInArgs );

    // If the position is updated because the parent's geometry is changed,
    // the relative distance in polar coordinates (length and angle) to the
    // linked selection point must not be changed.
    //m_bPositionUpdateOnParentGeometryChanged = true;
    updateText();
    updatePosition();
    //m_bPositionUpdateOnParentGeometryChanged = false;
}

//------------------------------------------------------------------------------
void CGraphObjLabel::onLinkedObjectZValueChanged(CGraphObj* i_pGraphObjLinked)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjItemChange, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pGraphObjLinked->keyInTree();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "onLinkedObjectZValueChanged",
        /* strAddInfo   */ strMthInArgs );

    // The labels anchor line should be drawn above the parent object.
    // Otherwise the anchor lines may be covered by the painting of the parent object.
    double fZValueParent = m_selPtLinkedObject.m_pGraphObj->getStackingOrderValue();
    setStackingOrderValue(fZValueParent + c_fStackingOrderOffsetLabels);
}

/*==============================================================================
protected: // overridables of base class QGraphicsItem
==============================================================================*/

//------------------------------------------------------------------------------
QVariant CGraphObjLabel::itemChange( GraphicsItemChange i_change, const QVariant& i_value )
//------------------------------------------------------------------------------
{
    if (m_bDtorInProgress) {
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
        /* strAddInfo   */ strMthInArgs );

    QVariant valChanged = i_value;

    bool bTreeEntryChanged = false;

    if (i_change == ItemSceneHasChanged) {
        // The item may have been removed from the scene.
        if (scene() != nullptr) {
            updateText();
            updatePosition();
        }
    }
    else if (i_change == ItemPositionHasChanged) {
        // If the position is updated because the parent's geometry is changed,
        // the relative distance in polar coordinates (length and angle) to the
        // linked selection point must not be changed.
        //if (!m_bPositionUpdateOnParentGeometryChanged) {
        if (!m_bUpdatePositionInProgress) {
            updatePolarCoorsToLinkedSelPt();
        }
        updateAnchorLines();
    }

    if (bTreeEntryChanged && m_pIdxTree != nullptr) {
        m_pIdxTree->onTreeEntryChanged(this);
    }

    valChanged = QGraphicsItem::itemChange(i_change, i_value);

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        QString strMthRet = qGraphicsItemChange2Str(i_change, valChanged, false);
        mthTracer.setMethodReturn(strMthRet);
    }
    return valChanged;
}

/*==============================================================================
protected: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
QPointF CGraphObjLabel::getPositionOfLinkedSelectionPointInSceneCoors(
    const SGraphObjSelectionPoint& i_selPt) const
//------------------------------------------------------------------------------
{
    QPointF ptSelPtLinkedObjectSceneCoors;
    if (i_selPt.m_pGraphObj != nullptr) {
        if (i_selPt.m_selPtType == ESelectionPointType::BoundingRectangle) {
            ptSelPtLinkedObjectSceneCoors =
                i_selPt.m_pGraphObj->getPositionOfSelectionPointInSceneCoors(
                    i_selPt.m_selPtType, i_selPt.m_selPt);
        }
        else {
            ptSelPtLinkedObjectSceneCoors =
                i_selPt.m_pGraphObj->getPositionOfSelectionPointInSceneCoors(
                    i_selPt.m_selPtType, i_selPt.m_idxPtOrLine);
        }
    }
    return ptSelPtLinkedObjectSceneCoors;
}

//------------------------------------------------------------------------------
CPhysVal CGraphObjLabel::getEffectiveRotationAngleOfLinkedObjectInSceneCoors() const
//------------------------------------------------------------------------------
{
    CPhysVal physValAngle;
    if (m_selPtLinkedObject.m_pGraphObj != nullptr) {
        // A line has to be treated in a special way as a line is not rotated around a center point.
        // Lines have an angle in itself. If we would call getEffectiveRotationAngleOnScene on a line,
        // the lines angle is not taken into account (the rotation angle of a line is alyways zero).
        if (m_selPtLinkedObject.m_pGraphObj->type() == EGraphObjTypeLine) {
            CGraphObjLine* pGraphObjLine = dynamic_cast<CGraphObjLine*>(m_selPtLinkedObject.m_pGraphObj);
            physValAngle = pGraphObjLine->rotationAngle(Units.Angle.Degree);
            if (pGraphObjLine->parentGroup() != nullptr) {
                physValAngle += pGraphObjLine->parentGroup()->getEffectiveRotationAngleOnScene();
            }
        }
        else {
            physValAngle = m_selPtLinkedObject.m_pGraphObj->getEffectiveRotationAngleOnScene();
        }
    }
    return physValAngle;
}

/*==============================================================================
protected: // overridable auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Virtual method to update the text which has to be indicated by the label.

    The default implementation does nothing assuming that the text set by invoking
    setText has to be indicated and don't need to be changed by the label itself-

    In derived classes indicating geometry values (like angle, width, height, etc.)
    this method must be overridden to trigger updating the text to be indicated.

    The method is called just before updatePosition is called.

    @note see updatePosition
*/
void CGraphObjLabel::updateText()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "updateText",
        /* strAddInfo   */ "");
}

//------------------------------------------------------------------------------
/*! @brief Internal auxiliary method to update the position of the label and the
           coordinates (start and end point) of the anchor lines.

    If the geometry of the parent item changes (position moved or size changed or
    any other geometry change) the item must be moved so that the relative position
    (distance and angle) of the item to the linked selection point remains the same.

    The method is called for several reasons.

    - On changing the selection point the label is linked to.
    - When recalling the distance of the label to the linked selection point
      on reading the object from file.
    - If the geometry or position of the linked object changes.
    - If the label is added to the scene.
*/
void CGraphObjLabel::updatePosition()
//------------------------------------------------------------------------------
{
    // "setPos" leads to a "itemChange" call with ItemPositionChange(d) whereupon
    // "updatePosition" would be called again. This reentry is not desired.
    if (m_bUpdatePositionInProgress) {
        return;
    }

    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "updatePosition",
        /* strAddInfo   */ "" );
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphObjStates(mthTracer, EMethodDir::Enter);
    }
    CRefCountGuard refCountGuardTrace(&m_iTraceBlockedCounter);
    if (m_selPtLinkedObject.m_pGraphObj != nullptr) {
        m_bUpdatePositionInProgress = true;
        QPointF ptSelPtLinkedObjectSceneCoors = getPositionOfLinkedSelectionPointInSceneCoors(m_selPtLinkedObject);
        // Lines have to be treated in a special way as a line is not rotated around a center point.
        // Lines have an angle in itself. The line item's rotation angle (CGraphObj::m_physValRotationAngle) is 0.
        // The angle of a line is defined by the end points of the line and returned as a result
        // of calling CPhysValLine::angle(). This angle is not taken into account when invoking
        // CGraphObj::getEffectiveRotationAngleOnScene().
        CPhysVal physValAngleInSceneCoors = getEffectiveRotationAngleOfLinkedObjectInSceneCoors();
        double fAngleSceneCoors_degrees = physValAngleInSceneCoors.getVal(Units.Angle.Degree)
                                        + m_polarCoorsToLinkedSelPt.m_fAngle_degrees;
        SPolarCoors polarCoorsOnScene(m_polarCoorsToLinkedSelPt.m_fLength_px, fAngleSceneCoors_degrees);
        QLineF anchorLine = getLineFromPolar(ptSelPtLinkedObjectSceneCoors, polarCoorsOnScene);
        // The position of a QGraphicsTextItem is defined by its top left corner.
        // Move item so that its center point is at the line end point of the anchor line.
        QRectF rctBoundingThis = getBoundingRect();
        QPointF anchorLineP2ScenePos = anchorLine.p2() - rctBoundingThis.center();
        if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
            QString strRuntimeInfo = "Pos {" + qPoint2Str(anchorLineP2ScenePos) + "} px";
            mthTracer.trace(strRuntimeInfo, ELogDetailLevel::Debug, ELogDetailLevel::None);
        }
        // Please note that on calling setPos the itemChange method of the
        // label is called invoking updateAnchorLines.
        if (pos() != anchorLineP2ScenePos) {
            QGraphicsItem_setPos(anchorLineP2ScenePos);
        }
        else {
            updateAnchorLines();
        }
        m_bUpdatePositionInProgress = false;
    }
    refCountGuardTrace.decrementAndReleaseCounter();
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphObjStates(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
/*! @brief Internal auxiliary method to update the relative position in polar
           coordinates (length in pixels, angle in degress) from the labels center
           point and the selection point the label is linked to.

    On moving the label the distance and the angle (polar coordinates) to the
    selection point, the label is linked to, have to be updated and saved.

    The linked selection point may be changed during runtime, either by the user
    or internally when moving the label around.

    When changing the geometry or position of the linked objects, the distance vector,
    given in polar coordinates, to the linked selection point should remain the same.
    This is managed by defining the length and the angle to the selection point
    of the linked object.

    The position of the label, where the distance and angle both are zero,
    depends on the type of label and the linked selection point.

    @Note Text items are positioned relative to their left top corner wheras almost
          all other items are positioned relative to the center point of their
          bounding rectangles (for text items, the origin of the local coorrdinate
          system is not the bounding rectangles center point). This has to be taken
          into account when calculating the polar coordinates depending on the
          position of the label.
*/
void CGraphObjLabel::updatePolarCoorsToLinkedSelPt()
//------------------------------------------------------------------------------
{
    // If the position is updated because the parent's geometry is changed,
    // the relative distance in polar coordinates (length and angle) to the
    // linked selection point must not be changed.
    //if (m_bPositionUpdateOnParentGeometryChanged) {
    if (m_bUpdatePositionInProgress) {
        return;
    }

    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "updatePolarCoorsToLinkedSelPt",
        /* strAddInfo   */ "" );
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphObjStates(mthTracer, EMethodDir::Enter);
    }
    CRefCountGuard refCountGuardTrace(&m_iTraceBlockedCounter);
    if (m_selPtLinkedObject.m_pGraphObj != nullptr) {
        QGraphicsItem* pGraphicsItemThis = dynamic_cast<QGraphicsItem*>(this);
        QRectF rctBoundingThis = getBoundingRect();
        QPointF ptCenterThis = rctBoundingThis.center();
        QPointF ptScenePosCenterThis = pGraphicsItemThis->mapToScene(ptCenterThis);
        QPointF ptSelPtLinkedObjectSceneCoors = getPositionOfLinkedSelectionPointInSceneCoors(m_selPtLinkedObject);
        QLineF anchorLine(ptSelPtLinkedObjectSceneCoors, ptScenePosCenterThis);
        SPolarCoors polarCoorsOnScene(anchorLine.length(), Math::toCounterClockWiseAngleDegree(anchorLine.angle()));
        // The polar coors are stored as if the linked object is not rotated.
        // If the object is rotated, the rotation angle need to be removed from the polar coors.
        CPhysVal physValAngleInSceneCoors = getEffectiveRotationAngleOfLinkedObjectInSceneCoors();
        double fAngleSceneCoors_degrees = physValAngleInSceneCoors.getVal(Units.Angle.Degree);
        polarCoorsOnScene.m_fAngle_degrees -= fAngleSceneCoors_degrees;
        polarCoorsOnScene.m_fAngle_degrees = Math::normalizeAngleInDegree(polarCoorsOnScene.m_fAngle_degrees);
        m_polarCoorsToLinkedSelPt = polarCoorsOnScene;
        if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
            QString strRuntimeInfo = "PolarCoors {" + QString::number(m_polarCoorsToLinkedSelPt.m_fLength_px) + " px" +
                ", " + QString::number(m_polarCoorsToLinkedSelPt.m_fAngle_degrees) + " " + QString(Math::c_chSymbolDegree) + "}";
            mthTracer.trace(strRuntimeInfo, ELogDetailLevel::Debug, ELogDetailLevel::None);
        }
        updateAnchorLines();
    }
    refCountGuardTrace.decrementAndReleaseCounter();
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphObjStates(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
/*! @brief Internal auxiliary method to update the coordinates (start and end point)
           of the anchor lines.

    The anchor lines will be drawn to one of the selection points at the bounding rectangle
    or to one of the polygon shape points of the linked graphical object.

    The method is called for several reasons.

    - On initially showing the anchor lines.
    - If the label's position is changed.
    - If the distance and angle from the label to its linked selecton point
      (given in polar coordinates) is changed.
*/
void CGraphObjLabel::updateAnchorLines()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "updateAnchorLines",
        /* strAddInfo   */ "" );
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphObjStates(mthTracer, EMethodDir::Enter);
    }
    CRefCountGuard refCountGuardTrace(&m_iTraceBlockedCounter);
    if (m_selPtLinkedObject.m_pGraphObj != nullptr) {
        QPointF ptSelPtLinkedObjectSceneCoors = getPositionOfLinkedSelectionPointInSceneCoors(m_selPtLinkedObject);
        QRectF rctBoundingThis = getBoundingRect();
        QPointF ptCenterThis = rctBoundingThis.center();
        QLineF anchorLine(ptCenterThis, mapFromScene(ptSelPtLinkedObjectSceneCoors));
        QGraphicsItem_prepareGeometryChange();
        if (m_anchorLines.isEmpty()) {
            m_anchorLines.append(anchorLine);
        }
        else {
            m_anchorLines[0] = anchorLine;
        }
    }
    refCountGuardTrace.decrementAndReleaseCounter();
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceGraphObjStates(mthTracer, EMethodDir::Leave);
    }
}

/*==============================================================================
protected: // overridable auxiliary instance methods of base class CGraphObj (method tracing)
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Internal method reimplementing the prepareGeometryChange method of
           graphics item to trace the method call.

    As the prepareGeometryChange method is a protected method of QGraphicsItem
    this method must be reimplemented by the derived classes.
*/
void CGraphObjLabel::QGraphicsItem_prepareGeometryChange()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjItemChange,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strObjName   */ path(),
        /* strMethod    */ "QGraphicsItem_prepareGeometryChange",
        /* strAddInfo   */ "" );

    prepareGeometryChange();
}

/*==============================================================================
protected: // must overridables of base class CGraphObj (method tracing)
==============================================================================*/

//------------------------------------------------------------------------------
QRectF CGraphObjLabel::boundingRectInternal() const
//------------------------------------------------------------------------------
{
    QRectF rctBounding = getBoundingRectInternal();
    int iPenWidth = m_drawSettings.penWidth();
    if ((m_pDrawingScene->getMode() == EMode::Edit) && (m_bIsHighlighted || isSelected())) {
        iPenWidth += 3; // see paint method
    }
    // If the object is selected and the anchor line is visible also this area need to be updated.
    if (isSelected() || m_bShowAnchorLine) {
        for (const QLineF& anchorLine : m_anchorLines) {
            QRectF rctBoundingAnchorLine(anchorLine.p1(), anchorLine.p2());
            rctBoundingAnchorLine = QRectF(
                rctBoundingAnchorLine.left() - static_cast<double>(iPenWidth) / 2.0,
                rctBoundingAnchorLine.top() - static_cast<double>(iPenWidth) / 2.0,
                rctBoundingAnchorLine.width() + static_cast<double>(iPenWidth),
                rctBoundingAnchorLine.height() + static_cast<double>(iPenWidth));
            rctBounding |= rctBoundingAnchorLine;
        }
    }
    for (const QPolygonF& polygon : m_arrowHeads) {
        QRectF rctBoundingArrowHead = polygon.boundingRect();
        rctBoundingArrowHead = QRectF(
            rctBoundingArrowHead.left() - static_cast<double>(iPenWidth) / 2.0,
            rctBoundingArrowHead.top() - static_cast<double>(iPenWidth) / 2.0,
            rctBoundingArrowHead.width() + static_cast<double>(iPenWidth),
            rctBoundingArrowHead.height() + static_cast<double>(iPenWidth));
        rctBounding |= rctBoundingArrowHead;
    }
    rctBounding = QRectF(
        rctBounding.left() - static_cast<double>(iPenWidth) / 2.0,
        rctBounding.top() - static_cast<double>(iPenWidth) / 2.0,
        rctBounding.width() + static_cast<double>(iPenWidth),
        rctBounding.height() + static_cast<double>(iPenWidth));
    return rctBounding;
}

//------------------------------------------------------------------------------
QRectF CGraphObjLabel::getBoundingRectInternal() const
//------------------------------------------------------------------------------
{
    return QGraphicsSimpleTextItem::boundingRect();
}

/*==============================================================================
protected: // overridable auxiliary instance methods of base class CGraphObj (method tracing)
==============================================================================*/

//------------------------------------------------------------------------------
void CGraphObjLabel::traceThisPositionInfo(
    CMethodTracer& i_mthTracer, EMethodDir i_mthDir, const QString& i_strFilter) const
//------------------------------------------------------------------------------
{
    if (m_iTraceBlockedCounter > 0 || m_iTracePositionInfoBlockedCounter > 0 || m_iTraceThisPositionInfoInfoBlockedCounter > 0) {
        return;
    }

    CGraphObj::traceThisPositionInfo(i_mthTracer, i_mthDir, i_strFilter);

    QString strRuntimeInfo;
    if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
    else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
    else strRuntimeInfo = " . ";
    strRuntimeInfo += "AnchoredTo {" + m_selPtLinkedObject.toString() + "}";
    i_mthTracer.trace(strRuntimeInfo);

    if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
    else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
    else strRuntimeInfo = " . ";
    strRuntimeInfo += "PolarCoors {" + m_polarCoorsToLinkedSelPt.toString() + "}";
    i_mthTracer.trace(strRuntimeInfo);

    if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
    else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
    else strRuntimeInfo = " . ";
    strRuntimeInfo += "AnchorLines [" + QString::number(m_anchorLines.size()) + "]" +
        ", Visible: " + bool2Str(m_bShowAnchorLine);
    i_mthTracer.trace(strRuntimeInfo);
    for (const QLineF& anchorLine : m_anchorLines) {
        if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ . ";
        else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- . ";
        else strRuntimeInfo = " . . ";
        strRuntimeInfo += "{" + qLine2Str(anchorLine) + "}";
        i_mthTracer.trace(strRuntimeInfo);
    }

    if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
    else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
    else strRuntimeInfo = " . ";
    strRuntimeInfo += "UpdatePositionInProgress: " + bool2Str(m_bUpdatePositionInProgress);
        //", PositionUpdateOnParentGeometryChanged: " + bool2Str(m_bPositionUpdateOnParentGeometryChanged);
    i_mthTracer.trace(strRuntimeInfo);
}
