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

#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjPolygonPropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjPolygonGeometryPropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjFillStylePropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjLineStylePropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjLabelsPropertiesWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/ZSDrawGraphObjStackingOrderPropertiesWdgt.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObjPolygon.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSSysGUI/ZSSysGUIDllMain.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysRefCountGuard.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtWidgets/qcombobox.h>
#include <QtWidgets/qlabel.h>
#include <QtWidgets/qlayout.h>
#include <QtWidgets/qmessagebox.h>
#include <QtWidgets/qpushbutton.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;
using namespace ZS::Draw;


/*******************************************************************************
class CWdgtGraphObjPolygonProperties : public CWdgtGraphObjPropertiesAbstract
*******************************************************************************/

/*==============================================================================
public: // type definitions and constants
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns the string representation of the given sub widget enum value.

    @param [in] i_widget
        Sub widget to get the name for.

    @return Name of the sub widget ("StackingOrder", "Labels", "Geometry",
            "LineStyle" or "FillStyle").
*/
QString CWdgtGraphObjPolygonProperties::widgetName(EWidget i_widget)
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
    return str;
}

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Constructs the widget used to view and modify the properties of a
           polygon or polyline graphical object.

    @param [in] i_pDrawingScene
        Drawing scene the widget belongs to.
    @param [in] i_strObjName
        Name of the graphical object instance.
    @param [in] i_bAddApplyResetButtons
        If true, an Apply and a Reset button are added at the bottom of the
        widget to let the user explicitly apply or discard the changes made
        in the edit controls.
    @param [in] i_pWdgtParent
        Parent widget.
*/
CWdgtGraphObjPolygonProperties::CWdgtGraphObjPolygonProperties(
    CDrawingScene* i_pDrawingScene,
    const QString& i_strObjName,
    bool i_bAddApplyResetButtons,
    QWidget* i_pWdgtParent) :
//------------------------------------------------------------------------------
    CWdgtGraphObjPropertiesAbstract(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs", "StandardShapes::Polygon",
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
        this, &CWdgtGraphObjPolygonProperties::onWdgtStackingOrderContentChanged);

    m_pWdgtGraphObjType = new QWidget();
    m_pLytWdgtGraphObjType = new QHBoxLayout();
    //m_pLytWdgtGraphObjType->setContentsMargins(0, 0, 0, 0);
    m_pWdgtGraphObjType->setLayout(m_pLytWdgtGraphObjType);
    m_pLblGraphObjType = new QLabel("Type:");
    m_pLytWdgtGraphObjType->addWidget(m_pLblGraphObjType);
    m_pCmbGraphObjType = new QComboBox();
    m_pCmbGraphObjType->addItem(QPixmap(":/ZS/Draw/GraphObjPolyline16x16.png"), graphObjType2Str(EGraphObjTypePolyline));
    m_pCmbGraphObjType->addItem(QPixmap(":/ZS/Draw/GraphObjPolygon16x16.png"), graphObjType2Str(EGraphObjTypePolygon));
    QObject::connect(
        m_pCmbGraphObjType, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
        this, &CWdgtGraphObjPolygonProperties::onCmbGraphObjTypeCurrentIndexChanged);
    m_pLytWdgtGraphObjType->addWidget(m_pCmbGraphObjType);
    m_pLytWdgtGraphObjType->addStretch();
    m_pLyt->addWidget(m_pWdgtGraphObjType);

    m_pWdgtLabels = new CWdgtGraphObjLabelsProperties(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs",
        "StandardShapes::Polygon", i_strObjName);
    m_pLyt->addWidget(m_pWdgtLabels);
    QObject::connect(
        m_pWdgtLabels, &CWdgtGraphObjLabelsProperties::contentChanged,
        this, &CWdgtGraphObjPolygonProperties::onWdgtLabelsContentChanged);

    m_pWdgtGeometry = new CWdgtGraphObjPolygonGeometryProperties(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs", i_strObjName);
    m_pLyt->addWidget(m_pWdgtGeometry);
    QObject::connect(
        m_pWdgtGeometry, &CWdgtGraphObjPolygonGeometryProperties::contentChanged,
        this, &CWdgtGraphObjPolygonProperties::onWdgtGeometryContentChanged);

    m_pWdgtLineStyle = new CWdgtGraphObjLineStyleProperties(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs",
        "StandardShapes::Polygon", i_strObjName);
    m_pLyt->addWidget(m_pWdgtLineStyle);
    QObject::connect(
        m_pWdgtLineStyle, &CWdgtGraphObjLineStyleProperties::contentChanged,
        this, &CWdgtGraphObjPolygonProperties::onWdgtLineStyleContentChanged);

    m_pWdgtFillStyle = new CWdgtGraphObjFillStyleProperties(
        i_pDrawingScene, NameSpace() + "::Widgets::GraphObjs",
        "StandardShapes::Polygon", i_strObjName);
    m_pLyt->addWidget(m_pWdgtFillStyle);
    QObject::connect(
        m_pWdgtFillStyle, &CWdgtGraphObjFillStyleProperties::contentChanged,
        this, &CWdgtGraphObjPolygonProperties::onWdgtFillStyleContentChanged);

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
/*! @brief Destructs the widget.
*/
CWdgtGraphObjPolygonProperties::~CWdgtGraphObjPolygonProperties()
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

    @param [in] i_widget
        Sub widget to be expanded or collapsed.
    @param [in] i_bExpand
        true to show the settings of the given sub widget, false to hide them.
*/
void CWdgtGraphObjPolygonProperties::expand(EWidget i_widget, bool i_bExpand)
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
}

/*==============================================================================
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Sets the key in the tree view identifying the graphical object
           whose properties are to be edited and refills the edit controls
           and all sub widgets accordingly.

    @param [in] i_strKeyInTree
        Key in the tree view identifying the graphical object (or empty if
        no graphical object is to be edited).

    @return true if the graphical object has been changed by calling this
            method, false otherwise.
*/
bool CWdgtGraphObjPolygonProperties::setKeyInTree(const QString& i_strKeyInTree)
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
                this, &CWdgtGraphObjPolygonProperties::onGraphObjNameChanged);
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
            EGraphObjType graphObjType = EGraphObjTypeUndefined;
            if (m_pGraphObj != nullptr) {
                graphObjType = m_pGraphObj->type();
            }
            if (graphObjType == EGraphObjTypePolygon) {
                m_pWdgtFillStyle->show();
            }
            else {
                m_pWdgtFillStyle->hide();
            }
        }
        if (m_pGraphObj != nullptr) {
            QObject::connect(
                m_pGraphObj, &CGraphObj::nameChanged,
                this, &CWdgtGraphObjPolygonProperties::onGraphObjNameChanged);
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
/*! @brief Returns whether any of the sub widgets currently contains erroneous
           input.

    @return true if at least one of the sub widgets reports an error, false
            otherwise.
*/
bool CWdgtGraphObjPolygonProperties::hasErrors() const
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

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bHasErrors);
    }
    return bHasErrors;
}

//------------------------------------------------------------------------------
/*! @brief Returns whether the graphical object's type combo box or any of
           the sub widgets currently contains changes compared to the
           graphical object.

    @return true if the type combo box or at least one of the sub widgets
            reports changes, false otherwise.
*/
bool CWdgtGraphObjPolygonProperties::hasChanges() const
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
        bHasChanges = m_pCmbGraphObjType->currentText() != m_pGraphObj->typeAsString();
        if (!bHasChanges) {
            bHasChanges = m_pWdgtStackingOrder->hasChanges();
        }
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
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bHasChanges);
    }
    return bHasChanges;
}

//------------------------------------------------------------------------------
/*! @brief Applies the changes made in the type combo box and in all sub
           widgets to the graphical object.

    If the widget currently has errors, a message box is shown and the
    changes are not applied. Otherwise, if there are changes, the graphical
    object's type is updated (if changed) and "acceptChanges" is called on
    all sub widgets.
*/
void CWdgtGraphObjPolygonProperties::acceptChanges()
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

                // When applying changes, the slot onGraphObjChanged is called.
                // If the ContentChangedSignalBlockedCounter would not be incremented
                // the abstract base class would call fillEditControls of the base class.
                // This is not a problem as the method does nothing. But the method is not
                // expected to be called so we avoid it for the sake of clarification
                // (and to have a clear method trace output where the unexpected call is not listed).

                CGraphObjPolygon* pGraphObjPolygon = dynamic_cast<CGraphObjPolygon*>(m_pGraphObj);
                if (pGraphObjPolygon != nullptr) {
                    QString strGraphObjType = m_pCmbGraphObjType->currentText();
                    EGraphObjType graphObjType = str2GraphObjType(strGraphObjType);
                    pGraphObjPolygon->setType(graphObjType);
                }

                m_pWdgtStackingOrder->acceptChanges();
                m_pWdgtLabels->acceptChanges();
                m_pWdgtGeometry->acceptChanges();
                m_pWdgtLineStyle->acceptChanges();
                m_pWdgtFillStyle->acceptChanges();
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
/*! @brief Rejects the changes made in the type combo box and in all sub
           widgets and refills the edit controls with the current properties
           of the graphical object.
*/
void CWdgtGraphObjPolygonProperties::rejectChanges()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "rejectChanges",
        /* strAddInfo   */ "" );

    {   CRefCountGuard refCountGuard(&m_iContentChangedSignalBlockedCounter);

        fillEditControls();

        m_pWdgtStackingOrder->rejectChanges();
        m_pWdgtLabels->rejectChanges();
        m_pWdgtGeometry->rejectChanges();
        m_pWdgtLineStyle->rejectChanges();
        m_pWdgtFillStyle->rejectChanges();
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
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Fills the graphical object type combo box with the current type of
           the graphical object.
*/
void CWdgtGraphObjPolygonProperties::fillEditControls()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "fillEditControls",
        /* strAddInfo   */ "" );

    if (m_pGraphObj != nullptr) {
        m_pCmbGraphObjType->setCurrentText(m_pGraphObj->typeAsString());
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the current index of the graphical object type
           combo box has changed.

    Shows or hides the fill style sub widget depending on whether the newly
    selected type is Polygon or Polyline.

    @param [in] i_idx
        Index of the newly selected item in the graphical object type combo box.
*/
void CWdgtGraphObjPolygonProperties::onCmbGraphObjTypeCurrentIndexChanged(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbGraphObjTypeCurrentIndexChanged",
        /* strAddInfo   */ strMthInArgs );

    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        QString strGraphObjType = m_pCmbGraphObjType->currentText();
        EGraphObjType graphObjType = str2GraphObjType(strGraphObjType);
        if (graphObjType == EGraphObjTypePolygon) {
            m_pWdgtFillStyle->show();
        }
        else {
            m_pWdgtFillStyle->hide();
        }
        updateButtonsEnabled();
        emit_contentChanged();
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the content of the stacking order sub widget has changed.

    If the contentChanged signal is currently not blocked, the enabled state
    of the Apply and Reset buttons is updated and the contentChanged signal
    is emitted. Otherwise, the m_bContentChanged flag is set so the signal
    can be emitted later once the block is released.
*/
void CWdgtGraphObjPolygonProperties::onWdgtStackingOrderContentChanged()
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
void CWdgtGraphObjPolygonProperties::onWdgtLabelsContentChanged()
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
/*! @brief Slot invoked when the content of the geometry sub widget has changed.

    If the contentChanged signal is currently not blocked, the enabled state
    of the Apply and Reset buttons is updated and the contentChanged signal
    is emitted. Otherwise, the m_bContentChanged flag is set so the signal
    can be emitted later once the block is released.
*/
void CWdgtGraphObjPolygonProperties::onWdgtGeometryContentChanged()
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
/*! @brief Slot invoked when the content of the line style sub widget has changed.

    If the contentChanged signal is currently not blocked, the enabled state
    of the Apply and Reset buttons is updated and the contentChanged signal
    is emitted. Otherwise, the m_bContentChanged flag is set so the signal
    can be emitted later once the block is released.
*/
void CWdgtGraphObjPolygonProperties::onWdgtLineStyleContentChanged()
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
/*! @brief Slot invoked when the content of the fill style sub widget has changed.

    If the contentChanged signal is currently not blocked, the enabled state
    of the Apply and Reset buttons is updated and the contentChanged signal
    is emitted. Otherwise, the m_bContentChanged flag is set so the signal
    can be emitted later once the block is released.
*/
void CWdgtGraphObjPolygonProperties::onWdgtFillStyleContentChanged()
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

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the name of the graphical object currently being
           edited by this widget has changed.

    Updates the headline label to show the new path of the graphical object.

    @param [in] i_pGraphObj
        Graphical object whose name has changed.
    @param [in] i_strNameNew
        New name of the graphical object.
    @param [in] i_strNameOld
        Previous name of the graphical object.
*/
void CWdgtGraphObjPolygonProperties::onGraphObjNameChanged(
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
