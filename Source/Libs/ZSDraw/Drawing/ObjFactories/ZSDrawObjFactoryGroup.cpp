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

#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryGroup.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactories.h"
#include "ZSDraw/Common/ZSDrawAux.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjGroup.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLabel.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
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
class CObjFactoryGroup : public CObjFactory
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CObjFactoryGroup::CObjFactoryGroup( const QPixmap& i_pxmToolIcon ) :
//------------------------------------------------------------------------------
    CObjFactory(
        /* strGroupName         */ c_strGroupNameStandardShapes,
        /* strTrcAdminNameSpace */ "ZS::Draw::Drawing::ObjFactories::StandardShapes",
        /* strClassName         */ ClassName(),
        /* iGraphObjType        */ EGraphObjTypeGroup,
        /* strGraphObjType      */ ZS::Draw::graphObjType2Str(EGraphObjTypeGroup),
        /* toolIcon             */ i_pxmToolIcon )
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "ctor",
        /* strAddInfo   */ "" );
}

//------------------------------------------------------------------------------
CObjFactoryGroup::~CObjFactoryGroup()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "dtor",
        /* strAddInfo   */ "" );
}

/*==============================================================================
protected: // ctor
==============================================================================*/

//------------------------------------------------------------------------------
CObjFactoryGroup::CObjFactoryGroup(
    const QString& i_strGroupName,
    const QString& i_strNameSpace,
    const QString& i_strClassName,
    const QString& i_strGraphObjType,
    const QPixmap& i_pxmToolIcon) :
//------------------------------------------------------------------------------
    CObjFactory(
        /* strGroupName    */ i_strGroupName,
        /* strNameSpace    */ i_strNameSpace,
        /* strClassName    */ i_strClassName,
        /* iGraphObjType   */ EGraphObjTypeGroup,
        /* strGraphObjType */ i_strGraphObjType,
        /* toolIcon        */ i_pxmToolIcon)
{
}

/*==============================================================================
public: // interface methods
==============================================================================*/

//------------------------------------------------------------------------------
int CObjFactoryGroup::getNumberOfCreatedGraphObjects() const
//------------------------------------------------------------------------------
{
    return CGraphObjGroup::s_iInstCount;
}

//------------------------------------------------------------------------------
CGraphObj* CObjFactoryGroup::createGraphObj(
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
    drawSettings.setGraphObjType(EGraphObjTypeGroup);
    CGraphObjGroup* pGraphObj = new CGraphObjGroup(i_pDrawingScene, getInitialObjName());
    QString strObjKey = pGraphObj->keyInTree();
    if (i_pDrawingScene->getGraphObj(strObjKey) != nullptr) {
        QString strObjName = i_pDrawingScene->findUniqueGraphObjName(pGraphObj);
        pGraphObj->setName(strObjName);
    }
    pGraphObj->setDrawSettings(drawSettings);

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(pGraphObj->path());
    }
    return pGraphObj;
}

//------------------------------------------------------------------------------
CGraphObj* CObjFactoryGroup::createGraphObj(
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
    drawSettings.setGraphObjType(EGraphObjTypeGroup);
    CGraphObjGroup* pGraphObj = new CGraphObjGroup(i_pDrawingScene, getInitialObjName());
    QString strObjKey = pGraphObj->keyInTree();
    if (i_pDrawingScene->getGraphObj(strObjKey) != nullptr) {
        QString strObjName = i_pDrawingScene->findUniqueGraphObjName(pGraphObj);
        pGraphObj->setName(strObjName);
    }
    pGraphObj->setDrawSettings(drawSettings);

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(pGraphObj->path());
    }
    return pGraphObj;
}

/*==============================================================================
public: // interface methods
==============================================================================*/

//------------------------------------------------------------------------------
SErrResultInfo CObjFactoryGroup::saveGraphObj(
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

    CGraphObjGroup* pGraphObj = dynamic_cast<CGraphObjGroup*>(i_pGraphObj);
    if (pGraphObj == nullptr) {
        throw CException(__FILE__, __LINE__, EResultInvalidDynamicTypeCast, "pGraphObj == nullptr");
    }

    const CDrawingScene* pDrawingScene = pGraphObj->drawingScene();
    const CDrawingSize& drawingSize = pDrawingScene->drawingSize();
    int iDecimals = 3;
    if (drawingSize.dimensionUnit() == EScaleDimensionUnit::Metric) {
        iDecimals = drawingSize.metricImageCoorsDecimals() + 3; // to avoid rounding errors add three digits
    }

    const CDrawGridSettings& gridSettings = pGraphObj->gridSettings();
    if (!gridSettings.isDefault()) {
        i_xmlStreamWriter.writeStartElement(XmlStreamParser::c_strXmlElemNameGridSettings);
        gridSettings.save(i_xmlStreamWriter);
        i_xmlStreamWriter.writeEndElement();
    }

    const CDrawSettings& drawSettings = pGraphObj->drawSettings();
    if (!drawSettings.isDefault()) {
        i_xmlStreamWriter.writeStartElement(XmlStreamParser::c_strXmlElemNameDrawSettings);
        drawSettings.save(i_xmlStreamWriter);
        i_xmlStreamWriter.writeEndElement();
    }

    CPhysValRect physValRect = pGraphObj->getRect(drawingSize.unit());
    i_xmlStreamWriter.writeStartElement(XmlStreamParser::c_strXmlElemNameGeometry);
    i_xmlStreamWriter.writeAttribute(XmlStreamParser::c_strXmlElemNameCenter, physValRect.center().toString(false, ", ", iDecimals));
    i_xmlStreamWriter.writeAttribute(XmlStreamParser::c_strXmlElemNameSize, physValRect.size().toString(false, ", ", iDecimals));
    i_xmlStreamWriter.writeAttribute(XmlStreamParser::c_strXmlElemNameAngle, physValRect.angle().toString());
    i_xmlStreamWriter.writeEndElement();

    if (pGraphObj->getStackingOrderZValue() != 0.0) {
        i_xmlStreamWriter.writeTextElement("ZValue", QString::number(pGraphObj->getStackingOrderZValue()));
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
    if (!i_pGraphObj->getConnectionPointsNames().isEmpty()) {
        i_xmlStreamWriter.writeStartElement(XmlStreamParser::c_strXmlElemNameConnectionPoints);
        saveGraphObjConnectionPoints(i_pGraphObj, i_xmlStreamWriter);
        i_xmlStreamWriter.writeEndElement();
    }

    // Connection points need to be recalled before the connection lines as on
    // creating the connection lines their connection points must already exist.
    // For this the connection lines will be saved at the end of the XML file.
    // Labels and selection points will not be saved at all (labels are created by their parents).
    for (CGraphObj* pGraphObjChild : pGraphObj->childs()) {
        if (!pGraphObjChild->isSelectionPoint() && !pGraphObjChild->isLabel() && !pGraphObjChild->isConnectionLine()) {
            QString strFactoryGroupName = pGraphObjChild->factoryGroupName();
            QString strGraphObjType = pGraphObjChild->typeAsString();
            QString strObjName = pGraphObjChild->name();
            CObjFactory* pObjFactoryChild = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
            if (pObjFactoryChild != nullptr) {
                i_xmlStreamWriter.writeStartElement(XmlStreamParser::c_strXmlElemNameGraphObj);
                i_xmlStreamWriter.writeAttribute(XmlStreamParser::c_strXmlElemNameGraphObjFactoryGroupName, strFactoryGroupName);
                i_xmlStreamWriter.writeAttribute(XmlStreamParser::c_strXmlElemNameGraphObjType, strGraphObjType);
                i_xmlStreamWriter.writeAttribute(XmlStreamParser::c_strXmlElemNameGraphObjName, strObjName);
                errResultInfo = pObjFactoryChild->saveGraphObj(pGraphObjChild, i_xmlStreamWriter);
                i_xmlStreamWriter.writeEndElement();
                if (errResultInfo.isErrorResult()) {
                    break;
                }
            }
        }
    }
    if (!errResultInfo.isErrorResult()) {
        for (CGraphObj* pGraphObjChild : pGraphObj->childs()) {
            if (pGraphObjChild->isConnectionLine()) {
                QString strFactoryGroupName = pGraphObjChild->factoryGroupName();
                QString strGraphObjType = pGraphObjChild->typeAsString();
                QString strObjName = pGraphObjChild->name();
                CObjFactory* pObjFactoryChild = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
                if (pObjFactoryChild != nullptr) {
                    i_xmlStreamWriter.writeStartElement(XmlStreamParser::c_strXmlElemNameGraphObj);
                    i_xmlStreamWriter.writeAttribute(XmlStreamParser::c_strXmlElemNameGraphObjFactoryGroupName, strFactoryGroupName);
                    i_xmlStreamWriter.writeAttribute(XmlStreamParser::c_strXmlElemNameGraphObjType, strGraphObjType);
                    i_xmlStreamWriter.writeAttribute(XmlStreamParser::c_strXmlElemNameGraphObjName, strObjName);
                    errResultInfo = pObjFactoryChild->saveGraphObj(pGraphObjChild, i_xmlStreamWriter);
                    i_xmlStreamWriter.writeEndElement();
                    if (errResultInfo.isErrorResult()) {
                        break;
                    }
                }
            }
        }
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(errResultInfo);
    }
    return errResultInfo;

} // saveGraphObj

//------------------------------------------------------------------------------
CGraphObj* CObjFactoryGroup::loadGraphObj(
    CDrawingScene* i_pDrawingScene,
    CGraphObjGroup* i_pGraphObjGroupParent,
    const QString& i_strObjName,
    QXmlStreamReader& i_xmlStreamReader ) const
//------------------------------------------------------------------------------
{
    if (i_pDrawingScene == nullptr) {
        throw ZS::System::CException( __FILE__, __LINE__, EResultArgOutOfRange, "pDrawingScene == nullptr" );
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

    CGraphObjGroup* pGraphObj = new CGraphObjGroup(i_pDrawingScene, i_strObjName);
    i_pDrawingScene->addGraphObj(pGraphObj, i_pGraphObjGroupParent);

    CDrawSettings drawSettings(EGraphObjTypeGroup);
    CDrawGridSettings gridSettings;
    CPhysValPoint physValPointCenter(*i_pDrawingScene);
    CPhysValSize physValSize(*i_pDrawingScene);
    CPhysVal physValAngle(Units.Angle.Degree);
    double fZValue = 0.0;
    QList<SLabelAnchorDscr> arTextLabels;
    QList<SLabelAnchorDscr> arGeometryLabels;
    QList<SLabelAnchorDscr> arConnectionPoints;
    bool bGeometrySet = false;
    bool bAddedToParentGroup = false;

    enum ELevel {
        ELevelThisGraphObj = 0,  // expecting GridSettings, DrawSettings, Geometry, ZValue, Labels, Childs
        ELevelChilds       = 1,  // expecting Childs
    };
    int iLevel = ELevelThisGraphObj;

    while (!i_xmlStreamReader.hasError() && !i_xmlStreamReader.atEnd()) {
        QXmlStreamReader::TokenType xmlStreamTokenType = i_xmlStreamReader.readNext();
        if (i_xmlStreamReader.isStartElement() || i_xmlStreamReader.isEndElement()) {
            QString strElemName = i_xmlStreamReader.name().toString();
            QString strElemAttr;
            if (iLevel == ELevelThisGraphObj) {
                if (i_xmlStreamReader.isStartElement()) {
                    if (strElemName == XmlStreamParser::c_strXmlElemNameDrawSettings) {
                        drawSettings.load(i_xmlStreamReader);
                        pGraphObj->setDrawSettings(drawSettings);
                    }
                    else if (strElemName == XmlStreamParser::c_strXmlElemNameGridSettings) {
                        gridSettings.load(i_xmlStreamReader);
                        pGraphObj->setGridSettings(gridSettings);
                    }
                    else if (strElemName == XmlStreamParser::c_strXmlElemNameGeometry) {
                        QXmlStreamAttributes xmlStreamAttrs = i_xmlStreamReader.attributes();
                        if (xmlStreamAttrs.hasAttribute(XmlStreamParser::c_strXmlElemNameCenter)) {
                            strElemAttr = xmlStreamAttrs.value(XmlStreamParser::c_strXmlElemNameCenter).toString();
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
                            }
                            else {
                                physValPointCenter = physValPointTmp;
                            }
                        }
                        else {
                            XmlStreamParser::raiseErrorAttributeNotDefined(
                                i_xmlStreamReader, strElemName, XmlStreamParser::c_strXmlElemNameCenter);
                        }
                        if (xmlStreamAttrs.hasAttribute(XmlStreamParser::c_strXmlElemNameSize)) {
                            strElemAttr = xmlStreamAttrs.value(XmlStreamParser::c_strXmlElemNameSize).toString();
                            bool bConverted = false;
                            CPhysValSize physValSizeTmp(*i_pDrawingScene);
                            try {
                                physValSizeTmp = strElemAttr;
                                bConverted = true;
                            }
                            catch (...) {
                                bConverted = false;
                            }
                            if (!bConverted) {
                                i_xmlStreamReader.raiseError(
                                    "Element \"" + strElemName + "\" (" + strElemAttr + ") cannot be converted to Size");
                            }
                            else if (!physValSizeTmp.isValid()) {
                                i_xmlStreamReader.raiseError(
                                    "Element \"" + strElemName + "\" (" + strElemAttr + ") cannot be converted to Size");
                            }
                            else {
                                physValSize = physValSizeTmp;
                            }
                        }
                        else {
                            XmlStreamParser::raiseErrorAttributeNotDefined(
                                i_xmlStreamReader, strElemName, XmlStreamParser::c_strXmlElemNameSize);
                        }
                        if (xmlStreamAttrs.hasAttribute(XmlStreamParser::c_strXmlElemNameAngle)) {
                            strElemAttr = xmlStreamAttrs.value(XmlStreamParser::c_strXmlElemNameAngle).toString();
                            bool bConverted = false;
                            CPhysVal physValAngleTmp(Units.Angle.Degree);
                            try {
                                physValAngleTmp = strElemAttr;
                                bConverted = true;
                            }
                            catch (...) {
                                bConverted = false;
                            }
                            if (!bConverted) {
                                i_xmlStreamReader.raiseError(
                                    "Element \"" + strElemName + "\" (" + strElemAttr + ") cannot be converted to Angle");
                            }
                            else {
                                physValAngle = physValAngleTmp;
                            }
                        }
                        if (!i_xmlStreamReader.hasError()) {
                            if (physValPointCenter.isValid() && physValSize.isValid()) {
                                CPhysValRect physValRect(*i_pDrawingScene);
                                physValRect.setSize(physValSize);
                                physValRect.setCenter(physValPointCenter);
                                pGraphObj->setRect(physValRect);
                            }
                            // Apply rotation angle after all childs have been added to the group.
                            //if (physValAngle.isValid()) {
                            //    pGraphObj->setRotationAngle(physValAngle);
                            //}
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
                    else if (strElemName == XmlStreamParser::c_strXmlElemNameConnectionPoints) {
                        arConnectionPoints = loadGraphObjConnectionPoints(i_xmlStreamReader);
                    }
                    else if (strElemName == XmlStreamParser::c_strXmlElemNameGraphObj) {
                        // The group has been added to the drawing scene at position (0, 0) right after creating the group.
                        // By adding child objects to the group the group will map the shape point coordinates of the child
                        // to the group coordinates and will try to resize the group so that the newly added object fits into
                        // the group. In order for the group to map the coordinates of the new child object, the group must
                        // already have gotten its final size - but must not have been rotated yet. The rotation angle got
                        // to be set after all childs have been added to the group.
                        if (!physValPointCenter.isValid() || !physValSize.isValid() || !physValAngle.isValid()) {
                            i_xmlStreamReader.raiseError("Incomplete geometry.");
                        }
                        else {
                            iLevel++;
                            QString strFactoryGroupName;
                            QString strGraphObjType;
                            QString strObjName;
                            QXmlStreamAttributes xmlStreamAttrs = i_xmlStreamReader.attributes();
                            if (xmlStreamAttrs.hasAttribute(XmlStreamParser::c_strXmlElemNameGraphObjFactoryGroupName)) {
                                strFactoryGroupName = xmlStreamAttrs.value(XmlStreamParser::c_strXmlElemNameGraphObjFactoryGroupName).toString();
                            }
                            else {
                                XmlStreamParser::raiseErrorAttributeNotDefined(
                                    i_xmlStreamReader, strElemName, XmlStreamParser::c_strXmlElemNameGraphObjFactoryGroupName);
                            }
                            if (!i_xmlStreamReader.hasError()) {
                                if (xmlStreamAttrs.hasAttribute(XmlStreamParser::c_strXmlElemNameGraphObjType)) {
                                    strGraphObjType = xmlStreamAttrs.value(XmlStreamParser::c_strXmlElemNameGraphObjType).toString();
                                }
                                else {
                                    XmlStreamParser::raiseErrorAttributeNotDefined(
                                        i_xmlStreamReader, strElemName, XmlStreamParser::c_strXmlElemNameGraphObjType);
                                }
                            }
                            if (!i_xmlStreamReader.hasError()) {
                                if (xmlStreamAttrs.hasAttribute(XmlStreamParser::c_strXmlElemNameGraphObjName)) {
                                    strObjName = xmlStreamAttrs.value(XmlStreamParser::c_strXmlElemNameGraphObjName).toString();
                                }
                                else {
                                    XmlStreamParser::raiseErrorAttributeNotDefined(
                                        i_xmlStreamReader, strElemName, XmlStreamParser::c_strXmlElemNameGraphObjName);
                                }
                            }
                            if (!i_xmlStreamReader.hasError()) {
                                CObjFactory* pObjFactory = CObjFactories::getObjFactory(strFactoryGroupName, strGraphObjType);
                                if (pObjFactory == nullptr) {
                                    i_xmlStreamReader.raiseError(
                                        "ObjectFactory \"" + strFactoryGroupName + "::" + strGraphObjType + "\" for element \"" + strElemName + "\" not found");
                                }
                                else {
                                    pObjFactory->loadGraphObj(
                                        /* pDrawingScene   */ i_pDrawingScene,
                                        /* pGraphObjParent */ pGraphObj,
                                        /* strObjName      */ strObjName,
                                        /* xmlStreamReader */ i_xmlStreamReader );
                                }
                            }
                            iLevel--;
                        }
                    }
                    else {
                        i_xmlStreamReader.raiseError(
                            "Invalid format in XML object: Element \"" + strElemName + "\" not expected.");
                    }
                }
                else /*if (i_xmlStreamReader.isEndElement())*/ {
                    if (strElemName == XmlStreamParser::c_strXmlElemNameGraphObj) {
                        if (iLevel == ELevelThisGraphObj) {
                            // Apply rotation angle after all childs have been added to the group.
                            if (physValAngle.isValid()) {
                                pGraphObj->setRotationAngle(physValAngle);
                            }
                            break;
                        }
                        else {
                            --iLevel;
                        }
                    }
                }
            }
            else if (iLevel == ELevelChilds) {
                if (i_xmlStreamReader.isStartElement()) {
                    if (strElemName == XmlStreamParser::c_strXmlElemNameRectangle) {
                        iLevel++;
                    }
                    else {
                        i_xmlStreamReader.raiseError(
                            "Invalid format in XML object: Element \"" + strElemName + "\" not expected.");
                    }
                }
                else {
                    if (strElemName == XmlStreamParser::c_strXmlElemNameGeometry) {
                        if (!physValPointCenter.isValid() || !physValSize.isValid() || !physValAngle.isValid()) {
                            if (!i_xmlStreamReader.hasError()) {
                                i_xmlStreamReader.raiseError("Incomplete geometry.");
                            }
                        }
                    }
                    iLevel--;
                }
            }
        } // if (i_xmlStreamReader.isStartElement() || i_xmlStreamReader.isEndElement()) {
    } // while (!i_xmlStreamReader.hasError() && !i_xmlStreamReader.atEnd())

    if (!i_xmlStreamReader.hasError()) {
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
                    pGraphObj->setTextLabelAnchorPoint(labelDscr.m_strKey, labelDscr.m_selPt.m_selPtType, labelDscr.m_selPt.m_selPt);
                }
                else {
                    pGraphObj->setTextLabelAnchorPoint(labelDscr.m_strKey, labelDscr.m_selPt.m_selPtType, labelDscr.m_selPt.m_idxPtOrLine);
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
        for (const SLabelAnchorDscr& labelDscr : arConnectionPoints) {
            if (pGraphObj->isConnectionPointAdded(labelDscr.m_strKey)) {
                i_xmlStreamReader.raiseError(
                    "Connection point with name \"" + labelDscr.m_strKey + "\". already existing.");
            }
            else {
                if (labelDscr.m_selPt.m_selPtType == ESelectionPointType::BoundingRectangle) {
                    pGraphObj->addConnectionPoint(labelDscr.m_strKey, labelDscr.m_selPt.m_selPtType, labelDscr.m_selPt.m_selPt);
                }
                else {
                    pGraphObj->addConnectionPoint(labelDscr.m_strKey, labelDscr.m_selPt.m_selPtType, labelDscr.m_selPt.m_idxPtOrLine);
                }
                pGraphObj->setConnectionPointPolarCoorsToLinkedSelectionPoint(
                    labelDscr.m_strKey, labelDscr.m_polarCoorsToLinkedSelPt);
                labelDscr.m_bShowAnchorLine ?
                    pGraphObj->showConnectionPointAnchorLine(labelDscr.m_strKey) :
                    pGraphObj->hideConnectionPointAnchorLine(labelDscr.m_strKey);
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

} // loadGraphObj
