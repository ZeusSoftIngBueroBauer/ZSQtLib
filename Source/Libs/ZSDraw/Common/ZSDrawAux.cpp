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

#include "ZSDraw/Common/ZSDrawAux.h"
#include "ZSDraw/Common/ZSDrawSettings.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjGroup.h"
#include "ZSPhysVal/ZSPhysVal.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysMath.h"

#include <QtCore/qmimedata.h>
#include <QtWidgets/qgraphicsitem.h>

#if QT_VERSION < 0x050000
#include <QtXml/qxmlstream.h>
#else
#include <QtCore/qxmlstream.h>
#endif

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::PhysVal;
using namespace ZS::Draw;



/*******************************************************************************
global type definitions and constants
*******************************************************************************/

/*==============================================================================
QPainterPath::ElementType
==============================================================================*/

const SEnumEntry s_arEnumStrPainterPathElemType[] =
{
    /*  0 */ SEnumEntry( QPainterPath::MoveToElement,      "MoveTo"      ),
    /*  1 */ SEnumEntry( QPainterPath::LineToElement,      "LineTo"      ),
    /*  2 */ SEnumEntry( QPainterPath::CurveToElement,     "CurveTo"     ),
    /*  3 */ SEnumEntry( QPainterPath::CurveToDataElement, "CurveToData" )
};

//------------------------------------------------------------------------------
/*! @brief Converts the given QPainterPath::ElementType enum value into a
           human readable string.

    @param [in] i_type
       Element type (QPainterPath::ElementType) to be converted.

    @return String representation of the element type.
*/
QString ZS::Draw::qPainterPathElemType2Str( int i_type )
//------------------------------------------------------------------------------
{
    return SEnumEntry::enumerator2Str( s_arEnumStrPainterPathElemType, _ZSArrLen(s_arEnumStrPainterPathElemType), i_type );
}

//------------------------------------------------------------------------------
/*! @brief Converts the given (simplified) painter path into a human readable
           string listing all of its elements mapped to scene coordinates.

    @param [in] i_pGraphObj
        Graphics item used to map the painter path element coordinates
        (which are in item coordinates) to scene coordinates.
    @param [in] i_painterPath
        Painter path to be converted. The path is simplified before being
        converted.

    @return String containing the number of elements followed by a
            comma separated list of the element type and position (in scene
            coordinates) of each element.
*/
QString ZS::Draw::qPainterPath2Str( QGraphicsItem* i_pGraphObj, const QPainterPath& i_painterPath )
//------------------------------------------------------------------------------
{
    QString str;
    QPainterPath painterPatherSimplified = i_painterPath.simplified();
    str = "[" + QString::number(painterPatherSimplified.elementCount()) + "]";
    if (painterPatherSimplified.elementCount() > 0) {
        str += "(";
        for (int idx = 0; idx < painterPatherSimplified.elementCount(); idx++) {
            if (idx > 0) str += ", ";
            QPainterPath::Element elem = painterPatherSimplified.elementAt(idx);
            QPointF ptElem = i_pGraphObj->mapToScene(QPointF(elem.x, elem.y));
            QString strElem = qPainterPathElemType2Str(elem.type) + " {" + qPoint2Str(ptElem) + "}";
            str += "[" + QString::number(idx) + "] {" + strElem + "}";
        }
        str += ")";
    }
    return str;
}


/*==============================================================================
QTransform
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Converts the given QTransform::TransformationType bit mask into a
           human readable, pipe separated string (e.g. "Translate|Rotate").

    @param [in] i_type
        Bit mask of transformation types (QTransform::TransformationType) to
        be converted.

    @return String representation of the transformation type(s), or "None" if
            no transformation type bit is set.
*/
QString ZS::Draw::qTransformationType2Str( int i_type )
//------------------------------------------------------------------------------
{
    QString str;

    if (i_type == QTransform::TxNone) {
        str = "None";
    }
    else /*if (i_type != QTransform::TxNone)*/ {
        if (i_type & QTransform::TxTranslate) {
            str = "Translate";
        }
        if( i_type & QTransform::TxScale ) {
            if( !str.isEmpty() ) {
                str += "|";
            }
            str += "Scale";
        }
        if( i_type & QTransform::TxRotate ) {
            if( !str.isEmpty() ) {
                str += "|";
            }
            str += "Rotate";
        }
        if( i_type & QTransform::TxShear ) {
            if( !str.isEmpty() ) {
                str += "|";
            }
            str += "Shear";
        }
        if( i_type & QTransform::TxProject ) {
            if( !str.isEmpty() ) {
                str += "|";
            }
            str += "Project";
        }
    }
    return str;
}

//------------------------------------------------------------------------------
/*! @brief Converts the given transformation matrix into a human readable list
           of formulas describing the transformation.

    The returned string list contains the type of the transformation (idx 0),
    the formula to calculate x' (idx 1) and the formula to calculate y' (idx 2).
    If the transformation is not affine, the formula to calculate w' (idx 3) and
    two additional entries indicating that x' and y' have to be divided by w'
    (idx 4 and 5) are appended.

    @param [in] i_transform
        Transformation matrix to be converted.

    @return String list with the formulas describing the transformation (see
            above).
*/
QStringList ZS::Draw::qTransformation2StrList( const QTransform& i_transform )
//------------------------------------------------------------------------------
{
    QStringList strlst;

    QString strType = qTransformationType2Str(i_transform.type());
    QString strFormula;

    /*
        m11 m12 m13
        m21 m22 m23
        m31 m32 m33

    Affine:
        x' = m11*x + m21*y + m31;
        y' = m22*y + m12*x + m32;

    Not Affine:
        w' = m32*x + m23*y + m33
        x' = x' / w'
        y' = y' / w'
    */

    QString strm11 = QString::number(fabs(i_transform.m11())); // = scale X (without rotation)
    QString strm12 = QString::number(fabs(i_transform.m12()));
    QString strm13 = QString::number(fabs(i_transform.m13()));
    QString strm21 = QString::number(fabs(i_transform.m21()));
    QString strm22 = QString::number(fabs(i_transform.m22())); // = scale Y (without rotation)
    QString strm23 = QString::number(fabs(i_transform.m23()));
    QString strm31 = QString::number(fabs(i_transform.m31())); // = dx
    QString strm32 = QString::number(fabs(i_transform.m32())); // = dy
    QString strm33 = QString::number(fabs(i_transform.m33()));

    strlst << strType; // Idx 0

    strFormula = "x' = ";

    if( i_transform.m11() > 0.0 ) {
        strFormula += strm11 + "*x";
    }
    else if( i_transform.m11() < 0.0 ) {
        strFormula += "-" + strm11 + "*x";
    }
    if( i_transform.m21() > 0.0 ) {
        strFormula += " + " + strm21 + "*y";
    }
    else if( i_transform.m21() < 0.0 ) {
        strFormula += " - " + strm21 + "*y";
    }
    if( i_transform.m31() > 0.0 ) {
        strFormula += " + " + strm31;
    }
    else if( i_transform.m31() < 0.0 ) {
        strFormula += " - " + strm31;
    }
    strlst << strFormula; // Idx 1

    strFormula = "y' = ";

    if( i_transform.m22() > 0.0 ) {
        strFormula += strm22 + "*y";
    }
    else if( i_transform.m22() < 0.0 ) {
        strFormula += "-" + strm22 + "*y";
    }
    if( i_transform.m12() > 0.0 ) {
        strFormula += " + " + strm12 + "*x";
    }
    else if( i_transform.m12() < 0.0 ) {
        strFormula += " - " + strm12 + "*x";
    }
    if( i_transform.m32() > 0.0 ) {
        strFormula += " + " + strm32;
    }
    else if( i_transform.m32() < 0.0 ) {
        strFormula += " - " + strm32;
    }

    strlst << strFormula; // Idx 2

    if( !i_transform.isAffine() ) {
        strFormula = "w' = ";

        if( i_transform.m32() > 0.0 ) {
            strFormula += strm32 + "*x";
        }
        else if( i_transform.m32() < 0.0 ) {
            strFormula += "-" + strm32 + "*x";
        }
        if( i_transform.m23() > 0.0 ) {
            strFormula += " + " + strm23 + "*y";
        }
        else if( i_transform.m23() < 0.0 ) {
            strFormula += " - " + strm23 + "*y";
        }
        if( i_transform.m33() > 0.0 ) {
            strFormula += " + " + strm33;
        }
        else if( i_transform.m33() < 0.0 ) {
            strFormula += " - " + strm33;
        }
        strlst << strFormula; // Idx 3

        strlst << "x' /= w'"; // Idx 4
        strlst << "y' /= w'"; // Idx 5
    }

    return strlst;

} // qTransformation2StrList


/*==============================================================================
QGraphicsItem::GraphicsItemChange
==============================================================================*/

const ZS::System::SEnumEntry s_arEnumStrGraphicsItemChange[] =
{
    /*  0 */ SEnumEntry( QGraphicsItem::ItemPositionChange, "PositionChange" ),
    /*  1 */ SEnumEntry( 1 /*QGraphicsItem::ItemMatrixChange*/, "MatrixChange" ),
    /*  2 */ SEnumEntry( QGraphicsItem::ItemVisibleChange, "VisibleChange" ),
    /*  3 */ SEnumEntry( QGraphicsItem::ItemEnabledChange, "EnabledChange" ),
    /*  4 */ SEnumEntry( QGraphicsItem::ItemSelectedChange, "SelectedChange" ),
    /*  5 */ SEnumEntry( QGraphicsItem::ItemParentChange, "ParentChange" ),
    /*  6 */ SEnumEntry( QGraphicsItem::ItemChildAddedChange, "ChildAddedChange" ),
    /*  7 */ SEnumEntry( QGraphicsItem::ItemChildRemovedChange, "ChildRemovedChange" ),
    /*  8 */ SEnumEntry( QGraphicsItem::ItemTransformChange, "TransformChange" ),
    /*  9 */ SEnumEntry( QGraphicsItem::ItemPositionHasChanged, "PositionHasChanged" ),
    /* 10 */ SEnumEntry( QGraphicsItem::ItemTransformHasChanged, "TransformHasChanged" ),
    /* 11 */ SEnumEntry( QGraphicsItem::ItemSceneChange, "SceneChange" ),
    /* 12 */ SEnumEntry( QGraphicsItem::ItemVisibleHasChanged, "VisibleHasChanged" ),
    /* 13 */ SEnumEntry( QGraphicsItem::ItemEnabledHasChanged, "EnabledHasChanged" ),
    /* 14 */ SEnumEntry( QGraphicsItem::ItemSelectedHasChanged, "SelectedHasChanged" ),
    /* 15 */ SEnumEntry( QGraphicsItem::ItemParentHasChanged, "ParentHasChanged" ),
    /* 16 */ SEnumEntry( QGraphicsItem::ItemSceneHasChanged, "SceneHasChanged" ),
    /* 17 */ SEnumEntry( QGraphicsItem::ItemCursorChange, "CursorChange" ),
    /* 18 */ SEnumEntry( QGraphicsItem::ItemCursorHasChanged, "CursorHasChanged" ),
    /* 19 */ SEnumEntry( QGraphicsItem::ItemToolTipChange, "ToolTipChange" ),
    /* 20 */ SEnumEntry( QGraphicsItem::ItemToolTipHasChanged, "ToolTipHasChanged" ),
    /* 21 */ SEnumEntry( QGraphicsItem::ItemFlagsChange, "FlagsChange" ),
    /* 22 */ SEnumEntry( QGraphicsItem::ItemFlagsHaveChanged, "FlagsHaveChanged" ),
    /* 23 */ SEnumEntry( QGraphicsItem::ItemZValueChange, "ZValueChange" ),
    /* 24 */ SEnumEntry( QGraphicsItem::ItemZValueHasChanged, "ZValueHasChanged" ),
    /* 25 */ SEnumEntry( QGraphicsItem::ItemOpacityChange, "OpacityChange" ),
    /* 26 */ SEnumEntry( QGraphicsItem::ItemOpacityHasChanged, "OpacityHasChanged" ),
    /* 27 */ SEnumEntry( QGraphicsItem::ItemScenePositionHasChanged, "ScenePositionHasChanged" ),
    #if QT_VERSION >= 0x040700
    /* 28 */ SEnumEntry( QGraphicsItem::ItemRotationChange, "RotationChange" ),
    /* 29 */ SEnumEntry( QGraphicsItem::ItemRotationHasChanged, "RotationHasChanged" ),
    /* 30 */ SEnumEntry( QGraphicsItem::ItemScaleChange, "ScaleChange" ),
    /* 31 */ SEnumEntry( QGraphicsItem::ItemScaleHasChanged, "ScaleHasChanged" ),
    /* 32 */ SEnumEntry( QGraphicsItem::ItemTransformOriginPointChange, "TransformOriginPointChange" ),
    /* 33 */ SEnumEntry( QGraphicsItem::ItemTransformOriginPointHasChanged, "TransformOriginPointHasChanged" )
    #else
    /* 28 */ SEnumEntry( 28, "28" )
    #endif
};

//------------------------------------------------------------------------------
/*! @brief Converts the given QGraphicsItem::GraphicsItemChange enum value
           together with the associated value into a human readable string.

    Depending on the given change type the value is converted differently
    (e.g. as boolean, as graphics item flags, as path of the linked graph obj
    or drawing scene, as point, as transformation or simply as string).

    @param [in] i_change
        Change type (QGraphicsItem::GraphicsItemChange) that occurred.
    @param [in] i_value
        Value associated with the change.
    @param [in] i_bIncludeChange
        If true, the change type itself is included in the returned string.

    @return String representation of the change type and/or its value.
*/
QString ZS::Draw::qGraphicsItemChange2Str(int i_change, const QVariant& i_value, bool i_bIncludeChange)
//------------------------------------------------------------------------------
{
    QString str;
    if (i_bIncludeChange) {
        str = SEnumEntry::enumerator2Str(
            s_arEnumStrGraphicsItemChange, _ZSArrLen(s_arEnumStrGraphicsItemChange), i_change);
    }
    if (!str.isEmpty()) str += ", ";
    #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    str += qVariantType2Str(i_value.type());
    #else
    str += qVariantType2Str(i_value.typeId());
    #endif
    if (((i_change == QGraphicsItem::ItemEnabledChange) || (i_change == QGraphicsItem::ItemEnabledHasChanged))
     || ((i_change == QGraphicsItem::ItemSelectedChange) || (i_change == QGraphicsItem::ItemSelectedHasChanged))
     || ((i_change == QGraphicsItem::ItemVisibleChange) || (i_change == QGraphicsItem::ItemVisibleHasChanged))) {
        str += " {" + bool2Str(i_value.toBool()) + "}";
    }
    else if ((i_change == QGraphicsItem::ItemFlagsChange) || (i_change == QGraphicsItem::ItemFlagsHaveChanged)) {
        str += " {" + qGraphicsItemFlags2Str(static_cast<QGraphicsItem::GraphicsItemFlags>(i_value.toUInt())) + "}";
    }
    else if ((i_change == QGraphicsItem::ItemParentChange) || (i_change == QGraphicsItem::ItemParentHasChanged)
          || (i_change == QGraphicsItem::ItemChildAddedChange) || (i_change == QGraphicsItem::ItemChildRemovedChange)) {
        QGraphicsItem* pGraphicsItem = i_value.value<QGraphicsItem*>();
        if (pGraphicsItem != nullptr) {
            CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pGraphicsItem);
            str += " {" + QString(pGraphObj == nullptr ? "null" : pGraphObj->path()) + "}";
        } else {
            str += " {null}";
        }
    }
    else if ((i_change == QGraphicsItem::ItemSceneChange) || (i_change == QGraphicsItem::ItemSceneHasChanged)) {
        QGraphicsScene* pGraphicsScene = i_value.value<QGraphicsScene*>();
        if (pGraphicsScene != nullptr) {
            CDrawingScene* pDrawingScene = dynamic_cast<CDrawingScene*>(pGraphicsScene);
            str += " {" + QString(pDrawingScene == nullptr ? "null" : pDrawingScene->objectName()) + "}";
        } else {
            str += " {null}";
        }
    }
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    if (i_value.type() == QVariant::Point) {
        str += " {" + qPoint2Str(i_value.toPoint()) + "}";
    } else if (i_value.type() == QVariant::PointF) {
        str += " {" + qPoint2Str(i_value.toPointF()) + "}";
    } else if (i_value.type() == QVariant::Bool) {
        str += " {" + bool2Str(i_value.toBool()) + "}";
    } else if (i_value.type() == QVariant::Transform) {
        str += " {" + qTransformation2StrList(i_value.value<QTransform>()).join(", ") + "}";
    } else if (i_value.type() == QVariant::Cursor) {
        str += " {Pos {" + qPoint2Str(i_value.value<QCursor>().pos()) + "}}";
#else
    if (i_value.typeId() == QMetaType::QPoint) {
        str += " {" + qPoint2Str(i_value.toPoint()) + "}";
    } else if (i_value.typeId() == QMetaType::QPointF) {
        str += " {" + qPoint2Str(i_value.toPointF()) + "}";
    } else if (i_value.typeId() == QMetaType::Bool) {
        str += " {" + bool2Str(i_value.toBool()) + "}";
    } else if (i_value.typeId() == QMetaType::QTransform) {
        str += " {" + qTransformation2StrList(i_value.value<QTransform>()).join(", ") + "}";
    } else if (i_value.typeId() == QMetaType::QCursor) {
        str += " {Pos {" + qPoint2Str(i_value.value<QCursor>().pos()) + "}}";
#endif
    } else {
        QString strVal = i_value.toString();
        str += strVal.isEmpty() ? "" : " {" + strVal + "}";
    }
    return str;
}

//------------------------------------------------------------------------------
/*! @brief Converts the given QGraphicsItem::GraphicsItemFlags into a human
           readable, pipe separated string (e.g. "IsMovable|IsSelectable").

    @param [in] i_flags
        Graphics item flags to be converted.

    @return String representation of the flags set in the given bit mask.
*/
QString ZS::Draw::qGraphicsItemFlags2Str(const QGraphicsItem::GraphicsItemFlags& i_flags)
//------------------------------------------------------------------------------
{
    QString str;
    QGraphicsItem::GraphicsItemFlags flags = i_flags;
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemIsMovable)) {
        if (!str.isEmpty()) str += "|";
        str += "IsMovable";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemIsSelectable)) {
        if (!str.isEmpty()) str += "|";
        str += "IsSelectable";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemIsFocusable)) {
        if (!str.isEmpty()) str += "|";
        str += "IsFocusable";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemClipsToShape)) {
        if (!str.isEmpty()) str += "|";
        str += "ClipsToShape";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemClipsChildrenToShape)) {
        if (!str.isEmpty()) str += "|";
        str += "ClipsChildrenToShape";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemIgnoresTransformations)) {
        if (!str.isEmpty()) str += "|";
        str += "IgnoresTransformations";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemIgnoresParentOpacity)) {
        if (!str.isEmpty()) str += "|";
        str += "IgnoresParentOpacity";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemDoesntPropagateOpacityToChildren)) {
        if (!str.isEmpty()) str += "|";
        str += "DoesntPropagateOpacityToChildren";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemStacksBehindParent)) {
        if (!str.isEmpty()) str += "|";
        str += "StacksBehindParent";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemUsesExtendedStyleOption)) {
        if (!str.isEmpty()) str += "|";
        str += "UsesExtendedStyleOption";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemHasNoContents)) {
        if (!str.isEmpty()) str += "|";
        str += "HasNoContents";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemSendsGeometryChanges)) {
        if (!str.isEmpty()) str += "|";
        str += "SendsGeometryChanges";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemAcceptsInputMethod)) {
        if (!str.isEmpty()) str += "|";
        str += "AcceptsInputMethod";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemNegativeZStacksBehindParent)) {
        if (!str.isEmpty()) str += "|";
        str += "NegativeZStacksBehindParent";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemIsPanel)) {
        if (!str.isEmpty()) str += "|";
        str += "IsPanel";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemIsFocusScope)) {
        if (!str.isEmpty()) str += "|";
        str += "IsFocusScope";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemSendsScenePositionChanges)) {
        if (!str.isEmpty()) str += "|";
        str += "SendsScenePositionChanges";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemStopsClickFocusPropagation)) {
        if (!str.isEmpty()) str += "|";
        str += "StopsClickFocusPropagation";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemStopsFocusHandling)) {
        if (!str.isEmpty()) str += "|";
        str += "StopsFocusHandling";
    }
    if (flags.testFlag(QGraphicsItem::GraphicsItemFlag::ItemContainsChildrenInShape)) {
        if (!str.isEmpty()) str += "|";
        str += "ContainsChildrenInShape";
    }
    return str;
}

/*==============================================================================
QGraphicsItem::Type
==============================================================================*/

const SEnumEntry s_arEnumStrGraphicsItemType[] =
{
    SEnumEntry(0, "? (0)"),
    SEnumEntry(1, "? (1)"),
    SEnumEntry(2, "Path"),
    SEnumEntry(3, "Rect"),
    SEnumEntry(4, "Ellipse"),
    SEnumEntry(5, "Polygon"),
    SEnumEntry(6, "Line"),
    SEnumEntry(7, "Pixmap"),
    SEnumEntry(8, "Text"),
    SEnumEntry(9, "SimpleText"),
    SEnumEntry(10, "Group")
};

//------------------------------------------------------------------------------
/*! @brief Converts the given QGraphicsItem::Type into a human readable string.

    @param [in] i_type
        Graphics item type to be converted. May also be QGraphicsItem::UserType
        or any value defined by a derived class.

    @return String representation of the graphics item type.
*/
QString ZS::Draw::qGraphicsItemType2Str(int i_type)
//------------------------------------------------------------------------------
{
    if (i_type >= 0 && i_type < _ZSArrLen(s_arEnumStrGraphicsItemType)) {
        return SEnumEntry::enumerator2Str(s_arEnumStrGraphicsItemType, _ZSArrLen(s_arEnumStrGraphicsItemType), i_type);
    }
    else if (i_type == QGraphicsItem::UserType) {
        return "User";
    }
    else {
        return "? (" + QString::number(i_type) + ")";
    }
}

/*==============================================================================
QGraphicsItem::QGraphicsSceneEvents
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Checks whether the given event is a QGraphicsSceneEvent.

    @param [in] i_pEv
        Event to be checked.

    @return true if the event can be dynamically casted to a
            QGraphicsSceneEvent, false otherwise.
*/
bool ZS::Draw::isGraphicsSceneEvent( QEvent* i_pEv )
//------------------------------------------------------------------------------
{
    return (dynamic_cast<QGraphicsSceneEvent*>(i_pEv) != nullptr);
}

//------------------------------------------------------------------------------
/*! @brief Converts the given graphics scene event into a human readable string.

    @param [in] i_pEv
        Event to be converted.

    @return String containing the event type and whether the event has been
            accepted.
*/
QString ZS::Draw::qGraphicsSceneEvent2Str( QGraphicsSceneEvent* i_pEv )
//------------------------------------------------------------------------------
{
    return "Type: " + qEventType2Str(i_pEv->type()) + ", Accepted: " + bool2Str(i_pEv->isAccepted());
}

//------------------------------------------------------------------------------
/*! @brief Checks whether the given event is a QGraphicsSceneDragDropEvent.

    @param [in] i_pEv
        Event to be checked.

    @return true if the event can be dynamically casted to a
            QGraphicsSceneDragDropEvent, false otherwise.
*/
bool ZS::Draw::isGraphicsSceneDragDropEvent( QEvent* i_pEv )
//------------------------------------------------------------------------------
{
    return (dynamic_cast<QGraphicsSceneDragDropEvent*>(i_pEv) != nullptr);
}

//------------------------------------------------------------------------------
/*! @brief Converts the given graphics scene drag and drop event into a human
           readable string.

    @param [in] i_pEv
        Event to be converted.
    @param [in] i_bIncludeMimeData
        If true, the mime data carried by the event is included in the
        returned string.

    @return String containing the event's position, buttons, modifiers,
            possible and proposed drop actions and, if requested, its mime data.
*/
QString ZS::Draw::qGraphicsSceneDragDropEvent2Str( QGraphicsSceneDragDropEvent* i_pEv, bool i_bIncludeMimeData )
//------------------------------------------------------------------------------
{
    QString str = qGraphicsSceneEvent2Str(i_pEv) +
        ", Pos {" + qPoint2Str(i_pEv->pos()) + "}" +
        ", ScenePos {" + qPoint2Str(i_pEv->scenePos()) + "}" +
        ", ScreenPos {" + qPoint2Str(i_pEv->screenPos()) + "}" +
        ", Buttons {" + qMouseButtons2Str(i_pEv->buttons()) + "}" +
        ", KeyboardModifiers {" + qKeyboardModifiers2Str(i_pEv->modifiers()) + "}" +
        ", PossibleActions {" + qDropActions2Str(i_pEv->possibleActions()) +
        ", DropAction: " + qDropAction2Str(i_pEv->dropAction()) +
        ", ProposedAction: " + qDropAction2Str(i_pEv->proposedAction());
    if (i_bIncludeMimeData) {
        str += ", MimeData {" + qMimeData2Str(i_pEv->mimeData()) + "}";
    }
    return str;
}

//------------------------------------------------------------------------------
/*! @brief Checks whether the given event is a QGraphicsSceneHoverEvent.

    @param [in] i_pEv
        Event to be checked.

    @return true if the event can be dynamically casted to a
            QGraphicsSceneHoverEvent, false otherwise.
*/
bool ZS::Draw::isGraphicsSceneHoverEvent( QEvent* i_pEv )
//------------------------------------------------------------------------------
{
    return (dynamic_cast<QGraphicsSceneHoverEvent*>(i_pEv) != nullptr);
}

//------------------------------------------------------------------------------
/*! @brief Converts the given graphics scene hover event into a human readable
           string.

    @param [in] i_pEv
        Event to be converted.

    @return String containing the event's current and last position (in item,
            scene and screen coordinates) and the keyboard modifiers.
*/
QString ZS::Draw::qGraphicsSceneHoverEvent2Str( QGraphicsSceneHoverEvent* i_pEv )
//------------------------------------------------------------------------------
{
    return qGraphicsSceneEvent2Str(i_pEv) +
        ", Pos {{" + qPoint2Str(i_pEv->pos()) + "}, " + ", Last {" + qPoint2Str(i_pEv->lastPos()) + "}}" +
        ", ScenePos {{" + qPoint2Str(i_pEv->scenePos()) + "}, Last {" + qPoint2Str(i_pEv->lastScenePos()) + "}}" +
        ", ScreenPos {{" + qPoint2Str(i_pEv->screenPos()) + "}, Last {" + qPoint2Str(i_pEv->lastScreenPos()) + "}}" +
        ", Modifiers: " + qKeyboardModifiers2Str(i_pEv->modifiers());
}

//------------------------------------------------------------------------------
/*! @brief Checks whether the given event is a QGraphicsSceneMouseEvent.

    @param [in] i_pEv
        Event to be checked.

    @return true if the event can be dynamically casted to a
            QGraphicsSceneMouseEvent, false otherwise.
*/
bool ZS::Draw::isGraphicsSceneMouseEvent( QEvent* i_pEv )
//------------------------------------------------------------------------------
{
    return (dynamic_cast<QGraphicsSceneMouseEvent*>(i_pEv) != nullptr);
}

//------------------------------------------------------------------------------
/*! @brief Converts the given graphics scene mouse event into a human readable
           string.

    @param [in] i_pEv
        Event to be converted.

    @return String containing the event's position (in item, scene and screen
            coordinates), the button that caused the event, the currently
            pressed buttons and the keyboard modifiers.
*/
QString ZS::Draw::qGraphicsSceneMouseEvent2Str( QGraphicsSceneMouseEvent* i_pEv )
//------------------------------------------------------------------------------
{
    return qGraphicsSceneEvent2Str(i_pEv) +
        ", Pos {" + qPoint2Str(i_pEv->pos()) + "}" +
        ", ScenePos {" + qPoint2Str(i_pEv->scenePos()) + "}" +
        ", ScreenPos {" + qPoint2Str(i_pEv->screenPos()) + "}" +
        ", Button: " + qMouseButton2Str(i_pEv->button()) +
        ", Buttons: " + qMouseButtons2Str(i_pEv->buttons()) +
        ", Modifiers: " + qKeyboardModifiers2Str(i_pEv->modifiers());
}

//------------------------------------------------------------------------------
/*! @brief Checks whether the given event is a QGraphicsSceneResizeEvent.

    @param [in] i_pEv
        Event to be checked.

    @return true if the event can be dynamically casted to a
            QGraphicsSceneResizeEvent, false otherwise.
*/
bool ZS::Draw::isGraphicsSceneResizeEvent( QEvent* i_pEv )
//------------------------------------------------------------------------------
{
    return (dynamic_cast<QGraphicsSceneResizeEvent*>(i_pEv) != nullptr);
}

//------------------------------------------------------------------------------
/*! @brief Converts the given graphics scene resize event into a human
           readable string.

    @param [in] i_pEv
        Event to be converted.

    @return String containing the event's new and old size.
*/
QString ZS::Draw::qGraphicsSceneResizeEvent2Str( QGraphicsSceneResizeEvent* i_pEv )
//------------------------------------------------------------------------------
{
    return qGraphicsSceneEvent2Str(i_pEv) +
        ", NewSize {" + qSize2Str(i_pEv->newSize()) + "}" +
        ", OldSize {" + qSize2Str(i_pEv->oldSize()) + "}";
}

//------------------------------------------------------------------------------
/*! @brief Checks whether the given event is a QGraphicsSceneContextMenuEvent.

    @param [in] i_pEv
        Event to be checked.

    @return true if the event can be dynamically casted to a
            QGraphicsSceneContextMenuEvent, false otherwise.
*/
bool ZS::Draw::isGraphicsSceneContextMenuEvent( QEvent* i_pEv )
//------------------------------------------------------------------------------
{
    return (dynamic_cast<QGraphicsSceneContextMenuEvent*>(i_pEv) != nullptr);
}

//------------------------------------------------------------------------------
/*! @brief Converts the given context menu event reason into a human readable
           string.

    @param [in] i_reason
        Reason (QGraphicsSceneContextMenuEvent::Reason) to be converted.

    @return String representation of the reason, or "? (<value>)" if the
            reason is out of range.
*/
QString ZS::Draw::qGraphicsSceneContextMenuEventReason2Str( QGraphicsSceneContextMenuEvent::Reason i_reason )
//------------------------------------------------------------------------------
{
    const SEnumEntry s_arEnumStrReasons[] =
    {
        SEnumEntry(QGraphicsSceneContextMenuEvent::Mouse, "Mouse"),
        SEnumEntry(QGraphicsSceneContextMenuEvent::Keyboard, "Keyboard"),
        SEnumEntry(QGraphicsSceneContextMenuEvent::Other, "Other")
    };
    if (i_reason >= 0 && i_reason < _ZSArrLen(s_arEnumStrReasons)) {
        return SEnumEntry::enumerator2Str(s_arEnumStrReasons, _ZSArrLen(s_arEnumStrReasons), i_reason);
    }
    return "? (" + QString::number(i_reason) + ")";
}

//------------------------------------------------------------------------------
/*! @brief Converts the given context menu event into a human readable string.

    @param [in] i_pEv
        Event to be converted.

    @return String containing the event's position (in item, scene and screen
            coordinates) and the reason the context menu event has been
            triggered.
*/
QString ZS::Draw::qGraphicsSceneContextMenuEvent2Str( QGraphicsSceneContextMenuEvent* i_pEv )
//------------------------------------------------------------------------------
{
    return qGraphicsSceneEvent2Str(i_pEv) +
        ", Pos {" + qPoint2Str(i_pEv->pos()) + "}" +
        ", ScenePos {" + qPoint2Str(i_pEv->scenePos()) + "}" +
        ", ScreenPos {" + qPoint2Str(i_pEv->screenPos()) + "}" +
        ", Reason {" + qGraphicsSceneContextMenuEventReason2Str(i_pEv->reason()) + "}";
}

/*******************************************************************************
exported methods implementation
*******************************************************************************/

//------------------------------------------------------------------------------
/*! @brief Returns the polygon points to draw an arrow head at the line end.

    The direction of the arrow head depends on whether the arrow should be shown
    at the line start (P1) or line end (P2). To draw an arrow head a polygon with
    either 3 or 4 points is used.
    The arrow head may be styled with a

    - FillStyle (NoFill, SolidPattern),
    - Width (Thin, Medium, Wide),
    - Length (Short, Medium, Long),
    - a BaseLine.

    Base line types for the arrow head:

        Note:  - Vertical lines are lines on the X-axis rotated by 90°
               - Polygons are closed polylines
               - See also EArrowHeadBaseLineType in DrawCommon on how
                 the points Pt .. Pt4 are counted.

         NoLine           Normal         Indented
        (Polyline)       (Polygon)      (Polygon)

           Pt2             Pt2             Pt2
            ^               ^               ^
           /|\             / \             / \
          / | \           /   \           /Pt4\
         /  |  \         /     \         /  ^  \
        /   |   \       /_______\       /__/ \__\
      Pt1   |   Pt3   Pt1   |   Pt3   Pt1   |   Pt3
            |               |               |
            |               |               |

    The figure below shows the line end polygons for the base line type indented.
    For the base line types NoLine or Normal Pt3 is at position of Pt4 and there
    is no Pt4.

                           |--Width--|
                               Pt2
         Line Start (P1)        ^                    ---
                               / \                    |
                              /   \                 Length
                             / Pt4 \                  |
                            /__/|\__\ BaseLine      ---
                          Pt1   |   Pt3
                                |
                                |
                          Pt3__ | __Pt1 BaseLine
                            \  \|/  /
                             \ Pt4 /
                              \   /
                               \ /
         Line End (P2)          '
                               Pt2

    @param [in] i_line
        Line for which the polygon points should be calculated.
    @param [in] i_drawSettings
        The draw settings contain the styling for the arrow heads.
    @param [out] i_pplgLineStart
        If not nullptr the polygon points for the arrow head at the line start
        point (P1) are calculated and stored in the passed polygon.
    @param [out] i_pplgLineEnd
        If not nullptr the polygon points for the arrow head at the line end
        point (P2) are calculated and stored in the passed polygon.
*/
void ZS::Draw::getLineEndArrowPolygons(
    const QLineF& i_line,
    const CDrawSettings& i_drawSettings,
    QPolygonF* i_pplgLineStart,
    QPolygonF* i_pplgLineEnd )
//------------------------------------------------------------------------------
{
    if ((i_drawSettings.lineEndStyle(ELinePoint::Start) != ELineEndStyle::Normal)
     || (i_drawSettings.lineEndStyle(ELinePoint::End) != ELineEndStyle::Normal))
    {
        double fdx = i_line.dx();
        double fdy = i_line.dy();
        double flen = i_line.length();

        double fAngle_rad = 0.0;
        if (fabs(flen) > 0.0) {
            fAngle_rad = acos(fdx/flen);
        }
        // Right of y axis ..
        if (fdx >= 0.0) {
            // "Above" x axis ( 1. quadrant, angle returned by acos: 0° <= f <= 90°) ..
            if (fdy <= 0.0) {
            }
            // "Below" x axis ( 2. quadrant, angle returned by acos: 90° <= f <= 180°) ..
            else {
                fAngle_rad *= -1.0;
            }
        }
        // Left of y axis ..
        else {
            // "Above" x axis ( 3. quadrant, angle returned by acos: 0° <= f <= 90°) ..
            if (fdy <= 0.0) {
            }
            // "Below" x axis ( 4. quadrant, angle returned by acos: 90° <= f <= 180°) ..
            else {
                fAngle_rad *= -1.0;
            }
        }

        #ifdef _DEBUG
        //double fAngle_deg = 360.0*fAngle_rad/Math::c_f2PI;
        #endif

        for (CEnumLinePoint linePoint = 0; linePoint < CEnumLinePoint::count(); linePoint++) {
            CEnumArrowHeadWidth width = i_drawSettings.arrowHeadWidth(linePoint);
            CEnumArrowHeadLength length = i_drawSettings.arrowHeadLength(linePoint);
            CEnumArrowHeadBaseLineType baseLineType = i_drawSettings.arrowHeadBaseLineType(linePoint);
            QPointF pt;

            if ((linePoint == ELinePoint::Start) && (i_pplgLineStart != nullptr)) {
                pt.setX(i_line.p1().x() + (arrowHeadLength2dx(length)-1.0));
                pt.setY(i_line.p1().y() + (arrowHeadWidth2dy(width)-1.0)/2.0);
                pt = rotatePoint(i_line.p1(), pt, fAngle_rad);
                *i_pplgLineStart = QPolygonF({pt}); // Pt1

                i_pplgLineStart->append(i_line.p1()); // Pt2

                pt.setX(i_line.p1().x() + (arrowHeadLength2dx(length)-1.0));
                pt.setY(i_line.p1().y() - (arrowHeadWidth2dy(width)-1.0)/2.0);
                pt = rotatePoint(i_line.p1(), pt, fAngle_rad);
                i_pplgLineStart->append(pt); // Pt3

                if (baseLineType == EArrowHeadBaseLineType::Indented) {
                    pt.setX(i_line.p1().x() + arrowHeadLength2dx(length)/2.0);
                    pt.setY(i_line.p1().y());
                    pt = rotatePoint(i_line.p1(), pt, fAngle_rad);
                    i_pplgLineStart->append(pt); // Pt4
                }
            }
            else if ((linePoint == ELinePoint::End) && (i_pplgLineEnd != nullptr)) {
                pt.setX(i_line.p2().x() - (arrowHeadLength2dx(length)-1.0));
                pt.setY(i_line.p2().y() - (arrowHeadWidth2dy(width)-1.0)/2.0);
                pt = rotatePoint(i_line.p2(), pt, fAngle_rad);
                *i_pplgLineEnd = QPolygonF({pt}); // Pt1

                i_pplgLineEnd->append(i_line.p2()); // Pt2

                pt.setX(i_line.p2().x() - (arrowHeadLength2dx(length)-1.0));
                pt.setY(i_line.p2().y() + (arrowHeadWidth2dy(width)-1.0)/2.0);
                pt = rotatePoint(i_line.p2(), pt, fAngle_rad);
                i_pplgLineEnd->append(pt); // Pt3

                if (baseLineType == EArrowHeadBaseLineType::Indented) {
                    pt.setX(i_line.p2().x() - arrowHeadLength2dx(length)/2.0);
                    pt.setY(i_line.p2().y());
                    pt = rotatePoint(i_line.p2(), pt, fAngle_rad);
                    i_pplgLineEnd->append(pt); // Pt4
                }
            }
        }
    } // if( i_drawSettings.lineEndStyle(ELinePoint::Start) != ELineEndStyle::Normal ..
} // getLineEndArrowPolygons

////------------------------------------------------------------------------------
//QRectF ZS::Draw::resizeRect(
//    const QRectF& i_rect,
//    const CEnumSelectionPoint& i_selPt,
//    const QPointF& i_ptSel,
//    CEnumSelectionPoint* o_pSelPt )
////------------------------------------------------------------------------------
//{
//    CEnumSelectionPoint selPt = i_selPt;
//
//    QRectF rctResult = i_rect;
//
//    double fXPos = i_ptSel.x();
//    double fYPos = i_ptSel.y();
//
//    switch (i_selPt.enumerator()) {
//        case ESelectionPoint::TopLeft: {
//            // Moved right and below right bottom corner ..
//            if (fXPos > rctResult.right() && fYPos > rctResult.bottom()) {
//                rctResult.setLeft(rctResult.right());
//                rctResult.setRight(fXPos);
//                rctResult.setTop(rctResult.bottom());
//                rctResult.setBottom(fYPos);
//                selPt = ESelectionPoint::BottomRight;
//            }
//            // Moved right of right border ..
//            else if (fXPos > rctResult.right()) {
//                rctResult.setLeft(rctResult.right());
//                rctResult.setRight(fXPos);
//                rctResult.setTop(fYPos);
//                selPt = ESelectionPoint::TopRight;
//            }
//            // Moved below bottom border ..
//            else if (fYPos > rctResult.bottom()) {
//                rctResult.setLeft(fXPos);
//                rctResult.setTop(rctResult.bottom());
//                rctResult.setBottom(fYPos);
//                selPt = ESelectionPoint::BottomLeft;
//            }
//            // If the bounding rectangle don't need to be twisted ...
//            else {
//                rctResult.setLeft(fXPos);
//                rctResult.setTop(fYPos);
//            }
//            break;
//        }
//        case ESelectionPoint::BottomLeft: {
//            // Moved right and above right top corner ..
//            if (fXPos > rctResult.right() && fYPos < rctResult.top()) {
//                rctResult.setLeft(rctResult.right());
//                rctResult.setRight(fXPos);
//                rctResult.setBottom(rctResult.top());
//                rctResult.setTop(fYPos);
//                selPt = ESelectionPoint::TopRight;
//            }
//            // Moved right of right border ..
//            else if (fXPos > rctResult.right()) {
//                rctResult.setLeft(rctResult.right());
//                rctResult.setRight(fXPos);
//                rctResult.setBottom(fYPos);
//                selPt = ESelectionPoint::BottomRight;
//            }
//            // Moved above top border ..
//            else if (fYPos < rctResult.top()) {
//                rctResult.setLeft(fXPos);
//                rctResult.setBottom(rctResult.top());
//                rctResult.setTop(fYPos);
//                selPt = ESelectionPoint::TopLeft;
//            }
//            // If the bounding rectangle don't need to be twisted ...
//            else {
//                rctResult.setLeft(fXPos);
//                rctResult.setBottom(fYPos);
//            }
//            break;
//        }
//        case ESelectionPoint::TopRight: {
//            // Moved left and below left bottom corner ..
//            if (fXPos < rctResult.left() && fYPos > rctResult.bottom()) {
//                rctResult.setRight(rctResult.left());
//                rctResult.setLeft(fXPos);
//                rctResult.setTop(rctResult.bottom());
//                rctResult.setBottom(fYPos);
//                selPt = ESelectionPoint::BottomLeft;
//            }
//            // Moved left of left border ..
//            else if (fXPos < rctResult.left()) {
//                rctResult.setRight(rctResult.left());
//                rctResult.setLeft(fXPos);
//                rctResult.setTop(fYPos);
//                selPt = ESelectionPoint::TopLeft;
//            }
//            // Moved below bottom border ..
//            else if (fYPos > rctResult.bottom()) {
//                rctResult.setRight(fXPos);
//                rctResult.setTop(rctResult.bottom());
//                rctResult.setBottom(fYPos);
//                selPt = ESelectionPoint::BottomRight;
//            }
//            // If the bounding rectangle don't need to be twisted ...
//            else {
//                rctResult.setRight(fXPos);
//                rctResult.setTop(fYPos);
//            }
//            break;
//        }
//        case ESelectionPoint::BottomRight: {
//            // Moved left and above left top corner ..
//            if (fXPos < rctResult.left() && fYPos < rctResult.top()) {
//                rctResult.setRight(rctResult.left());
//                rctResult.setLeft(fXPos);
//                rctResult.setBottom(rctResult.top());
//                rctResult.setTop(fYPos);
//                selPt = ESelectionPoint::TopLeft;
//            }
//            // Moved left of left border ..
//            else if (fXPos < rctResult.left()) {
//                rctResult.setRight(rctResult.left());
//                rctResult.setLeft(fXPos);
//                rctResult.setBottom(fYPos);
//                selPt = ESelectionPoint::BottomLeft;
//            }
//            // Moved above top border ..
//            else if (fYPos < rctResult.top()) {
//                rctResult.setRight(fXPos);
//                rctResult.setBottom(rctResult.top());
//                rctResult.setTop(fYPos);
//                selPt = ESelectionPoint::TopRight;
//            }
//            // If the bounding rectangle don't need to be twisted ...
//            else {
//                rctResult.setRight(fXPos);
//                rctResult.setBottom(fYPos);
//            }
//            break;
//        }
//        case ESelectionPoint::LeftCenter: {
//            // Moved right of right border ..
//            if (fXPos > rctResult.right()) {
//                rctResult.setLeft(rctResult.right());
//                rctResult.setRight(fXPos);
//                selPt = ESelectionPoint::RightCenter;
//            }
//            // If the bounding rectangle don't need to be twisted ...
//            else {
//                rctResult.setLeft(fXPos);
//            }
//            break;
//        }
//        case ESelectionPoint::RightCenter: {
//            // Moved left of left border ..
//            if (fXPos < rctResult.left()) {
//                rctResult.setRight(rctResult.left());
//                rctResult.setLeft(fXPos);
//                selPt = ESelectionPoint::LeftCenter;
//            }
//            // If the bounding rectangle don't need to be twisted ...
//            else {
//                rctResult.setRight(fXPos);
//            }
//            break;
//        }
//        case ESelectionPoint::TopCenter:
//        {
//            // Moved below bottom border ..
//            if (fYPos > rctResult.bottom()) {
//                rctResult.setTop(rctResult.bottom());
//                rctResult.setBottom(fYPos);
//                selPt = ESelectionPoint::BottomCenter;
//            }
//            // If the bounding rectangle don't need to be twisted ...
//            else {
//                rctResult.setTop(fYPos);
//            }
//            break;
//        }
//        case ESelectionPoint::BottomCenter: {
//            // Moved above top border ..
//            if (fYPos < rctResult.top()) {
//                rctResult.setBottom(rctResult.top());
//                rctResult.setTop(fYPos);
//                selPt = ESelectionPoint::TopCenter;
//            }
//            // If the bounding rectangle don't need to be twisted ...
//            else {
//                rctResult.setBottom(fYPos);
//            }
//            break;
//        }
//        case ESelectionPoint::Center:
//        case ESelectionPoint::RotateTop:
//        case ESelectionPoint::RotateBottom:
//        default:
//        {
//            break;
//        }
//    }
//    if (o_pSelPt != nullptr) {
//        *o_pSelPt = selPt;
//    }
//    return rctResult;
//}

////------------------------------------------------------------------------------
//QPolygonF ZS::Draw::resizePolygon(
//    const QPolygonF& i_plg,
//    const QRectF& i_rctBoundingNew,
//    const QRectF& i_rctBoundingOld )
////------------------------------------------------------------------------------
//{
//    QPolygonF plgResult = i_plg;
//
//    QRectF rctBoundingOld = i_rctBoundingOld;
//
//    if (!rctBoundingOld.isValid()) {
//        rctBoundingOld = plgResult.boundingRect();
//    }
//
//    double fx0Old = rctBoundingOld.left();
//    double fy0Old = rctBoundingOld.top();
//    double fWOld  = fabs(rctBoundingOld.width());
//    double fHOld  = fabs(rctBoundingOld.height());
//
//    double fx0New = i_rctBoundingNew.left();
//    double fy0New = i_rctBoundingNew.top();
//    double fWNew  = fabs(i_rctBoundingNew.width());
//    double fHNew  = fabs(i_rctBoundingNew.height());
//
//    double fScaleX = 1.0;
//    double fScaleY = 1.0;
//
//    if (fWOld > 0.0) {
//        fScaleX = fWNew / fWOld;
//    }
//    if (fHOld > 0.0) {
//        fScaleY = fHNew / fHOld;
//    }
//
//    for (QPointF& pt : plgResult) {
//        double fxdOld = pt.x() - fx0Old;
//        double fydOld = pt.y() - fy0Old;
//        double fxdNew = fScaleX * fxdOld;
//        double fydNew = fScaleY * fydOld;
//        pt.setX(fx0New + fxdNew);
//        pt.setY(fy0New + fydNew);
//        //plgResult[idxPt] = pt;
//    }
//    return plgResult;
//}

//------------------------------------------------------------------------------
/*! @brief Returns the bounding rectangle of the circle defined by its center
           point and radius.
*/
QRectF ZS::Draw::boundingRect(const QPointF& i_pt, double i_fRadius)
//------------------------------------------------------------------------------
{
    return QRectF(i_pt.x()-i_fRadius,  i_pt.y()-i_fRadius, 2.0*i_fRadius, 2.0*i_fRadius);
}

//------------------------------------------------------------------------------
/*! @brief Returns the bounding rectangle of the given line.

    The position of P1 and P2 is not relevant. If P1 would be right or up
    P2 the left top corner of the bounding rectangle is either at P1 or P2.
*/
QRectF ZS::Draw::boundingRect(const QLineF& i_line)
//------------------------------------------------------------------------------
{
    QPolygonF plg = line2Polygon(i_line);
    return plg.boundingRect();
}

//------------------------------------------------------------------------------
/*! @brief Returns the bounding rectangle of the given polygon.

    The position of P1 and P2 is not relevant. If P1 would be right or up
    P2 the left top corner of the bounding rectangle is either at P1 or P2.
*/
QRectF ZS::Draw::boundingRect(const QPolygonF& i_polygon)
//------------------------------------------------------------------------------
{
    return i_polygon.boundingRect();
}


//------------------------------------------------------------------------------
/*! @brief Returns the bounding rectangle of the given graphics items in coordinates
           relative to the given parent group.

    If no parent group is passed (nullptr) the bounding rectangle is returned in
    scene coordinates.
*/
QRectF ZS::Draw::boundingRect(
    const QList<QGraphicsItem*>& i_arpGraphicsItems, QGraphicsItem* i_pGrapicsItemParentGroup)
//------------------------------------------------------------------------------
{
    QVector<CGraphObj*> arpGraphObjChilds;
    for (QGraphicsItem* pGraphicsItemChild : i_arpGraphicsItems) {
        CGraphObj* pGraphObjChild = dynamic_cast<CGraphObj*>(pGraphicsItemChild);
        if (pGraphObjChild != nullptr) {
            arpGraphObjChilds.append(pGraphObjChild);
        }
    }
    CGraphObjGroup* pGraphObjGroup = dynamic_cast<CGraphObjGroup*>(i_pGrapicsItemParentGroup);
    return boundingRect(arpGraphObjChilds, pGraphObjGroup);
}

//------------------------------------------------------------------------------
/*! @brief Returns the bounding rectangle of the given graphics items in coordinates
           relative to the given parent group.

    If no parent group is passed (nullptr) the bounding rectangle is returned in
    scene coordinates.
*/
QRectF ZS::Draw::boundingRect(
    const QVector<CGraphObj*>& i_arpGraphObjs, CGraphObjGroup* i_pGraphObjGroup)
//------------------------------------------------------------------------------
{
    QRectF rectBounding;
    double fXLeftMin = INT_MAX;
    double fYTopMin = INT_MAX;
    double fXRightMax = INT_MIN;
    double fYBottomMax = INT_MIN;
    QGraphicsItem* pGraphicsItemParentGroup = dynamic_cast<QGraphicsItem*>(i_pGraphObjGroup);
    for (CGraphObj* pGraphObj : i_arpGraphObjs) {
        QGraphicsItem* pGraphicsItem = dynamic_cast<QGraphicsItem*>(pGraphObj);
        if (pGraphicsItem != nullptr) {
            if (!pGraphObj->isConnectionLine() && !pGraphObj->isSelectionPoint() && !pGraphObj->isLabel()) {
                QRectF rectItem = pGraphObj->getBoundingRect();
                if (i_pGraphObjGroup != nullptr) {
                    rectItem = pGraphicsItem->mapRectToItem(pGraphicsItemParentGroup, rectItem);
                }
                else {
                    rectItem = pGraphicsItem->mapRectToScene(rectItem);
                }
                if (rectItem.width() >= 0.0) {
                    if (rectItem.left() < fXLeftMin) {
                        fXLeftMin = rectItem.left();
                    }
                    if (rectItem.right() > fXRightMax) {
                        fXRightMax = rectItem.right();
                    }
                }
                else {
                    if (rectItem.right() < fXLeftMin) {
                        fXLeftMin = rectItem.right();
                    }
                    if (rectItem.left() > fXRightMax) {
                        fXRightMax = rectItem.left();
                    }
                }
                if (rectItem.height() >= 0.0) {
                    if (rectItem.top() < fYTopMin) {
                        fYTopMin = rectItem.top();
                    }
                    if (rectItem.bottom() > fYBottomMax) {
                        fYBottomMax = rectItem.bottom();
                    }
                }
                else {
                    if (rectItem.bottom() < fYTopMin) {
                        fYTopMin = rectItem.bottom();
                    }
                    if (rectItem.top() > fYBottomMax) {
                        fYBottomMax = rectItem.top();
                    }
                }
            }
        }
    }
    if (fXLeftMin == INT_MAX || fYTopMin == INT_MAX || fXRightMax == INT_MIN || fYBottomMax == INT_MIN) {
        fXLeftMin = 0.0;
        fYTopMin = 0.0;
        fXRightMax = 0.0;
        fYBottomMax = 0.0;
    }
    rectBounding.setLeft(fXLeftMin);
    rectBounding.setTop(fYTopMin);
    rectBounding.setRight(fXRightMax);
    rectBounding.setBottom(fYBottomMax);
    return rectBounding;
}

//------------------------------------------------------------------------------
/*! @brief Converts the given line into a polygon with the two end points
           of the line (P1 and P2) as polygon points.

    @param [in] i_line
        Line to be converted.

    @return Polygon with 2 points (P1 and P2 of the line).
*/
QPolygonF ZS::Draw::line2Polygon(const QLineF& i_line)
//------------------------------------------------------------------------------
{
    QPolygonF plg;
    plg << i_line.p1() << i_line.p2();
    return plg;
}

//------------------------------------------------------------------------------
/*! @brief Converts the given rectangle into a polygon using either the default
           order of corner and/or center selection points (TopLeft, TopRight,
           BottomRight, BottomLeft) or the given list of selection points.

    @param [in] i_rct
        Rectangle to be converted.
    @param [in] i_iSelPtsCount
        Number of selection points in i_pSelPts. Ignored if i_pSelPts is nullptr.
    @param [in] i_pSelPts
        Optional array of selection points defining which points of the
        rectangle (corners and/or center points) should be added to the
        resulting polygon and in which order. If nullptr, the default order
        (TopLeft, TopRight, BottomRight, BottomLeft) is used.

    @return Polygon containing the coordinates of the requested selection
            points of the rectangle.
*/
QPolygonF ZS::Draw::rect2Polygon(const QRectF& i_rct, int i_iSelPtsCount, const ESelectionPoint* i_pSelPts)
//------------------------------------------------------------------------------
{
    static const ESelectionPoint s_arSelPts[] = {
        ESelectionPoint::TopLeft,
        ESelectionPoint::TopRight,
        ESelectionPoint::BottomRight,
        ESelectionPoint::BottomLeft
    };

    const ESelectionPoint* pSelPts = i_pSelPts;
    int iSelPtsCount = i_iSelPtsCount;

    if (pSelPts == nullptr) {
        iSelPtsCount = _ZSArrLen(s_arSelPts);
        pSelPts = s_arSelPts;
    }

    QPolygonF plg(iSelPtsCount);

    for (int idxSelPt = 0; idxSelPt < 4 && idxSelPt < plg.size(); idxSelPt++) {
        ESelectionPoint selPt = pSelPts[idxSelPt];
        switch (selPt) {
            case ESelectionPoint::TopLeft: {
                plg[idxSelPt] = i_rct.topLeft();
                break;
            }
            case ESelectionPoint::TopRight: {
                plg[idxSelPt] = i_rct.topRight();
                break;
            }
            case ESelectionPoint::BottomRight: {
                plg[idxSelPt] = i_rct.bottomRight();
                break;
            }
            case ESelectionPoint::BottomLeft: {
                plg[idxSelPt] = i_rct.bottomLeft();
                break;
            }
            case ESelectionPoint::BottomCenter: {
                plg[idxSelPt] = QLineF(i_rct.bottomLeft(), i_rct.bottomRight()).center();
                break;
            }
            case ESelectionPoint::TopCenter: {
                plg[idxSelPt] = QLineF(i_rct.topLeft(), i_rct.topRight()).center();
                break;
            }
            case ESelectionPoint::RightCenter: {
                plg[idxSelPt] = QLineF(i_rct.topRight(), i_rct.bottomRight()).center();
                break;
            }
            case ESelectionPoint::LeftCenter: {
                plg[idxSelPt] = QLineF(i_rct.topLeft(), i_rct.bottomLeft()).center();
                break;
            }
            case ESelectionPoint::Center: {
                plg[idxSelPt] = i_rct.center();
                break;
            }
            case ESelectionPoint::RotateTop:
            case ESelectionPoint::RotateBottom:
            default: {
                break;
            }
        }
    }
    return plg;
}

//------------------------------------------------------------------------------
/*! @brief Checks whether the given point is hit by the given point taking the
           given tolerance into account.

    The method checks whether the point to be checked has been hit.
    For this a rectangle with the given tolerance is created around
    the given point and then it will be checked whether the line end points are
    within those rectangles.

    The method creates a perpendicular line to the given line going through the given point.
    The intersection point of those thow lines is determined and afterwards the distance
    between the point and the line is calculated.
    If the distance is less than the passed hit tolerance the line is hit at the intersection point.

               line
                + P1
                |
                | intersection point
                |/
         Pt x --+------ perpendicular line
                |
                |
                + P2

    @param [in] i_pt1
        Point to be checked whether it has been hit.
    @param [in] i_pt2
        Point to be checked whether it hits i_pt1 within the given tolerance.
    @param [in] i_fTolerance_px
        Tolerance in pixels.
    @param [out] o_pHitInfo
        If a valid pointer is passed the hit info is filled with additional info
        of the hit point including the intersection point.

    @return true, if the given point hits the point within the given tolarance, false otherwise.
*/
bool ZS::Draw::isPointHit(
    const QPointF& i_pt1,
    const QPointF& i_pt2,
    double i_fTolerance_px,
    SGraphObjHitInfo* o_pHitInfo)
//------------------------------------------------------------------------------
{
    bool bIsHit = false;

    double fTolerance = i_fTolerance_px;
    if (fTolerance <= 0.0) {
        fTolerance = 2.0;
    }
    if (o_pHitInfo != nullptr) {
        o_pHitInfo->reset();
        o_pHitInfo->m_cursor = Qt::ArrowCursor;
    }

    QRectF rctBndTmp(QPointF(i_pt1.x() - fTolerance, i_pt1.y() - fTolerance),
                     QPointF(i_pt1.x() + fTolerance, i_pt1.y() + fTolerance));

    if (rctBndTmp.contains(i_pt2)) {
        bIsHit = true;
        if (o_pHitInfo != nullptr) {
            o_pHitInfo->m_idxPolygonShapePoint = 0;
            o_pHitInfo->m_ptHit = i_pt2;
            o_pHitInfo->m_cursor = Qt::CrossCursor;
        }
    }
    return bIsHit;
}

//------------------------------------------------------------------------------
/*! @brief Checks whether the given line is hit by the given point taking the
           given tolerance into account.

    The method first checks whether the start point or end point of the given line
    has been hit. For this a rectangle with the given tolerance is created around
    the given point and then it will be checked whether the line end points are
    within those rectangles.

    The method creates a perpendicular line to the given line going through the given point.
    The intersection point of those thow lines is determined and afterwards the distance
    between the point and the line is calculated.
    If the distance is less than the passed hit tolerance the line is hit at the intersection point.

               line
                + P1
                |
                | intersection point
                |/
         Pt x --+------ perpendicular line
                |
                |
                + P2

    @param [in] i_line
        Line to be checked.
    @param [in] i_pt
        Point to be checked.
    @param [in] i_fTolerance_px
        Tolerance in pixels.
    @param [out] o_pHitInfo
        If a valid pointer is passed the hit info is filled with additional info
        of the hit point including the intersection point.

    @return true, if the given point hits the line within the given tolarance, false otherwise.
*/
bool ZS::Draw::isLineHit(
    const QLineF& i_line,
    const QPointF& i_pt,
    double i_fTolerance_px,
    SGraphObjHitInfo* o_pHitInfo)
//------------------------------------------------------------------------------
{
    bool bIsHit = false;

    double fTolerance = i_fTolerance_px;
    if (fTolerance <= 0.0) {
        fTolerance = 2.0;
    }
    if (o_pHitInfo != nullptr) {
        o_pHitInfo->reset();
        o_pHitInfo->m_cursor = Qt::ArrowCursor;
    }

    QRectF rctBndTmp;
    if (i_line.dx() >= 0.0 && i_line.dy() >= 0.0) {
        rctBndTmp = QRectF(i_line.p1(), QSizeF(i_line.dx(), i_line.dy()));
    }
    else if (i_line.dx() < 0.0 && i_line.dy() < 0.0) {
        rctBndTmp = QRectF(i_line.p2(), QSizeF(fabs(i_line.dx()), fabs(i_line.dy())));
    }
    else if (i_line.dx() < 0.0) {
        rctBndTmp = QRectF(QPointF(i_line.p2().x(), i_line.p1().y()), QSizeF(fabs(i_line.dx()), fabs(i_line.dy())));
    }
    else if (i_line.dy() < 0.0) {
        rctBndTmp = QRectF(QPointF(i_line.p1().x(), i_line.p2().y()), QSizeF(fabs(i_line.dx()), fabs(i_line.dy())));
    }
    rctBndTmp.setLeft(rctBndTmp.left() - fTolerance);
    rctBndTmp.setTop(rctBndTmp.top() - fTolerance);
    rctBndTmp.setRight(rctBndTmp.right() + fTolerance);
    rctBndTmp.setBottom(rctBndTmp.bottom() + fTolerance);

    if (rctBndTmp.contains(i_pt)) {
        double fXLeft   = i_pt.x() - fTolerance;
        double fYTop    = i_pt.y() - fTolerance;
        double fXRight  = i_pt.x() + fTolerance;
        double fYBottom = i_pt.y() + fTolerance;
        QRectF rctPt(QPointF(fXLeft, fYTop), QPointF(fXRight, fYBottom));

        if (rctPt.contains(i_line.p1())) {
            bIsHit = true;
            if (o_pHitInfo != nullptr) {
                o_pHitInfo->m_selPt = ESelectionPoint::PolygonPoint;
                o_pHitInfo->m_idxPolygonShapePoint = 0;
                o_pHitInfo->m_ptHit = i_line.p1();
                o_pHitInfo->m_cursor = Qt::CrossCursor;
            }
        }
        else if (rctPt.contains(i_line.p2())) {
            bIsHit = true;
            if (o_pHitInfo != nullptr) {
                o_pHitInfo->m_selPt = ESelectionPoint::PolygonPoint;
                o_pHitInfo->m_idxPolygonShapePoint = 1;
                o_pHitInfo->m_ptHit = i_line.p2();
                o_pHitInfo->m_cursor = Qt::CrossCursor;
            }
        }
        else if (rctPt.contains(i_line.center())) {
            bIsHit = true;
            if (o_pHitInfo != nullptr) {
                o_pHitInfo->m_selPt = ESelectionPoint::LineCenterPoint;
                o_pHitInfo->m_idxLineSegment = 0;
                o_pHitInfo->m_ptHit = i_line.center();
                o_pHitInfo->m_cursor = Qt::SizeAllCursor;
            }
        }
        else {
            QPointF ptIntersection;
            QLineF linePerpendicular = getPerpendicularLine(i_line, i_pt, fTolerance, &ptIntersection);
            // Point exactly on the line ..
            if (i_pt == ptIntersection) {
                bIsHit = true;
                if (o_pHitInfo != nullptr) {
                    o_pHitInfo->m_idxLineSegment = 0;
                    o_pHitInfo->m_ptHit = ptIntersection;
                    o_pHitInfo->m_cursor = Qt::SizeAllCursor;
                }
            }
            // Please note that the calculated perpendicular line may not intersect the given line.
            // If close enough to the given line ..
            else if ((linePerpendicular.length() - 0.1) <= fTolerance) {
                // We check whether the perpendicular line has an "unbound intersection" to the given line
                // and therefore the line has not really been hit.
                // Please note that if the perpendicular line is very close to the start or end point
                // of the line, the start or end point has already been determined as the hit point a
                // few code lines above.
                if (i_line.intersects(linePerpendicular, nullptr) == QLineF::BoundedIntersection) {
                    bIsHit = true;
                    if (o_pHitInfo != nullptr) {
                        o_pHitInfo->m_idxLineSegment = 0;
                        o_pHitInfo->m_ptHit = ptIntersection;
                        o_pHitInfo->m_cursor = Qt::SizeAllCursor;
                    }
                }
            }
        }
    }
    return bIsHit;
}

//------------------------------------------------------------------------------
/*! @brief Checks whether the given rectangle (incl. corner and center
           selection points as well as its border lines) is hit by the given
           point taking the given tolerance into account.

    @param [in] i_rct
        Rectangle to be checked.
    @param [in] i_fillStyle
        Fill style used to draw the rectangle. For solid pattern, the
        rectangle is also hit if the point is within the enclosed area.
    @param [in] i_pt
        Point to be checked.
    @param [in] i_fTolerance
        Tolerance in pixels.
    @param [out] o_pHitInfo
        If a valid pointer is passed the hit info is filled with additional
        info about the hit point (selection point, hit line segment, etc.).

    @return true if the given point hits the rectangle within the given
            tolerance, false otherwise.
*/
bool ZS::Draw::isRectHit(
    const QRectF& i_rct,
    const CEnumFillStyle& i_fillStyle,
    const QPointF& i_pt,
    double i_fTolerance,
    SGraphObjHitInfo* o_pHitInfo )
//------------------------------------------------------------------------------
{
    static const ESelectionPoint s_arSelPtsCorners[] = {
        ESelectionPoint::BottomRight,
        ESelectionPoint::TopRight,
        ESelectionPoint::BottomLeft,
        ESelectionPoint::TopLeft
    };

    static const ESelectionPoint s_arSelPtsLineCenters[] = {
        ESelectionPoint::BottomCenter,
        ESelectionPoint::RightCenter,
        ESelectionPoint::LeftCenter,
        ESelectionPoint::TopCenter
    };

    bool bIsHit = false;

    double fTolerance = i_fTolerance;
    if (fTolerance <= 0.0) {
        fTolerance = 2.0;
    }
    if (o_pHitInfo != nullptr) {
        o_pHitInfo->reset();
        o_pHitInfo->m_cursor = Qt::ArrowCursor;
    }

    QRectF rctBndTmp = i_rct;
    rctBndTmp.setLeft( i_rct.left() - fTolerance );
    rctBndTmp.setTop( i_rct.top() - fTolerance );
    rctBndTmp.setRight( i_rct.right() + fTolerance );
    rctBndTmp.setBottom( i_rct.bottom() + fTolerance );

    if (rctBndTmp.contains(i_pt)) {
        QPolygonF plg = rect2Polygon(i_rct, _ZSArrLen(s_arSelPtsCorners), s_arSelPtsCorners);
        for (int idxPt = 0; idxPt < plg.size(); ++idxPt) {
            const QPointF& pt = plg[idxPt];
            ESelectionPoint selPt = s_arSelPtsCorners[idxPt];
            QRectF rct = boundingRect(pt, fTolerance);
            if (rct.contains(i_pt)) {
                bIsHit = true;
                if (o_pHitInfo != nullptr) {
                    o_pHitInfo->m_selPt = selPt;
                    o_pHitInfo->m_idxPolygonShapePoint = -1;
                    o_pHitInfo->m_idxLineSegment = -1;
                    o_pHitInfo->m_ptHit = pt;
                    o_pHitInfo->m_cursor = selectionPoint2Cursor(selPt);
                }
                break;
            }
        }
        if (!bIsHit) {
            plg = rect2Polygon(i_rct, _ZSArrLen(s_arSelPtsLineCenters), s_arSelPtsLineCenters);
            for (int idxPt = 0; idxPt < plg.size(); idxPt++) {
                const QPointF& pt = plg[idxPt];
                ESelectionPoint selPt = s_arSelPtsLineCenters[idxPt];
                QRectF rct = boundingRect(pt, fTolerance);
                if (rct.contains(i_pt)) {
                    bIsHit = true;
                    if (o_pHitInfo != nullptr) {
                        o_pHitInfo->m_selPt = selPt;
                        o_pHitInfo->m_idxPolygonShapePoint = -1;
                        o_pHitInfo->m_idxLineSegment = -1;
                        o_pHitInfo->m_ptHit = pt;
                        o_pHitInfo->m_cursor = selectionPoint2Cursor(selPt);
                    }
                    break;
                }
            }
        }
        if (!bIsHit) {
            plg = i_rct; // this cast returns 5 points (left top corner twice)
            for (int idxPt = 0; idxPt < plg.size()-1; idxPt++) {
                QLineF lin(plg[idxPt], plg[idxPt+1]);
                if (isLineHit(lin, i_pt, fTolerance, o_pHitInfo)) {
                    bIsHit = true;
                    if (o_pHitInfo != nullptr) {
                        o_pHitInfo->m_idxLineSegment = idxPt;
                        o_pHitInfo->m_ptHit = i_pt;
                    }
                    break;
                }
            }
        }
        if (!bIsHit) {
            if (i_fillStyle == EFillStyle::SolidPattern) {
                bIsHit = true;
                if (o_pHitInfo != nullptr) {
                    o_pHitInfo->m_selPt = ESelectionPoint::None;
                    o_pHitInfo->m_idxPolygonShapePoint = -1;
                    o_pHitInfo->m_idxLineSegment = -1;
                    o_pHitInfo->m_ptHit = i_pt;
                    o_pHitInfo->m_cursor = Qt::SizeAllCursor;
                }
            }
        }
    }
    return bIsHit;
}

//------------------------------------------------------------------------------
/*! @brief Checks whether the given ellipse (incl. center selection points as
           well as its outline) is hit by the given point taking the given
           tolerance into account.

    @param [in] i_rct
        Bounding rectangle of the ellipse to be checked.
    @param [in] i_fillStyle
        Fill style used to draw the ellipse. For solid pattern, the ellipse
        is also hit if the point is within the enclosed area.
    @param [in] i_pt
        Point to be checked.
    @param [in] i_fTolerance
        Tolerance in pixels.
    @param [out] o_pHitInfo
        If a valid pointer is passed the hit info is filled with additional
        info about the hit point (selection point, cursor, etc.).

    @return true if the given point hits the ellipse within the given
            tolerance, false otherwise.
*/
bool ZS::Draw::isEllipseHit(
    const QRectF& i_rct,
    const CEnumFillStyle& i_fillStyle,
    const QPointF& i_pt,
    double i_fTolerance,
    SGraphObjHitInfo* o_pHitInfo )
//------------------------------------------------------------------------------
{
    static const ESelectionPoint s_arSelPtsLineCenters[] = {
        ESelectionPoint::BottomCenter,
        ESelectionPoint::RightCenter,
        ESelectionPoint::LeftCenter,
        ESelectionPoint::TopCenter
    };

    bool bIsHit = false;

    double fTolerance = i_fTolerance;
    if (fTolerance <= 0.0) {
        fTolerance = 2.0;
    }
    if( o_pHitInfo != nullptr )
    {
        o_pHitInfo->reset();
        o_pHitInfo->m_cursor = Qt::ArrowCursor;
    }

    QRectF rctBndTmp = i_rct;
    rctBndTmp.setLeft( i_rct.left() - fTolerance );
    rctBndTmp.setTop( i_rct.top() - fTolerance );
    rctBndTmp.setRight( i_rct.right() + fTolerance );
    rctBndTmp.setBottom( i_rct.bottom() + fTolerance );

    if (rctBndTmp.contains(i_pt)) {
        QPointF ptC = i_rct.center();
        QPolygonF plg = rect2Polygon(i_rct, _ZSArrLen(s_arSelPtsLineCenters), s_arSelPtsLineCenters);
        for (int idxPt = 0; idxPt < plg.size(); idxPt++) {
            const QPointF& pt = plg[idxPt];
            ESelectionPoint selPt = s_arSelPtsLineCenters[idxPt];
            QRectF rct = boundingRect(pt, fTolerance);
            if (rct.contains(i_pt)) {
                bIsHit = true;
                if (o_pHitInfo != nullptr) {
                    o_pHitInfo->m_selPt = selPt;
                    o_pHitInfo->m_idxPolygonShapePoint = -1;
                    o_pHitInfo->m_idxLineSegment = -1;
                    o_pHitInfo->m_ptHit = pt;
                    o_pHitInfo->m_cursor = selectionPoint2Cursor(selPt);
                }
                break;
            }
        }
        if (!bIsHit) {
            double fa = i_rct.width() / 2.0;
            double fb = i_rct.height() / 2.0;
            double fx = i_pt.x() - ptC.x();
            double fy = i_pt.y() - ptC.y();

            // Ellipse as vertical line ..
            if (fa == 0.0) {
                if (fabs(fx) <= fTolerance) {
                    bIsHit = true;
                    if (o_pHitInfo != nullptr) {
                        o_pHitInfo->m_selPt = ESelectionPoint::RightCenter;
                        o_pHitInfo->m_idxPolygonShapePoint = -1;
                        o_pHitInfo->m_idxLineSegment = -1;
                        o_pHitInfo->m_ptHit = i_pt;
                        o_pHitInfo->m_cursor = selectionPoint2Cursor(ESelectionPoint::RightCenter);
                    }
                }
            }
            // Ellipse as horizontal line ..
            else if (fb == 0.0) {
                if (fabs(fy) <= fTolerance) {
                    bIsHit = true;
                    if (o_pHitInfo != nullptr) {
                        o_pHitInfo->m_selPt = ESelectionPoint::BottomCenter;
                        o_pHitInfo->m_idxPolygonShapePoint = -1;
                        o_pHitInfo->m_idxLineSegment = -1;
                        o_pHitInfo->m_ptHit = i_pt;
                        o_pHitInfo->m_cursor = selectionPoint2Cursor(ESelectionPoint::BottomCenter);
                    }
                }
            }
            // Ellipse is a circle ..
            else if (fa == fb) {
                // Circle equation:
                //   x² + y² = r²
                //   y = sqrt(r² - x²)
                double fyTmp = sqrt(Math::sqr(fa) - Math::sqr(fx));
                if ((fy + fTolerance >= fyTmp) && (fy - fTolerance <= fyTmp)) {
                    bIsHit = true;
                }
                else if ((fy + fTolerance >= -fyTmp) && (fy - fTolerance <= -fyTmp)) {
                    bIsHit = true;
                }
                if (bIsHit && o_pHitInfo != nullptr) {
                    o_pHitInfo->m_selPt = ESelectionPoint::None;
                    o_pHitInfo->m_idxPolygonShapePoint = -1;
                    o_pHitInfo->m_idxLineSegment = -1;
                    o_pHitInfo->m_ptHit = i_pt;
                    o_pHitInfo->m_cursor = Qt::SizeAllCursor;
                }
            }
            else  {
                // Ellipse equation:
                //   x²/a² + y²/b² = 1
                //   y²/b² = 1 - x²/a²
                //   y² = b² * (1 - x²/a²)
                //   y = b * sqrt(1 - x²/a²)
                if (fx == fa) {
                    if (fabs(fy) <= fTolerance) {
                        bIsHit = true;
                    }
                }
                else if (fy == fb) {
                    if (fabs(fx) <= fTolerance) {
                        bIsHit = true;
                    }
                }
                else {
                    double fyTmp = fb * sqrt(1.0 - Math::sqr(fx/fa));
                    if ((fy + fTolerance >= fyTmp) && (fy - fTolerance <= fyTmp)) {
                        bIsHit = true;
                    }
                    else if ((fy + fTolerance >= -fyTmp) && (fy - fTolerance <= -fyTmp)) {
                        bIsHit = true;
                    }
                }
                if (bIsHit && o_pHitInfo != nullptr) {
                    o_pHitInfo->m_selPt = ESelectionPoint::None;
                    o_pHitInfo->m_idxPolygonShapePoint = -1;
                    o_pHitInfo->m_idxLineSegment = -1;
                    o_pHitInfo->m_ptHit = i_pt;
                    o_pHitInfo->m_cursor = Qt::SizeAllCursor;
                }
            }
        }
        if (!bIsHit) {
            if (i_fillStyle == EFillStyle::SolidPattern) {
                bIsHit = true;
                if (o_pHitInfo != nullptr) {
                    o_pHitInfo->m_selPt = ESelectionPoint::None;
                    o_pHitInfo->m_idxPolygonShapePoint = -1;
                    o_pHitInfo->m_idxLineSegment = -1;
                    o_pHitInfo->m_ptHit = i_pt;
                    o_pHitInfo->m_cursor = Qt::SizeAllCursor;
                }
            }
        }
    }
    return bIsHit;
}

//------------------------------------------------------------------------------
/*! @brief Checks whether the given polyline is hit by the passed point.

    The method first checks whether any of the polyline points has been hit.
    If not, the method checks, whether any line segment has been hit.

    In contrast to "isPolygonHit" the line segment between the last and first
    polygon point is not taken into account. Polylines also have no "enclosed area"
    and therefore the polyline is only hit if a line segment or the end points of
    the line segments have been hit.

    @param [in] i_plg The polyline to be checked.
    @param [in] i_pt The point to be checked,
    @param [in] i_fTolerance The hit tolerance in pixels.
    @param [out] o_pHitInfo
        If a valid pointer is passed, the hit info describes whether a polyline point
        or a line segment has been hit (the first line segment has the index 0).

    @return true, if the polyline was hit, false otherwise.
*/
bool ZS::Draw::isPolylineHit(
    const QPolygonF& i_plg,
    const QPointF& i_pt,
    double i_fTolerance,
    SGraphObjHitInfo* o_pHitInfo )
//------------------------------------------------------------------------------
{
    bool bIsHit = false;
    double fTolerance = i_fTolerance;

    if (fTolerance <= 0.0) {
        fTolerance = 2.0;
    }
    if (o_pHitInfo != nullptr) {
        o_pHitInfo->reset();
        o_pHitInfo->m_cursor = Qt::ArrowCursor;
    }

    QRectF rctBndTmp = i_plg.boundingRect();
    rctBndTmp.setLeft(rctBndTmp.left() - fTolerance);
    rctBndTmp.setTop(rctBndTmp.top() - fTolerance);
    rctBndTmp.setRight(rctBndTmp.right() + fTolerance);
    rctBndTmp.setBottom(rctBndTmp.bottom() + fTolerance);

    if (rctBndTmp.contains(i_pt)) {
        for (int idxPt = 0; idxPt < i_plg.size(); idxPt++) {
            const QPointF& pt = i_plg[idxPt];
            QRectF rct = boundingRect(pt, fTolerance);
            if (rct.contains(i_pt)) {
                bIsHit = true;
                if (o_pHitInfo != nullptr) {
                    o_pHitInfo->m_selPt = ESelectionPoint::PolygonPoint;
                    o_pHitInfo->m_idxPolygonShapePoint = idxPt;
                    o_pHitInfo->m_ptHit = pt;
                    o_pHitInfo->m_cursor = Qt::CrossCursor;
                }
                break;
            }
        }
        if (!bIsHit && i_plg.size() > 1) {
            for (int idxPt = 0; idxPt < (i_plg.size()-1); idxPt++) {
                QLineF lin(i_plg[idxPt], i_plg[idxPt+1]);
                if (isPointHit(lin.center(), i_pt, fTolerance, o_pHitInfo)) {
                    bIsHit = true;
                    if (o_pHitInfo != nullptr) {
                        o_pHitInfo->m_selPt = ESelectionPoint::LineCenterPoint;
                        o_pHitInfo->m_idxPolygonShapePoint = -1;
                        o_pHitInfo->m_idxLineSegment = idxPt;
                        o_pHitInfo->m_ptHit = lin.center();
                        o_pHitInfo->m_cursor = Qt::CrossCursor;
                    }
                    break;
                }
                else if (isLineHit(lin, i_pt, fTolerance, o_pHitInfo)) {
                    bIsHit = true;
                    if (o_pHitInfo != nullptr) {
                        o_pHitInfo->m_idxLineSegment = idxPt;
                        o_pHitInfo->m_cursor = Qt::CrossCursor; // inserting points at line segments
                    }
                    break;
                }
            }
        }
    }
    return bIsHit;
}

//------------------------------------------------------------------------------
/*! @brief Checks whether the given polygon is hit by the passed point.

    The method first checks whether any of the polygon points has been hit.
    If not, the method checks, whether any line segment has been hit.
    If neither a polygon point nor a line segment has been hit and if the
    polygons fill style is a solid pattern, the method checks, whether the
    point is within the area of the polygon.

    @param [in] i_plg The polyline to be checked.
    @param [in] i_fillStyle
        Fill style used to draw the polyong. For solid pattern, the polygon
        is also hit if the point is within the area enclosed by the polygon.
    @param [in] i_pt The point to be checked,
    @param [in] i_fTolerance The hit tolerance in pixels.
    @param [out] o_pHitInfo
        If a valid pointer is passed, the hit info describes whether a polyline point
        or a line segment has been hit (the first line segment has the index 0).

    @return true, if the polygon was hit, false otherwise.
*/
bool ZS::Draw::isPolygonHit(
    const QPolygonF& i_plg,
    const CEnumFillStyle& i_fillStyle,
    const QPointF& i_pt,
    double i_fTolerance,
    SGraphObjHitInfo* o_pHitInfo )
//------------------------------------------------------------------------------
{
    bool bIsHit = false;
    double fTolerance = i_fTolerance;

    if (fTolerance <= 0.0) {
        fTolerance = 2.0;
    }
    if (o_pHitInfo != nullptr) {
        o_pHitInfo->reset();
        o_pHitInfo->m_cursor = Qt::ArrowCursor;
    }

    QRectF rctBndTmp = i_plg.boundingRect();
    rctBndTmp.setLeft(rctBndTmp.left() - fTolerance);
    rctBndTmp.setTop(rctBndTmp.top() - fTolerance);
    rctBndTmp.setRight(rctBndTmp.right() + fTolerance);
    rctBndTmp.setBottom(rctBndTmp.bottom() + fTolerance);

    if (rctBndTmp.contains(i_pt)) {
        for (int idxPt = 0; idxPt < i_plg.size(); idxPt++) {
            const QPointF& pt = i_plg[idxPt];
            QRectF rct = boundingRect(pt, fTolerance);
            if (rct.contains(i_pt)) {
                bIsHit = true;
                if (o_pHitInfo != nullptr) {
                    o_pHitInfo->m_selPt = ESelectionPoint::PolygonPoint;
                    o_pHitInfo->m_idxPolygonShapePoint = idxPt;
                    o_pHitInfo->m_ptHit = pt;
                    o_pHitInfo->m_cursor = Qt::CrossCursor;
                }
                break;
            }
        }
        if (!bIsHit && i_plg.size() > 1) {
            for (int idxPt = 0; idxPt < i_plg.size(); idxPt++) {
                QLineF lin(i_plg[idxPt], idxPt < (i_plg.size()-1) ? i_plg[idxPt+1] : i_plg[0]);
                if (isPointHit(lin.center(), i_pt, fTolerance, o_pHitInfo)) {
                    bIsHit = true;
                    if (o_pHitInfo != nullptr) {
                        o_pHitInfo->m_selPt = ESelectionPoint::LineCenterPoint;
                        o_pHitInfo->m_idxPolygonShapePoint = -1;
                        o_pHitInfo->m_idxLineSegment = idxPt;
                        o_pHitInfo->m_ptHit = lin.center();
                        o_pHitInfo->m_cursor = Qt::CrossCursor;
                    }
                    break;
                }
                else if (isLineHit(lin, i_pt, fTolerance, o_pHitInfo)) {
                    bIsHit = true;
                    if (o_pHitInfo != nullptr) {
                        o_pHitInfo->m_idxLineSegment = idxPt;
                        o_pHitInfo->m_cursor = Qt::CrossCursor;
                    }
                    break;
                }
            }
        }
        if (!bIsHit && i_fillStyle == EFillStyle::SolidPattern) {
            bIsHit = true;
            if (o_pHitInfo != nullptr) {
                o_pHitInfo->m_selPt = ESelectionPoint::None;
                o_pHitInfo->m_idxPolygonShapePoint = -1;
                o_pHitInfo->m_idxLineSegment = -1;
                o_pHitInfo->m_ptHit = i_pt;
                o_pHitInfo->m_cursor = Qt::SizeAllCursor;
            }
        }
    }
    return bIsHit;
}

//------------------------------------------------------------------------------
/*! @brief Returns the shortest distance from the given point to the given line.
*/
double ZS::Draw::getDistance( const QPointF& i_pt, const QLineF& i_line )
//------------------------------------------------------------------------------
{
    // Get a parallel line to the line to which the distance has to be
    // calculated with the given point as the start point.
    QPointF ptOffset = i_pt - i_line.p1();
    QLineF parallelLine = i_line.translated(ptOffset);
    // Get perpendicular line of the parallel line and determine
    // the intersection point with the linked line.
    QLineF perpendicularLine = parallelLine.normalVector();
    QPointF ptIntersection;
    perpendicularLine.intersects(i_line, &ptIntersection);
    return QLineF(i_pt, ptIntersection).length();
}

//------------------------------------------------------------------------------
/*! @brief Calculates the radius (half of the diagonal line) of a rectangle given
           by the size (width and height) of the rectangle.

    @param [in] i_size
*/
double ZS::Draw::getRadius(const QSizeF& i_size)
//------------------------------------------------------------------------------
{
    double fRadius = 0.0;
    // QSizeF::isValid cannot be used as the method returns false if either width
    // or height is less than 0.0. For metric units with YAxisScaleOrientation
    // BottomUp the top edge has lower values than the bottom edge and the height
    // is negative. Also negative widths are allowed.
    if (fabs(i_size.width()) > 0.0 || fabs(i_size.height()) > 0.0) {
        fRadius = Math::sqrt(Math::sqr(i_size.width()/2.0) + Math::sqr(i_size.height()/2.0));
    }
    return fRadius;
}

//------------------------------------------------------------------------------
/*! @brief Calculates the coordinates of the corner point of the rectangle
           rotated clockwise by the given angle.

    If both width and height are 0.0, the center point is returned.

            TL-------------------TR
            |    Q2         Q1    |
            |                     |
            |          X          |
            |                     |
            |    Q3         Q4    |
            BL-------------------BR

    @param [in] i_ptCenter
        Center point of the rectangle.
    @param [in] i_size
        Size of the rectangle. Width and height must be greater or equal than 0.
    @param [in] i_fAngle_rad Range [0.0 .. 2PI]
        Rotation angle (clockwise counted) of the rectangle.
    @param [in] i_eSelPt Range [TopRight, TopLeft, BottomLeft, BottomRight]
        Selection point for which the corner point has to be returned.
*/
QPointF ZS::Draw::getCornerPoint(
    const QPointF& i_ptCenter, const QSizeF& i_size, double i_fAngle_rad, ESelectionPoint i_selPt)
//------------------------------------------------------------------------------
{
    double fX = i_ptCenter.x();
    double fY = i_ptCenter.y();
    double dx = i_size.width() / 2.0;
    double dy = i_size.height() / 2.0;
    double fRadius = getRadius(i_size);
    QPointF ptCorner;
    if (i_selPt == ESelectionPoint::TopRight) {
        ptCorner = QPointF(fX + dx, fY - dy);
    }
    else if (i_selPt == ESelectionPoint::TopLeft) {
        ptCorner = QPointF(fX - dx, fY - dy);
    }
    else if (i_selPt == ESelectionPoint::BottomLeft) {
        ptCorner = QPointF(fX - dx, fY + dy);
    }
    else if (i_selPt == ESelectionPoint::BottomRight) {
        ptCorner = QPointF(fX + dx, fY + dy);
    }
    QLineF lineDiag(i_ptCenter, ptCorner);
    double fPhi_degree = lineDiag.angle(); // counterclockwise
    double fPhi_rad = Math::degree2Rad(fPhi_degree);
    fX += fRadius * cos(fPhi_rad - i_fAngle_rad);
    fY -= fRadius * sin(fPhi_rad - i_fAngle_rad);
    return QPointF(fX, fY);
}

////------------------------------------------------------------------------------
///*! @brief Calculates the angle in radiant of the diagonal line of a rectangle
//           from the bottom left corner to the top right corner.
//
//    The returned angle is counted counterclockwise.
//    In addition to the angle in radiant the quadrant of the angle is returned.
//
//    The rectangle is defined by its size (width and height). Width and height
//    may both be less than 0.
//
//    - If both width and height are greater than 0 the resulting angle is in quadrant Q1.
//    - If width is less than 0 and height is greater than 0 the resulting angle is in quadrant Q2.
//    - If width is less than 0 and height is less than 0 the resulting angle is in quadrant Q3.
//    - If width is greater than 0 and height is less than 0 the resulting angle is in quadrant Q4.
//    - If width is zero and height is greater than 0 the resulting angle is PI/2 (90°) in quadrant Q1.
//    - If width is zero and height is less than 0 the resulting angle is 3PI/2 (270°) in quadrant Q3.
//    - If height is zero and width is greater than 0 the resulting angle is 0 (0°) in quadrant Q1.
//    - If height is zero and width is less than 0 the resulting angle is PI (180°) in quadrant Q2.
//    - If both width and height are 0 the angle cannot be calculated. If a valid pointer for the
//      quadrant is passed, the quadrant is set to -1 (invalid). If no valid pointer for the quadrant
//      is passed an exception is thrown.
//
//                      (w < 0)  <-- 0 -->  (w > 0)
//                +-----------------+-----------------+
//        (h > 0) |       Q2        |      Q1         |
//              ^ |                 | (0.0 .. PI/2)   |
//              | |                 | (0 .. 90°)      |
//              0 +-----------------X-----------------+
//              | |                 |                 |
//              + |                 |                 |
//        (h < 0) |       Q3        |      Q4         |
//                +-----------------+-----------------+
//
//    @param [in] i_size
//    @param [out] (optional) o_piQuadrant Range [-1, 1, 2, 3, 4]
//        -1 indicates that the angle could not be converted.
//*/
//double ZS::Draw::getAngleRad(const QSizeF& i_size, int* o_piQuadrant)
////------------------------------------------------------------------------------
//{
//    double fAngle_rad = 0.0;
//    int iQuadrant = -1; // invalid as default
//    if (i_size.width() == 0.0 && i_size.height() == 0.0) {
//        if (o_piQuadrant == nullptr) {
//            throw CException(__FILE__, __LINE__, EResultArgOutOfRange);
//        }
//    }
//    else if (i_size.width() == 0.0) {
//        if (i_size.height() > 0.0) {
//            fAngle_rad = Math::c_f90Degrees_rad;
//            iQuadrant = 1;
//        }
//        else {
//            fAngle_rad = Math::c_f270Degrees_rad;
//            iQuadrant = 3;
//        }
//    }
//    else if (i_size.height() == 0.0) {
//        if (i_size.width() > 0.0) {
//            fAngle_rad = 0.0;
//            iQuadrant = 1;
//        }
//        else {
//            fAngle_rad = Math::c_f180Degrees_rad;
//            iQuadrant = 2;
//        }
//    }
//    else {
//        fAngle_rad = atan(fabs(i_size.height()) / fabs(i_size.width()));
//        if (i_size.width() > 0.0 && i_size.height() > 0.0) {
//            iQuadrant = 1;
//        }
//        else if (i_size.width() < 0.0 && i_size.height() > 0.0) {
//            iQuadrant = 2;
//            fAngle_rad = Math::c_f180Degrees_rad - fAngle_rad;
//        }
//        else if (i_size.width() < 0.0 && i_size.height() < 0.0) {
//            iQuadrant = 3;
//            fAngle_rad = Math::c_f180Degrees_rad + fAngle_rad;
//        }
//        else /*if (i_size.width() > 0.0 && i_size.height() < 0.0)*/ {
//            iQuadrant = 4;
//            fAngle_rad = Math::c_f360Degrees_rad - fAngle_rad;
//        }
//    }
//    if (o_piQuadrant != nullptr) {
//        *o_piQuadrant = iQuadrant;
//    }
//    return fAngle_rad;
//}
//
////------------------------------------------------------------------------------
///*! @brief Same as method getAngleRad but returns the angle in degrees.
//*/
//double ZS::Draw::getAngleDegree(const QSizeF& i_size, int* o_piQuadrant)
////------------------------------------------------------------------------------
//{
//    double fAngle_rad = getAngleRad(i_size, o_piQuadrant);
//    return Math::rad2Degree(fAngle_rad);
//}

//------------------------------------------------------------------------------
/*! @brief Calculates the angle between point 2 and point 1.

    Point 1 is considered to be the origin of the coordinate system.
    The returned angle is counted counterclockwise.

                         90°
                Q2        |      Q1        
          (PI/2 .. PI)    | (0.0 .. PI/2)  
          (90° .. 180°)   | (0 .. 90°)     
                          |                
    180° -----------------Pt1--------------- 0.0°
                          |                
          (-180° .. -90°) | (-90 .. 0°)    
          (-PI .. -PI/2)  | (-PI/2 .. 0.0) 
                Q3        |      Q4        
                        270°
*/
double ZS::Draw::getAngleRad( const QPointF& i_pt1, const QPointF& i_pt2 )
//------------------------------------------------------------------------------
{
    double fAngle_rad = 0.0;

    // If both points are at the same y position (horizontal line) ...
    if (i_pt1.y() == i_pt2.y()) {
        // If its a line from right to left ..
        if (i_pt2.x() < i_pt1.x()) {
            fAngle_rad = ZS::System::Math::c_fPI;
        }
    }
    else {
        double fWidth_px  = i_pt2.x() - i_pt1.x();
        double fRadius_px = QLineF(i_pt1, i_pt2).length();
        fAngle_rad = acos(fWidth_px/fRadius_px);
        if (i_pt2.y() > i_pt1.y()) {
            fAngle_rad *= -1.0;
        }
    }
    return fAngle_rad;
}

//------------------------------------------------------------------------------
/*! @brief Same as method getAngleRad but returns the angle in degrees.
*/
double ZS::Draw::getAngleDegree(const QPointF& i_pt1, const QPointF& i_pt2)
//------------------------------------------------------------------------------
{
    double fAngle_rad = getAngleRad(i_pt1, i_pt2);
    return Math::rad2Degree(fAngle_rad);
}

//------------------------------------------------------------------------------
/*! @brief Rotates the given point around the given center point by the given angle.

    @param [in] i_ptCenter
    @param [in] i_pt Point to be rotated.
    @param [in] i_fAngle_rad
        Angle in radiants the point has to be returned around the center. The angle
        is counted counter clockwise (3 o'clock = 0°, 12 o'clock = 90°).
*/
QPointF ZS::Draw::rotatePoint(const QPointF& i_ptCenter, const QPointF& i_pt, double i_fAngle_rad)
//------------------------------------------------------------------------------
{
    QPointF ptRotated = i_pt;
    if (i_fAngle_rad != 0.0) {
        double fRadius_px = QLineF(i_ptCenter, i_pt).length();
        double fAnglePt_rad = getAngleRad(i_ptCenter, i_pt);
        double fAngleRes_rad = fAnglePt_rad + i_fAngle_rad;
        ptRotated.setX(i_ptCenter.x() + fRadius_px * cos(fAngleRes_rad));
        ptRotated.setY(i_ptCenter.y() - fRadius_px * sin(fAngleRes_rad));
    }
    return ptRotated;
}

//------------------------------------------------------------------------------
/*! @brief Rotates the given line around the given center point by the given
           angle.

    @param [in] i_ptCenter
        Center point around which the line is rotated.
    @param [in] i_line
        Line to be rotated.
    @param [in] i_fAngle_rad
        Angle in radiants by which the line's end points have to be rotated
        around the center point. The angle is counted counter clockwise
        (3 o'clock = 0°, 12 o'clock = 90°).

    @return Line with both end points (P1 and P2) rotated around the given
            center point by the given angle.
*/
QLineF ZS::Draw::rotateLine(const QPointF& i_ptCenter, const QLineF& i_line, double i_fAngle_rad)
//------------------------------------------------------------------------------
{
    QLineF lineRotated;
    lineRotated.setP1(rotatePoint(i_ptCenter, i_line.p1(), i_fAngle_rad));
    lineRotated.setP2(rotatePoint(i_ptCenter, i_line.p2(), i_fAngle_rad));
    return lineRotated;
}

//------------------------------------------------------------------------------
/*! @brief Rotates the corner points of the given rectangle around the given
           center point by the given angle.

    @param [in] i_ptCenter
        Center point around which the rectangle's corners are rotated.
    @param [in] i_rct
        Rectangle whose corners have to be rotated.
    @param [in] i_fAngle_rad
        Angle in radiants by which the corner points have to be rotated
        around the center point. The angle is counted counter clockwise
        (3 o'clock = 0°, 12 o'clock = 90°).

    @return Polygon with 4 points (TopLeft, TopRight, BottomRight, BottomLeft)
            each rotated around the given center point by the given angle.
*/
QPolygonF ZS::Draw::rotateRect(const QPointF& i_ptCenter, const QRectF& i_rct, double i_fAngle_rad)
//------------------------------------------------------------------------------
{
    QPolygonF polygonRectRotated;
    polygonRectRotated.resize(4);
    polygonRectRotated[0] = rotatePoint(i_ptCenter, i_rct.topLeft(), i_fAngle_rad);
    polygonRectRotated[1] = rotatePoint(i_ptCenter, i_rct.topRight(), i_fAngle_rad);
    polygonRectRotated[2] = rotatePoint(i_ptCenter, i_rct.bottomRight(), i_fAngle_rad);
    polygonRectRotated[3] = rotatePoint(i_ptCenter, i_rct.bottomLeft(), i_fAngle_rad);
    return polygonRectRotated;
}

//------------------------------------------------------------------------------
/*! @brief Rotates all points of the given polygon around the given center
           point by the given angle.

    @param [in] i_ptCenter
        Center point around which the polygon's points are rotated.
    @param [in] i_polygon
        Polygon whose points have to be rotated.
    @param [in] i_fAngle_rad
        Angle in radiants by which the points have to be rotated around the
        center point. The angle is counted counter clockwise (3 o'clock = 0°,
        12 o'clock = 90°). If 0.0, the points are copied unchanged.

    @return Polygon with the same number of points as the given polygon, each
            rotated around the given center point by the given angle.
*/
QPolygonF ZS::Draw::rotatePolygon(const QPointF& i_ptCenter, const QPolygonF& i_polygon, double i_fAngle_rad)
//------------------------------------------------------------------------------
{
    QPolygonF polygonRotated;
    if (i_polygon.size() > 0) {
        polygonRotated.resize(i_polygon.size());
        for (int idxPt = 0; idxPt < i_polygon.size(); idxPt++) {
            if (i_fAngle_rad != 0.0) {
                polygonRotated[idxPt] = rotatePoint(i_ptCenter, i_polygon[idxPt], i_fAngle_rad);
            }
            else {
                polygonRotated[idxPt] = i_polygon[idxPt];
            }
        }
    }
    return polygonRotated;
}

//------------------------------------------------------------------------------
/*! @brief Normalizes the given polygon by removing "identical" points
           (rounded to integer precision) and points lying on a direct line
           between two of their neighbor points.

    @param [in] i_plg
        Polygon to be normalized.
    @param [in] i_iPrecision
        Tolerance (in pixels) used to detect whether a point lies on the
        direct line between two of its neighbor points (see isLineHit()).

    @return Normalized polygon with redundant points removed.
*/
QPolygonF ZS::Draw::normalizePolygon(const QPolygonF& i_plg, int i_iPrecision)
//------------------------------------------------------------------------------
{
    QPolygonF plgNormalized = i_plg;

    // Remove "identical" points:
    if (plgNormalized.size() > 2) {
        QPointF pt1;
        QPointF pt2;
        QString strPt1;
        QString strPt2;

        for (int idxPt = plgNormalized.size()-1; idxPt >= 2; idxPt--) {
            QPointF pt1 = plgNormalized[idxPt];
            QPointF pt2 = plgNormalized[idxPt-1];
            QString strPt1 = qPoint2Str(pt1, ",", 'f', 0);
            QString strPt2 = qPoint2Str(pt2, ",", 'f', 0);
            if (strPt1 == strPt2) {
                plgNormalized.remove(idxPt);
            }
        }
    }

    // Remove points on direct lines between two neighbor points:
    if (plgNormalized.size() > 2) {
        bool bPtRemoved = true;
        while (bPtRemoved) {
            bPtRemoved = false;
            for (int idxPt = plgNormalized.size()-1; idxPt >= 2; idxPt--) {
                QLineF ln = QLineF( plgNormalized[idxPt], plgNormalized[idxPt-2] );
                QPointF ptCheck = plgNormalized[idxPt-1];
                if (isLineHit(ln, ptCheck, i_iPrecision, nullptr)) {
                    plgNormalized.remove(idxPt-1);
                    bPtRemoved = true;
                    break;
                }
            }
        }
    }
    return plgNormalized;

} // normalizePolygon

////------------------------------------------------------------------------------
//QRectF ZS::Draw::rotatePolygonRect2HorRect( const QPointF& i_ptCenter, const QPolygonF& i_polygonRect )
////------------------------------------------------------------------------------
//{
//    QRectF rctHor;
//
//    if( i_polygonRect.size() == 4 )
//    {
//        double fAngle_rad = getAngleRad( i_polygonRect[0], i_polygonRect[1] );
//
//        if( fAngle_rad != 0.0 )
//        {
//            QPointF ptTopLeft     = rotatePoint( i_ptCenter, i_polygonRect[0], -fAngle_rad );
//            QPointF ptBottomRight = rotatePoint( i_ptCenter, i_polygonRect[2], -fAngle_rad );
//
//            rctHor = QRectF( ptTopLeft, ptBottomRight );
//        }
//        else
//        {
//            rctHor = QRectF( i_polygonRect[0], i_polygonRect[2] );
//        }
//    }
//
//    return rctHor;
//
//} // rotatePolygonRect2HorRect

////------------------------------------------------------------------------------
//QPolygonF ZS::Draw::rotatePolygonRectSelectionPoints2HorRectSelectionPoints( const QPointF& i_ptCenter, const QPolygonF& i_polygonRectSelectionPoints )
////------------------------------------------------------------------------------
//{
//    QPolygonF polygonRectSelectionPoints;
//
//    polygonRectSelectionPoints.resize(CEnumSelectionPoint::count());
//
//    if( i_polygonRectSelectionPoints.size() == CEnumSelectionPoint::count() )
//    {
//        double fAngle_rad = getAngleRad( i_polygonRectSelectionPoints[ESelectionPoint::TopLeft], i_polygonRectSelectionPoints[ESelectionPoint::TopRight] );
//
//        double fDistPtRotate2TopCenter = QLineF(i_polygonRectSelectionPoints[ESelectionPointRotate], i_polygonRectSelectionPoints[ESelectionPoint::TopCenter]).length();
//
//        polygonRectSelectionPoints[ESelectionPoint::TopLeft] = rotatePoint( i_ptCenter, i_polygonRectSelectionPoints[ESelectionPoint::TopLeft], -fAngle_rad );
//        polygonRectSelectionPoints[ESelectionPoint::BottomRight] = rotatePoint( i_ptCenter, i_polygonRectSelectionPoints[ESelectionPoint::BottomRight], -fAngle_rad );
//
//        QRectF rctTmp( polygonRectSelectionPoints[ESelectionPoint::TopLeft], polygonRectSelectionPoints[ESelectionPoint::BottomRight] );
//
//        polygonRectSelectionPoints[ESelectionPoint::TopRight] = rctTmp.topRight();
//        polygonRectSelectionPoints[ESelectionPoint::BottomLeft] = rctTmp.bottomLeft();
//
//        QPointF ptCenterTmp = rctTmp.center();
//
//        polygonRectSelectionPoints[ESelectionPoint::LeftCenter].setX( rctTmp.left() );
//        polygonRectSelectionPoints[ESelectionPoint::LeftCenter].setY( ptCenterTmp.y() );
//        polygonRectSelectionPoints[ESelectionPoint::RightCenter].setX( rctTmp.right() );
//        polygonRectSelectionPoints[ESelectionPoint::RightCenter].setY( ptCenterTmp.y() );
//        polygonRectSelectionPoints[ESelectionPoint::TopCenter].setX( ptCenterTmp.x() );
//        polygonRectSelectionPoints[ESelectionPoint::TopCenter].setY( rctTmp.top() );
//        polygonRectSelectionPoints[ESelectionPoint::BottomCenter].setX( ptCenterTmp.x() );
//        polygonRectSelectionPoints[ESelectionPoint::BottomCenter].setY( rctTmp.bottom() );
//
//        polygonRectSelectionPoints[ESelectionPointRotate].setX( ptCenterTmp.x() );
//        polygonRectSelectionPoints[ESelectionPointRotate].setY( rctTmp.top() - fDistPtRotate2TopCenter );
//
//        polygonRectSelectionPoints[ESelectionPoint::Center] = ptCenterTmp;
//        polygonRectSelectionPoints[ESelectionPointRotate] = ;
//    }
//
//    return polygonRectSelectionPoints;
//
//} // rotatePolygonRectSelectionPoints2HorRectSelectionPoints

//------------------------------------------------------------------------------
/*! @brief Returns the center point of the bounding rectangle defined by the
           given polygon (expected to contain 4 points of a, possibly rotated,
           rectangle).

    @param [in] i_polygonRect
        Polygon with 4 points describing a (possibly rotated) rectangle.

    @return Center point of the bounding rectangle of the given polygon, or
            a default constructed (0, 0) point if the polygon does not
            contain exactly 4 points.
*/
QPointF ZS::Draw::getCenterPointOfPolygonRect( const QPolygonF& i_polygonRect )
//------------------------------------------------------------------------------
{
    QPointF ptCenter;

    if (i_polygonRect.size() == 4) {
        double fXLeft   = i_polygonRect[0].x();
        double fYTop    = i_polygonRect[0].y();
        double fXRight  = i_polygonRect[0].x();
        double fYBottom = i_polygonRect[0].y();
        for (int idxPt = 1; idxPt < i_polygonRect.size(); idxPt++) {
            if (i_polygonRect[idxPt].x() < fXLeft) {
                fXLeft = i_polygonRect[idxPt].x();
            }
            if (i_polygonRect[idxPt].y() < fYTop) {
                fYTop = i_polygonRect[idxPt].y();
            }
            if (i_polygonRect[idxPt].x() > fXRight) {
                fXRight = i_polygonRect[idxPt].x();
            }
            if (i_polygonRect[idxPt].y() > fYBottom) {
                fYBottom = i_polygonRect[idxPt].y();
            }
        }
        if (fXLeft > fXRight) {
            double fXLeftTmp = fXLeft;
            fXLeft = fXRight;
            fXRight = fXLeftTmp;
        }
        if (fYTop > fYBottom) {
            double fYTopTmp = fYTop;
            fYTop = fYBottom;
            fYBottom = fYTopTmp;
        }
        ptCenter.setX( fXLeft + (fXRight-fXLeft)/2.0 );
        ptCenter.setY( fYTop + (fYBottom-fYTop)/2.0 );
    }
    return ptCenter;

} // getCenterPointOfPolygonRect

//------------------------------------------------------------------------------
/*! @brief Calculates the mass center (centroid) point of the given polygon.

    For polygons with just one or two points the mass center is simply the
    point itself respectively the center of the line between the two points.
    For polygons with more than two points the mass center is calculated using
    the standard centroid formula based on the signed area of the polygon.

    @param [in] i_polygon
        Polygon for which the mass center point should be calculated.

    @return Mass center (centroid) point of the polygon.
*/
QPointF ZS::Draw::getMassCenterPointOfPolygon( const QPolygonF& i_polygon )
//------------------------------------------------------------------------------
{
    QPointF ptCenter;
    if (i_polygon.size() == 1) {
        ptCenter = i_polygon[0];
    }
    else if (i_polygon.size() == 2) {
        ptCenter.setX( (i_polygon[0].x() + i_polygon[1].x()) / 2.0 );
        ptCenter.setY( (i_polygon[0].y() + i_polygon[1].y()) / 2.0 );
    }
    else { // if( i_polygon.size() > 2 )
        int idxPt, idxPt2;
        double ai, atmp = 0, xtmp = 0, ytmp = 0;
        for (idxPt = i_polygon.size()-1, idxPt2 = 0; idxPt2 < i_polygon.size(); idxPt = idxPt2, idxPt2++) {
            ai = i_polygon[idxPt].x() * i_polygon[idxPt2].y() - i_polygon[idxPt2].x() * i_polygon[idxPt].y();
            atmp += ai;
            xtmp += (i_polygon[idxPt2].x() + i_polygon[idxPt].x()) * ai;
            ytmp += (i_polygon[idxPt2].y() + i_polygon[idxPt].y()) * ai;
        }
        if (atmp != 0.0) {
            ptCenter.setX( xtmp / (3.0 * atmp) );
            ptCenter.setY( ytmp / (3.0 * atmp) );
        }
        else {
            ptCenter = i_polygon[0];
        }
    }
    return ptCenter;
}

//------------------------------------------------------------------------------
/*! @brief Returns the (axis aligned, not rotated) bounding rectangle of the
           given polygon as a 4 point polygon (TopLeft, TopRight, BottomRight,
           BottomLeft).

    @param [in] i_polygon
        Polygon for which the bounding rectangle should be calculated.

    @return Polygon with 4 points describing the bounding rectangle of the
            given polygon. If the given polygon is empty, all 4 points are
            default constructed (0, 0) points.
*/
QPolygonF ZS::Draw::getBoundingRectPolygon( const QPolygonF& i_polygon )
//------------------------------------------------------------------------------
{
    QPolygonF polygonBoundingRect;
    polygonBoundingRect.resize(4);
    if (i_polygon.size() > 0) {
        double fXLeft   = i_polygon[0].x();
        double fYTop    = i_polygon[0].y();
        double fXRight  = i_polygon[0].x();
        double fYBottom = i_polygon[0].y();
        for (int idxPt = 1; idxPt < i_polygon.size(); idxPt++) {
            if (i_polygon[idxPt].x() < fXLeft) {
                fXLeft = i_polygon[idxPt].x();
            }
            if (i_polygon[idxPt].y() < fYTop) {
                fYTop = i_polygon[idxPt].y();
            }
            if (i_polygon[idxPt].x() > fXRight) {
                fXRight = i_polygon[idxPt].x();
            }
            if (i_polygon[idxPt].y() > fYBottom) {
                fYBottom = i_polygon[idxPt].y();
            }
        }
        if (fXLeft > fXRight) {
            double fXLeftTmp = fXLeft;
            fXLeft = fXRight;
            fXRight = fXLeftTmp;
        }
        if (fYTop > fYBottom) {
            double fYTopTmp = fYTop;
            fYTop = fYBottom;
            fYBottom = fYTopTmp;
        }
        polygonBoundingRect[0] = QPointF(fXLeft,fYTop);
        polygonBoundingRect[1] = QPointF(fXRight,fYTop);
        polygonBoundingRect[2] = QPointF(fXRight,fYBottom);
        polygonBoundingRect[3] = QPointF(fXLeft,fYBottom);
    }
    return polygonBoundingRect;
}

//------------------------------------------------------------------------------
/*! @brief Returns the two focus points of the ellipse defined by the given
           bounding rectangle.

    If the ellipse is a circle (width equals height) both focus points are
    identical and located at the center of the rectangle.

    @param [in] i_rct
        Bounding rectangle of the ellipse.

    @return Polygon with 2 points containing the coordinates of the two focus
            points of the ellipse.
*/
QPolygonF ZS::Draw::getEllipseFocusPoints( const QRectF& i_rct )
//------------------------------------------------------------------------------
{
    QPolygonF plgFocusPoints(2);
    QPointF ptC = i_rct.center();
    if (i_rct.width() == i_rct.height()) {
        plgFocusPoints[0] = ptC;
        plgFocusPoints[1] = ptC;
    }
    else if (i_rct.width() > i_rct.height()) {
        double fe = getEllipseCenterFocusDist(i_rct);
        plgFocusPoints[0] = QPointF( ptC.x() - fe, ptC.y() );
        plgFocusPoints[1] = QPointF( ptC.x() + fe, ptC.y() );
    }
    else { // if( i_rct.width() < i_rct.height() )
        double fe = getEllipseCenterFocusDist(i_rct);
        plgFocusPoints[0] = QPointF( ptC.x(), ptC.y() - fe );
        plgFocusPoints[1] = QPointF( ptC.x(), ptC.y() + fe );
    }
    return plgFocusPoints;
}

//------------------------------------------------------------------------------
/*! @brief Calculates the distance between the center point of the ellipse
           defined by the given bounding rectangle and one of its focus points.

    @param [in] i_rct
        Bounding rectangle of the ellipse.

    @return Distance between the ellipse's center and either of its focus
            points.
*/
double ZS::Draw::getEllipseCenterFocusDist( const QRectF& i_rct )
//------------------------------------------------------------------------------
{
    double fa = i_rct.width();
    double fb = i_rct.height();
    if (fa < fb) {
        double fTmp = fb;
        fb = fa;
        fa = fTmp;
    }
    return sqrt(Math::sqr(fa) - Math::sqr(fb));
}

//------------------------------------------------------------------------------
/*! @brief Returns the coordinates of the given selection point on the given
           line.

    Only ESelectionPoint::Center, ESelectionPoint::TopLeft (interpreted as P1)
    and ESelectionPoint::BottomRight (interpreted as P2) are supported.

    @param [in] i_lin
        Line with the given selection point.
    @param [in] i_selPt
        Selection point at the line whose coordinates have to be returned.

    @return Coordinates of the selection point, or a default constructed
            (0, 0) point if the given selection point is not supported.
*/
QPointF ZS::Draw::getSelectionPointCoors( const QLineF& i_lin, ESelectionPoint i_selPt )
//------------------------------------------------------------------------------
{
    QPointF pt;
    if (i_selPt == ESelectionPoint::Center) {
        pt = i_lin.center();
    }
    else if (i_selPt == ESelectionPoint::TopLeft) {
        pt = i_lin.p1();
    }
    else if (i_selPt == ESelectionPoint::BottomRight) {
        pt = i_lin.p2();
    }
    return pt;
}

//------------------------------------------------------------------------------
/*! @brief Returns the coordinates of the given selection point.

    @param [in] i_rct
        Rectangle with the given selection point.
    @param [in] i_selPt
        Selection point at the rectangle whose coordinates have to be returned.
*/
QPointF ZS::Draw::getSelectionPointCoors( const QRectF& i_rct, ESelectionPoint i_selPt )
//------------------------------------------------------------------------------
{
    QPointF pt;
    if (i_selPt == ESelectionPoint::Center) {
        pt = i_rct.center();
    }
    else if (i_selPt == ESelectionPoint::TopLeft) {
        pt = i_rct.topLeft();
    }
    else if (i_selPt == ESelectionPoint::TopRight) {
        pt = i_rct.topRight();
    }
    else if (i_selPt == ESelectionPoint::BottomRight) {
        pt = i_rct.bottomRight();
    }
    else if (i_selPt == ESelectionPoint::BottomLeft) {
        pt = i_rct.bottomLeft();
    }
    else if (i_selPt == ESelectionPoint::TopCenter) {
        pt = QPointF(i_rct.center().x(), i_rct.top());
    }
    else if (i_selPt == ESelectionPoint::RightCenter) {
        pt = QPointF(i_rct.right(), i_rct.center().y());
    }
    else if (i_selPt == ESelectionPoint::BottomCenter) {
        pt = QPointF(i_rct.center().x(), i_rct.bottom());
    }
    else if (i_selPt == ESelectionPoint::LeftCenter) {
        pt = QPointF(i_rct.left(), i_rct.center().y());
    }
    else if (i_selPt == ESelectionPoint::RotateTop) {
        pt = QPointF(i_rct.center().x(), i_rct.top() - getSelectionPointRotateDistance());
    }
    else if (i_selPt == ESelectionPoint::RotateBottom) {
        pt = QPointF(i_rct.center().x(), i_rct.bottom() + getSelectionPointRotateDistance());
    }
    return pt;
}

//------------------------------------------------------------------------------
/*! @brief Returns the coordinates of the given selection point.

    @param [in] i_polygon
        Polygon containing the shape point or line center point.
    @param [in] i_selPtType
        Type of the selection point. Only PolygonPoint or LineCenterPoint is allowed here.
    @param [in] i_idxPtOrLine
        Depending on the selection point type either the index of the
        shape point (starting with index 0) or the index of the line segment
        (also starting with index 0).
        A polyline with 5 points has 4 line segments (L0 to L3).
        A polygon with 5 points has 5 line segments (L0 to L4).

         P0 +----L0----+ P1
            |          L1
            |          + P2
            L4        /
            |       L2
            |       /
         P4 +--L3--+ P3
*/
QPointF ZS::Draw::getSelectionPointCoors(
    const QPolygonF& i_polygon, ESelectionPointType i_selPtType, int i_idxPtOrLine)
//------------------------------------------------------------------------------
{
    QPointF pt;
    if (i_selPtType == ESelectionPointType::PolygonPoint) {
        if (!i_polygon.empty() && (i_idxPtOrLine < i_polygon.size())) {
            pt = i_polygon[i_idxPtOrLine];
        }
    }
    else if (i_selPtType == ESelectionPointType::LineCenterPoint) {
        if (!i_polygon.empty() && (i_idxPtOrLine < i_polygon.size())) {
            if (i_idxPtOrLine < (i_polygon.size()-1)) {
                pt = QLineF(i_polygon[i_idxPtOrLine], i_polygon[i_idxPtOrLine+1]).center();
            }
            else {
                pt = QLineF(i_polygon[i_idxPtOrLine], i_polygon[0]).center();
            }
        }
    }
    else {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, CEnumSelectionPointType(i_selPtType).toString());
    }
    return pt;
}

//------------------------------------------------------------------------------
/*! @brief Calculates the best position at the given rectangle to connect a line.

    The best position is one of the center points at the given rectangle.

    "QLineF::angle" is used to calculate the angle of the line between the two anchor points.

    From Qts documentation:
    -----------------------
    The return value will be in the range of values from 0.0 up
    to but not including 360.0. The angles are measured counter-clockwise from
    a point on the x-axis to the right of the origin (x > 0).
    The following diagram should also clarify whats been returned by "QLineF::angle":

                     90°
       135°    16     1     2    45°
            15        |        3
          14      +---+---+      4
    180° 13-------| Label |-------5   0°  (360°)
          12      +---+---+      6
            11        |        7
       225°    10     9     8   315°
                     270°

    Selection Point Position | clockwise | Selectoin Point
    of "Parent Item"         |           | of Label
    -------------------------+-----------+-----------------
    16, 1, 2                 | 135°-45°  | TopCenter
    3, 4, 5, 6, 7            |  45°-315° | RightCenter
    8, 9, 10                 | 315°-225° | BottomCenter
    11, 12, 13, 14, 15       | 225°-135° | LeftCenter

    If the angle is calculated the distance between the linked selection point
    of the parent item to the anchor line will also be taken into account.
    E.g. if the label is very close to the parent item it is better not to draw
    the anchor line.

    @param [in] i_line
    @param [in] i_rct
    @param [out] o_pSelPt

    @return Coorindates of the selection points on the bounding rectangle.
*/
QPointF ZS::Draw::getSelectionPointCoors(
    const QLineF& i_lin, const QRectF& i_rct, ESelectionPoint* o_pSelPt )
//------------------------------------------------------------------------------
{
    double fAngle = i_lin.angle();
    ESelectionPoint selPt = ESelectionPoint::None;
    if (fAngle >= 45.0 && fAngle <= 135.0) {
        selPt = ESelectionPoint::TopCenter;
    }
    else if (fAngle >= 225.0 && fAngle <= 315.0) {
        selPt = ESelectionPoint::BottomCenter;
    }
    else if (fAngle > 135.0 && fAngle < 225.0) {
        selPt = ESelectionPoint::LeftCenter;
    }
    else if ((fAngle > 315.0 && fAngle <= 360.0) || (fAngle >= 0.0 && fAngle < 45.0)) {
        selPt = ESelectionPoint::RightCenter;
    }
    if (o_pSelPt != nullptr) {
        *o_pSelPt = selPt;
    }
    return ZS::Draw::getSelectionPointCoors(i_rct, selPt);
}

//------------------------------------------------------------------------------
/*! @brief Returns a line with the given length and angle starting at the passed point.

    @param [in] i_ptStart
        Start point of the line to be returned.
    @param [in] i_polarCoors
        Desired length and angle of the resulting line.
        The angle must be passed clockwise counted as used by the graphics item
        coordinate system with 0.0 degrees at 3 o'clock.

    @note In contrast to the graphics item coordinate system QLineF counts the
          angle counter clockwise with 0.0 degrees at 3 o'clock.

          QLineF(P1, P2).angle()
          ----------------------

                            90°
                            P2
                            +       Angle is counter clockwise counted
                            |
                            |P1
            180° P2 +-------+-------+ P2 0.0°
                            |
                            |
                            +
                            P2
                           270°

          QGraphicsItem coordinate system
          -------------------------------

                           270°
                            +       Angle is clockwise counted
                            |
                            |
               180° +-------+-------+ 0.0°
                            |
                            |
                            +
                            90°

    @Examples
    ---------

    Input: Any Length, Angle = -90° (= +270°)

                  ptEnd
                    +
                    |
         Calculated |
         Line       | -90°
                    +
                  ptStart

    Input: Any Length, Angle = 60°

                  ptStart
                    +
                     \
         Calculated   \   60°
         Line          \
                        \
                         + ptEnd
*/
QLineF ZS::Draw::getLineFromPolar(const QPointF& i_ptStart, const SPolarCoors& i_polarCoors)
//------------------------------------------------------------------------------
{
    double fAngle_degrees = Math::toCounterClockWiseAngleDegree(i_polarCoors.m_fAngle_degrees);
    QLineF line = QLineF::fromPolar(i_polarCoors.m_fLength_px, fAngle_degrees);
    line.translate(i_ptStart);
    return line;
}

//------------------------------------------------------------------------------
/*! @brief Calculates the length and angle (polar coordinates) for a given point
           in relation to the given start (center) point.

    @note The returned angle is clockwise counted (see getLineFromPolar).

    @param [in] i_pt
        Point for which the polar coordinates should be calculated.

    @param [in] i_ptCenter
        Center point to which the polar coordinates have to be calculated.

    @note see getLineFromPolar.

    @Examples
    ---------

                                                               pt +
                0°                                                | 270°
    ptCenter +-----+ Pt   ptCenter               ptCenter         |
                              +                     +             +
                               \                   /           ptCenter
                                \  60°            /  120°
                                 \               /
                                  + Pt       Pt +
*/
SPolarCoors ZS::Draw::getPolarCoors(const QPointF& i_pt, const QPointF& i_ptCenter)
//------------------------------------------------------------------------------
{
    QLineF lineToPt(i_ptCenter, i_pt);
    double fAngle_degrees = lineToPt.angle();
    fAngle_degrees = Math::toCounterClockWiseAngleDegree(fAngle_degrees);
    return SPolarCoors(lineToPt.length(), fAngle_degrees);
}

//------------------------------------------------------------------------------
/*! @brief Calculates the length and angle (polar coordinates) for a given point
           in relation to the selection point at the given rectangle.

    @note The returned angle is clockwise counted (see getLineFromPolar).

    @param [in] i_pt
        Point for which the polar coordinates should be calculated.
    @param [in] i_rctBounding
        Bounding rectangle containing the selection point.
    @param [in] i_selPtType
        Type of the selection point. Only BoundingRectangle is allowed here.
    @param [in] i_selPt
        Selection point at the bounding rectangle.

    @note see getLineFromPolar.
*/
SPolarCoors ZS::Draw::getPolarCoors(
    const QPointF& i_pt, const QRectF& i_rctBounding,
    ESelectionPointType i_selPtType, ESelectionPoint i_selPt)
//------------------------------------------------------------------------------
{
    if (i_selPtType != ESelectionPointType::BoundingRectangle) {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, CEnumSelectionPointType(i_selPtType).toString());
    }
    QPointF ptCenter = getSelectionPointCoors(i_rctBounding, i_selPt);
    return getPolarCoors(i_pt, ptCenter);
}

//------------------------------------------------------------------------------
/*! @brief Calculates the length and angle (polar coordinates) for a given point
           in relation to the shape point or line center point of the given polygon.

    @note The returned angle is clockwise counted (see getLineFromPolar).

    @param [in] i_pt
        Point for which the polar coordinates should be calculated.
    @param [in] i_polygon
        Polygon containing the shape point or line center point.
    @param [in] i_selPtType
        Type of the selection point. Only PolygonPoint or LineCenterPoint is allowed here.
    @param [in] i_idxPtOrLine
        Depending on the selection point type either the index of the
        shape point (starting with index 0) or the index of the line segment
        (also starting with index 0).
        A polyline with 5 points has 4 line segments (L0 to L3).
        A polygon with 5 points has 5 line segments (L0 to L4).

         P0 +----L0----+ P1
            |          L1
            |          + P2
            L4        /
            |       L2
            |       /
         P4 +--L3--+ P3

    @note see getLineFromPolar.
*/
SPolarCoors ZS::Draw::getPolarCoors(
    const QPointF& i_pt, const QPolygonF& i_polygon,
    ESelectionPointType i_selPtType, int i_idxPtOrLine)
//------------------------------------------------------------------------------
{
    if ((i_selPtType != ESelectionPointType::PolygonPoint) && (i_selPtType != ESelectionPointType::LineCenterPoint)) {
        throw CException(__FILE__, __LINE__, EResultArgOutOfRange, CEnumSelectionPointType(i_selPtType).toString());
    }
    QPointF ptCenter = getSelectionPointCoors(i_polygon, i_selPtType, i_idxPtOrLine);
    return getPolarCoors(i_pt, ptCenter);
}

//------------------------------------------------------------------------------
/*! @brief Calculates the perpendicular line to the given line.
           The start point of the resulting line is at the passed point.
           The end point of the resulting line is on the given line.

                i_pt
                 x
                 | Perpendicular line through i_pt
                 |
        P1 +-----x-------------------------+ P2 i_line

    @param [in] i_line
        Line for which the perpendicular should be calculated.
    @param [in] i_pt
        Start point from which the perpendicular line starts.
    @param [in] i_fMinLength_px
        Minimum length of the returned perpendicular line.
        Ignored if set to value <= 0.0.
        For values > 0.0 the returned perpendiculars length is of this
        minimum length. Useful if the passed line is on the given line
        as in this case the resulting line would have zero length.
    @param [out] o_pPtIntersection
        Intersection of the perpendicular line with the passed line.

    @return Perpendicular line with the given length whose start point is
            at the given point and whose end point is on the given line.
            If for the mimimum length a value > 0.0 is provided, the end point may
            not be on the given line but the perpendicular may pass the given line.
            If for the mimimum length a value <= 0.0 is provided, the end point may
            be on the given line. In addition the length of the perpendicular may be 0.0.
*/
QLineF ZS::Draw::getPerpendicularLine(
    const QLineF& i_line, const QPointF& i_pt, double i_fMinLength_px, QPointF* o_pPtIntersection)
//------------------------------------------------------------------------------
{
    QPointF ptIntersection;
    // Find parallel line to the given line that passes through the given point.
    QPointF ptOffset = i_pt - i_line.p1();
    QLineF parallelLine = i_line.translated(ptOffset);
    // Returns a line that is perpendicular to this line with the same starting point and length.
    QLineF perpendicularLineTmp = parallelLine.normalVector();
    // Now get the intersection point of the perpendicular line with the given line.
    perpendicularLineTmp.intersects(i_line, &ptIntersection);
    // Return the line from the given point to the intersection point.
    QLineF perpendicularLine(i_pt, ptIntersection);
    if (i_fMinLength_px > 0.0 && perpendicularLine.length() < i_fMinLength_px) {
        // If the passed point lies on the passed line or the extended line ..
        if (i_pt == ptIntersection) {
            // .. use the calculated normal vector.
            perpendicularLine = perpendicularLineTmp;
        }
        perpendicularLine.setLength(i_fMinLength_px);
    }
    if (o_pPtIntersection != nullptr) {
        *o_pPtIntersection = ptIntersection;
    }
    return perpendicularLine;
}

////------------------------------------------------------------------------------
//QString ZS::Draw::qRect2Str( const QPolygon& i_polygon, const QString& i_strSeparator )
////------------------------------------------------------------------------------
//{
//    QString str;
//    if (i_polygon.size() >= 4) {
//        for (int idxPt = 0; idxPt < i_polygon.size() && idxPt < 4; idxPt++) {
//            if (idxPt > 0) str += i_strSeparator;
//            str += qPoint2Str(i_polygon[idxPt], i_strSeparator);
//        }
//    }
//    return str;
//}
//
////------------------------------------------------------------------------------
//QString ZS::Draw::qRect2Str( const QPolygonF& i_polygon, const QString& i_strSeparator, char i_cF, int i_iPrecision, bool i_bRound2Nearest )
////------------------------------------------------------------------------------
//{
//    QString str;
//    if (i_polygon.size() >= 4) {
//        for (int idxPt = 0; idxPt < i_polygon.size() && idxPt < 4; idxPt++) {
//            if (idxPt > 0) str += i_strSeparator;
//            str += qPoint2Str(i_polygon[idxPt], i_strSeparator, i_cF, i_iPrecision, i_bRound2Nearest);
//        }
//    }
//    return str;
//}

//------------------------------------------------------------------------------
/*! @brief Converts the given integer polygon into a human readable string.

    @param [in] i_polygon
        Polygon to be converted.
    @param [in] i_strSeparator
        Separator to be used between the individual polygon points.

    @return String containing the number of points followed by a list of the
            index and coordinates of each polygon point.
*/
QString ZS::Draw::qPolygon2Str( const QPolygon& i_polygon, const QString& i_strSeparator )
//------------------------------------------------------------------------------
{
    QString str = "[" + QString::number(i_polygon.size()) + "]";
    if (!i_polygon.isEmpty()) {
        str += "(";
        for (int idxPt = 0; idxPt < i_polygon.size(); idxPt++) {
            if (!str.endsWith("(")) str += i_strSeparator;
            str += QString::number(idxPt) + ": {" + qPoint2Str(i_polygon[idxPt]) + "}";
        }
        str += ")";
    }
    return str;
}

//------------------------------------------------------------------------------
/*! @brief Converts the given floating point polygon into a human readable
           string.

    @param [in] i_polygon
        Polygon to be converted.
    @param [in] i_strSeparator
        Separator to be used between the individual polygon points.
    @param [in] i_cF
        Format character forwarded to qPoint2Str() to format each coordinate.
    @param [in] i_iPrecision
        Number of decimal digits forwarded to qPoint2Str() to format each
        coordinate.
    @param [in] i_bRound2Nearest
        If true, forwarded to qPoint2Str() to round each coordinate to the
        nearest representable value at the given precision.

    @return String containing the number of points followed by a list of the
            index and coordinates of each polygon point.
*/
QString ZS::Draw::qPolygon2Str( const QPolygonF& i_polygon, const QString& i_strSeparator, char i_cF, int i_iPrecision, bool i_bRound2Nearest )
//------------------------------------------------------------------------------
{
    QString str = "[" + QString::number(i_polygon.size()) + "]";
    if (!i_polygon.isEmpty()) {
        str += "(";
        for (int idxPt = 0; idxPt < i_polygon.size(); idxPt++) {
            if (!str.endsWith("(")) str += i_strSeparator;
            str += QString::number(idxPt) + ": {" + qPoint2Str(i_polygon[idxPt], i_strSeparator, i_cF, i_iPrecision, i_bRound2Nearest) + "}";
        }
        str += ")";
    }
    return str;
}

////------------------------------------------------------------------------------
//QPolygon ZS::Draw::str2QPolygon( const QString& i_str, bool* o_pbConverted, const QString& i_strSeparator )
////------------------------------------------------------------------------------
//{
//    bool bConverted = false;
//    QPolygon plg;
//    QStringList strlst = i_str.split(i_strSeparator);
//    for (int idxPt = 0; idxPt < strlst.size(); idxPt++) {
//        QString strPt = strlst[idxPt];
//        QPoint pt = str2QPoint(strPt, &bConverted, i_strSeparator);
//        if (!bConverted) {
//            break;
//        }
//        plg.append(pt);
//    }
//    if (o_pbConverted != nullptr) {
//        *o_pbConverted = bConverted;
//    }
//    return plg;
//}

////------------------------------------------------------------------------------
//QPolygonF ZS::Draw::str2QPolygonF( const QString& i_str, bool* o_pbConverted, const QString& i_strSeparator )
////------------------------------------------------------------------------------
//{
//    bool bConverted = false;
//    QPolygonF plg;
//    QStringList strlst = i_str.split(i_strSeparator);
//    for (int idxPt = 0; idxPt < strlst.size(); idxPt++) {
//        QString strPt = strlst[idxPt];
//        QPointF pt = str2QPointF(strPt, &bConverted, i_strSeparator);
//        if (!bConverted) {
//            break;
//        }
//        plg.append(pt);
//    }
//    if (o_pbConverted != nullptr) {
//        *o_pbConverted = bConverted;
//    }
//    return plg;
//}

//------------------------------------------------------------------------------
/*! @brief Returns the graphical objects contained in the given list of
           graphics items, filtered by the given parent group and sorted by
           the given sort order.

    Items which are not graphical objects (CGraphObj), selection points or
    labels are ignored. Only items whose parent branch matches the given
    parent group (or, if i_pGraphObjGroupParent is nullptr, items without a
    parent branch) are included in the result.

    @param [in] i_pGraphObjGroupParent
        Parent group the items must belong to in order to be included in the
        result. If nullptr, only items without a parent branch are included.
    @param [in] i_arpGraphicItems
        List of graphics items to be filtered and sorted.
    @param [in] i_sortOrder
        Desired sort order of the resulting list. For stacking order the
        items are sorted by their index within the parent branch, for name
        order the items are sorted alphabetically by their name.

    @return List of graphical objects matching the given parent group, sorted
            according to the given sort order.
*/
QList<CGraphObj*> ZS::Draw::sortItems(
    CGraphObjGroup* i_pGraphObjGroupParent,
    QList<QGraphicsItem*> i_arpGraphicItems,
    EGraphObjSortOrder i_sortOrder)
//------------------------------------------------------------------------------
{
    QList<CGraphObj*> arpGraphObjsSorted;
    if (    (i_sortOrder == EGraphObjSortOrder::StackingOrderAscending)
        ||  (i_sortOrder == EGraphObjSortOrder::StackingOrderDescending))
    {
        std::map<int, CGraphObj*> arpMapGraphObjsSorted;
        for (QGraphicsItem* pGraphicsItem : i_arpGraphicItems) {
            CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pGraphicsItem);
            if ((pGraphObj != nullptr) && !pGraphObj->isSelectionPoint() && !pGraphObj->isLabel()) {
                if (i_pGraphObjGroupParent == nullptr) {
                    if (pGraphObj->parentGroup() == nullptr) {
                        arpMapGraphObjsSorted.emplace(pGraphObj->indexInParentBranch(), pGraphObj);
                    }
                }
                else  {
                    if (pGraphObj->parentGroup() == i_pGraphObjGroupParent) {
                        arpMapGraphObjsSorted.emplace(pGraphObj->indexInParentBranch(), pGraphObj);
                    }
                }
            }
        }
        if (i_sortOrder == EGraphObjSortOrder::StackingOrderDescending) {
            for (auto it = arpMapGraphObjsSorted.rbegin(); it != arpMapGraphObjsSorted.rend(); ++it) {
                arpGraphObjsSorted.append(it->second);
            }
        }
        else {
            for (auto it = arpMapGraphObjsSorted.cbegin(); it != arpMapGraphObjsSorted.cend(); ++it) {
                arpGraphObjsSorted.append(it->second);
            }
        }
    }
    else {
        std::map<QString, CGraphObj*> arpMapGraphObjsSorted;
        for (QGraphicsItem* pGraphicsItem : i_arpGraphicItems) {
            CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pGraphicsItem);
            if (i_pGraphObjGroupParent == nullptr) {
                if (pGraphObj->parentBranch() == nullptr) {
                    arpMapGraphObjsSorted.emplace(pGraphObj->name(), pGraphObj);
                }
            }
            else  {
                if (pGraphObj->parentBranch() == i_pGraphObjGroupParent) {
                    arpMapGraphObjsSorted.emplace(pGraphObj->name(), pGraphObj);
                }
            }
        }
        if (i_sortOrder == EGraphObjSortOrder::NameDescending) {
            for (auto it = arpMapGraphObjsSorted.rbegin(); it != arpMapGraphObjsSorted.rend(); ++it) {
                arpGraphObjsSorted.append(it->second);
            }
        }
        else {
            for (auto it = arpMapGraphObjsSorted.cbegin(); it != arpMapGraphObjsSorted.cend(); ++it) {
                arpGraphObjsSorted.append(it->second);
            }
        }
    }
    return arpGraphObjsSorted;
}

//==============================================================================
// namespace ZS::Draw::XmlStreamParser
//==============================================================================

//------------------------------------------------------------------------------
/*! @brief Raises an error on the given XML stream reader indicating that a
           mandatory attribute has not been defined for the given element.

    @param [in,out] i_xmlStreamReader
        XML stream reader on which the error is raised.
    @param [in] i_strElemName
        Name of the XML element the attribute belongs to.
    @param [in] i_strAttrName
        Name of the missing attribute.
*/
void ZS::Draw::XmlStreamParser::raiseErrorAttributeNotDefined(
    QXmlStreamReader& i_xmlStreamReader,
    const QString& i_strElemName,
    const QString& i_strAttrName)
//------------------------------------------------------------------------------
{
    i_xmlStreamReader.raiseError(
        "Attribute \"" + i_strAttrName + "\" for element \"" + i_strElemName + "\" not defined");
}

//------------------------------------------------------------------------------
/*! @brief Raises an error on the given XML stream reader indicating that an
           attribute's value could not be converted or is out of range.

    @param [in,out] i_xmlStreamReader
        XML stream reader on which the error is raised.
    @param [in] i_strElemName
        Name of the XML element the attribute belongs to.
    @param [in] i_strAttrName
        Name of the attribute whose value is invalid.
    @param [in] i_strAttrVal
        Invalid value read for the attribute.
*/
void ZS::Draw::XmlStreamParser::raiseErrorAttributeOutOfRange(
    QXmlStreamReader& i_xmlStreamReader,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    const QString& i_strAttrVal)
//------------------------------------------------------------------------------
{
    i_xmlStreamReader.raiseError(
        "Attribute \"" + i_strAttrName + "\" for element \"" + i_strElemName + "\" (=" + i_strAttrVal + ") is out of range");
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the scale dimension unit from the given
           attribute of the given element's attributes.

    If the attribute is missing and marked as mandatory, or if its value
    cannot be converted, an error is raised on the XML stream reader
    (see raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_eDefaultVal
        Default value returned if the attribute is missing and not mandatory.

    @return Scale dimension unit read from the attribute, or i_eDefaultVal if
            the attribute was missing and not mandatory.
*/
CEnumScaleDimensionUnit ZS::Draw::XmlStreamParser::getDimensionUnit(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    const CEnumScaleDimensionUnit& i_eDefaultVal )
//------------------------------------------------------------------------------
{
    CEnumScaleDimensionUnit dimensionUnit = i_eDefaultVal;
    if( !i_xmlStreamAttrs.hasAttribute(i_strAttrName) ) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        bool bOk = true;
        CEnumScaleDimensionUnit eVal = CEnumScaleDimensionUnit::fromString(strAttrVal, &bOk);
        if (bOk) {
            dimensionUnit = eVal;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return dimensionUnit;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the Y axis scale orientation from the given
           attribute of the given element's attributes.

    If the attribute is missing and marked as mandatory, or if its value
    cannot be converted, an error is raised on the XML stream reader
    (see raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_eDefaultVal
        Default value returned if the attribute is missing and not mandatory.

    @return Y axis scale orientation read from the attribute, or i_eDefaultVal
            if the attribute was missing and not mandatory.
*/
CEnumYScaleAxisOrientation ZS::Draw::XmlStreamParser::getYScaleAxisOrientation(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    const CEnumYScaleAxisOrientation& i_eDefaultVal )
//------------------------------------------------------------------------------
{
    CEnumYScaleAxisOrientation yScaleAxisOrientation = i_eDefaultVal;
    if( !i_xmlStreamAttrs.hasAttribute(i_strAttrName) ) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        bool bOk = true;
        CEnumYScaleAxisOrientation eVal = CEnumYScaleAxisOrientation::fromString(strAttrVal, &bOk);
        if (bOk) {
            yScaleAxisOrientation = eVal;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return yScaleAxisOrientation;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the normed paper size from the given attribute
           of the given element's attributes.

    If the attribute is missing and marked as mandatory, or if its value
    cannot be converted, an error is raised on the XML stream reader
    (see raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_eDefaultVal
        Default value returned if the attribute is missing and not mandatory.

    @return Normed paper size read from the attribute, or i_eDefaultVal if the
            attribute was missing and not mandatory.
*/
CEnumNormedPaperSize ZS::Draw::XmlStreamParser::getNormedPaperSize(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    const CEnumNormedPaperSize& i_eDefaultVal )
//------------------------------------------------------------------------------
{
    CEnumNormedPaperSize paperSize = i_eDefaultVal;
    if( !i_xmlStreamAttrs.hasAttribute(i_strAttrName) ) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        bool bOk = true;
        CEnumNormedPaperSize eVal = CEnumNormedPaperSize::fromString(strAttrVal, &bOk);
        if (bOk) {
            paperSize = eVal;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return paperSize;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the orientation from the given attribute of the
           given element's attributes.

    If the attribute is missing and marked as mandatory, or if its value
    cannot be converted, an error is raised on the XML stream reader
    (see raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_eDefaultVal
        Default value returned if the attribute is missing and not mandatory.

    @return Orientation read from the attribute, or i_eDefaultVal if the
            attribute was missing and not mandatory.
*/
CEnumOrientation ZS::Draw::XmlStreamParser::getOrientation(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    const CEnumOrientation& i_eDefaultVal )
//------------------------------------------------------------------------------
{
    CEnumOrientation orientation = i_eDefaultVal;
    if( !i_xmlStreamAttrs.hasAttribute(i_strAttrName) ) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        bool bOk = true;
        CEnumOrientation eVal = CEnumOrientation::fromString(strAttrVal, &bOk);
        if (bOk) {
            orientation = eVal;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return orientation;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the line style from the given attribute of the
           given element's attributes.

    If the attribute is missing and marked as mandatory, or if its value
    cannot be converted, an error is raised on the XML stream reader
    (see raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_eDefaultVal
        Default value returned if the attribute is missing and not mandatory.

    @return Line style read from the attribute, or i_eDefaultVal if the
            attribute was missing and not mandatory.
*/
CEnumLineStyle ZS::Draw::XmlStreamParser::getLineStyle(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    const CEnumLineStyle& i_eDefaultVal )
//------------------------------------------------------------------------------
{
    CEnumLineStyle eLineStyle = i_eDefaultVal;
    if( !i_xmlStreamAttrs.hasAttribute(i_strAttrName) ) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        bool bOk = true;
        CEnumLineStyle eVal = CEnumLineStyle::fromString(strAttrVal, &bOk);
        if (bOk) {
            eLineStyle = eVal;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return eLineStyle;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the text size from the given attribute of the
           given element's attributes.

    If the attribute is missing and marked as mandatory, or if its value
    cannot be converted, an error is raised on the XML stream reader
    (see raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_eDefaultVal
        Default value returned if the attribute is missing and not mandatory.

    @return Text size read from the attribute, or i_eDefaultVal if the
            attribute was missing and not mandatory.
*/
ETextSize ZS::Draw::XmlStreamParser::getTextSize(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    ETextSize i_eDefaultVal )
//------------------------------------------------------------------------------
{
    ETextSize textSize = i_eDefaultVal;
    if( !i_xmlStreamAttrs.hasAttribute(i_strAttrName) ) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        bool bOk = true;
        ETextSize eVal = str2TextSize(strAttrVal, &bOk);
        if (bOk) {
            textSize = eVal;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return textSize;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the text style from the given attribute of the
           given element's attributes.

    If the attribute is missing and marked as mandatory, or if its value
    cannot be converted, an error is raised on the XML stream reader
    (see raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_eDefaulVal
        Default value returned if the attribute is missing and not mandatory.

    @return Text style read from the attribute, or i_eDefaulVal if the
            attribute was missing and not mandatory.
*/
CEnumTextStyle ZS::Draw::XmlStreamParser::getTextStyle(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    const CEnumTextStyle& i_eDefaulVal )
//------------------------------------------------------------------------------
{
    CEnumTextStyle eTextStyle = i_eDefaulVal;
    if( !i_xmlStreamAttrs.hasAttribute(i_strAttrName) ) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        bool bOk = true;
        CEnumTextStyle eVal = CEnumTextStyle::fromString(strAttrVal, &bOk);
        if (bOk) {
            eTextStyle = eVal;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return eTextStyle;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the text effect from the given attribute of the
           given element's attributes.

    If the attribute is missing and marked as mandatory, or if its value
    cannot be converted, an error is raised on the XML stream reader
    (see raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_eDefaultVal
        Default value returned if the attribute is missing and not mandatory.

    @return Text effect read from the attribute, or i_eDefaultVal if the
            attribute was missing and not mandatory.
*/
CEnumTextEffect ZS::Draw::XmlStreamParser::getTextEffect(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    const CEnumTextEffect& i_eDefaultVal )
//------------------------------------------------------------------------------
{
    CEnumTextEffect eTextEffect = i_eDefaultVal;
    if( !i_xmlStreamAttrs.hasAttribute(i_strAttrName) ) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        bool bOk = true;
        CEnumTextEffect eVal = CEnumTextEffect::fromString(strAttrVal, &bOk);
        if (bOk) {
            eTextEffect = eVal;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return eTextEffect;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the unit from the given attribute of the given
           element's attributes.

    If the attribute is missing and marked as mandatory, an error is raised
    on the XML stream reader (see raiseErrorAttributeNotDefined()). If the
    attribute value does not represent a valid unit, an error is raised via
    raiseErrorAttributeOutOfRange().

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_unitDefault
        Default value returned if the attribute is missing and not mandatory.

    @return Unit read from the attribute, or i_unitDefault if the attribute
            was missing and not mandatory.
*/
CUnit ZS::Draw::XmlStreamParser::getUnit(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    const CUnit& i_unitDefault )
//------------------------------------------------------------------------------
{
    CUnit unit = i_unitDefault;
    if( !i_xmlStreamAttrs.hasAttribute(i_strAttrName) ) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        CUnit unitTmp = strAttrVal;
        if (unitTmp.isValid()) {
            unit = unitTmp;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return unit;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the physical value from the given attribute of
           the given element's attributes.

    If the attribute is missing and marked as mandatory, an error is raised
    on the XML stream reader (see raiseErrorAttributeNotDefined()). If the
    attribute value does not represent a valid physical value, an error is
    raised via raiseErrorAttributeOutOfRange().

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_physValDefault
        Default value returned if the attribute is missing and not mandatory.

    @return Physical value read from the attribute, or i_physValDefault if
            the attribute was missing and not mandatory.
*/
CPhysVal ZS::Draw::XmlStreamParser::getPhysVal(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    const CPhysVal& i_physValDefault )
//------------------------------------------------------------------------------
{
    CPhysVal physVal = i_physValDefault;
    if( !i_xmlStreamAttrs.hasAttribute(i_strAttrName) ) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        CPhysVal physValTmp(Units.Length);
        physValTmp = strAttrVal;
        if (physValTmp.isValid()) {
            physVal = physValTmp;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return physVal;
}

//------------------------------------------------------------------------------
/*! @brief Reads the font family from the given attribute of the given
           element's attributes.

    If the attribute is missing and marked as mandatory, an error is raised
    on the XML stream reader (see raiseErrorAttributeNotDefined()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_fntDefault
        Default font (and family) returned if the attribute is missing and
        not mandatory.

    @return Font with the family set to the attribute's value, or i_fntDefault
            if the attribute was missing and not mandatory.
*/
QFont ZS::Draw::XmlStreamParser::getFont(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    const QFont& i_fntDefault )
//------------------------------------------------------------------------------
{
    QFont fnt = i_fntDefault;
    if (!i_xmlStreamAttrs.hasAttribute(i_strAttrName)) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        fnt.setFamily(strAttrVal);
    }
    return fnt;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the color from the given attribute of the given
           element's attributes.

    If the attribute is missing and marked as mandatory, an error is raised
    on the XML stream reader (see raiseErrorAttributeNotDefined()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_clrDefault
        Default color returned if the attribute is missing and not mandatory.

    @return Color read from the attribute (parsed via QColor::setNamedColor()
            or QColor::fromString() depending on the Qt version), or
            i_clrDefault if the attribute was missing and not mandatory.
*/
QColor ZS::Draw::XmlStreamParser::getColor(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    const QColor& i_clrDefault )
//------------------------------------------------------------------------------
{
    QColor clr = i_clrDefault;
    if (!i_xmlStreamAttrs.hasAttribute(i_strAttrName)) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        clr.setNamedColor(strAttrVal);
        #else
        clr = QColor::fromString(strAttrVal);
        #endif
    }
    return clr;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the boolean value from the given attribute of
           the given element's attributes.

    If the attribute is missing and marked as mandatory, or if its value
    cannot be converted, an error is raised on the XML stream reader
    (see raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_bValDefault
        Default value returned if the attribute is missing and not mandatory.

    @return Boolean value read from the attribute, or i_bValDefault if the
            attribute was missing and not mandatory.
*/
bool ZS::Draw::XmlStreamParser::getBoolVal(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    bool i_bValDefault )
//------------------------------------------------------------------------------
{
    bool bVal = i_bValDefault;
    if (!i_xmlStreamAttrs.hasAttribute(i_strAttrName)) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        bool bOk = true;
        bool bValTmp = str2Bool(strAttrVal, &bOk);
        if (bOk) {
            bVal = bValTmp;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return bVal;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the integer value from the given attribute of
           the given element's attributes.

    If the attribute is missing and marked as mandatory, or if its value
    cannot be converted, an error is raised on the XML stream reader
    (see raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_iValDefault
        Default value returned if the attribute is missing and not mandatory.

    @return Integer value read from the attribute, or i_iValDefault if the
            attribute was missing and not mandatory.
*/
int ZS::Draw::XmlStreamParser::getIntVal(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    int i_iValDefault )
//------------------------------------------------------------------------------
{
    int iVal = i_iValDefault;
    if (!i_xmlStreamAttrs.hasAttribute(i_strAttrName)) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        bool bOk = true;
        int iValTmp = strAttrVal.toInt(&bOk);
        if (bOk) {
            iVal = iValTmp;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return iVal;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts a pair of two integer values, separated by the
           given delimiter, from the given attribute of the given element's
           attributes.

    If the attribute is missing and marked as mandatory, or if its value does
    not consist of exactly two integer values separated by the given
    delimiter, an error is raised on the XML stream reader (see
    raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_strDelimiter
        Delimiter used to split the attribute's value into the two integer
        values.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_valDefault
        Default value returned if the attribute is missing and not mandatory.

    @return Pair of integer values read from the attribute, or i_valDefault if
            the attribute was missing and not mandatory.
*/
std::pair<int, int> ZS::Draw::XmlStreamParser::getIntPair(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    const QString& i_strDelimiter,
    bool i_bAttrIsMandatory,
    const std::pair<int, int>& i_valDefault )
//------------------------------------------------------------------------------
{
    std::pair<int, int> iPair = i_valDefault;
    if (!i_xmlStreamAttrs.hasAttribute(i_strAttrName)) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        QStringList strlstVals = strAttrVal.split(i_strDelimiter, Qt::SkipEmptyParts);
        if (strlstVals.size() != 2) {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
        else {
            bool bOk = true;
            int iVal1 = strlstVals[0].toInt(&bOk);
            if (!bOk) {
                raiseErrorAttributeOutOfRange(
                    i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
            }
            else {
                int iVal2 = strlstVals[1].toInt(&bOk);
                if (!bOk) {
                    raiseErrorAttributeOutOfRange(
                        i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
                }
                else {
                    iPair = std::make_pair(iVal1, iVal2);
                }
            }
        }
    }
    return iPair;
}

//------------------------------------------------------------------------------
/*! @brief Reads and converts the double value from the given attribute of
           the given element's attributes.

    If the attribute is missing and marked as mandatory, or if its value
    cannot be converted, an error is raised on the XML stream reader
    (see raiseErrorAttributeNotDefined() and raiseErrorAttributeOutOfRange()).

    @param [in,out] i_xmlStreamReader
        XML stream reader used to raise an error if necessary.
    @param [in] i_xmlStreamAttrs
        Attributes of the current XML element.
    @param [in] i_strElemName
        Name of the XML element (used for error messages).
    @param [in] i_strAttrName
        Name of the attribute to be read.
    @param [in] i_bAttrIsMandatory
        If true, an error is raised if the attribute is missing.
    @param [in] i_fValDefault
        Default value returned if the attribute is missing and not mandatory.

    @return Double value read from the attribute, or i_fValDefault if the
            attribute was missing and not mandatory.
*/
double ZS::Draw::XmlStreamParser::getDoubleVal(
    QXmlStreamReader& i_xmlStreamReader,
    QXmlStreamAttributes& i_xmlStreamAttrs,
    const QString& i_strElemName,
    const QString& i_strAttrName,
    bool i_bAttrIsMandatory,
    double i_fValDefault )
//------------------------------------------------------------------------------
{
    double fVal = i_fValDefault;
    if (!i_xmlStreamAttrs.hasAttribute(i_strAttrName)) {
        if (i_bAttrIsMandatory) {
            raiseErrorAttributeNotDefined(i_xmlStreamReader, i_strElemName, i_strAttrName);
        }
    }
    else {
        QString strAttrVal = i_xmlStreamAttrs.value(i_strAttrName).toString();
        bool bOk = true;
        double fValTmp = strAttrVal.toDouble(&bOk);
        if (bOk) {
            fVal = fValTmp;
        } else {
            raiseErrorAttributeOutOfRange(
                i_xmlStreamReader, i_strElemName, i_strAttrName, strAttrVal);
        }
    }
    return fVal;
}
