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

#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryConnectionLine.h"
#include "ZSDraw/Common/ZSDrawAux.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjConnectionLine.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjConnectionPoint.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjGroup.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLabel.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"

#if QT_VERSION < 0x050000
#include <QtXml/qxmlstream.h>
#else
#include <QtCore/qxmlstream.h>
#endif

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::System;
using namespace ZS::Draw;
using namespace ZS::PhysVal;


/*******************************************************************************
class CObjFactoryConnectionLine : public CObjFactory
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CObjFactoryConnectionLine::CObjFactoryConnectionLine( const QPixmap& i_pxmToolIcon ) :
//------------------------------------------------------------------------------
    CObjFactory(
        /* strGroupName         */ c_strGroupNameConnections,
        /* strTrcAdminNameSpace */ "ZS::Draw::Drawing::ObjFactories::Connections",
        /* strClassName         */ ClassName(),
        /* iGraphObjType        */ EGraphObjTypeConnectionLine,
        /* strGraphObjType      */ ZS::Draw::graphObjType2Str(EGraphObjTypeConnectionLine),
        /* toolIcon             */ i_pxmToolIcon )
{
}

//------------------------------------------------------------------------------
CObjFactoryConnectionLine::~CObjFactoryConnectionLine()
//------------------------------------------------------------------------------
{
}

/*==============================================================================
public: // interface methods
==============================================================================*/

//------------------------------------------------------------------------------
int CObjFactoryConnectionLine::getNumberOfCreatedGraphObjects() const
//------------------------------------------------------------------------------
{
    return CGraphObjConnectionLine::s_iInstCount;
}

//------------------------------------------------------------------------------
CGraphObj* CObjFactoryConnectionLine::createGraphObj(
    CDrawingScene* i_pDrawingScene, const CDrawSettings& i_drawSettings) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "DrawSettings {" + i_drawSettings.toString() + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createGraphObj",
        /* strAddInfo   */ strMthInArgs );

    CDrawSettings drawSettings = i_drawSettings;
    drawSettings.setGraphObjType(EGraphObjTypeConnectionLine);
    CGraphObjConnectionLine* pGraphObj = new CGraphObjConnectionLine(i_pDrawingScene, getInitialObjName());
    QString strObjKey = pGraphObj->keyInTree();
    if (i_pDrawingScene->getGraphObj(strObjKey) != nullptr) {
        QString strObjName = i_pDrawingScene->findUniqueGraphObjName(pGraphObj);
        pGraphObj->setName(strObjName);
    }
    pGraphObj->setDrawSettings(drawSettings);
    return pGraphObj;
}

//------------------------------------------------------------------------------
CGraphObj* CObjFactoryConnectionLine::createGraphObj(
    CDrawingScene* i_pDrawingScene,
    const CPhysValPoint& i_physValPoint,
    const CDrawSettings& i_drawSettings) const
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Point {" + i_physValPoint.toString(true) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createGraphObj",
        /* strAddInfo   */ strMthInArgs );
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsDetailed)) {
        strMthInArgs = "DrawSettings {" + i_drawSettings.toString() + "}";
        mthTracer.trace(strMthInArgs);
    }

    CDrawSettings drawSettings = i_drawSettings;
    drawSettings.setGraphObjType(EGraphObjTypeConnectionLine);
    CGraphObjConnectionLine* pGraphObj = new CGraphObjConnectionLine(i_pDrawingScene, getInitialObjName());
    QString strObjKey = pGraphObj->keyInTree();
    if (i_pDrawingScene->getGraphObj(strObjKey) != nullptr) {
        QString strObjName = i_pDrawingScene->findUniqueGraphObjName(pGraphObj);
        pGraphObj->setName(strObjName);
    }
    pGraphObj->setDrawSettings(drawSettings);

    QPolygonF polygon({i_physValPoint.toQPointF(), i_physValPoint.toQPointF()});
    CPhysValPolygon physValPolygon(*i_pDrawingScene, polygon, i_physValPoint.unit());
    pGraphObj->setPolygon(physValPolygon);

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(pGraphObj->path());
    }
    return pGraphObj;
}

//------------------------------------------------------------------------------
SErrResultInfo CObjFactoryConnectionLine::saveGraphObj(
    CGraphObj* i_pGraphObj, QXmlStreamWriter& i_xmlStreamWriter) const
//------------------------------------------------------------------------------
{
    if (i_pGraphObj == nullptr) {
        throw ZS::System::CException( __FILE__, __LINE__, EResultArgOutOfRange, "pGraphObj == nullptr" );
    }

    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_pGraphObj->path();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "saveGraphObj",
        /* strAddInfo   */ strMthInArgs );

    SErrResultInfo errResultInfo;

    CGraphObjConnectionLine* pGraphObj = dynamic_cast<CGraphObjConnectionLine*>(i_pGraphObj);
    if (pGraphObj == nullptr) {
        throw ZS::System::CException(__FILE__, __LINE__, EResultInvalidDynamicTypeCast, "pGraphObjCnctLine == nullptr");
    }

    CGraphObjConnectionPoint* pCnctPtStart = pGraphObj->getConnectionPoint(ELinePoint::Start);
    if (pCnctPtStart == nullptr) {
        throw ZS::System::CException(__FILE__, __LINE__, EResultConnectionError, "pCnctPtStart == nullptr");
    }
    CGraphObjConnectionPoint* pCnctPtEnd = pGraphObj->getConnectionPoint(ELinePoint::End);
    if (pCnctPtEnd == nullptr) {
        throw ZS::System::CException(__FILE__, __LINE__, EResultConnectionError, "pCnctPtEnd == nullptr");
    }

    // Connection lines don't belong to groups. But their connection points may.
    // To find the connection point it's not sufficient just to store the name in
    // the XML file but it's necessary to store the id of the connection point.
    i_xmlStreamWriter.writeTextElement(XmlStreamParser::c_strXmlElemNameLineStart, pCnctPtStart->keyInTree());
    i_xmlStreamWriter.writeTextElement(XmlStreamParser::c_strXmlElemNameLineEnd, pCnctPtEnd->keyInTree());

    const CDrawingScene* pDrawingScene = pGraphObj->drawingScene();
    const CDrawingSize& drawingSize = pDrawingScene->drawingSize();
    int iDecimals = 3;
    if (drawingSize.dimensionUnit() == EScaleDimensionUnit::Metric) {
        iDecimals = drawingSize.metricImageCoorsDecimals() + 3; // to avoid rounding errors add three digits
    }

    CDrawSettings drawSettings = pGraphObj->drawSettings();
    if (!drawSettings.isDefault()) {
        i_xmlStreamWriter.writeStartElement(XmlStreamParser::c_strXmlElemNameDrawSettings);
        drawSettings.save(i_xmlStreamWriter);
        i_xmlStreamWriter.writeEndElement();
    }

    CPhysValPolygon physValPolygon = pGraphObj->getPolygon(drawingSize.unit());
    // The first and last points of the polygon are not stored in the XML file as they
    // are superfluous and already specified by the connection points.
    // Rotating a connection line makes no sense and is not possible. No use to save a rotation angle.
    if (physValPolygon.isValid() && physValPolygon.count() > 2) {
        i_xmlStreamWriter.writeStartElement(XmlStreamParser::c_strXmlElemNameGeometry);
        for (int idxPt = 1; idxPt < physValPolygon.count()-1; ++idxPt) {
            QPointF pt = physValPolygon.at(idxPt).toQPointF();
            i_xmlStreamWriter.writeAttribute(
                XmlStreamParser::c_strXmlElemNameShapePointP + QString::number(idxPt+1), qPoint2Str(pt, ", ", 'f', iDecimals));
        }
        i_xmlStreamWriter.writeEndElement();
    }

    if (pGraphObj->getStackingOrderZValue() != 0.0) {
        i_xmlStreamWriter.writeTextElement(XmlStreamParser::c_strXmlElemNameZValue, QString::number(pGraphObj->getStackingOrderZValue()));
    }

    if (!i_pGraphObj->getTextLabelNames().isEmpty()) {
        i_xmlStreamWriter.writeStartElement(XmlStreamParser::c_strXmlElemNameTextLabels);
        saveGraphObjTextLabels(i_pGraphObj, i_xmlStreamWriter);
        i_xmlStreamWriter.writeEndElement();
    }
    if (!i_pGraphObj->getGeometryLabelNames().isEmpty()) {
        i_xmlStreamWriter.writeStartElement(XmlStreamParser::c_strXmlElemNameGeometryLabels);
        saveGraphObjGeometryLabels(i_pGraphObj, i_xmlStreamWriter);
        i_xmlStreamWriter.writeEndElement();
    }
 
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(errResultInfo);
    }
    return errResultInfo;
}

//------------------------------------------------------------------------------
/*! @brief
    @note Connection lines never belong to groups.
*/
CGraphObj* CObjFactoryConnectionLine::loadGraphObj(
    CDrawingScene* i_pDrawingScene,
    CGraphObjGroup* i_pGraphObjGroupParent,
    const QString& i_strObjName,
    QXmlStreamReader& i_xmlStreamReader) const
//------------------------------------------------------------------------------
{
    if (i_pDrawingScene == nullptr) {
        throw ZS::System::CException(__FILE__, __LINE__, EResultArgOutOfRange, "pDrawingScene == nullptr");
    }

    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ParentGroup: " + QString(i_pGraphObjGroupParent == nullptr ? "null" : i_pGraphObjGroupParent->path())
            + ", ObjName: " + i_strObjName;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "loadGraphObj",
        /* strAddInfo   */ strMthInArgs );

    CGraphObjConnectionLine* pGraphObj = new CGraphObjConnectionLine(i_pDrawingScene, i_strObjName);
    i_pDrawingScene->addGraphObj(pGraphObj, i_pGraphObjGroupParent);

    CDrawSettings drawSettings(EGraphObjTypePolyline);
    CPhysValPolygon physValPolygon(*i_pDrawingScene, false);
    double fZValue = 0.0;
    QList<SLabelAnchorDscr> arTextLabels;
    QList<SLabelAnchorDscr> arGeometryLabels;

    CGraphObjConnectionPoint* pCnctPtStart = nullptr;
    CGraphObjConnectionPoint* pCnctPtEnd   = nullptr;

    while (!i_xmlStreamReader.hasError() && !i_xmlStreamReader.atEnd()) {
        QXmlStreamReader::TokenType xmlStreamTokenType = i_xmlStreamReader.readNext();
        if (i_xmlStreamReader.isStartElement() || i_xmlStreamReader.isEndElement()) {
            QString strElemName = i_xmlStreamReader.name().toString();
            QString strElemAttr;
            if (i_xmlStreamReader.isStartElement()) {
                if (strElemName == XmlStreamParser::c_strXmlElemNameLineStart) {
                    QString strObjId = i_xmlStreamReader.readElementText();
                    CGraphObj* pGraphObjTmp = i_pDrawingScene->getGraphObj(strObjId);
                    pCnctPtStart = dynamic_cast<CGraphObjConnectionPoint*>(pGraphObjTmp);
                }
                else if (strElemName == XmlStreamParser::c_strXmlElemNameLineEnd) {
                    QString strObjId = i_xmlStreamReader.readElementText();
                    CGraphObj* pGraphObjTmp = i_pDrawingScene->getGraphObj(strObjId);
                    pCnctPtEnd = dynamic_cast<CGraphObjConnectionPoint*>(pGraphObjTmp);
                }
                else if (strElemName == XmlStreamParser::c_strXmlElemNameDrawSettings) {
                    drawSettings.load(i_xmlStreamReader);
                    pGraphObj->setDrawSettings(drawSettings);
                }
                else if (strElemName == XmlStreamParser::c_strXmlElemNameGeometry) {
                    QXmlStreamAttributes xmlStreamAttrs = i_xmlStreamReader.attributes();
                    // The first and last points of the polygon are not stored in the XML file as they
                    // are superfluous and already specified by the connection points.
                    int idxPt = 1;
                    QString strShapePointAttr = XmlStreamParser::c_strXmlElemNameShapePointP + QString::number(idxPt+1);
                    while (xmlStreamAttrs.hasAttribute(strShapePointAttr)) {
                        strElemAttr = xmlStreamAttrs.value(strShapePointAttr).toString();
                        bool bConverted = false;
                        CPhysValPoint physValPointTmp(*i_pDrawingScene);
                        try {
                            physValPointTmp = strElemAttr;
                            bConverted = true;
                        }
                        catch (...) {
                            bConverted = false;
                        }
                        if (!bConverted) {
                            i_xmlStreamReader.raiseError(
                                "Element \"" + strElemName + "\" (" + strElemAttr + ") cannot be converted to Point");
                            break;
                        }
                        physValPolygon.append(physValPointTmp);
                        strShapePointAttr = XmlStreamParser::c_strXmlElemNameShapePointP + QString::number(++idxPt+1);
                    }
                    // Rotating a connection line makes no sense and is not possible. No use to save and load a rotation angle.
                    if (!i_xmlStreamReader.hasError()) {
                        if (physValPolygon.isValid()) {
                            pGraphObj->setPolygon(physValPolygon);
                        }
                    }
                }
                else if (strElemName == XmlStreamParser::c_strXmlElemNameZValue) {
                    QString strElemText = i_xmlStreamReader.readElementText();
                    bool bConverted = false;
                    double fTmp = strElemText.toDouble(&bConverted);
                    if (!bConverted) {
                        i_xmlStreamReader.raiseError(
                            "Element \"" + strElemName + "\" (" + strElemText + ") cannot be converted to ZValue");
                    }
                    else {
                        fZValue = fTmp;
                        pGraphObj->setStackingOrderZValue(fZValue);
                    }
                }
                else if (strElemName == XmlStreamParser::c_strXmlElemNameTextLabels) {
                    arTextLabels = loadGraphObjTextLabels(i_xmlStreamReader);
                }
                else if (strElemName == XmlStreamParser::c_strXmlElemNameGeometryLabels) {
                    arGeometryLabels = loadGraphObjGeometryLabels(i_xmlStreamReader);
                }
                else {
                    i_xmlStreamReader.raiseError(
                        "Invalid format in XML object: Element \"" + strElemName + "\" not expected.");
                }
            }
            else if (i_xmlStreamReader.isEndElement()) {
                if (strElemName == XmlStreamParser::c_strXmlElemNameGraphObj) {
                    break;
                }
            }
        } // if (i_xmlStreamReader.isStartElement() || i_xmlStreamReader.isEndElement())
    } // while( !i_xmlStreamReader.hasError() && !i_xmlStreamReader.atEnd() )

    if (pCnctPtStart == nullptr || pCnctPtEnd == nullptr) {
        if (!i_xmlStreamReader.hasError()) {
            i_xmlStreamReader.raiseError("Incomplete geometry.");
        }
    }

    if (!i_xmlStreamReader.hasError()) {
        pGraphObj->setConnectionPoint(ELinePoint::Start, pCnctPtStart);
        pGraphObj->setConnectionPoint(ELinePoint::End, pCnctPtEnd);
        for (const SLabelAnchorDscr& labelDscr : arTextLabels) {
            if (!pGraphObj->isTextLabelAdded(labelDscr.m_strKey)) {
                if (labelDscr.m_selPt.m_selPtType == ESelectionPointType::BoundingRectangle) {
                    pGraphObj->addTextLabel(
                        labelDscr.m_strKey, labelDscr.m_strText, labelDscr.m_selPt.m_selPtType, labelDscr.m_selPt.m_selPt);
                }
                else {
                    pGraphObj->addTextLabel(
                        labelDscr.m_strKey, labelDscr.m_strText, labelDscr.m_selPt.m_selPtType, labelDscr.m_selPt.m_idxPtOrLine);
                }
            }
            else {
                pGraphObj->setTextLabelText(labelDscr.m_strKey, labelDscr.m_strText);
                if (labelDscr.m_selPt.m_selPtType == ESelectionPointType::BoundingRectangle) {
                    pGraphObj->setTextLabelAnchorPoint(
                        labelDscr.m_strKey, labelDscr.m_selPt.m_selPtType, labelDscr.m_selPt.m_selPt);
                }
                else {
                    pGraphObj->setTextLabelAnchorPoint(
                        labelDscr.m_strKey, labelDscr.m_selPt.m_selPtType, labelDscr.m_selPt.m_idxPtOrLine);
                }
            }
            pGraphObj->setTextLabelPolarCoorsToLinkedSelectionPoint(
                labelDscr.m_strKey, labelDscr.m_polarCoorsToLinkedSelPt);
            labelDscr.m_bIsVisible ?
                pGraphObj->showTextLabel(labelDscr.m_strKey) :
                pGraphObj->hideTextLabel(labelDscr.m_strKey);
            labelDscr.m_bShowAnchorLine ?
                pGraphObj->showTextLabelAnchorLine(labelDscr.m_strKey) :
                pGraphObj->hideTextLabelAnchorLine(labelDscr.m_strKey);
        }
        // Geometry Labels
        for (const SLabelAnchorDscr& labelDscr : arGeometryLabels) {
            if (!pGraphObj->isValidGeometryLabelName(labelDscr.m_strKey)) {
                i_xmlStreamReader.raiseError(
                    "Invalid geometry label name \"" + labelDscr.m_strKey + "\".");
            }
            else {
                if (labelDscr.m_selPt.m_selPtType == ESelectionPointType::BoundingRectangle) {
                    pGraphObj->setGeometryLabelAnchorPoint(
                        labelDscr.m_strKey, labelDscr.m_selPt.m_selPtType, labelDscr.m_selPt.m_selPt);
                }
                else {
                    pGraphObj->setGeometryLabelAnchorPoint(
                        labelDscr.m_strKey, labelDscr.m_selPt.m_selPtType, labelDscr.m_selPt.m_idxPtOrLine);
                }
                pGraphObj->setGeometryLabelPolarCoorsToLinkedSelectionPoint(
                    labelDscr.m_strKey, labelDscr.m_polarCoorsToLinkedSelPt);
                labelDscr.m_bIsVisible ?
                    pGraphObj->showGeometryLabel(labelDscr.m_strKey) :
                    pGraphObj->hideGeometryLabel(labelDscr.m_strKey);
                labelDscr.m_bShowAnchorLine ?
                    pGraphObj->showGeometryLabelAnchorLine(labelDscr.m_strKey) :
                    pGraphObj->hideGeometryLabelAnchorLine(labelDscr.m_strKey);
            }
        }
    }
    else {
        delete pGraphObj;
        pGraphObj = nullptr;
    }

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodOutArgs(i_xmlStreamReader.errorString());
        QString strMthRet = QString(pGraphObj == nullptr ? "null" : pGraphObj->path());
        mthTracer.setMethodReturn(strMthRet);
    }
    return pGraphObj;
}
