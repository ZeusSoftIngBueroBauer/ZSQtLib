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

#ifndef ZSDraw_GraphObjLabel_h
#define ZSDraw_GraphObjLabel_h

#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObj.h"

#if QT_VERSION < 0x050000
#include <QtGui/QGraphicsSimpleTextItem>
#else
#include <QtWidgets/QGraphicsSimpleTextItem>
#endif

namespace ZS::Draw
{
//******************************************************************************
/*! @brief Class to indicate text labels.

    Labels are used to indicate a descriptive text or coordinates of the object they
    are linked to. This class is also used as the base class for all geometry labels.

    Labels are positioned relative to the graphical object they are linked to.
    The relative position is defined in polar coordinates (distance and angle to the
    linked selection point). Labels are positioned in scene coordinates and never
    belong to groups.

    @note Labels should not belong as child to the graphics items for which the
          labels are created. Otherwise the "boundingRect" call of groups
          (which implicitly calls childrenBoundingRect) does not work as the
          label of the bounding rectangle would be included.

    When positioning a label on the graphics scene the setPos method moves the
    top left corner of the text item.

    +-Drawing-Scene--------------------------------------------------------------------+
    |(0/0)                                                                             |
    |  Scene coordinates                                Text item's local coordinates  |
    |                                                                                  |
    |                                                                                  |
    |                                                                                  |
    |                                                                                  |
    |                                                                                  |
    |                                                  TL             TR               |
    |  (120/90) = text.pos                        (0/0) +-------------+                |
    |                                                   | Hello World |                |
    |                                                   +-------------+ (40/30)        |
    |  (160/120) = text.bottomRight                    BL              BR              |
    |                                                                                  |
    |                                                                                  |
    |                                                                                  |
    +----------------------------------------------------------------------------------+
*/
class ZSDRAWDLL_API CGraphObjLabel : public CGraphObj, public QGraphicsSimpleTextItem
//******************************************************************************
{
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::Draw"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CGraphObjLabel"; }
public: // class methods
    static QPainter::RenderHints painterRenderHints();
    static void setPainterRenderHints(QPainter::RenderHints i_renderHints);
    static void resetPainterRenderHints();
public: // ctors and dtor (text labels)
    CGraphObjLabel(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strKey,
        const QString& i_strText,
        const SGraphObjSelectionPoint& i_selPt);
protected: // ctor (geometry labels)
    CGraphObjLabel(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strKey,
        EGraphObjType i_labelType,
        const SGraphObjSelectionPoint& i_selPt);
public: // dtor
    ~CGraphObjLabel() override;
public: // overridables of base class QGraphicsItem
    int type() const override;
public: // must overridables of base class CIdxTreeEntry
    CIdxTreeEntry* clone() const override;
    void assign(const CIdxTreeEntry& i_other) override;
public: // replacing methods of QGraphicsSimpleTextItem
    void setText(const QString& i_strText);
    //QString text() const;
public: // instance methods
    void setLinkedObjectSelectionPoint(const SGraphObjSelectionPoint& i_selPt);
    SGraphObjSelectionPoint selectionPointAtLinkedObject() const;
    CGraphObj* linkedObject() const override;
    QString pathNameOfLinkedObject() const override;
    QString path() const override;
public: // instance methods
    void setPolarCoorsToLinkedSelectionPoint(const SPolarCoors& i_polarCoors);
    SPolarCoors polarCoorsToLinkedSelectionPoint() const;
public: // instance methods
    void showAnchorLines();
    void hideAnchorLines();
    bool isAnchorLineVisible() const;
public: // overridables of base class CGraphObj
    virtual void onDrawSettingsChanged(const CDrawSettings& i_drawSettingsOld) override;
public: // must overridables of base class CGraphObj
    virtual QRectF getBoundingRect() const override;
protected: // must overridables of base class CGraphObj
    virtual void showSelectionPoints(TSelectionPointTypes i_selPts = c_uSelectionPointsAll) override {};
public: // must overridables of base class QGraphicsItem
    virtual QRectF boundingRect() const override;
    virtual QPainterPath shape() const override;
    virtual void paint(QPainter* i_pPainter, const QStyleOptionGraphicsItem* i_pStyleOption, QWidget* i_pWdgt = nullptr) override;
protected: // overridables of base class QGraphicsItem
    virtual void hoverEnterEvent(QGraphicsSceneHoverEvent* i_pEv) override;
    virtual void hoverMoveEvent(QGraphicsSceneHoverEvent* i_pEv) override;
    virtual void hoverLeaveEvent(QGraphicsSceneHoverEvent* i_pEv) override;
protected: // overridables of base class QGraphicsItem
    virtual void mousePressEvent(QGraphicsSceneMouseEvent* i_pEv) override;
    virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent* i_pEv) override;
    virtual void mouseDoubleClickEvent(QGraphicsSceneMouseEvent* i_pEv) override;
    virtual void mouseMoveEvent(QGraphicsSceneMouseEvent* i_pEv) override;
public slots: // overridables of base class CGraphObj
    virtual void onLinkedObjectGeometryOnSceneChanged(CGraphObj* i_pGraphObjLinked);
    virtual void onLinkedObjectZValueChanged(CGraphObj* i_pGraphObjLinked);
protected: // overridables of base class QGraphicsItem
    virtual QVariant itemChange(GraphicsItemChange i_change, const QVariant& i_value) override;
protected: // auxiliary instance methods
    virtual QPointF getPositionOfLinkedSelectionPointInSceneCoors(const SGraphObjSelectionPoint& i_selPt) const;
    virtual ZS::PhysVal::CPhysVal getEffectiveRotationAngleOfLinkedObjectInSceneCoors() const;
protected: // overridable auxiliary instance methods
    virtual void updateText();
    virtual void updatePosition();
    virtual void updatePolarCoorsToLinkedSelPt();
    virtual void updateAnchorLines();
protected: // overridable auxiliary instance methods of base class CGraphObj (method tracing)
    void QGraphicsItem_prepareGeometryChange() override;
protected: // must overridables of base class CGraphObj (method tracing)
    virtual QRectF boundingRectInternal() const override;
    virtual QRectF getBoundingRectInternal() const override;
protected: // overridable auxiliary instance methods of base class CGraphObj (method tracing)
    void traceThisPositionInfo(
        ZS::System::CMethodTracer& i_mthTracer,
        ZS::System::EMethodDir i_mthDir = ZS::System::EMethodDir::Undefined,
        const QString& i_strFilter = "") const override;
protected: // class members
    static QPainter::RenderHints s_painterRenderHints;
protected: // instance members
    /*!< Key and selection point(s) the label is linked to. */
    SGraphObjSelectionPoint m_selPtLinkedObject;
    /*!< When modifying the shape of graphical objects the relative position of labels
         linked to the graphical objects should always be the same.
         This can only be achieved when keeping the distance and the angle to the selection point
         after moving the labels. The polar coordinates are scene coordinates but the angle
         is not changed if the linked object is rotated. The angle is stored as if the linked
         object is not rotated. */
    SPolarCoors m_polarCoorsToLinkedSelPt;
    /*!< Flag to indicate whether the anchor line (line from anchored object to the parent's
         anchor point) should be visible. */
    bool m_bShowAnchorLine = false;
    /*!< Coordindates of the line segments forming the anchor lines. Each line segment is stored
         in local coordinates drawn from the label to the selection point(s) of the parent.
         The start point of the line at the label depend on the position of the label relative
         to the selection point(s) of the parent (see "updatePosition" for more details). */
    QList<QLineF> m_anchorLines;
    /*!< Polygon points for arrow heads at line ends of the anchor lines. */
    QList<QPolygonF> m_arrowHeads;
    /*!< Draw settings used to draw the arrow heads at the ends of the circle segment. */
    CDrawSettings m_drawSettingsArrowHeads;
    /*!< Flag used to avoid recursive calls of "updatePosition". */
    bool m_bUpdatePositionInProgress = false;
    /*!< Flag used to avoid that the relative distance in polar coordinates (length and angle)
         to the linked selection point is changed if the position is updated because the parent's
         geometry is changed. */
    //bool m_bPositionUpdateOnParentGeometryChanged = false;

}; // class CGraphObjLabel

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjLabel_h
