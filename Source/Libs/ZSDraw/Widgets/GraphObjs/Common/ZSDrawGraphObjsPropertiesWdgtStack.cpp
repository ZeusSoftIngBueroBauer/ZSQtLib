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

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjsPropertiesWdgtStack.h"
#include "ZSDraw/Widgets/GraphObjs/Connections/ConnectionLine/ZSDrawGraphObjConnectionLinePropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/Connections/ConnectionPoint/ZSDrawGraphObjConnectionPointPropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/StandardShapes/Ellipse/ZSDrawGraphObjEllipsePropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/StandardShapes/Group/ZSDrawGraphObjGroupPropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/StandardShapes/Line/ZSDrawGraphObjLinePropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/StandardShapes/Polygon/ZSDrawGraphObjPolygonPropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/StandardShapes/Rect/ZSDrawGraphObjRectPropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/StandardShapes/Text/ZSDrawGraphObjTextPropertiesWdgt.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSDraw/Widgets/Drawing/ZSDrawingViewPropertiesWdgt.h"
#include "ZSDraw/Widgets/Drawing/ZSDrawingView.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtWidgets/qlayout.h>
#include <QtWidgets/qlineedit.h>
#include <QtWidgets/qmessagebox.h>
#include <QtWidgets/qscrollarea.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::Draw;


/*******************************************************************************
class CWdgtStackGraphObjsProperties : public QWidget
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Constructs the widget stack and creates the initial properties
           widget showing the properties of the drawing view itself (as no
           graphical object is selected yet).

    @param i_pDrawingView [in]
        Drawing view whose graphical objects' properties should be shown by
        this widget stack.
    @param i_pWdgtParent [in]
        Parent widget.
    @param i_wflags [in]
        Window flags passed to the base class QWidget.
*/
CWdgtStackGraphObjsProperties::CWdgtStackGraphObjsProperties(
    CDrawingView* i_pDrawingView) :
//------------------------------------------------------------------------------
    QWidget(),
    m_pDrawingView(i_pDrawingView),
    m_pIdxTree(i_pDrawingView->drawingScene()->getGraphObjsIdxTree())
{
    setObjectName(i_pDrawingView->objectName());
    m_pTrcAdminObj = CTrcServer::GetTraceAdminObj(
        NameSpace() + "::Widgets::GraphObjs", ClassName(), objectName());
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "ctor",
        /* strAddInfo   */ "" );

    QObject::connect(
        m_pIdxTree, &CIdxTree::aboutToBeDestroyed,
        this, &CWdgtStackGraphObjsProperties::onIdxTreeAboutToBeDestroyed);

    m_pLyt = new QVBoxLayout();
    setLayout(m_pLyt);

    m_pScrollArea = new QScrollArea();
    m_pScrollArea->setWidgetResizable(true);
    m_pLyt->addWidget(m_pScrollArea, 1);
    m_pScrollArea->setWidget(createGraphObjPropertiesWidget(""));
}

//------------------------------------------------------------------------------
/*! @brief Destroys the widget stack and releases the trace admin object.
*/
CWdgtStackGraphObjsProperties::~CWdgtStackGraphObjsProperties()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "CWdgtGraphObjPropertiesAbstract::dtor",
        /* strAddInfo   */ "" );

    mthTracer.onAdminObjAboutToBeReleased();

    CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObj);
    m_pTrcAdminObj = nullptr;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Sets the graphical object or drawing view whose properties have to
           be indicated graphical and may have to be changed.

    If the previously shown properties widget contains unsaved changes, the
    user is asked whether to resume editing (Retry), apply or discard the
    changes. If the user chooses to resume editing, the key is not changed
    and the method returns false. Otherwise, if the type of the newly
    selected object differs from the previously selected object's type, a new
    properties widget matching the new object's type is created and shown.

    @param i_strKeyInTree [in]
        Key of the tree entry (graphical object or drawing view) whose
        properties should be shown.
        If the properties of the drawing view have to be changed, the key
        of the root entry has to be provided.

    @return true if the key has been applied and the properties widget has
            been updated accordingly, false if the user chose to resume
            editing the previous object's unsaved changes (in which case the
            key remains unchanged).
*/
bool CWdgtStackGraphObjsProperties::setTreeEntry(const QString& i_strKeyInTree)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "KeyInTree: " + i_strKeyInTree;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "setTreeEntry",
        /* strAddInfo   */ strMthInArgs );

    bool bTreeEntrySwitched = true;
    ZS::System::CIdxTreeEntry* pTreeEntryPrev = m_pTreeEntry;
    ZS::System::CIdxTreeEntry* pTreeEntryNew = m_pIdxTree->findEntry(i_strKeyInTree);

    if (pTreeEntryPrev != pTreeEntryNew) {
        QString strGraphObjTypePrev; // as string to also support "DrawingView" which isn't a GraphObjType
        CWdgtGraphObjPropertiesAbstract* pWdgtPropertiesPrev =
            dynamic_cast<CWdgtGraphObjPropertiesAbstract*>(m_pScrollArea->widget());
        if (pWdgtPropertiesPrev != nullptr) {
            if (pTreeEntryPrev != nullptr && !pTreeEntryPrev->isAboutToBeDestroyed()) {
                if (pWdgtPropertiesPrev->hasChanges()) {
                    QString strGraphObjName;
                    if (pTreeEntryPrev->isRoot()) {
                        strGraphObjTypePrev = "DrawingView";
                    }
                    else {
                        CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pTreeEntryPrev);
                        if (pGraphObj != nullptr) {
                            strGraphObjTypePrev = pGraphObj->typeAsString();
                            strGraphObjName = pGraphObj->name();
                        }
                    }
                    int iRes = QMessageBox::Apply;
                    if (pWdgtPropertiesPrev->hasErrors()) {
                        iRes = QMessageBox::question(
                            this, ZS::System::GUI::getMainWindowTitle() + ": Unsaved changes",
                            "You made erroneous changes to " + strGraphObjTypePrev + " " + strGraphObjName + ".\n"
                            "Do you want to resume (Retry) the edit session or Discard the changes?",
                            QMessageBox::Retry | QMessageBox::Discard);
                    }
                    else {
                        iRes = QMessageBox::question(
                            this, ZS::System::GUI::getMainWindowTitle() + ": Unsaved changes",
                            "You made changes to " + strGraphObjTypePrev + " " + strGraphObjName + ".\n"
                            "Do you want to resume (Retry) the edit session, Apply or Discard the changes?",
                            QMessageBox::Retry | QMessageBox::Discard | QMessageBox::Apply);
                    }
                    if (iRes == QMessageBox::Apply) {
                        pWdgtPropertiesPrev->acceptChanges();
                    }
                    else if (iRes == QMessageBox::Discard) {
                        pWdgtPropertiesPrev->rejectChanges();
                    }
                    else if (iRes == QMessageBox::Retry) {
                        bTreeEntrySwitched = false;
                    }
                }
            }
        }
        if (bTreeEntrySwitched) {
            QString strGraphObjTypeCurr;
            m_strKeyInTree = i_strKeyInTree;
            m_pTreeEntry = pTreeEntryNew;
            if (m_pIdxTree != nullptr) {
                QString strEntryPath;
                if (m_pTreeEntry != nullptr) {
                    strEntryPath = m_pTreeEntry->path();
                    if (m_pTreeEntry->isRoot()) {
                        strGraphObjTypeCurr = "DrawingView";
                    }
                    else {
                        CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(m_pTreeEntry);
                        if (pGraphObj != nullptr) {
                            strGraphObjTypeCurr = pGraphObj->typeAsString();
                        }
                    }
                }
                if (strGraphObjTypeCurr != strGraphObjTypePrev) {
                    // As changing the selected object may has been triggered by the currently
                    // visible properties widget itself (e.g. on moving the graphical object
                    // in the tree to change the stacking order) the current widget is deleted
                    // later so that the objects (e.g. the combo box to trigger the change
                    // of the stacking order) is not accessed after they have been deleted.
                    QWidget* pWdgtProperties = m_pScrollArea->takeWidget();
                    pWdgtProperties->deleteLater();
                    m_pScrollArea->setWidget(createGraphObjPropertiesWidget(strGraphObjTypeCurr));
                }
                CWdgtGraphObjPropertiesAbstract* pWdgtPropertiesCurr =
                    dynamic_cast<CWdgtGraphObjPropertiesAbstract*>(m_pScrollArea->widget());
                if (pWdgtPropertiesCurr != nullptr) {
                    pWdgtPropertiesCurr->setTreeEntry(m_pTreeEntry);
                }
            }
        }
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bTreeEntrySwitched);
    }
    return bTreeEntrySwitched;
}

/*==============================================================================
protected: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Creates the properties widget matching the given graphical object type.

    @param i_strGraphObjType [in]
        Type of the graphical object as string (e.g. "Line", "Rect",
        "Ellipse", "Text", "Group", "Polyline", "Polygon",
        "ConnectionPoint", "ConnectionLine") or "DrawingView" to create the
        properties widget for the drawing view itself. If the type does not
        match any known graphical object type, a dummy properties widget is
        created.

    @return Newly created properties widget matching the given graphical
            object type. Ownership is passed to the caller.
*/
CWdgtGraphObjPropertiesAbstract* CWdgtStackGraphObjsProperties::createGraphObjPropertiesWidget(
    const QString& i_strGraphObjType) const
//------------------------------------------------------------------------------
{
    CWdgtGraphObjPropertiesAbstract* pWidget = nullptr;
    if (i_strGraphObjType == "DrawingView") {
        pWidget = new CWdgtDrawingViewProperties(
            m_pDrawingView, "WdgtStackGraphObjProperties");
    }
    else {
        EGraphObjType eGraphObjType = str2GraphObjType(i_strGraphObjType);
        if (eGraphObjType == EGraphObjTypeGroup) {
            pWidget = new CWdgtGraphObjGroupProperties(
                m_pDrawingView->drawingScene(), "WdgtStackGraphObjProperties", true);
        }
        else if (eGraphObjType == EGraphObjTypeLine) {
            pWidget = new CWdgtGraphObjLineProperties(
                m_pDrawingView->drawingScene(), "WdgtStackGraphObjProperties", true);
        }
        else if (eGraphObjType == EGraphObjTypeRect) {
            pWidget = new CWdgtGraphObjRectProperties(
                m_pDrawingView->drawingScene(), "WdgtStackGraphObjProperties", true);
        }
        else if (eGraphObjType == EGraphObjTypeEllipse) {
            pWidget = new CWdgtGraphObjEllipseProperties(
                m_pDrawingView->drawingScene(), "WdgtStackGraphObjProperties", true);
        }
        else if (eGraphObjType == EGraphObjTypeText) {
            pWidget = new CWdgtGraphObjTextProperties(
                m_pDrawingView->drawingScene(), "WdgtStackGraphObjProperties", true);
        }
        else if (eGraphObjType == EGraphObjTypePolyline || eGraphObjType == EGraphObjTypePolygon) {
            pWidget = new CWdgtGraphObjPolygonProperties(
                m_pDrawingView->drawingScene(), "WdgtStackGraphObjProperties", true);
        }
        else if (eGraphObjType == EGraphObjTypeConnectionPoint) {
            pWidget = new CWdgtGraphObjConnectionPointProperties(
                m_pDrawingView->drawingScene(), "WdgtStackGraphObjProperties", true);
        }
        else if (eGraphObjType == EGraphObjTypeConnectionLine) {
            pWidget = new CWdgtGraphObjConnectionLineProperties(
                m_pDrawingView->drawingScene(), "WdgtStackGraphObjProperties", true);
        }
        else {
            pWidget = new CWdgtGraphObjPropertiesAbstract(
                m_pDrawingView->drawingScene(),
                NameSpace() + "::Widgets::GraphObjs", "Dummy",
                "CWdgtGraphObjPropertiesAbstract", "WdgtStackGraphObjProperties");
        }
    }
    return pWidget;
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot invoked just before the index tree of the drawing scene is
           destroyed.

    Resets the internal pointer to the index tree to nullptr so that it is
    no longer accessed after being destroyed.
*/
void CWdgtStackGraphObjsProperties::onIdxTreeAboutToBeDestroyed()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onIdxTreeAboutToBeDestroyed",
        /* strAddInfo   */ "" );

    m_pIdxTree = nullptr;
}
