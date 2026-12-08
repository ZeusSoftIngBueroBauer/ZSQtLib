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

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjStackingOrderPropertiesWdgt.h"
#include "ZSDraw/Common/ZSDrawAux.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObj.h"
#include "ZSSysGUI/ZSSysGUIDllMain.h"
#include "ZSSysGUI/ZSSysSepLine.h"
#include "ZSSysGUI/ZSSysGUIAux.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysMath.h"
#include "ZSSys/ZSSysRefCountGuard.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <algorithm>

#include <QtGui/qevent.h>
#include <QtGui/qpainter.h>

#include <QtWidgets/qlabel.h>
#include <QtWidgets/qlayout.h>
#include <QtWidgets/qmessagebox.h>
#include <QtWidgets/qpushbutton.h>
#include <QtWidgets/qspinbox.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;
using namespace ZS::Draw;


/*******************************************************************************
class CWdgtGraphObjStackingOrderProperties : public CWdgtGraphObjPropertiesAbstract
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Constructs the stacking order properties widget and creates the
           collapsible headline as well as the grid of edit controls for the
           stacking order value.

    @param i_pDrawingScene [in]
        Drawing scene containing the graphical objects whose text style
        should be shown and edited. Also used as fallback if no graphical
        object is set.
    @param i_strNameSpace [in]
        Namespace used to create the trace admin object.
    @param i_strGraphObjType [in]
        Type of the graphical object as string, used to create the trace
        admin object.
    @param i_strObjName [in]
        Object name used to create the trace admin object.
    @param i_pWdgtParent [in]
        Parent widget.
*/
CWdgtGraphObjStackingOrderProperties::CWdgtGraphObjStackingOrderProperties(
    CDrawingScene* i_pDrawingScene,
    const QString& i_strNameSpace,
    const QString& i_strGraphObjType,
    const QString& i_strObjName,
    QWidget* i_pWdgtParent) :
//------------------------------------------------------------------------------
    CWdgtGraphObjPropertiesAbstract(
        i_pDrawingScene,
        i_strNameSpace, i_strGraphObjType,
        ClassName(), i_strObjName, i_pWdgtParent),
    m_pxmBtnDown(":/ZS/Button/ButtonArrowDown.png"),
    m_pxmBtnUp(":/ZS/Button/ButtonArrowUp.png")
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "NameSpace: " + i_strNameSpace + ", GraphObjType: " + i_strGraphObjType +
            ", ObjName: " + i_strObjName;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "ctor",
        /* strAddInfo   */ strMthInArgs);

    // We need to fill the edit controls if the graphical object emits the drawSettingsChanged signal.
    // The flag is checked if "setGraphObj" is called.
    m_bContentUpdateOnDrawSettingsChanged = true;

    // <Widget> Headline
    //==================

    m_pWdgtHeadline = new QWidget();
    m_pLytWdgtHeadline = new QHBoxLayout();
    m_pLytWdgtHeadline->setContentsMargins(0, 0, 0, 0);
    m_pWdgtHeadline->setLayout(m_pLytWdgtHeadline);
    m_pLyt->addWidget(m_pWdgtHeadline);

    m_pBtnCollapse = new QPushButton();
    if (s_bWdgtStackingOrderVisible) {
        m_pBtnCollapse->setIcon(m_pxmBtnUp);
    }
    else {
        m_pBtnCollapse->setIcon(m_pxmBtnDown);
    }
    m_pLytWdgtHeadline->addWidget(m_pBtnCollapse);

    QObject::connect(
        m_pBtnCollapse, &QPushButton::clicked,
        this, &CWdgtGraphObjStackingOrderProperties::onBtnCollapseClicked);

    QPixmap pxmHeadline(":/ZS/Draw/DrawSettingsStackingOrder16x16.png");
    m_pLblHeadlineIcon = new QLabel();
    m_pLblHeadlineIcon->setPixmap(pxmHeadline);
    m_pLytWdgtHeadline->addWidget(m_pLblHeadlineIcon);

    m_pLblHeadline = new QLabel("Stacking Order");
    QFont fntHeadline = m_pLblHeadline->font();
    fntHeadline.setPointSize(fntHeadline.pointSize() + 2);
    m_pLblHeadline->setFont(fntHeadline);
    m_pLytWdgtHeadline->addWidget(m_pLblHeadline);

    m_pSepHeadline = new CSepLine();
    m_pLytWdgtHeadline->addWidget(m_pSepHeadline, 1);

    m_pLytWdgtHeadline->addStretch();

    // <Widget> Stacking Order
    //========================

    m_pWdgtStackingOrderSettings = new QWidget();
    m_pLytWdgtStackingOrderSettings = new QHBoxLayout();
    m_pLytWdgtStackingOrderSettings->setContentsMargins(0, 0, 0, 0);
    m_pWdgtStackingOrderSettings->setLayout(m_pLytWdgtStackingOrderSettings);
    m_pLyt->addWidget(m_pWdgtStackingOrderSettings);

    m_pLblStackingOrderValue = new QLabel("Stacking Order:");
    m_pLytWdgtStackingOrderSettings->addWidget(m_pLblStackingOrderValue);

    m_pEdtStackingOrderValue = new QSpinBox();
    m_pEdtStackingOrderValue->setMinimumWidth(40);
    m_pEdtStackingOrderValue->setMinimum(0);
    m_pEdtStackingOrderValue->setMaximum(0);
    m_pEdtStackingOrderValue->setValue(0);
    m_pLytWdgtStackingOrderSettings->addWidget(m_pEdtStackingOrderValue);
    QObject::connect(
        m_pEdtStackingOrderValue, &QSpinBox::valueChanged,
        this, &CWdgtGraphObjStackingOrderProperties::onEdtStackingOrderValueChanged);

    // Restore visibility
    //-------------------

    if (!s_bWdgtStackingOrderVisible) {
        m_pWdgtStackingOrderSettings->hide();
    }
}

//------------------------------------------------------------------------------
/*! @brief Destroys the widget and releases the cached pixmap.
*/
CWdgtGraphObjStackingOrderProperties::~CWdgtGraphObjStackingOrderProperties()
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
/*! @brief Expands or collapses the grid of text style edit controls and
           updates the collapse/expand icon accordingly.

    @param i_bExpand [in]
        true to expand, false to collapse the text style settings widget.
*/
void CWdgtGraphObjStackingOrderProperties::expand(bool i_bExpand)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bExpand);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "expand",
        /* strAddInfo   */ strMthInArgs );

    if (i_bExpand && m_pWdgtStackingOrderSettings->isHidden()) {
        m_pBtnCollapse->setIcon(m_pxmBtnUp);
        m_pWdgtStackingOrderSettings->show();
        s_bWdgtStackingOrderVisible = true;
    }
    else if (!i_bExpand && !m_pWdgtStackingOrderSettings->isHidden()) {
        m_pBtnCollapse->setIcon(m_pxmBtnDown);
        m_pWdgtStackingOrderSettings->hide();
        s_bWdgtStackingOrderVisible = false;
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn("Expanded: " + bool2Str(s_bWdgtStackingOrderVisible));
    }
}

/*==============================================================================
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns whether the cached stacking order value differs from the
           current stacking order value of the graphical object.

    @return true, if at least one of the cached settings differs from the current
            settings of the linked graphic item.
*/
bool CWdgtGraphObjStackingOrderProperties::hasChanges() const
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "hasChanges",
        /* strAddInfo   */ "" );

    bool bHasChanges = false;

    int iStackingOrder = -1;
    if (m_pGraphObj != nullptr) {
        iStackingOrder = m_pGraphObj->indexInParentBranch();
    }
    if (m_iStackingOrder != iStackingOrder) {
        bHasChanges = true;
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bHasChanges);
    }
    return bHasChanges;
}

//------------------------------------------------------------------------------
/*! @brief Applies the changed settings at the graphical object.

    The widget is used to modify only part of the settings and is very
    likely a child of a widget used to modify also other attributes.
    The parent widget is responsibly for updating all the settings at
    the graphical object.
    For this the parent widget will set the flag i_bImmediatelyApplySettings to
    false and will update the changed settings after all child widgets have
    forwarded the changes to the graphical object.

    @param [in] i_bImmediatelyApplySetting (default: true)
        Set this flag to false if further set<DrawAttribute> will follow and
        all changes have to be updated at once later on.
*/
void CWdgtGraphObjStackingOrderProperties::applySettings(bool i_bImmediatelyApplySettings)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ImmediatelyApply: " + bool2Str(i_bImmediatelyApplySettings);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "applySettings",
        /* strAddInfo   */ strMthInArgs );
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    if (!hasErrors() && hasChanges()) {
        if (m_pGraphObj != nullptr) {
            //m_pGraphObj->setStackingOrder(m_iStackingOrder, false);
            //if (i_bImmediatelyApplySettings) {
            //    m_pGraphObj->updateDrawSettings();
            //}
        }
    }

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

/*==============================================================================
protected: // overridables of base class CWdgtGraphObjPropertiesAbstract
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtGraphObjStackingOrderProperties::fillEditControls()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "fillEditControls",
        /* strAddInfo   */ "" );
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    m_iStackingOrder = -1;
    int iMaxStackingOrder = m_pDrawingScene->getGraphObjsIdxTree()->root()->count();
    if (m_pGraphObj != nullptr) {
        m_iStackingOrder = m_pGraphObj->indexInParentBranch();
        if (m_pGraphObj->parentBranch() != nullptr) {
            iMaxStackingOrder = m_pGraphObj->parentBranch()->count() - 1;
        }
    }
    m_pEdtStackingOrderValue->setMaximum(iMaxStackingOrder);

    updateEditStackingOrderValue(m_iStackingOrder);

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtGraphObjStackingOrderProperties::onBtnCollapseClicked(bool /*i_bChecked*/)
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onBtnCollapseClicked",
        /* strAddInfo   */ "" );

    if (m_pWdgtStackingOrderSettings->isHidden()) {
        expand(true);
    }
    else {
        expand(false);
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtGraphObjStackingOrderProperties::onEdtStackingOrderValueChanged(int i_iVal)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_iVal);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onEdtStackingOrderValueChanged",
        /* strAddInfo   */ strMthInArgs);

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceValues(mthTracer, EMethodDir::Enter);
    }
    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        m_iStackingOrder = i_iVal;
        emit_contentChanged();
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

/*==============================================================================
private: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtGraphObjStackingOrderProperties::updateEditStackingOrderValue(int i_iStackingOrder)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_iStackingOrder);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateEditStackingOrderValue",
        /* strAddInfo   */ strMthInArgs );

    m_pEdtStackingOrderValue->setValue(i_iStackingOrder);
}

/*==============================================================================
protected: // instance methods (method tracing)
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtGraphObjStackingOrderProperties::traceValues(
    CMethodTracer& i_mthTracer, EMethodDir i_mthDir, const QString& i_strFilter) const
//------------------------------------------------------------------------------
{
    CWdgtGraphObjPropertiesAbstract::traceValues(i_mthTracer, i_mthDir, i_strFilter);
    QString strRuntimeInfo;
    if (i_strFilter.isEmpty() || i_strFilter.contains("Common")) {
        if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
        else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
        else strRuntimeInfo = "   ";
        strRuntimeInfo += "StackingOrder: " + QString::number(m_iStackingOrder) +
            ", GraphObj.StackingOrder: " +
                QString(m_pGraphObj == nullptr ? "?" : QString::number(m_pGraphObj->indexInParentBranch()));
        i_mthTracer.trace(strRuntimeInfo);
    }
}
