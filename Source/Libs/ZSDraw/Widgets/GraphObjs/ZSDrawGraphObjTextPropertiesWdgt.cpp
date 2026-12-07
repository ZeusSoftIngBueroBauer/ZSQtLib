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

#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjTextPropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjFillStylePropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjLabelsPropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjLineStylePropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjStackingOrderPropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjTextGeometryPropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjTextStylePropertiesWdgt.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjLine.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSSysGUI/ZSSysGUIDllMain.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysRefCountGuard.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtWidgets/qlabel.h>
#include <QtWidgets/qlayout.h>
#include <QtWidgets/qmessagebox.h>
#include <QtWidgets/qpushbutton.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;
using namespace ZS::Draw;


/*******************************************************************************
class CWdgtGraphObjTextProperties : public CWdgtGraphObjPropertiesAbstract
*******************************************************************************/

/*==============================================================================
public: // type definitions and constants
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns the given EWidget value as string (e.g. for tracing purposes).

    @param i_widget [in]
        Widget enum value to be converted to a string.

    @return String representation of the given enum value.
*/
QString CWdgtGraphObjTextProperties::widgetName(EWidget i_widget)
//------------------------------------------------------------------------------
{
    QString str;
    if (i_widget == EWidget::StackingOrder) {
        str = "StackingOrder";
    }
    else if (i_widget == EWidget::Labels) {
        str = "Labels";
    }
    else if (i_widget == EWidget::Geometry) {
        str = "Geometry";
    }
    else if (i_widget == EWidget::LineStyle) {
        str = "LineStyle";
    }
    else if (i_widget == EWidget::FillStyle) {
        str = "FillStyle";
    }
    else if (i_widget == EWidget::TextStyle) {
        str = "TextStyle";
    }
    return str;
}

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Constructs the properties widget for text graphical objects and
           creates the headline label as well as the sub widgets for labels,
           geometry, line style, fill style and text style.

    @param i_pDrawingScene [in]
        Drawing scene containing the graphical objects whose properties
        should be shown and edited.
    @param i_strObjName [in]
        Object name used to create the trace admin object and forwarded to
        the sub widgets.
    @param i_bAddApplyResetButtons [in]
        If true, an Apply and Reset button is added below the sub widgets.
    @param i_pWdgtParent [in]
        Parent widget.
*/
CWdgtGraphObjTextProperties::CWdgtGraphObjTextProperties(
    CDrawingScene* i_pDrawingScene,
    const QString& i_strObjName,
    bool i_bAddApplyResetButtons,
    QWidget* i_pWdgtParent) :
//------------------------------------------------------------------------------
    CWdgtGraphObjPropertiesAbstract(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs", "StandardShapes::Line",
        ClassName(), i_strObjName, i_pWdgtParent)
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs =
            "DrawingScene: " + QString(i_pDrawingScene == nullptr ? "null" : i_pDrawingScene->objectName()) +
            ", ObjName: " + i_strObjName +
            ", AddButtons: " + bool2Str(i_bAddApplyResetButtons);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "ctor",
        /* strAddInfo   */ strMthInArgs );

    m_pWdgtHeadLine = new QWidget();
    m_pLytHeadLine = new QHBoxLayout();
    m_pWdgtHeadLine->setLayout(m_pLytHeadLine);
    m_pLblHeadLine = new QLabel();
    QFont fntHeadLine = m_pLblHeadLine->font();
    fntHeadLine.setBold(true);
    m_pLblHeadLine->setFont(fntHeadLine);
    m_pLytHeadLine->addWidget(m_pLblHeadLine, 1);
    m_pLyt->addWidget(m_pWdgtHeadLine);
    m_pLyt->addSpacing(4);

    m_pWdgtStackingOrder = new CWdgtGraphObjStackingOrderProperties(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs",
        "StandardShapes::Text", i_strObjName);
    m_pLyt->addWidget(m_pWdgtStackingOrder);
    QObject::connect(
        m_pWdgtStackingOrder, &CWdgtGraphObjStackingOrderProperties::contentChanged,
        this, &CWdgtGraphObjTextProperties::onWdgtStackingOrderContentChanged);

    m_pWdgtLabels = new CWdgtGraphObjLabelsProperties(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs",
        "StandardShapes::Text", i_strObjName);
    m_pLyt->addWidget(m_pWdgtLabels);
    QObject::connect(
        m_pWdgtLabels, &CWdgtGraphObjLabelsProperties::contentChanged,
        this, &CWdgtGraphObjTextProperties::onWdgtLabelsContentChanged);

    m_pWdgtGeometry = new CWdgtGraphObjTextGeometryProperties(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs", i_strObjName);
    m_pLyt->addWidget(m_pWdgtGeometry);
    QObject::connect(
        m_pWdgtGeometry, &CWdgtGraphObjTextGeometryProperties::contentChanged,
        this, &CWdgtGraphObjTextProperties::onWdgtGeometryContentChanged);

    m_pWdgtLineStyle = new CWdgtGraphObjLineStyleProperties(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs",
        "StandardShapes::Text", i_strObjName);
    m_pLyt->addWidget(m_pWdgtLineStyle);
    QObject::connect(
        m_pWdgtLineStyle, &CWdgtGraphObjLineStyleProperties::contentChanged,
        this, &CWdgtGraphObjTextProperties::onWdgtLineStyleContentChanged);

    m_pWdgtFillStyle = new CWdgtGraphObjFillStyleProperties(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs",
        "StandardShapes::Text", i_strObjName);
    m_pLyt->addWidget(m_pWdgtFillStyle);
    QObject::connect(
        m_pWdgtFillStyle, &CWdgtGraphObjFillStyleProperties::contentChanged,
        this, &CWdgtGraphObjTextProperties::onWdgtFillStyleContentChanged);

    m_pWdgtTextStyle = new CWdgtGraphObjTextStyleProperties(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs",
        "StandardShapes::Text", i_strObjName);
    m_pLyt->addWidget(m_pWdgtTextStyle);
    QObject::connect(
        m_pWdgtTextStyle, &CWdgtGraphObjTextStyleProperties::contentChanged,
        this, &CWdgtGraphObjTextProperties::onWdgtTextStyleContentChanged);

    // <Buttons>
    //==========

    if (i_bAddApplyResetButtons) {
        m_pLyt->addSpacing(10);
        createButtonsLineWidget();
        m_pLyt->addWidget(m_pWdgtButtons);
    }
    m_pLyt->addStretch();

} // ctor

//------------------------------------------------------------------------------
/*! @brief Destroys the properties widget.
*/
CWdgtGraphObjTextProperties::~CWdgtGraphObjTextProperties()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "dtor",
        /* strAddInfo   */ "" );
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Expands or collapses the given sub widget.

    @param i_widget [in]
        Sub widget to be expanded or collapsed.
    @param i_bExpand [in]
        true to expand, false to collapse the given sub widget.
*/
void CWdgtGraphObjTextProperties::expand(EWidget i_widget, bool i_bExpand)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = widgetName(i_widget) + ", " + bool2Str(i_bExpand);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "expand",
        /* strAddInfo   */ strMthInArgs );

    if (i_widget == EWidget::StackingOrder) {
        m_pWdgtStackingOrder->expand(i_bExpand);
    }
    else if (i_widget == EWidget::Labels) {
        m_pWdgtLabels->expand(i_bExpand);
    }
    else if (i_widget == EWidget::Geometry) {
        m_pWdgtGeometry->expand(i_bExpand);
    }
    else if (i_widget == EWidget::LineStyle) {
        m_pWdgtLineStyle->expand(i_bExpand);
    }
    else if (i_widget == EWidget::FillStyle) {
        m_pWdgtFillStyle->expand(i_bExpand);
    }
    else if (i_widget == EWidget::TextStyle) {
        m_pWdgtTextStyle->expand(i_bExpand);
    }
}

/*==============================================================================
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Selects the text graphical object to be shown and edited by this
           widget and forwards the key to all sub widgets.

    Updates the headline label with the path of the newly selected object
    and (re-)connects to the nameChanged signal of the graphical object to
    keep the headline up to date.

    @param i_strKeyInTree [in]
        Unique key of the graphical object to be edited.

    @return true if the key has changed and the sub widgets have been
            updated accordingly, false otherwise.
*/
bool CWdgtGraphObjTextProperties::setKeyInTree(const QString& i_strKeyInTree)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_strKeyInTree;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "setKeyInTree",
        /* strAddInfo   */ strMthInArgs );

    bool bObjectChanged = false;
    if (m_strKeyInTree != i_strKeyInTree) {
        bObjectChanged = true;
        if (m_pGraphObj != nullptr) {
            QObject::disconnect(
                m_pGraphObj, &CGraphObj::nameChanged,
                this, &CWdgtGraphObjTextProperties::onGraphObjNameChanged);
        }
        // Fill the content of the edit controls.
        {   CRefCountGuard refCountGuard(&m_iContentChangedSignalBlockedCounter);

            CWdgtGraphObjPropertiesAbstract::setKeyInTree(i_strKeyInTree);
            m_pLblHeadLine->setText(m_pGraphObj == nullptr ? "---" : m_pGraphObj->path());
            m_pWdgtStackingOrder->setKeyInTree(i_strKeyInTree);
            m_pWdgtLabels->setKeyInTree(i_strKeyInTree);
            m_pWdgtGeometry->setKeyInTree(i_strKeyInTree);
            m_pWdgtLineStyle->setKeyInTree(i_strKeyInTree);
            m_pWdgtFillStyle->setKeyInTree(i_strKeyInTree);
            m_pWdgtTextStyle->setKeyInTree(i_strKeyInTree);
        }
        if (m_pGraphObj != nullptr) {
            QObject::connect(
                m_pGraphObj, &CGraphObj::nameChanged,
                this, &CWdgtGraphObjTextProperties::onGraphObjNameChanged);
        }
        updateButtonsEnabled();
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bObjectChanged);
    }
    return bObjectChanged;
}

/*==============================================================================
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns whether at least one of the sub widgets contains erroneous
           input.

    @return true, if at least one sub widget (labels, geometry, line style,
            fill style or text style) has an erroneous setting, false
            otherwise.
*/
bool CWdgtGraphObjTextProperties::hasErrors() const
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "hasErrors",
        /* strAddInfo   */ "" );

    bool bHasErrors = m_pWdgtStackingOrder->hasErrors();
    if (!bHasErrors) {
        bHasErrors = m_pWdgtLabels->hasErrors();
    }
    if (!bHasErrors) {
        bHasErrors = m_pWdgtGeometry->hasErrors();
    }
    if (!bHasErrors) {
        bHasErrors = m_pWdgtLineStyle->hasErrors();
    }
    if (!bHasErrors) {
        bHasErrors = m_pWdgtFillStyle->hasErrors();
    }
    if (!bHasErrors) {
        bHasErrors = m_pWdgtTextStyle->hasErrors();
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bHasErrors);
    }
    return bHasErrors;
}

//------------------------------------------------------------------------------
/*! @brief Returns whether at least one of the sub widgets contains unapplied
           changes.

    If the edited graphical object has already been destroyed (m_pGraphObj is
    nullptr), false is returned as the sub widgets may not yet have been
    informed about the destruction.

    @return true, if at least one sub widget (labels, geometry, line style,
            fill style or text style) has unapplied changes, false otherwise.
*/
bool CWdgtGraphObjTextProperties::hasChanges() const
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "hasChanges",
        /* strAddInfo   */ "" );

    // If the graphical object is about to be destroyed, "onGraphObjChanged" is called
    // to update the content of the widget. But the child property widgets may not
    // have been informed yet that the graphical object is about to be destroyed as
    // here we are in the call stack of the "onGraphObjAboutToBeDestroyed" of this widget.
    // The child widgets slot may be called sometimes afterwards.

    bool bHasChanges = false;
    if (m_pGraphObj != nullptr) {
        bHasChanges = m_pWdgtStackingOrder->hasChanges();
        if (!bHasChanges) {
            bHasChanges = m_pWdgtLabels->hasChanges();
        }
        if (!bHasChanges) {
            bHasChanges = m_pWdgtGeometry->hasChanges();
        }
        if (!bHasChanges) {
            bHasChanges = m_pWdgtLineStyle->hasChanges();
        }
        if (!bHasChanges) {
            bHasChanges = m_pWdgtFillStyle->hasChanges();
        }
        if (!bHasChanges) {
            bHasChanges = m_pWdgtTextStyle->hasChanges();
        }
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bHasChanges);
    }
    return bHasChanges;
}

//------------------------------------------------------------------------------
/*! @brief Applies the changes made in the sub widgets' edit controls to the
           edited graphical object.

    If the sub widgets contain erroneous input, a message box is shown
    instead of applying the changes. Otherwise, if there are unapplied
    changes, each sub widget's acceptChanges method is called while the
    contentChanged signal is blocked, and the contentChanged signal is
    emitted once afterwards (if necessary).
*/
void CWdgtGraphObjTextProperties::acceptChanges()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "acceptChanges",
        /* strAddInfo   */ "" );

    if (m_pGraphObj != nullptr)
    {
        if (hasErrors()) {
            // Not really necessary as the apply button should be disabled if an
            // input control has an erronous value. But kept as an example how
            // the user could be informed that he should correct the values.
            QMessageBox::critical(
                this, ZS::System::GUI::getMainWindowTitle() + ": Cannot save changes",
                "Some input is erroneous. Please correct the relevant input first.");
        }
        else if (hasChanges()) {
            {   CRefCountGuard refCountGuard(&m_iContentChangedSignalBlockedCounter);

                // When applying changes onGraphObjChanged is called.
                // If the ContentChangedSignalBlockedCounter would not be incremented
                // the abstract base class would call fillEditControls of the base class.
                // This is not a problem as the method does nothing. But the method is not
                // expected to be called so we avoid it for the sake of clarification
                // (and to have a clear method trace output where the unexpected call is not listed).
                m_pWdgtStackingOrder->acceptChanges();
                m_pWdgtLabels->acceptChanges();
                m_pWdgtGeometry->acceptChanges();
                m_pWdgtLineStyle->acceptChanges();
                m_pWdgtFillStyle->acceptChanges();
                m_pWdgtTextStyle->acceptChanges();
            }

            // If the "contentChanged" signal is no longer blocked and the content of
            // properties widget has been changed ...
            if (m_iContentChangedSignalBlockedCounter == 0 && m_bContentChanged) {
                // .. emit the contentChanged signal and update the enabled state
                // of the Apply and Reset buttons.
                updateButtonsEnabled();
                emit_contentChanged();
            }
        }
    }
}

//------------------------------------------------------------------------------
/*! @brief Discards the changes made in the sub widgets' edit controls and
           restores the current settings of the edited graphical object.

    Each sub widget's rejectChanges method is called while the
    contentChanged signal is blocked, and the contentChanged signal is
    emitted once afterwards (if necessary).
*/
void CWdgtGraphObjTextProperties::rejectChanges()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "rejectChanges",
        /* strAddInfo   */ "" );

    {   CRefCountGuard refCountGuard(&m_iContentChangedSignalBlockedCounter);

        m_pWdgtStackingOrder->rejectChanges();
        m_pWdgtLabels->rejectChanges();
        m_pWdgtGeometry->rejectChanges();
        m_pWdgtLineStyle->rejectChanges();
        m_pWdgtFillStyle->rejectChanges();
        m_pWdgtTextStyle->rejectChanges();
    }

    // If the "contentChanged" signal is no longer blocked and the content of
    // properties widget has been changed ...
    if (m_iContentChangedSignalBlockedCounter == 0 && m_bContentChanged) {
        // .. emit the contentChanged signal and update the enabled state
        // of the Apply and Reset buttons.
        updateButtonsEnabled();
        emit_contentChanged();
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the content of the stacking order sub widget has changed.

    If the contentChanged signal is currently not blocked, the enabled state
    of the Apply and Reset buttons is updated and the contentChanged signal
    is emitted. Otherwise, the m_bContentChanged flag is set so the signal
    can be emitted later once the block is released.
*/
void CWdgtGraphObjTextProperties::onWdgtStackingOrderContentChanged()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onWdgtStackingOrderContentChanged",
        /* strAddInfo   */ "");

    if (m_iContentChangedSignalBlockedCounter == 0) {
        updateButtonsEnabled();
        emit_contentChanged();
    }
    else {
        m_bContentChanged = true;
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the content of the labels sub widget has changed.

    If the contentChanged signal is currently not blocked, the enabled state
    of the Apply and Reset buttons is updated and the contentChanged signal
    is emitted. Otherwise, the m_bContentChanged flag is set so the signal
    can be emitted later once the block is released.
*/
void CWdgtGraphObjTextProperties::onWdgtLabelsContentChanged()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onWdgtLabelsContentChanged",
        /* strAddInfo   */ "" );

    if (m_iContentChangedSignalBlockedCounter == 0) {
        updateButtonsEnabled();
        emit_contentChanged();
    }
    else {
        m_bContentChanged = true;
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the content of the geometry sub widget has
           changed.

    See description of onWdgtLabelsContentChanged for details.
*/
void CWdgtGraphObjTextProperties::onWdgtGeometryContentChanged()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onWdgtGeometryContentChanged",
        /* strAddInfo   */ "" );

    if (m_iContentChangedSignalBlockedCounter == 0) {
        updateButtonsEnabled();
        emit_contentChanged();
    }
    else {
        m_bContentChanged = true;
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the content of the line style sub widget has
           changed.

    See description of onWdgtLabelsContentChanged for details.
*/
void CWdgtGraphObjTextProperties::onWdgtLineStyleContentChanged()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onWdgtLineStyleContentChanged",
        /* strAddInfo   */ "" );

    if (m_iContentChangedSignalBlockedCounter == 0) {
        updateButtonsEnabled();
        emit_contentChanged();
    }
    else {
        m_bContentChanged = true;
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the content of the fill style sub widget has
           changed.

    See description of onWdgtLabelsContentChanged for details.
*/
void CWdgtGraphObjTextProperties::onWdgtFillStyleContentChanged()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onWdgtFillStyleContentChanged",
        /* strAddInfo   */ "" );

    if (m_iContentChangedSignalBlockedCounter == 0) {
        updateButtonsEnabled();
        emit_contentChanged();
    }
    else {
        m_bContentChanged = true;
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the content of the text style sub widget has
           changed.

    See description of onWdgtLabelsContentChanged for details.
*/
void CWdgtGraphObjTextProperties::onWdgtTextStyleContentChanged()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onWdgtTextStyleContentChanged",
        /* strAddInfo   */ "" );

    if (m_iContentChangedSignalBlockedCounter == 0) {
        updateButtonsEnabled();
        emit_contentChanged();
    }
    else {
        m_bContentChanged = true;
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot method connected to the nameChanged signal of the edited
           graphical object.

    Updates the headline label with the new path of the graphical object if
    the signal was emitted by the currently edited object.

    @param i_pGraphObj [in]
        Graphical object whose name has changed.
    @param i_strNameNew [in]
        New name of the graphical object.
    @param i_strNameOld [in]
        Previous name of the graphical object.
*/
void CWdgtGraphObjTextProperties::onGraphObjNameChanged(
    CGraphObj* i_pGraphObj, const QString& i_strNameNew, const QString& i_strNameOld)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "GraphObj: " + QString(i_pGraphObj == nullptr ? "null" : i_pGraphObj->path()) +
            "Name {New: " + i_strNameNew + ", Old: " + i_strNameOld + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onGraphObjNameChanged",
        /* strAddInfo   */ strMthInArgs );

    if (i_pGraphObj == m_pGraphObj) {
        m_pLblHeadLine->setText(m_pGraphObj == nullptr ? "---" : m_pGraphObj->path());
    }
}
