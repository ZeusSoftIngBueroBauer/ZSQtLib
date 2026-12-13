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
#include "ZSSysGUI/ZSSysComboBoxIconOnly.h"
#include "ZSSysGUI/ZSSysGUIAux.h"
#include "ZSSysGUI/ZSSysSepLine.h"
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
    const QString& i_strObjName) :
//------------------------------------------------------------------------------
    CWdgtGraphObjPropertiesAbstract(
        i_pDrawingScene, i_strNameSpace, i_strGraphObjType,
        ClassName(), i_strObjName),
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
    // The flag is checked if "setTreeEntry" is called.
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
    m_pLytWdgtStackingOrderSettings = new QGridLayout();
    m_pLytWdgtStackingOrderSettings->setContentsMargins(0, 0, 0, 0);
    m_pWdgtStackingOrderSettings->setLayout(m_pLytWdgtStackingOrderSettings);
    m_pLyt->addWidget(m_pWdgtStackingOrderSettings);

    /* Grid Layout (see m_ariClmWidths initialization in ctor of base class CWdgtGraphObjPropertiesAbstract)

          |     0    |1| 2 |3|  4  |5| 6   |7| 8    | 
        --+----------+-+---+-+-----+-+-----+-+------+----
        0 |Lbl       | |Edt| |     | |     | |      |<-->
        1 |Lbl       | |Cmb| |     | |     | |      |<-->
        2 |Lbl       | |Cmb| |     | |     | |      |<-->
        3 |Lbl       | |Edt| |     | |     | |      |<-->
    */

    int iClmCount = 9;
    for (int idxClm = 0; idxClm < iClmCount; ++idxClm) {
        m_pLytWdgtStackingOrderSettings->setColumnMinimumWidth(idxClm, m_ariClmWidths[idxClm]);
    }
    m_pLytWdgtStackingOrderSettings->setColumnStretch(iClmCount, 1);

    // Row 0:
    const int iClmLblStackingOrderZValue = 0;
    const int iClmEdtStackingOrderZValue = 2;
    // Row 1:
    const int iClmLblStackingOrderPredecessor = 0;
    const int iClmCmbStackingOrderMoveToFront = 2;
    const int iClmEdtStackingOrderPredecessor = 4;
    // Row 2:
    const int iClmLblStackingOrderSuccessor = 0;
    const int iClmCmbStackingOrderMoveToBack = 2;
    const int iClmEdtStackingOrderSuccessor = 4;
    // Row 3:
    const int iClmLblIndexInParentBranch = 0;
    const int iClmEdtIndexInParentBranch = 2;

    // <Row 0> ZValue
    //----------------------------

    int iRow = 0;

    int iClm = iClmLblStackingOrderZValue;
    m_pLblIndexInParentBranch = new QLabel("ZValue:");
    m_pLytWdgtStackingOrderSettings->addWidget(m_pLblIndexInParentBranch, iRow, iClm);

    iClm = iClmEdtStackingOrderZValue;
    m_pEdtStackingOrderZValue = new QDoubleSpinBox();
    m_pEdtStackingOrderZValue->setRange(0.0, 1000.0);
    m_pEdtStackingOrderZValue->setSingleStep(0.1);
    m_pEdtStackingOrderZValue->setValue(0.0);
    m_pEdtStackingOrderZValue->setEnabled(false);
    m_pLytWdgtStackingOrderSettings->addWidget(m_pEdtStackingOrderZValue, iRow, iClm);
    QObject::connect(
        m_pEdtStackingOrderZValue, static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
        this, &CWdgtGraphObjStackingOrderProperties::onEdtStackingOrderZValueChanged);

    // <Row 1> StackingOrderPredecessor
    //---------------------------------

    iRow = 1;

    iClm = iClmLblStackingOrderPredecessor;
    m_pLblStackingOrderPredecessor = new QLabel("Predecessor:");
    m_pLytWdgtStackingOrderSettings->addWidget(m_pLblStackingOrderPredecessor, iRow, iClm);

    QIcon iconEditMoveToBack;
    QPixmap pxmEditMoveToBack(":/ZS/Draw/EditMoveToBack16x16.png");
    iconEditMoveToBack.addPixmap(pxmEditMoveToBack);

    QIcon iconEditMoveToBottom;
    QPixmap pxmEditMoveToBottom(":/ZS/Draw/EditMoveToBottom16x16.png");
    iconEditMoveToBottom.addPixmap(pxmEditMoveToBottom);

    iClm = iClmCmbStackingOrderMoveToBack;
    m_pCmbStackingOrderMoveToBack = new ZS::System::GUI::CComboBoxIconOnly();
    m_pCmbStackingOrderMoveToBack->addItem(iconEditMoveToBack, "Move one level back");
    m_pCmbStackingOrderMoveToBack->addItem(iconEditMoveToBottom, "Move to background");
    m_pCmbStackingOrderMoveToBack->setStatusTip(tr("Move the selected item(s) to back"));
    m_pCmbStackingOrderMoveToBack->setEnabled(true);
    m_pCmbStackingOrderMoveToBack->setMaximumWidth(64);
    m_pLytWdgtStackingOrderSettings->addWidget(m_pCmbStackingOrderMoveToBack, iRow, iClm);

    QObject::connect(
        m_pCmbStackingOrderMoveToBack, &QComboBox::activated,
        this, &CWdgtGraphObjStackingOrderProperties::onCmbStackingOrderMoveToBackActivated);

    iClm = iClmEdtStackingOrderPredecessor;
    m_pEdtStackingOrderPredecessor = new QLabel();
    m_pLytWdgtStackingOrderSettings->addWidget(m_pEdtStackingOrderPredecessor, iRow, iClm);

    // <Row 2> StackingOrderSuccessor
    //---------------------------------

    iRow = 2;

    iClm = iClmLblStackingOrderSuccessor;
    m_pLblStackingOrderSuccessor = new QLabel("Successor:");
    m_pLytWdgtStackingOrderSettings->addWidget(m_pLblStackingOrderSuccessor, iRow, iClm);

    QIcon iconEditMoveToFront;
    QPixmap pxmEditMoveToFront(":/ZS/Draw/EditMoveToFront16x16.png");
    iconEditMoveToFront.addPixmap(pxmEditMoveToFront);

    QIcon iconEditMoveToTop;
    QPixmap pxmEditMoveToTop(":/ZS/Draw/EditMoveToTop16x16.png");
    iconEditMoveToTop.addPixmap(pxmEditMoveToTop);

    iClm = iClmCmbStackingOrderMoveToFront;
    m_pCmbStackingOrderMoveToFront = new ZS::System::GUI::CComboBoxIconOnly();
    m_pCmbStackingOrderMoveToFront->addItem(iconEditMoveToFront, "Move one level forward");
    m_pCmbStackingOrderMoveToFront->addItem(iconEditMoveToTop, "Move to forefront");
    m_pCmbStackingOrderMoveToFront->setStatusTip(tr("Move the selected item(s) to front"));
    m_pCmbStackingOrderMoveToFront->setEnabled(true);
    m_pCmbStackingOrderMoveToFront->setMaximumWidth(64);
    m_pLytWdgtStackingOrderSettings->addWidget(m_pCmbStackingOrderMoveToFront, iRow, iClm);

    QObject::connect(
        m_pCmbStackingOrderMoveToFront, &QComboBox::activated,
        this, &CWdgtGraphObjStackingOrderProperties::onCmbStackingOrderMoveToFrontActivated);

    iClm = iClmEdtStackingOrderSuccessor;
    m_pEdtStackingOrderSuccessor = new QLabel();
    m_pLytWdgtStackingOrderSettings->addWidget(m_pEdtStackingOrderSuccessor, iRow, iClm);

    // <Row 3> IndexInParentBranch
    //----------------------------

    iRow = 3;

    iClm = iClmLblIndexInParentBranch;
    m_pLblIndexInParentBranch = new QLabel("Index in Parent Branch:");
    m_pLytWdgtStackingOrderSettings->addWidget(m_pLblIndexInParentBranch, iRow, iClm);

    iClm = iClmEdtIndexInParentBranch;
    m_pEdtIndexInParentBranch = new QLabel();
    m_pLytWdgtStackingOrderSettings->addWidget(m_pEdtIndexInParentBranch, iRow, iClm);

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

    CGraphObj* pGraphObj = nullptr;
    if ((m_pTreeEntry != nullptr) && !m_pTreeEntry->isRoot()) {
        pGraphObj = dynamic_cast<CGraphObj*>(m_pTreeEntry);
    }

    double iIndexInParentBranch = m_idxInParentBranch;
    if (pGraphObj != nullptr) {
        iIndexInParentBranch = pGraphObj->indexInParentBranch();
    }
    if (m_idxInParentBranch != iIndexInParentBranch) {
        bHasChanges = true;
    }

    double fStackingOrderZValue = m_fStackingOrderZValue;
    if (pGraphObj != nullptr) {
        fStackingOrderZValue = pGraphObj->getStackingOrderZValue();
    }
    if (m_fStackingOrderZValue != fStackingOrderZValue) {
        bHasChanges = true;
    }

    QString strPredecessor = m_strGraphObjPredecessor;
    if ((pGraphObj != nullptr) && (pGraphObj->getStackingOrderPredecessor() != nullptr)) {
        strPredecessor = pGraphObj->getStackingOrderPredecessor()->path();
    }
    if (m_strGraphObjPredecessor != strPredecessor) {
        bHasChanges = true;
    }

    QString strSuccessor = m_strGraphObjSuccessor;
    if ((pGraphObj != nullptr) && (pGraphObj->getStackingOrderSuccessor() != nullptr)) {
        strSuccessor = pGraphObj->getStackingOrderSuccessor()->path();
    }
    if (m_strGraphObjSuccessor != strSuccessor) {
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
        CGraphObj* pGraphObj = nullptr;
        if ((m_pTreeEntry != nullptr) && !m_pTreeEntry->isRoot()) {
            pGraphObj = dynamic_cast<CGraphObj*>(m_pTreeEntry);
        }
        if (pGraphObj != nullptr) {
            //pGraphObj->setStackingOrderZValue(m_fStackingOrderZValue);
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

    CGraphObj* pGraphObj = nullptr;
    if ((m_pTreeEntry != nullptr) && !m_pTreeEntry->isRoot()) {
        pGraphObj = dynamic_cast<CGraphObj*>(m_pTreeEntry);
    }

    int idxInParentBranch = m_idxInParentBranch;
    if (pGraphObj != nullptr) {
        idxInParentBranch = pGraphObj->indexInParentBranch();
    }
    if (idxInParentBranch != m_idxInParentBranch) {
        m_idxInParentBranch = idxInParentBranch;
        updateEditIndexInParentBranch(m_idxInParentBranch);
        if (m_idxInParentBranch > 0) {
            m_pCmbStackingOrderMoveToBack->setEnabled(true);
        }
        else {
            m_pCmbStackingOrderMoveToBack->setEnabled(false);
        }
        bool bEdtEnabled = false;
        if (pGraphObj->parentBranch() != nullptr) {
            if (m_idxInParentBranch < (pGraphObj->parentBranch()->count() - 1)) {
                bEdtEnabled = true;
            }
        }
        m_pCmbStackingOrderMoveToFront->setEnabled(bEdtEnabled);
    }

    double fStackingOrderZValue = m_fStackingOrderZValue;
    if (pGraphObj != nullptr) {
        fStackingOrderZValue = pGraphObj->getStackingOrderZValue();
    }
    if (fStackingOrderZValue != m_fStackingOrderZValue) {
        m_fStackingOrderZValue = fStackingOrderZValue;
        updateEditStackingOrderZValue(m_fStackingOrderZValue);
    }

    QString strGraphObjPredecessor = m_strGraphObjPredecessor;
    if ((pGraphObj != nullptr) && (pGraphObj->getStackingOrderPredecessor() != nullptr)) {
        strGraphObjPredecessor = pGraphObj->getStackingOrderPredecessor()->path();
    }
    if (strGraphObjPredecessor != m_strGraphObjPredecessor) {
        m_strGraphObjPredecessor = strGraphObjPredecessor;
        updateEditStackingOrderPredecessor(m_strGraphObjPredecessor);
    }

    QString strGraphObjSuccessor = m_strGraphObjSuccessor;
    if ((pGraphObj != nullptr) && (pGraphObj->getStackingOrderSuccessor() != nullptr)) {
        strGraphObjSuccessor = pGraphObj->getStackingOrderSuccessor()->path();
    }
    if (strGraphObjSuccessor != m_strGraphObjSuccessor) {
        m_strGraphObjSuccessor = strGraphObjSuccessor;
        updateEditStackingOrderSuccessor(m_strGraphObjSuccessor);
    }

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
void CWdgtGraphObjStackingOrderProperties::onEdtStackingOrderZValueChanged(double i_fZValue)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_fZValue);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onEdtStackingOrderZValueChanged",
        /* strAddInfo   */ strMthInArgs);

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceValues(mthTracer, EMethodDir::Enter);
    }
    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        m_fStackingOrderZValue = i_fZValue;
        emit_contentChanged();
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal) && mthTracer.isRuntimeInfoActive(ELogDetailLevel::Debug)) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot called if an item of the combo box "Edit - Move - ToBack" has been selected.

    @param [in] i_idx
        Index of the selected item.
*/
void CWdgtGraphObjStackingOrderProperties::onCmbStackingOrderMoveToBackActivated(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Idx: " + QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbStackingOrderMoveToBackActivated",
        /* strAddInfo   */ strMthInArgs);

    bool bMoveOneStepDown = (i_idx == 0);
    m_pCmbStackingOrderMoveToBack->setCurrentIndex(0);

    CGraphObj* pGraphObj = nullptr;
    if ((m_pTreeEntry != nullptr) && !m_pTreeEntry->isRoot()) {
        pGraphObj = dynamic_cast<CGraphObj*>(m_pTreeEntry);
    }
    if ((pGraphObj != nullptr) && (pGraphObj->parentBranch() != nullptr)) {
        if (m_idxInParentBranch > 0) {
            if (bMoveOneStepDown) {
                int idxPredecessor = m_idxInParentBranch - 1;
                m_pDrawingScene->getGraphObjsIdxTree()->move(
                    pGraphObj, pGraphObj->parentBranch(), idxPredecessor);
                // The selected node is changed. But we want to keep editing the node
                // for which we changed the stacking order. Otherwise changes to draw
                // settings or the geometry would get lost or force the user to accept
                // changing the selected node.
                // This should be fixed by keeping the selected node in the index tree.
                // Currently, on moving nodes, the tree entries are first removed and
                // afterwards inserted at the new position
                // "begin/end removeRows" and "begin/end insertRows" should be changed to "begin/end moveRows".
                //QTimer::singleShot(0, this, SLOT(selectModelIndex(m_modelIdx)));
            }
            else {
                m_pDrawingScene->getGraphObjsIdxTree()->move(
                    pGraphObj, pGraphObj->parentBranch(), 0);
            }
        }
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot called if an item of the combo box "Edit - Move - ToFront" has been selected.

    @param [in] i_idx
        Index of the selected item.
*/
void CWdgtGraphObjStackingOrderProperties::onCmbStackingOrderMoveToFrontActivated(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Idx: " + QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbStackingOrderMoveToFrontActivated",
        /* strAddInfo   */ strMthInArgs);

    bool bMoveOneStepUp = (i_idx == 0);
    m_pCmbStackingOrderMoveToFront->setCurrentIndex(0);

    CGraphObj* pGraphObj = nullptr;
    if ((m_pTreeEntry != nullptr) && !m_pTreeEntry->isRoot()) {
        pGraphObj = dynamic_cast<CGraphObj*>(m_pTreeEntry);
    }
    if ((pGraphObj != nullptr) && (pGraphObj->parentBranch() != nullptr)) {
        if (m_idxInParentBranch < (pGraphObj->parentBranch()->count() - 1)) {
            if (bMoveOneStepUp) {
                int idxSuccessor = m_idxInParentBranch + 1;
                m_pDrawingScene->getGraphObjsIdxTree()->move(
                    pGraphObj, pGraphObj->parentBranch(), idxSuccessor);
                // The selected node is changed. But we want to keep editing the node
                // for which we changed the stacking order. Otherwise changes to draw
                // settings or the geometry would get lost or force the user to accept
                // changing the selected node.
                // This should be fixed by keeping the selected node in the index tree.
                // Currently, on moving nodes, the tree entries are first removed and
                // afterwards inserted at the new position
                // "begin/end removeRows" and "begin/end insertRows" should be changed to "begin/end moveRows".
                //QTimer::singleShot(0, this, SLOT(selectModelIndex(m_modelIdx)));
            }
            else {
                m_pDrawingScene->getGraphObjsIdxTree()->move(
                    pGraphObj, pGraphObj->parentBranch(), pGraphObj->parentBranch()->count() - 1);
            }
        }
    }
}

/*==============================================================================
private: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtGraphObjStackingOrderProperties::updateEditStackingOrderZValue(double i_fZValue)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_fZValue);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateEditStackingOrderZValue",
        /* strAddInfo   */ strMthInArgs );

    m_pEdtStackingOrderZValue->setValue(i_fZValue);
}

//------------------------------------------------------------------------------
void CWdgtGraphObjStackingOrderProperties::updateEditStackingOrderPredecessor(const QString& i_strPath)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_strPath;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateEditStackingOrderPredecessor",
        /* strAddInfo   */ strMthInArgs );

    m_pEdtStackingOrderPredecessor->setText(i_strPath);
}

//------------------------------------------------------------------------------
void CWdgtGraphObjStackingOrderProperties::updateEditStackingOrderSuccessor(const QString& i_strPath)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_strPath;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateEditStackingOrderSuccessor",
        /* strAddInfo   */ strMthInArgs );

    m_pEdtStackingOrderSuccessor->setText(i_strPath);
}

//------------------------------------------------------------------------------
void CWdgtGraphObjStackingOrderProperties::updateEditIndexInParentBranch(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateEditIndexInParentBranch",
        /* strAddInfo   */ strMthInArgs );

    m_pEdtIndexInParentBranch->setText(QString::number(i_idx));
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
        strRuntimeInfo += "Cached {IndexInParentBranch: " + QString::number(m_idxInParentBranch) + 
            ", ZValue: " + QString::number(m_fStackingOrderZValue) +
            ", Predecessor: " + m_strGraphObjPredecessor +
            ", Sucessor: " + m_strGraphObjSuccessor + "}";
        i_mthTracer.trace(strRuntimeInfo);
        if (i_mthDir == EMethodDir::Enter) strRuntimeInfo = "-+ ";
        else if (i_mthDir == EMethodDir::Leave) strRuntimeInfo = "+- ";
        else strRuntimeInfo = "   ";
        CGraphObj* pGraphObj = nullptr;
        if ((m_pTreeEntry != nullptr) && !m_pTreeEntry->isRoot()) {
            pGraphObj = dynamic_cast<CGraphObj*>(m_pTreeEntry);
        }
        if (pGraphObj == nullptr) {
            strRuntimeInfo += "GraphObj {null}";
        }
        else {
            QString strPredecessor = pGraphObj->getStackingOrderPredecessor() == nullptr ?
                "null" : pGraphObj->getStackingOrderPredecessor()->path();
            QString strSucccessor = pGraphObj->getStackingOrderSuccessor() == nullptr ?
                "null" : pGraphObj->getStackingOrderSuccessor()->path();
            strRuntimeInfo += "GraphObj {IndexInParentBranch: " + QString::number(pGraphObj->indexInParentBranch()) + 
                ", ZValue: " + QString::number(pGraphObj->getStackingOrderZValue()) +
                ", Predecessor: " + strPredecessor +
                ", Sucessor: " + strSucccessor + "}";
        }
        i_mthTracer.trace(strRuntimeInfo);
    }
}
