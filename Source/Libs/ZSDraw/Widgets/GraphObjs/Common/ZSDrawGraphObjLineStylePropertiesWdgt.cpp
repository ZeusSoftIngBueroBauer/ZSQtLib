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

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjLineStylePropertiesWdgt.h"
#include "ZSDraw/Common/ZSDrawAux.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObj.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSSysGUI/ZSSysGUIDllMain.h"
#include "ZSSysGUI/ZSSysSepLine.h"
#include "ZSSysGUI/ZSSysGUIAux.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysMath.h"
#include "ZSSys/ZSSysRefCountGuard.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtGui/qevent.h>
#include <QtGui/qpainter.h>
#include <QtGui/qstandarditemmodel.h>
#include <QtWidgets/qcolordialog.h>
#include <QtWidgets/qcombobox.h>
#include <QtWidgets/qlabel.h>
#include <QtWidgets/qlayout.h>
#include <QtWidgets/qlineedit.h>
#include <QtWidgets/qpushbutton.h>
#include <QtWidgets/qspinbox.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;
using namespace ZS::Draw;


/*******************************************************************************
class CWdgtGraphObjLineStyleProperties : public CWdgtGraphObjPropertiesAbstract
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Constructs the widget used to view and modify the line style draw
           settings either of the drawing scene itself or of a selected
           graphical object.

    @param [in] i_pDrawingScene
        Drawing scene the widget belongs to.
    @param [in] i_strNameSpace
        Namespace of the graphical object class (or the drawing scene if
        i_strGraphObjType is empty).
    @param [in] i_strGraphObjType
        Type of the graphical object the widget is used for (or empty if the
        widget is used to modify the draw settings of the drawing scene itself).
    @param [in] i_strObjName
        Name of the graphical object instance (or the drawing scene if
        i_strGraphObjType is empty).
    @param [in] i_pWdgtParent
        Parent widget.
*/
CWdgtGraphObjLineStyleProperties::CWdgtGraphObjLineStyleProperties(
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
    if (s_bWdgtLineStyleVisible) {
        m_pBtnCollapse->setIcon(m_pxmBtnUp);
    }
    else {
        m_pBtnCollapse->setIcon(m_pxmBtnDown);
    }
    m_pLytWdgtHeadline->addWidget(m_pBtnCollapse);

    QObject::connect(
        m_pBtnCollapse, &QPushButton::clicked,
        this, &CWdgtGraphObjLineStyleProperties::onBtnCollapseClicked);

    QPixmap pxmHeadline(":/ZS/Draw/DrawSettingsLineStyle16x16.png");
    m_pLblHeadlineIcon = new QLabel();
    m_pLblHeadlineIcon->setPixmap(pxmHeadline);
    m_pLytWdgtHeadline->addWidget(m_pLblHeadlineIcon);

    m_pLblHeadline = new QLabel("Line Style");
    QFont fntHeadline = m_pLblHeadline->font();
    fntHeadline.setPointSize(fntHeadline.pointSize() + 2);
    m_pLblHeadline->setFont(fntHeadline);
    m_pLytWdgtHeadline->addWidget(m_pLblHeadline);

    m_pSepHeadline = new CSepLine();
    m_pLytWdgtHeadline->addWidget(m_pSepHeadline, 1);

    m_pLytWdgtHeadline->addStretch();

    // <Widget> Style
    //===============

    QSize iconSize;

    m_pWdgtLineStyleSettings = new QWidget();
    m_pLytWdgtLineStyleSettings = new QGridLayout();
    m_pLytWdgtLineStyleSettings->setContentsMargins(0, 0, 0, 0);
    m_pWdgtLineStyleSettings->setLayout(m_pLytWdgtLineStyleSettings);
    m_pLyt->addWidget(m_pWdgtLineStyleSettings);

    /* Grid Layout
         |     0    |1| 2 |3|  4  |5| 6   |7| 8    | 
       --+----------+-+---+-+-----+-+-----+-+------+----
       0 |Line:     | |   | |Style| |Width| |Color |<-->
       1 |End Points| |P1:| |Style| |Width| |Length|<-->
       2 |          | |P2:| |Style| |Width| |Length|<-->
    */
    int iClmCount = 9;
    for (int idxClm = 0; idxClm < iClmCount; ++idxClm) {
        m_pLytWdgtLineStyleSettings->setColumnMinimumWidth(idxClm, m_ariClmWidths[idxClm]);
    }
    m_pLytWdgtLineStyleSettings->setColumnStretch(iClmCount, 1);

    // Row 0:
    const int iClmLblLineStyle = 0;
    const int iClmCmbLineStyle = 4;
    const int iClmEdtLineWidth = 6;
    const int iClmBtnLineColor = 8;
    // Row 1:
    const int iClmLblEndPoints = 0;
    const int iClmLblEndPoint = 2;
    const int iClmCmbEndPointStyle = 4;
    const int iClmCmbEndPointWidth = 6;
    const int iClmCmbEndPointLength = 8;
    // Row 2:
    //const int iClmLblEndPoints = 0;
    //const int iClmLblEndPoint = 2;
    //const int iClmCmbEndPointStyle = 4;
    //const int iClmCmbEndPointWidth = 6;
    //const int iClmCmbEndPointLength = 8;

    // <Row 0> Line Style
    //-------------------

    int iRow = 0;

    int iClm = iClmLblLineStyle;
    m_pLblLineStyle = new QLabel("Line Style:");
    m_pLytWdgtLineStyleSettings->addWidget(m_pLblLineStyle, iRow, iClm);

    QLabel* pLblDummy = new QLabel();
    //pLblDummy->setMinimumWidth(m_ariClmWidths[2]);
    m_pLytWdgtLineStyleSettings->addWidget(pLblDummy, iRow, 2, Qt::AlignRight);

    iClm = iClmCmbLineStyle;
    m_pModelLineStyles = new QStandardItemModel();
    iconSize = fillLineStylesModel();
    m_pCmbLineStyle = new QComboBox();
    m_pCmbLineStyle->setModel(m_pModelLineStyles);
    m_pCmbLineStyle->setIconSize(iconSize);
    m_pLytWdgtLineStyleSettings->addWidget(m_pCmbLineStyle, iRow, iClm);
    QObject::connect(
        m_pCmbLineStyle, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
        this, &CWdgtGraphObjLineStyleProperties::onCmbLineStyleCurrentIndexChanged);

    iClm = iClmEdtLineWidth;
    m_pEdtLineWidth = new QSpinBox();
    m_pEdtLineWidth->setMinimum(1);
    m_pEdtLineWidth->setMaximum(9999);
    m_pEdtLineWidth->setSuffix(" px");
    m_pLytWdgtLineStyleSettings->addWidget(m_pEdtLineWidth, iRow, iClm);
    QObject::connect(
        m_pEdtLineWidth, static_cast<void (QSpinBox::*)(int)>(&QSpinBox::valueChanged),
        this, &CWdgtGraphObjLineStyleProperties::onEdtLineWidthValueChanged);

    iClm = iClmBtnLineColor;
    m_pBtnLineColor = new QPushButton();
    m_pPxmBtnLineColor = new QPixmap(":/ZS/Draw/GraphObjLine16x16.png");
    m_pBtnLineColor->setIcon(*m_pPxmBtnLineColor);
    m_pLytWdgtLineStyleSettings->addWidget(m_pBtnLineColor, iRow, iClm);
    QObject::connect(
        m_pBtnLineColor, &QPushButton::clicked,
        this, &CWdgtGraphObjLineStyleProperties::onBtnPenColorClicked);

    // <Row 1> P1 End Styles
    //----------------------

    iRow = 1;

    iClm = iClmLblEndPoints;
    m_pLblLineEndStyles = new QLabel("End Points");
    //m_pLblLineEndStyles->setFixedWidth(m_ariClmWidths[0]);
    m_pLytWdgtLineStyleSettings->addWidget(m_pLblLineEndStyles, iRow, iClm);

    iClm = iClmLblEndPoint;
    m_pLblP1LineEndStyles = new QLabel("P1:");
    //m_pLblP1LineEndStyles->setFixedWidth(m_ariClmWidths[2]);
    m_pLytWdgtLineStyleSettings->addWidget(m_pLblP1LineEndStyles, iRow, 2, Qt::AlignRight);

    iClm = iClmCmbEndPointStyle;
    m_pModelP1LineEndStyles = new QStandardItemModel();
    iconSize = fillLineEndStylesModel(ELinePoint::Start);
    m_pCmbP1LineEndStyle = new QComboBox();
    m_pCmbP1LineEndStyle->setModel(m_pModelP1LineEndStyles);
    m_pCmbP1LineEndStyle->setIconSize(iconSize);
    m_pLytWdgtLineStyleSettings->addWidget(m_pCmbP1LineEndStyle, iRow, iClm);
    QObject::connect(
        m_pCmbP1LineEndStyle, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
        this, &CWdgtGraphObjLineStyleProperties::onCmbP1LineEndStyleCurrentIndexChanged);

    iClm = iClmCmbEndPointWidth;
    m_pModelP1ArrowHeadWidth = new QStandardItemModel();
    fillArrowHeadWidthModel(ELinePoint::Start);
    m_pCmbP1ArrowHeadWidth = new QComboBox();
    m_pCmbP1ArrowHeadWidth->setModel(m_pModelP1ArrowHeadWidth);
    m_pLytWdgtLineStyleSettings->addWidget(m_pCmbP1ArrowHeadWidth, iRow, iClm);
    QObject::connect(
        m_pCmbP1ArrowHeadWidth, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
        this, &CWdgtGraphObjLineStyleProperties::onCmbP1ArrowHeadWidthClicked);

    iClm = iClmCmbEndPointLength;
    m_pModelP1ArrowHeadLength = new QStandardItemModel();
    fillArrowHeadLengthModel(ELinePoint::Start);
    m_pCmbP1ArrowHeadLength = new QComboBox();
    m_pCmbP1ArrowHeadLength->setModel(m_pModelP1ArrowHeadLength);
    m_pLytWdgtLineStyleSettings->addWidget(m_pCmbP1ArrowHeadLength, iRow, iClm);
    QObject::connect(
        m_pCmbP1ArrowHeadLength, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
        this, &CWdgtGraphObjLineStyleProperties::onCmbP1ArrowHeadLengthClicked);

    // <Row 2> P2 End Styles
    //----------------------

    iRow = 2;

    iClm = iClmLblEndPoint;
    m_pLblP2LineEndStyles = new QLabel("P2:");
    //m_pLblP2LineEndStyles->setFixedWidth(m_ariClmWidths[2]);
    m_pLytWdgtLineStyleSettings->addWidget(m_pLblP2LineEndStyles, iRow, iClm, Qt::AlignRight);

    iClm = iClmCmbEndPointStyle;
    m_pModelP2LineEndStyles = new QStandardItemModel();
    iconSize = fillLineEndStylesModel(ELinePoint::End);
    m_pCmbP2LineEndStyle = new QComboBox();
    m_pCmbP2LineEndStyle->setModel(m_pModelP2LineEndStyles);
    m_pCmbP2LineEndStyle->setIconSize(iconSize);
    m_pLytWdgtLineStyleSettings->addWidget(m_pCmbP2LineEndStyle, iRow, iClm);
    QObject::connect(
        m_pCmbP2LineEndStyle, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
        this, &CWdgtGraphObjLineStyleProperties::onCmbP2LineEndStyleCurrentIndexChanged);

    iClm = iClmCmbEndPointWidth;
    m_pModelP2ArrowHeadWidth = new QStandardItemModel();
    fillArrowHeadWidthModel(ELinePoint::End);
    m_pCmbP2ArrowHeadWidth = new QComboBox();
    m_pCmbP2ArrowHeadWidth->setModel(m_pModelP2ArrowHeadWidth);
    m_pLytWdgtLineStyleSettings->addWidget(m_pCmbP2ArrowHeadWidth, iRow, iClm);
    QObject::connect(
        m_pCmbP2ArrowHeadWidth, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
        this, &CWdgtGraphObjLineStyleProperties::onCmbP2ArrowHeadWidthClicked);

    iClm = iClmCmbEndPointLength;
    m_pModelP2ArrowHeadLength = new QStandardItemModel();
    fillArrowHeadLengthModel(ELinePoint::End);
    m_pCmbP2ArrowHeadLength = new QComboBox();
    m_pCmbP2ArrowHeadLength->setModel(m_pModelP2ArrowHeadLength);
    m_pLytWdgtLineStyleSettings->addWidget(m_pCmbP2ArrowHeadLength, iRow, iClm);
    QObject::connect(
        m_pCmbP2ArrowHeadLength, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
        this, &CWdgtGraphObjLineStyleProperties::onCmbP2ArrowHeadLengthClicked);

    // Restore visibility
    //-------------------

    if (!s_bWdgtLineStyleVisible) {
        m_pWdgtLineStyleSettings->hide();
    }

} // ctor

//------------------------------------------------------------------------------
/*! @brief Destructs the widget and releases the dynamically allocated item
           models and pixmaps.
*/
CWdgtGraphObjLineStyleProperties::~CWdgtGraphObjLineStyleProperties()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "dtor",
        /* strAddInfo   */ "" );

    try {
        delete m_pModelLineStyles;
    }
    catch(...) {
    }
    try {
        delete m_pPxmBtnLineColor;
    }
    catch(...) {
    }
    try {
        delete m_pModelP1LineEndStyles;
    }
    catch(...) {
    }
    try {
        delete m_pModelP1ArrowHeadWidth;
    }
    catch(...) {
    }
    try {
        delete m_pModelP1ArrowHeadLength;
    }
    catch(...) {
    }
    try {
        delete m_pModelP2LineEndStyles;
    }
    catch(...) {
    }
    try {
        delete m_pModelP2ArrowHeadWidth;
    }
    catch(...) {
    }
    try {
        delete m_pModelP2ArrowHeadLength;
    }
    catch(...) {
    }
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Expands or collapses the line style settings widget.

    @param [in] i_bExpand
        true to show the line style settings widget, false to hide it.
*/
void CWdgtGraphObjLineStyleProperties::expand(bool i_bExpand)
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

    if (i_bExpand && m_pWdgtLineStyleSettings->isHidden()) {
        m_pBtnCollapse->setIcon(m_pxmBtnUp);
        m_pWdgtLineStyleSettings->show();
        s_bWdgtLineStyleVisible = true;
    }
    else if (!i_bExpand && !m_pWdgtLineStyleSettings->isHidden()) {
        m_pBtnCollapse->setIcon(m_pxmBtnDown);
        m_pWdgtLineStyleSettings->hide();
        s_bWdgtLineStyleVisible = false;
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn("Expanded: " + bool2Str(s_bWdgtLineStyleVisible));
    }
}

/*==============================================================================
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns whether the edit controls contain changes compared to the
           current draw settings of the drawing scene or the graphical object.

    @return true if at least one of the used draw attributes has been changed
            in the edit controls, false otherwise.
*/
bool CWdgtGraphObjLineStyleProperties::hasChanges() const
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

    CDrawSettings drawSettings;
    if (pGraphObj == nullptr) {
        drawSettings = m_pDrawingScene->drawSettings();
    }
    else {
        drawSettings = pGraphObj->drawSettings();
    }

    if (drawSettings.isAttributeUsed(EDrawAttributePenColor) && m_penColor != drawSettings.penColor()) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributePenWidth) && m_iPenWidth != drawSettings.penWidth()) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineStyle) && m_lineStyle != drawSettings.lineStyle()) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineRecordType) && m_lineRecordType != drawSettings.lineRecordType()) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineExtent) && m_iLineExtent != drawSettings.lineExtent()) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineP1EndStyle) && m_lineEndStyleP1 != drawSettings.lineEndStyle(ELinePoint::Start)) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadBaseLineType) && m_arrowHeadBaseLineTypeP1 != drawSettings.arrowHeadBaseLineType(ELinePoint::Start)) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadFillStyle) && m_arrowHeadFillStyleP1 != drawSettings.arrowHeadFillStyle(ELinePoint::Start)) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadWidth) && m_arrowHeadWidthP1 != drawSettings.arrowHeadWidth(ELinePoint::Start)) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadLength) && m_arrowHeadLengthP1 != drawSettings.arrowHeadLength(ELinePoint::Start)) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineP2EndStyle) && m_lineEndStyleP2 != drawSettings.lineEndStyle(ELinePoint::End)) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadBaseLineType) && m_arrowHeadBaseLineTypeP2 != drawSettings.arrowHeadBaseLineType(ELinePoint::End)) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadFillStyle) && m_arrowHeadFillStyleP2 != drawSettings.arrowHeadFillStyle(ELinePoint::End)) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadWidth) && m_arrowHeadWidthP2 != drawSettings.arrowHeadWidth(ELinePoint::End)) {
        bHasChanges = true;
    }
    else if (drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadLength) && m_arrowHeadLengthP2 != drawSettings.arrowHeadLength(ELinePoint::End)) {
        bHasChanges = true;
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bHasChanges);
    }
    return bHasChanges;
}

//------------------------------------------------------------------------------
/*! @brief Applies the changed settings at either the graphics scene or the
           graphical object.

    The widget is used to modify only part of the draw settings and is very
    likely a child of a widget used to modify also other draw setting attributes.
    The parent widget is responsibly for updating all the draw settings at
    the drawing scene or the graphical object. For this the parent widget
    will set the flag i_bImmediatelyApplySettings to false and will update the
    changed settings after all child widgets have forwarded the changes to
    either the graphics scene or the graphical object.

    @param [in] i_bImmediatelyApplySetting (default: true)
        Set this flag to false if further set<DrawAttribute> will follow and
        all changes have to be updated at once later on.
*/
void CWdgtGraphObjLineStyleProperties::applySettings(bool i_bImmediatelyApplySettings)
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

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    if (!hasErrors() && hasChanges()) {
        CGraphObj* pGraphObj = nullptr;
        if ((m_pTreeEntry != nullptr) && !m_pTreeEntry->isRoot()) {
            pGraphObj = dynamic_cast<CGraphObj*>(m_pTreeEntry);
        }
        CRefCountGuard refCountGuard(&m_iContentChangedSignalBlockedCounter);
        if (pGraphObj == nullptr) {
            m_pDrawingScene->setPenColor(m_penColor, false);
            m_pDrawingScene->setPenWidth(m_iPenWidth, false);
            m_pDrawingScene->setLineStyle(m_lineStyle, false);
            m_pDrawingScene->setLineRecordType(m_lineRecordType, false);
            m_pDrawingScene->setLineExtent(m_iLineExtent, false);
            m_pDrawingScene->setLineEndStyle(ELinePoint::Start, m_lineEndStyleP1, false);
            m_pDrawingScene->setArrowHeadBaseLineType(ELinePoint::Start, m_arrowHeadBaseLineTypeP1, false);
            m_pDrawingScene->setArrowHeadFillStyle(ELinePoint::Start, m_arrowHeadFillStyleP1, false);
            m_pDrawingScene->setArrowHeadWidth(ELinePoint::Start, m_arrowHeadWidthP1, false);
            m_pDrawingScene->setArrowHeadLength(ELinePoint::Start, m_arrowHeadLengthP1, false);
            m_pDrawingScene->setLineEndStyle(ELinePoint::End, m_lineEndStyleP2, false);
            m_pDrawingScene->setArrowHeadBaseLineType(ELinePoint::End, m_arrowHeadBaseLineTypeP2, false);
            m_pDrawingScene->setArrowHeadFillStyle(ELinePoint::End, m_arrowHeadFillStyleP2, false);
            m_pDrawingScene->setArrowHeadWidth(ELinePoint::End, m_arrowHeadWidthP2, false);
            m_pDrawingScene->setArrowHeadLength(ELinePoint::End, m_arrowHeadLengthP2, false);
            if (i_bImmediatelyApplySettings) {
                m_pDrawingScene->updateDrawSettings();
            }
        }
        else {
            CDrawSettings drawSettings = pGraphObj->drawSettings();
            if (drawSettings.isAttributeUsed(EDrawAttributePenColor)) {
                pGraphObj->setPenColor(m_penColor, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributePenWidth)) {
                pGraphObj->setPenWidth(m_iPenWidth, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineStyle)) {
                pGraphObj->setLineStyle(m_lineStyle, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineRecordType)) {
                pGraphObj->setLineRecordType(m_lineRecordType, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineExtent)) {
                pGraphObj->setLineExtent(m_iLineExtent, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineP1EndStyle)) {
                pGraphObj->setLineEndStyle(ELinePoint::Start, m_lineEndStyleP1, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadBaseLineType)) {
                pGraphObj->setArrowHeadBaseLineType(ELinePoint::Start, m_arrowHeadBaseLineTypeP1, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadFillStyle)) {
                pGraphObj->setArrowHeadFillStyle(ELinePoint::Start, m_arrowHeadFillStyleP1, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadWidth)) {
                pGraphObj->setArrowHeadWidth(ELinePoint::Start, m_arrowHeadWidthP1, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadLength)) {
                pGraphObj->setArrowHeadLength(ELinePoint::Start, m_arrowHeadLengthP1, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineP2EndStyle)) {
                pGraphObj->setLineEndStyle(ELinePoint::End, m_lineEndStyleP2, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadBaseLineType)) {
                pGraphObj->setArrowHeadBaseLineType(ELinePoint::End, m_arrowHeadBaseLineTypeP2, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadFillStyle)) {
                pGraphObj->setArrowHeadFillStyle(ELinePoint::End, m_arrowHeadFillStyleP2, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadWidth)) {
                pGraphObj->setArrowHeadWidth(ELinePoint::End, m_arrowHeadWidthP2, false);
            }
            if (drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadLength)) {
                pGraphObj->setArrowHeadLength(ELinePoint::End, m_arrowHeadLengthP2, false);
            }
            if (i_bImmediatelyApplySettings) {
                pGraphObj->updateDrawSettings();
            }
        }
    }

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

/*==============================================================================
protected: // overridables of base class CWdgtGraphObjPropertiesAbstract
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Fills the edit controls (combo boxes, spin box, color button) with
           the current draw settings of the drawing scene or the graphical
           object and shows or hides the edit controls depending on whether
           the corresponding draw attribute is used.
*/
void CWdgtGraphObjLineStyleProperties::fillEditControls()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "fillEditControls",
        /* strAddInfo   */ "" );
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    CGraphObj* pGraphObj = nullptr;
    if ((m_pTreeEntry != nullptr) && !m_pTreeEntry->isRoot()) {
        pGraphObj = dynamic_cast<CGraphObj*>(m_pTreeEntry);
    }

    CDrawSettings drawSettings;
    if (pGraphObj == nullptr) {
        drawSettings = m_pDrawingScene->drawSettings();
    }
    else {
        drawSettings = pGraphObj->drawSettings();
    }

    m_penColor = drawSettings.penColor();
    m_iPenWidth = drawSettings.penWidth();
    m_lineStyle = drawSettings.lineStyle();
    m_lineRecordType = drawSettings.lineRecordType();
    m_iLineExtent = drawSettings.lineExtent();
    m_lineEndStyleP1 = drawSettings.lineEndStyle(ELinePoint::Start);
    m_arrowHeadBaseLineTypeP1 = drawSettings.arrowHeadBaseLineType(ELinePoint::Start);
    m_arrowHeadFillStyleP1 = drawSettings.arrowHeadFillStyle(ELinePoint::Start);
    m_arrowHeadWidthP1 = drawSettings.arrowHeadWidth(ELinePoint::Start);
    m_arrowHeadLengthP1 = drawSettings.arrowHeadLength(ELinePoint::Start);
    m_lineEndStyleP2 = drawSettings.lineEndStyle(ELinePoint::End);
    m_arrowHeadBaseLineTypeP2 = drawSettings.arrowHeadBaseLineType(ELinePoint::End);
    m_arrowHeadFillStyleP2 = drawSettings.arrowHeadFillStyle(ELinePoint::End);
    m_arrowHeadWidthP2 = drawSettings.arrowHeadWidth(ELinePoint::End);
    m_arrowHeadLengthP2 = drawSettings.arrowHeadLength(ELinePoint::End);

    bool bLineStyleUsed = false;
    if (drawSettings.isAttributeUsed(EDrawAttributePenColor)) {
        m_pBtnLineColor->show();
        bLineStyleUsed = true;
    }
    else {
        m_pBtnLineColor->hide();
    }
    if (drawSettings.isAttributeUsed(EDrawAttributePenWidth)) {
        m_pEdtLineWidth->show();
        bLineStyleUsed = true;
    }
    else {
        m_pEdtLineWidth->hide();
    }
    if (drawSettings.isAttributeUsed(EDrawAttributeLineStyle)) {
        m_pCmbLineStyle->show();
        bLineStyleUsed = true;
    }
    else {
        m_pCmbLineStyle->hide();
    }
    if (drawSettings.isAttributeUsed(EDrawAttributeLineRecordType)) {
    }
    else {
    }
    if (drawSettings.isAttributeUsed(EDrawAttributeLineExtent)) {
    }
    else {
    }
    if (bLineStyleUsed) {
        m_pLblLineStyle->show();
    }
    else {
        m_pLblLineStyle->hide();
    }


    bool bEndPointsStyleUsed = false;
    bool bP1EndPointStyleUsed = false;
    if (drawSettings.isAttributeUsed(EDrawAttributeLineP1EndStyle)
     || drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadBaseLineType)
     || drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadFillStyle))
    {
        m_pCmbP1LineEndStyle->show();
        bEndPointsStyleUsed = true;
        bP1EndPointStyleUsed = true;
    }
    else {
        m_pCmbP1LineEndStyle->hide();
    }
    if (drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadWidth)) {
        m_pCmbP1ArrowHeadWidth->show();
        bEndPointsStyleUsed = true;
        bP1EndPointStyleUsed = true;
    }
    else {
        m_pCmbP1ArrowHeadWidth->hide();
    }
    if (drawSettings.isAttributeUsed(EDrawAttributeLineP1ArrowHeadLength)) {
        m_pCmbP1ArrowHeadLength->show();
        bEndPointsStyleUsed = true;
        bP1EndPointStyleUsed = true;
    }
    else {
        m_pCmbP1ArrowHeadLength->hide();
    }

    bool bP2EndPointStyleUsed = false;
    if (drawSettings.isAttributeUsed(EDrawAttributeLineP2EndStyle)
     || drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadBaseLineType)
     || drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadFillStyle))
    {
        m_pCmbP2LineEndStyle->show();
        bEndPointsStyleUsed = true;
        bP2EndPointStyleUsed = true;
    }
    else {
        m_pCmbP2LineEndStyle->hide();
    }
    if (drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadWidth)) {
        m_pCmbP2ArrowHeadWidth->show();
        bEndPointsStyleUsed = true;
        bP2EndPointStyleUsed = true;
    }
    else {
        m_pCmbP2ArrowHeadWidth->hide();
    }
    if (drawSettings.isAttributeUsed(EDrawAttributeLineP2ArrowHeadLength)) {
        m_pCmbP2ArrowHeadLength->show();
        bEndPointsStyleUsed = true;
        bP2EndPointStyleUsed = true;
    }
    else {
        m_pCmbP2ArrowHeadLength->hide();
    }

    if (bP1EndPointStyleUsed) {
        m_pLblP1LineEndStyles->show();
    }
    else {
        m_pLblP1LineEndStyles->hide();
    }
    if (bP2EndPointStyleUsed) {
        m_pLblP2LineEndStyles->show();
    }
    else {
        m_pLblP2LineEndStyles->hide();
    }
    if (bEndPointsStyleUsed) {
        m_pLblLineEndStyles->show();
    }
    else {
        m_pLblLineEndStyles->hide();
    }

    if (bLineStyleUsed) {
        updateCmbLineStyle(m_lineStyle);
        m_pEdtLineWidth->setValue(m_iPenWidth);
        updateBtnPenColor(m_penColor);
    }

    if (bP1EndPointStyleUsed) {
        ELinePoint linePoint = ELinePoint::Start;
        updateCmbLineEndStyle(linePoint, m_lineEndStyleP1, m_arrowHeadFillStyleP1, m_arrowHeadBaseLineTypeP1);
        updateCmbArrowHeadWidth(linePoint, m_arrowHeadWidthP1);
        updateCmbArrowHeadLength(linePoint, m_arrowHeadLengthP1);
    }
    if (bP2EndPointStyleUsed) {
        ELinePoint linePoint = ELinePoint::End;
        updateCmbLineEndStyle(linePoint, m_lineEndStyleP2, m_arrowHeadFillStyleP2, m_arrowHeadBaseLineTypeP2);
        updateCmbArrowHeadWidth(linePoint, m_arrowHeadWidthP2);
        updateCmbArrowHeadLength(linePoint, m_arrowHeadLengthP2);
    }

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

/*==============================================================================
protected slots: // overridables of base class CWdgtGraphObjPropertiesAbstract
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the draw settings of the drawing scene have been
           changed externally (e.g. by another properties widget).

    Refills the edit controls with the changed draw settings unless the
    "contentChanged" signal is currently blocked (e.g. while applying settings
    from this widget itself).

    @param [in] i_drawSettings
        The changed draw settings of the drawing scene.
*/
void CWdgtGraphObjLineStyleProperties::onDrawingSceneDrawSettingsChanged(const CDrawSettings& i_drawSettings)
//------------------------------------------------------------------------------
{
    if( m_iContentChangedSignalBlockedCounter > 0 ) {
        return;
    }

    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_drawSettings.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onDrawingSceneDrawSettingsChanged",
        /* strAddInfo   */ strMthInArgs );

    // When applying the changes from the edit controls by invoking "acceptChanges"
    // the ContentChangedSignalBlockedCounter is incremented to avoid that
    // "onDrawingSceneDrawSettingsChanged" overwrites settings in edit controls which
    // haven't been applied yet.
    if (m_iContentChangedSignalBlockedCounter == 0)
    {
        {   CRefCountGuard refCountGuard(&m_iContentChangedSignalBlockedCounter);

            // Here the derived class should apply the properties from the graphical
            // object to the edit controls.
            fillEditControls();
        }

        // If the "contentChanged" signal is no longer blocked and the content of
        // properties widget has been changed ...
        if (m_iContentChangedSignalBlockedCounter == 0 && m_bContentChanged) {
            // .. emit the contentChanged signal and update the enabled state
            // of the Apply and Reset buttons.
            emit_contentChanged();
            m_bContentChanged = false;
        }
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the collapse/expand button has been clicked.

    Toggles the visibility of the line style settings widget.

    @param [in] i_bChecked
        Not used.
*/
void CWdgtGraphObjLineStyleProperties::onBtnCollapseClicked(bool /*i_bChecked*/)
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onBtnCollapseClicked",
        /* strAddInfo   */ "" );

    if (m_pWdgtLineStyleSettings->isHidden()) {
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
/*! @brief Slot invoked if the current index of the line style combo box has
           changed.

    @param [in] i_idx
        Index of the newly selected item in the line style combo box.
*/
void CWdgtGraphObjLineStyleProperties::onCmbLineStyleCurrentIndexChanged(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbLineStyleCurrentIndexChanged",
        /* strAddInfo   */ strMthInArgs );
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        QVariant varData = m_pCmbLineStyle->itemData(i_idx, Qt::UserRole);
        m_lineStyle = static_cast<ELineStyle>(varData.toInt());
        emit_contentChanged();
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the value of the line width spin box has changed.

    @param [in] i_iVal
        New pen width value (in pixels).
*/
void CWdgtGraphObjLineStyleProperties::onEdtLineWidthValueChanged(int i_iVal)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_iVal);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onEdtLineWidthValueChanged",
        /* strAddInfo   */ strMthInArgs );

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }
    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        m_iPenWidth = i_iVal;
        emit_contentChanged();
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the pen color button has been clicked.

    Opens a color dialog to let the user select the pen color and updates
    the pen color button icon and the internal pen color member accordingly.

    @param [in] i_bChecked
        Not used.
*/
void CWdgtGraphObjLineStyleProperties::onBtnPenColorClicked(bool /*i_bChecked*/)
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onBtnPenColorClicked",
        /* strAddInfo   */ "" );

    QColor clr = QColorDialog::getColor(
        /* clrInitial  */ m_penColor,
        /* pWdgtParent */ m_pBtnLineColor,
        /* strTitle    */ "Colors",
        /* options     */ QColorDialog::ShowAlphaChannel );

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }
    if (clr.isValid()) {
        if (m_penColor != clr) {
            updateBtnPenColor(clr);
            if (m_iContentChangedSignalBlockedCounter > 0) {
                m_bContentChanged = true;
                m_penColor = clr;
            }
            else {
                m_penColor = clr;
                emit_contentChanged();
            }
        }
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the current index of the P1 line end style combo
           box has changed.

    @param [in] i_idx
        Index of the newly selected item in the P1 line end style combo box.
*/
void CWdgtGraphObjLineStyleProperties::onCmbP1LineEndStyleCurrentIndexChanged(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbP1LineEndStyleCurrentIndexChanged",
        /* strAddInfo   */ strMthInArgs );

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }
    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        m_lineEndStyleP1 = static_cast<ELineEndStyle>(m_pCmbP1LineEndStyle->itemData(
            i_idx, static_cast<int>(EItemDataRoleModelLineEndStyle::LineEndStyle)).toInt());
        m_arrowHeadFillStyleP1 = static_cast<EArrowHeadFillStyle>(m_pCmbP1LineEndStyle->itemData(
            i_idx, static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadFillStyle)).toInt());
        m_arrowHeadBaseLineTypeP1 = static_cast<EArrowHeadBaseLineType>(m_pCmbP1LineEndStyle->itemData(
            i_idx, static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadBaseLineType)).toInt());
        emit_contentChanged();
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the current index of the P1 arrow head width combo
           box has changed.

    @param [in] i_idx
        Index of the newly selected item in the P1 arrow head width combo box.
*/
void CWdgtGraphObjLineStyleProperties::onCmbP1ArrowHeadWidthClicked(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbP1ArrowHeadWidthClicked",
        /* strAddInfo   */ strMthInArgs );

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }
    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        m_arrowHeadWidthP1 =
            m_pCmbP1ArrowHeadWidth->itemData(i_idx, Qt::DisplayRole).toString();
        emit_contentChanged();
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the current index of the P1 arrow head length combo
           box has changed.

    @param [in] i_idx
        Index of the newly selected item in the P1 arrow head length combo box.
*/
void CWdgtGraphObjLineStyleProperties::onCmbP1ArrowHeadLengthClicked(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbP1ArrowHeadLengthClicked",
        /* strAddInfo   */ strMthInArgs );

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }
    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        m_arrowHeadLengthP1 =
            m_pCmbP1ArrowHeadLength->itemData(i_idx, Qt::DisplayRole).toString();
        emit_contentChanged();
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the current index of the P2 line end style combo
           box has changed.

    @param [in] i_idx
        Index of the newly selected item in the P2 line end style combo box.
*/
void CWdgtGraphObjLineStyleProperties::onCmbP2LineEndStyleCurrentIndexChanged(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbP2LineEndStyleCurrentIndexChanged",
        /* strAddInfo   */ strMthInArgs );

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }
    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        m_lineEndStyleP2 = static_cast<ELineEndStyle>(m_pCmbP2LineEndStyle->itemData(
            i_idx, static_cast<int>(EItemDataRoleModelLineEndStyle::LineEndStyle)).toInt());
        m_arrowHeadFillStyleP2 = static_cast<EArrowHeadFillStyle>(m_pCmbP2LineEndStyle->itemData(
            i_idx, static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadFillStyle)).toInt());
        m_arrowHeadBaseLineTypeP2 = static_cast<EArrowHeadBaseLineType>(m_pCmbP2LineEndStyle->itemData(
            i_idx, static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadBaseLineType)).toInt());
        emit_contentChanged();
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the current index of the P2 arrow head width combo
           box has changed.

    @param [in] i_idx
        Index of the newly selected item in the P2 arrow head width combo box.
*/
void CWdgtGraphObjLineStyleProperties::onCmbP2ArrowHeadWidthClicked(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbP2ArrowHeadWidthClicked",
        /* strAddInfo   */ strMthInArgs );

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }
    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        m_arrowHeadWidthP2 =
            m_pCmbP2ArrowHeadWidth->itemData(i_idx, Qt::DisplayRole).toString();
        emit_contentChanged();
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked if the current index of the P2 arrow head length combo
           box has changed.

    @param [in] i_idx
        Index of the newly selected item in the P2 arrow head length combo box.
*/
void CWdgtGraphObjLineStyleProperties::onCmbP2ArrowHeadLengthClicked(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbP2ArrowHeadLengthClicked",
        /* strAddInfo   */ strMthInArgs );

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }
    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        m_arrowHeadLengthP2 =
            m_pCmbP2ArrowHeadLength->itemData(i_idx, Qt::DisplayRole).toString();
        emit_contentChanged();
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

/*==============================================================================
private: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Fills the line styles model with all available line styles
           (except NoLine), each entry decorated with a small preview icon
           showing the corresponding Qt pen style.

    @return Size of the preview icons used in the model (and in turn the icon
            size to be set at the combo box).
*/
QSize CWdgtGraphObjLineStyleProperties::fillLineStylesModel()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "fillLineStylesModel",
        /* strAddInfo   */ "" );

    QSize iconSize(48, 16);
    QPixmap pxmLineStyle(iconSize);
    QPainter painter;
    QPen pen;

    for (CEnumLineStyle lineStyle = 0; lineStyle < CEnumLineStyle::count(); ++lineStyle) {
        if (lineStyle != ELineStyle::NoLine) {
            pxmLineStyle.fill(Qt::white);
            painter.begin(&pxmLineStyle);
            pen.setStyle(lineStyle2QtPenStyle(lineStyle.enumerator()));
            pen.setColor(Qt::black);
            pen.setWidth(1);
            painter.setPen(pen);
            painter.drawLine(4, pxmLineStyle.height()/2, pxmLineStyle.width()-4, pxmLineStyle.height()/2);
            painter.end();
            QStandardItem* pLineStyleItem = new QStandardItem();
            pLineStyleItem->setData(pxmLineStyle, Qt::DecorationRole);
            pLineStyleItem->setData(lineStyle.enumeratorAsInt(), Qt::UserRole);
            m_pModelLineStyles->appendRow(pLineStyleItem);
        }
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(qSize2Str(iconSize));
    }
    return iconSize;
}

//------------------------------------------------------------------------------
/*! @brief Fills the line end styles model for the given line point (start or
           end) with all available combinations of line end style, arrow head
           fill style and arrow head base line type, each entry decorated with
           a preview icon illustrating the corresponding line end.

    @param [in] i_linePoint
        Line point (Start or End) the model is created for.

    @return Size of the preview icons used in the model (and in turn the icon
            size to be set at the combo box).
*/
QSize CWdgtGraphObjLineStyleProperties::fillLineEndStylesModel(const CEnumLinePoint& i_linePoint)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_linePoint.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "fillLineEndStylesModel",
        /* strAddInfo   */ strMthInArgs );

    QStandardItemModel* pModel = nullptr;
    if (i_linePoint == ELinePoint::Start) {
        pModel = m_pModelP1LineEndStyles;
    }
    else {
        pModel = m_pModelP2LineEndStyles;
    }

    QPixmap pxmLineEnd(48, 16);
    QRect   rctPxm = pxmLineEnd.rect();
    QLine   line;
    QPoint  ptArrowHead1;
    QPoint  ptArrowHead2;
    QPoint  ptArrowHead3;
    QPoint  ptArrowHead4;

    if (i_linePoint == ELinePoint::Start) {
        line = QLine(5, rctPxm.center().y(), rctPxm.right() - 4, rctPxm.center().y());
        ptArrowHead1 = QPoint(line.p1().x() + 7, line.p1().y() + 6);
        ptArrowHead2 = QPoint(line.p1().x() - 2, line.p1().y());
        ptArrowHead3 = QPoint(line.p1().x() + 7, line.p1().y() - 6);
        ptArrowHead4 = QPoint(line.p1().x() + 3, line.p1().y());
    }
    else {
        line = QLine(4, rctPxm.center().y(), rctPxm.right() - 5, rctPxm.center().y());
        ptArrowHead1 = QPoint(line.p2().x() - 7, line.p2().y() + 6);
        ptArrowHead2 = QPoint(line.p2().x() + 2, line.p2().y());
        ptArrowHead3 = QPoint(line.p2().x() - 7, line.p2().y() - 6);
        ptArrowHead4 = QPoint(line.p2().x() - 3, line.p2().y());
    }

    QPoint arPts[4] = {ptArrowHead1, ptArrowHead2, ptArrowHead3, ptArrowHead4};

    QPainter painter;
    QPen pen;
    QBrush brsh;

    // ELineEndStyle::Normal
    //======================

    CEnumLineEndStyle lineEndStyle = ELineEndStyle::Normal;
    CEnumArrowHeadFillStyle arrowHeadFillStyle = EArrowHeadFillStyle::NoFill;
    CEnumArrowHeadBaseLineType arrowHeadBaseLineType = EArrowHeadBaseLineType::NoLine;
    QString strItemId = lineEndStyle.toString()
        + ", " + arrowHeadFillStyle.toString()
        + ", " + arrowHeadBaseLineType.toString();

    int idxRow = 0;

    pxmLineEnd.fill(Qt::white);
    painter.begin(&pxmLineEnd);
    pen.setColor(Qt::black);
    pen.setWidth(3);
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    painter.drawLine(line);
    painter.end();

    QStandardItem* pLineEndItem = new QStandardItem();
    pLineEndItem->setData(pxmLineEnd, Qt::DecorationRole);
    pLineEndItem->setData(strItemId, static_cast<int>(EItemDataRoleModelLineEndStyle::Id));
    pLineEndItem->setData(lineEndStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::LineEndStyle));
    pLineEndItem->setData(arrowHeadFillStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadFillStyle));
    pLineEndItem->setData(arrowHeadBaseLineType.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadBaseLineType));
    pModel->setItem(idxRow, pLineEndItem);
    pLineEndItem = nullptr;

    // ELineEndStyle::ArrowHead
    //=========================

    lineEndStyle = ELineEndStyle::ArrowHead;

    // EArrowHeadFillStyle::NoFill && EArrowHeadBaseLineType::NoLine
    //--------------------------------------------------------------

    arrowHeadFillStyle = EArrowHeadFillStyle::NoFill;
    arrowHeadBaseLineType = EArrowHeadBaseLineType::NoLine;
    strItemId = lineEndStyle.toString()
        + ", " + arrowHeadFillStyle.toString()
        + ", " + arrowHeadBaseLineType.toString();

    ++idxRow;

    pxmLineEnd.fill(Qt::white);
    painter.begin(&pxmLineEnd);
    pen.setColor(Qt::black);
    pen.setWidth(3);
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    painter.drawLine(line);
    pen.setColor(Qt::black);
    pen.setWidth(3);
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawPolyline(arPts, 3);
    painter.end();

    pLineEndItem = new QStandardItem();
    pLineEndItem->setData(pxmLineEnd, Qt::DecorationRole);
    pLineEndItem->setData(strItemId, static_cast<int>(EItemDataRoleModelLineEndStyle::Id));
    pLineEndItem->setData(lineEndStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::LineEndStyle));
    pLineEndItem->setData(arrowHeadFillStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadFillStyle));
    pLineEndItem->setData(arrowHeadBaseLineType.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadBaseLineType));
    pModel->setItem(idxRow, pLineEndItem);
    pLineEndItem = nullptr;

    // EArrowHeadFillStyle::NoFill && EArrowHeadBaseLineType::Normal
    //--------------------------------------------------------------

    if (i_linePoint == ELinePoint::Start) {
        line.setP1(QPoint(ptArrowHead1.x(), rctPxm.center().y()));
    }
    else {
        line.setP2(QPoint(ptArrowHead1.x(), rctPxm.center().y()));
    }

    arrowHeadFillStyle = EArrowHeadFillStyle::NoFill;
    arrowHeadBaseLineType = EArrowHeadBaseLineType::Normal;
    strItemId = lineEndStyle.toString()
        + ", " + arrowHeadFillStyle.toString()
        + ", " + arrowHeadBaseLineType.toString();

    ++idxRow;

    pxmLineEnd.fill(Qt::white);
    painter.begin(&pxmLineEnd);
    pen.setColor(Qt::black);
    pen.setWidth(3);
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    painter.drawLine(line);
    pen.setColor(Qt::black);
    pen.setWidth(1);
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawPolygon(arPts, 3);
    painter.end();

    pLineEndItem = new QStandardItem();
    pLineEndItem->setData(pxmLineEnd, Qt::DecorationRole);
    pLineEndItem->setData(strItemId, static_cast<int>(EItemDataRoleModelLineEndStyle::Id));
    pLineEndItem->setData(lineEndStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::LineEndStyle));
    pLineEndItem->setData(arrowHeadFillStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadFillStyle));
    pLineEndItem->setData(arrowHeadBaseLineType.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadBaseLineType));
    pModel->setItem(idxRow, pLineEndItem);
    pLineEndItem = nullptr;

    // EArrowHeadFillStyle::SolidPattern && EArrowHeadBaseLineType::Normal
    //--------------------------------------------------------------------

    arrowHeadFillStyle = EArrowHeadFillStyle::SolidPattern;
    arrowHeadBaseLineType = EArrowHeadBaseLineType::Normal;
    strItemId = lineEndStyle.toString()
        + ", " + arrowHeadFillStyle.toString()
        + ", " + arrowHeadBaseLineType.toString();

    ++idxRow;

    pxmLineEnd.fill(Qt::white);
    painter.begin(&pxmLineEnd);
    pen.setColor(Qt::black);
    pen.setWidth(3);
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    painter.drawLine(line);
    pen.setColor(Qt::black);
    pen.setWidth(1);
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    brsh.setColor(Qt::black);
    brsh.setStyle(Qt::SolidPattern);
    painter.setBrush(brsh);
    painter.drawPolygon(arPts, 3);
    painter.end();

    pLineEndItem = new QStandardItem();
    pLineEndItem->setData(pxmLineEnd, Qt::DecorationRole);
    pLineEndItem->setData(strItemId, static_cast<int>(EItemDataRoleModelLineEndStyle::Id));
    pLineEndItem->setData(lineEndStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::LineEndStyle));
    pLineEndItem->setData(arrowHeadFillStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadFillStyle));
    pLineEndItem->setData(arrowHeadBaseLineType.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadBaseLineType));
    pModel->setItem(idxRow, pLineEndItem);
    pLineEndItem = nullptr;

    // EArrowHeadFillStyle::NoFill && EArrowHeadBaseLineType::Indented
    //----------------------------------------------------------------

    arrowHeadFillStyle = EArrowHeadFillStyle::NoFill;
    arrowHeadBaseLineType = EArrowHeadBaseLineType::Indented;
    strItemId = lineEndStyle.toString()
        + ", " + arrowHeadFillStyle.toString()
        + ", " + arrowHeadBaseLineType.toString();

    ++idxRow;

    pxmLineEnd.fill(Qt::white);
    painter.begin(&pxmLineEnd);
    pen.setColor(Qt::black);
    pen.setWidth(3);
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    painter.drawLine(line);
    pen.setColor(Qt::black);
    pen.setWidth(1);
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawPolygon(arPts,4);
    painter.end();

    pLineEndItem = new QStandardItem();
    pLineEndItem->setData(pxmLineEnd, Qt::DecorationRole);
    pLineEndItem->setData(strItemId, static_cast<int>(EItemDataRoleModelLineEndStyle::Id));
    pLineEndItem->setData(lineEndStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::LineEndStyle));
    pLineEndItem->setData(arrowHeadFillStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadFillStyle));
    pLineEndItem->setData(arrowHeadBaseLineType.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadBaseLineType));
    pModel->setItem(idxRow, pLineEndItem);
    pLineEndItem = nullptr;

    // EArrowHeadFillStyle::SolidPattern && EArrowHeadBaseLineType::Indented
    //----------------------------------------------------------------------

    arrowHeadFillStyle = EArrowHeadFillStyle::SolidPattern;
    arrowHeadBaseLineType = EArrowHeadBaseLineType::Indented;
    strItemId = lineEndStyle.toString()
        + ", " + arrowHeadFillStyle.toString()
        + ", " + arrowHeadBaseLineType.toString();

    ++idxRow;

    pxmLineEnd.fill(Qt::white);
    painter.begin(&pxmLineEnd);
    pen.setColor(Qt::black);
    pen.setWidth(3);
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    painter.drawLine(line);
    pen.setColor(Qt::black);
    pen.setWidth(1);
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    brsh.setColor(Qt::black);
    brsh.setStyle(Qt::SolidPattern);
    painter.setBrush(brsh);
    painter.drawPolygon(arPts,4);
    painter.end();

    pLineEndItem = new QStandardItem();
    pLineEndItem->setData(pxmLineEnd, Qt::DecorationRole);
    pLineEndItem->setData(strItemId, static_cast<int>(EItemDataRoleModelLineEndStyle::Id));
    pLineEndItem->setData(lineEndStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::LineEndStyle));
    pLineEndItem->setData(arrowHeadFillStyle.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadFillStyle));
    pLineEndItem->setData(arrowHeadBaseLineType.enumeratorAsInt(), static_cast<int>(EItemDataRoleModelLineEndStyle::ArrowHeadBaseLineType));
    pModel->setItem(idxRow, pLineEndItem);
    pLineEndItem = nullptr;

    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(qSize2Str(pxmLineEnd.size()));
    }
    return pxmLineEnd.size();
}

//------------------------------------------------------------------------------
/*! @brief Fills the arrow head width model for the given line point (start or
           end) with all available arrow head width enum values.

    @param [in] i_linePoint
        Line point (Start or End) the model is created for.
*/
void CWdgtGraphObjLineStyleProperties::fillArrowHeadWidthModel(const CEnumLinePoint& i_linePoint)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_linePoint.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "fillArrowHeadWidthModel",
        /* strAddInfo   */ strMthInArgs );

    QStandardItemModel* pModel = nullptr;
    if (i_linePoint == ELinePoint::Start) {
        pModel = m_pModelP1ArrowHeadWidth;
    }
    else {
        pModel = m_pModelP2ArrowHeadWidth;
    }

    for (CEnumArrowHeadWidth arrowHeadWidth = 0; arrowHeadWidth < CEnumArrowHeadWidth::count(); arrowHeadWidth++) {
        QStandardItem* pLineEndItem = new QStandardItem();
        pLineEndItem->setData(arrowHeadWidth.toString(), Qt::DisplayRole);
        pModel->setItem(arrowHeadWidth.enumeratorAsInt(), pLineEndItem);
        pLineEndItem = nullptr;
    }
}

//------------------------------------------------------------------------------
/*! @brief Fills the arrow head length model for the given line point (start
           or end) with all available arrow head length enum values.

    @param [in] i_linePoint
        Line point (Start or End) the model is created for.
*/
void CWdgtGraphObjLineStyleProperties::fillArrowHeadLengthModel(const CEnumLinePoint& i_linePoint)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_linePoint.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "fillArrowHeadLengthModel",
        /* strAddInfo   */ strMthInArgs );

    QStandardItemModel* pModel = nullptr;
    if (i_linePoint == ELinePoint::Start) {
        pModel = m_pModelP1ArrowHeadLength;
    }
    else {
        pModel = m_pModelP2ArrowHeadLength;
    }

    for (CEnumArrowHeadLength arrowHeadLength = 0; arrowHeadLength < CEnumArrowHeadLength::count(); arrowHeadLength++) {
        QStandardItem* pLineEndItem = new QStandardItem();
        pLineEndItem->setData(arrowHeadLength.toString(), Qt::DisplayRole);
        pModel->setItem(arrowHeadLength.enumeratorAsInt(), pLineEndItem);
        pLineEndItem = nullptr;
    }
}

/*==============================================================================
private: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Updates the line style combo box to show the given line style as
           the currently selected item.

    @param [in] i_lineStyle
        Line style to be selected in the combo box.
*/
void CWdgtGraphObjLineStyleProperties::updateCmbLineStyle(const CEnumLineStyle& i_lineStyle)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_lineStyle.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateCmbLineStyle",
        /* strAddInfo   */ strMthInArgs );

    int idx = m_pCmbLineStyle->findData(i_lineStyle.enumeratorAsInt(), Qt::UserRole);
    if (idx >= 0) {
        m_pCmbLineStyle->setCurrentIndex(idx);
    }
}

//------------------------------------------------------------------------------
/*! @brief Updates the pen color button icon to visualize the given color by
           repainting a diagonal line and a small color checker pattern onto
           the button's pixmap.

    @param [in] i_clr
        Pen color to be visualized by the button.
*/
void CWdgtGraphObjLineStyleProperties::updateBtnPenColor(const QColor& i_clr)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = qColor2Str(i_clr);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateBtnPenColor",
        /* strAddInfo   */ strMthInArgs );

    QSize sizePxm = m_pPxmBtnLineColor->size();
    QPainter painter(m_pPxmBtnLineColor);
    QPen pen(i_clr, 2);
    painter.setPen(pen);
    painter.setRenderHints(QPainter::Antialiasing, true);
    painter.drawLine(3, 3, sizePxm.width()-4, sizePxm.height()-4);
    painter.setPen(Qt::red);
    painter.drawRect(sizePxm.width()/2 + 1, 1, 2, 2);
    painter.setPen(Qt::green);
    painter.drawRect(sizePxm.width()/2 + 3, 1, 2, 2);
    painter.setPen(Qt::yellow);
    painter.drawRect(sizePxm.width()/2 + 1, 3, 2, 2);
    painter.setPen(Qt::blue);
    painter.drawRect(sizePxm.width()/2 + 3, 3, 2, 2);
    m_pBtnLineColor->setIcon(*m_pPxmBtnLineColor);
}

//------------------------------------------------------------------------------
/*! @brief Updates the line end style combo box of the given line point to
           show the item matching the given line end style, arrow head fill
           style and arrow head base line type as the currently selected item.

    @param [in] i_linePoint
        Line point (Start or End) whose combo box is to be updated.
    @param [in] i_lineEndStyle
        Line end style to be selected.
    @param [in] i_arrowHeadFillStyle
        Arrow head fill style to be selected.
    @param [in] i_arrowHeadBaseLineType
        Arrow head base line type to be selected.
*/
void CWdgtGraphObjLineStyleProperties::updateCmbLineEndStyle(
    const CEnumLinePoint& i_linePoint,
    const CEnumLineEndStyle& i_lineEndStyle,
    const CEnumArrowHeadFillStyle& i_arrowHeadFillStyle,
    const CEnumArrowHeadBaseLineType& i_arrowHeadBaseLineType)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_linePoint.toString()
            + ", " + i_lineEndStyle.toString()
            + ", " + i_arrowHeadFillStyle.toString()
            + ", " + i_arrowHeadBaseLineType.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateCmbLineEndStyle",
        /* strAddInfo   */ strMthInArgs );

    QComboBox* pCmb = nullptr;
    if (i_linePoint == ELinePoint::Start) {
        pCmb = m_pCmbP1LineEndStyle;
    }
    else {
        pCmb = m_pCmbP2LineEndStyle;
    }
    QString strItemId = i_lineEndStyle.toString()
        + ", " + i_arrowHeadFillStyle.toString()
        + ", " + i_arrowHeadBaseLineType.toString();
    int idx = pCmb->findData(strItemId, static_cast<int>(EItemDataRoleModelLineEndStyle::Id));
    if (idx >= 0) {
        pCmb->setCurrentIndex(idx);
    }
}

//------------------------------------------------------------------------------
/*! @brief Updates the arrow head width combo box of the given line point to
           show the item matching the given arrow head width as the currently
           selected item.

    @param [in] i_linePoint
        Line point (Start or End) whose combo box is to be updated.
    @param [in] i_lineEndWidth
        Arrow head width to be selected.
*/
void CWdgtGraphObjLineStyleProperties::updateCmbArrowHeadWidth(
    const CEnumLinePoint& i_linePoint,
    const CEnumArrowHeadWidth& i_lineEndWidth)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_linePoint.toString() + ", " + i_lineEndWidth.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateCmbArrowHeadWidth",
        /* strAddInfo   */ strMthInArgs );

    QComboBox* pCmb = nullptr;
    if (i_linePoint == ELinePoint::Start) {
        pCmb = m_pCmbP1ArrowHeadWidth;
    }
    else {
        pCmb = m_pCmbP2ArrowHeadWidth;
    }
    int idx = pCmb->findData(i_lineEndWidth.toString(), Qt::DisplayRole);
    if (idx >= 0) {
        pCmb->setCurrentIndex(idx);
    }
}

//------------------------------------------------------------------------------
/*! @brief Updates the arrow head length combo box of the given line point to
           show the item matching the given arrow head length as the currently
           selected item.

    @param [in] i_linePoint
        Line point (Start or End) whose combo box is to be updated.
    @param [in] i_lineEndLength
        Arrow head length to be selected.
*/
void CWdgtGraphObjLineStyleProperties::updateCmbArrowHeadLength(
    const CEnumLinePoint& i_linePoint,
    const CEnumArrowHeadLength& i_lineEndLength)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_linePoint.toString() + ", " + i_lineEndLength.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateCmbArrowHeadLength",
        /* strAddInfo   */ strMthInArgs );

    QComboBox* pCmb = nullptr;
    if (i_linePoint == ELinePoint::Start) {
        pCmb = m_pCmbP1ArrowHeadLength;
    }
    else {
        pCmb = m_pCmbP2ArrowHeadLength;
    }
    int idx = pCmb->findData(i_lineEndLength.toString(), Qt::DisplayRole);
    if (idx >= 0) {
        pCmb->setCurrentIndex(idx);
    }
}

/*==============================================================================
protected: // instance methods (method tracing)
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Traces the current member values and edit control contents of the
           widget for diagnostic purposes.

    @param [in] mthTracer
        Method tracer instance used to output the traced information.
    @param [in] i_methodDir
        Indicates whether the values are traced upon entering or leaving the
        calling method.
*/
void CWdgtGraphObjLineStyleProperties::traceValues(
    CMethodTracer& i_mthTracer, EMethodDir i_methodDir, const QString& i_strFilter) const
//------------------------------------------------------------------------------
{
    CEnumLineStyle lineStyle = m_pCmbLineStyle->itemData(m_pCmbLineStyle->currentIndex(), Qt::UserRole).toInt();
    QString strLineEndStyleP1 = m_pCmbP1LineEndStyle->itemData(m_pCmbP1LineEndStyle->currentIndex(), static_cast<int>(EItemDataRoleModelLineEndStyle::Id)).toString();
    QString strLineEndStyleP2 = m_pCmbP2LineEndStyle->itemData(m_pCmbP2LineEndStyle->currentIndex(), static_cast<int>(EItemDataRoleModelLineEndStyle::Id)).toString();
    QString strMthLog = QString(i_methodDir == EMethodDir::Enter ? "-+ " : "+- ")
        + "ContentChanged {" + bool2Str(m_bContentChanged)
        + ", SignalBlockCounter: " + QString::number(m_iContentChangedSignalBlockedCounter) + "}";
    i_mthTracer.trace(strMthLog);
    strMthLog = QString(i_methodDir == EMethodDir::Enter ? "-+ " : "+- ")
        + "DrawSettings {"
        + "Pen {"
            + "Color: " + m_penColor.name()
            + ", Width: " + QString::number(m_iPenWidth)
        + "}, Line {"
            + "Style: " + m_lineStyle.toString()
            + ", RecordType: " + m_lineRecordType.toString()
            + ", Extent: " + QString::number(m_iLineExtent)
        + "}, P1 {"
            + "EndStyle: " + m_lineEndStyleP1.toString()
            + ", ArrowHead {"
                + "BaseLine: " + m_arrowHeadBaseLineTypeP1.toString()
                + ", FillStyle: " + m_arrowHeadFillStyleP1.toString()
                + ", Width: " + m_arrowHeadWidthP1.toString()
                + ", Length: " + m_arrowHeadLengthP1.toString()
            + "}"
         + "}, P2 {"
            + "EndStyle: " + m_lineEndStyleP2.toString()
            + ", ArrowHead {" +
                + "BaseLine: " + m_arrowHeadBaseLineTypeP2.toString()
                + ", FillStyle: " + m_arrowHeadFillStyleP2.toString()
                + ", Width: " + m_arrowHeadWidthP2.toString()
                + ", Length: " + m_arrowHeadLengthP2.toString()
            + "}"
        + "}";
    i_mthTracer.trace(strMthLog);
    strMthLog = QString(i_methodDir == EMethodDir::Enter ? "-+ " : "+- ")
        + "EditControls {"
            + "LineStyle: " + lineStyle.toString()
            + ", LineWidth: " + m_pEdtLineWidth->text()
            + ", P1 {" +
                + "Style: " + strLineEndStyleP1
                + ", Width: " + m_pCmbP1ArrowHeadWidth->currentText()
                + ", Length: " + m_pCmbP1ArrowHeadLength->currentText()
            + "}, P2 {"
                + "Style: " + strLineEndStyleP2
                + ", Width: " + m_pCmbP1ArrowHeadWidth->currentText()
                + ", Length: " + m_pCmbP1ArrowHeadLength->currentText()
            + "}"
        + "}";
    i_mthTracer.trace(strMthLog);
}
