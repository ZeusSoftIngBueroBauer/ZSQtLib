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

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjTextStylePropertiesWdgt.h"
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
#include <QtGui/qstandarditemmodel.h>

#include <QtWidgets/qcolordialog.h>
#include <QtWidgets/qcombobox.h>
#include <QtWidgets/qfontcombobox.h>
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
class CWdgtGraphObjTextStyleProperties : public CWdgtGraphObjPropertiesAbstract
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Constructs the text style properties widget and creates the
           collapsible headline as well as the grid of edit controls for font,
           font size, text color and text effects (bold, italic, underline,
           strikeout).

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
CWdgtGraphObjTextStyleProperties::CWdgtGraphObjTextStyleProperties(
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
    if (s_bWdgtTextStyleVisible) {
        m_pBtnCollapse->setIcon(m_pxmBtnUp);
    }
    else {
        m_pBtnCollapse->setIcon(m_pxmBtnDown);
    }
    m_pLytWdgtHeadline->addWidget(m_pBtnCollapse);

    QObject::connect(
        m_pBtnCollapse, &QPushButton::clicked,
        this, &CWdgtGraphObjTextStyleProperties::onBtnCollapseClicked);

    QPixmap pxmHeadline(":/ZS/Draw/DrawSettingsTextStyle16x16.png");
    m_pLblHeadlineIcon = new QLabel();
    m_pLblHeadlineIcon->setPixmap(pxmHeadline);
    m_pLytWdgtHeadline->addWidget(m_pLblHeadlineIcon);

    m_pLblHeadline = new QLabel("Text Style");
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

    m_pWdgtTextStyleSettings = new QWidget();
    m_pLytWdgtTextStyleSettings = new QGridLayout();
    m_pLytWdgtTextStyleSettings->setContentsMargins(0, 0, 0, 0);
    m_pWdgtTextStyleSettings->setLayout(m_pLytWdgtTextStyleSettings);
    m_pLyt->addWidget(m_pWdgtTextStyleSettings);

    /* Grid Layout
           |     0    |1| 2 |3|  4  |5| 6    |7| 8    |9|  10   | 
         --+----------+-+---+-+-----+-+------+-+------+-+-------+----
         0 |Font:     | |   | |Font          | |Size  | |Color  |<-->
         1 |Effects:  | |   | |Bold | |Kursiv| |UnderL| |StrikeT|<-->
    */
    int iClmCount = std::min(11, static_cast<int>(m_ariClmWidths.size()));
    for (int idxClm = 0; idxClm < iClmCount; ++idxClm) {
        m_pLytWdgtTextStyleSettings->setColumnMinimumWidth(idxClm, m_ariClmWidths[idxClm]);
    }
    m_pLytWdgtTextStyleSettings->setColumnStretch(iClmCount, 1);

    // <Row 0> Font
    //-------------

    int iRow = 0;

    m_pLblFont = new QLabel("Font:");
    m_pLytWdgtTextStyleSettings->addWidget(m_pLblFont, iRow, 0);

    QLabel* pLbDummy = new QLabel();
    m_pLytWdgtTextStyleSettings->addWidget(pLbDummy, iRow, 2, Qt::AlignRight);

    m_pCmbFont = new QFontComboBox();
    m_pLytWdgtTextStyleSettings->addWidget(m_pCmbFont, iRow, 4, 1, 3);
    QObject::connect(
        m_pCmbFont, &QFontComboBox::currentFontChanged,
        this, &CWdgtGraphObjTextStyleProperties::onCmbFontCurrentFontChanged);

    m_pCmbFontSize = new QComboBox();
    m_pLytWdgtTextStyleSettings->addWidget(m_pCmbFontSize, iRow, 8);
    for (int idx = 0; idx < ETextSizeCount; idx++) {
        m_pCmbFontSize->addItem(
            textSize2Str(static_cast<ETextSize>(idx)),
            textSize2SizeInPixels(static_cast<ETextSize>(idx)));
    }
    QObject::connect(
        m_pCmbFontSize, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
        this, &CWdgtGraphObjTextStyleProperties::onCmbFontSizeCurrentIndexChanged);

    m_pPxmBtnTextColor = new QPixmap(":/ZS/Draw/DrawSettingsTextStyle16x16.png");
    m_pBtnTextColor = new QPushButton();
    m_pLytWdgtTextStyleSettings->addWidget(m_pBtnTextColor, iRow, 10);
    QObject::connect(
        m_pBtnTextColor, &QPushButton::clicked,
        this, &CWdgtGraphObjTextStyleProperties::onBtnTextColorClicked);

    // <Row 1> Text Effects
    //---------------------

    // <Line> Grid Scale Labels Font Style and Font Effect
    //----------------------------------------------------

    QFont font;

    ++iRow;

    m_pLblEffects = new QLabel("Effects:");
    m_pLytWdgtTextStyleSettings->addWidget(m_pLblEffects, iRow, 0);

    pLbDummy = new QLabel();
    m_pLytWdgtTextStyleSettings->addWidget(pLbDummy, iRow, 2, Qt::AlignRight);

    m_pBtnFontStyleBold = new QPushButton("F");
    font = m_pBtnFontStyleBold->font();
    font.setBold(true);
    m_pBtnFontStyleBold->setFont(font);
    m_pBtnFontStyleBold->setCheckable(true);
    m_pLytWdgtTextStyleSettings->addWidget(m_pBtnFontStyleBold, iRow, 4);
    QObject::connect(
        m_pBtnFontStyleBold, &QPushButton::toggled,
        this, &CWdgtGraphObjTextStyleProperties::onBtnFontStyleBoldToggled);

    m_pBtnFontStyleItalic = new QPushButton("I");
    font = m_pBtnFontStyleItalic->font();
    font.setItalic(true);
    m_pBtnFontStyleItalic->setFont(font);
    m_pBtnFontStyleItalic->setCheckable(true);
    m_pLytWdgtTextStyleSettings->addWidget(m_pBtnFontStyleItalic, iRow, 6);
    QObject::connect(
        m_pBtnFontStyleItalic, &QPushButton::toggled,
        this, &CWdgtGraphObjTextStyleProperties::onBtnFontStyleItalicToggled);

    m_pBtnTextEffectUnderline = new QPushButton("U");
    font = m_pBtnTextEffectUnderline->font();
    font.setUnderline(true);
    m_pBtnTextEffectUnderline->setFont(font);
    m_pBtnTextEffectUnderline->setCheckable(true);
    m_pLytWdgtTextStyleSettings->addWidget(m_pBtnTextEffectUnderline, iRow, 8);
    QObject::connect(
        m_pBtnTextEffectUnderline, &QPushButton::toggled,
        this, &CWdgtGraphObjTextStyleProperties::onBtnTextEffectUnderlineToggled);

    m_pBtnTextEffectStrikeout = new QPushButton("ab");
    font = m_pBtnTextEffectStrikeout->font();
    font.setStrikeOut(true);
    m_pBtnTextEffectStrikeout->setFont(font);
    m_pBtnTextEffectStrikeout->setCheckable(true);
    m_pLytWdgtTextStyleSettings->addWidget(m_pBtnTextEffectStrikeout, iRow, 10);
    QObject::connect(
        m_pBtnTextEffectStrikeout, &QPushButton::toggled,
        this, &CWdgtGraphObjTextStyleProperties::onBtnTextEffectStrikeoutToggled);

    // Restore visibility
    //-------------------

    if (!s_bWdgtTextStyleVisible) {
        m_pWdgtTextStyleSettings->hide();
    }
}

//------------------------------------------------------------------------------
/*! @brief Destroys the widget and releases the cached pixmap.
*/
CWdgtGraphObjTextStyleProperties::~CWdgtGraphObjTextStyleProperties()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "dtor",
        /* strAddInfo   */ "" );

    try {
        delete m_pPxmBtnTextColor;
    }
    catch(...) {
    }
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
void CWdgtGraphObjTextStyleProperties::expand(bool i_bExpand)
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

    if (i_bExpand && m_pWdgtTextStyleSettings->isHidden()) {
        m_pBtnCollapse->setIcon(m_pxmBtnUp);
        m_pWdgtTextStyleSettings->show();
        s_bWdgtTextStyleVisible = true;
    }
    else if (!i_bExpand && !m_pWdgtTextStyleSettings->isHidden()) {
        m_pBtnCollapse->setIcon(m_pxmBtnDown);
        m_pWdgtTextStyleSettings->hide();
        s_bWdgtTextStyleVisible = false;
    }
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn("Expanded: " + bool2Str(s_bWdgtTextStyleVisible));
    }
}

/*==============================================================================
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns whether the cached text style settings differ from the
           current draw settings of the graphical object (or drawing scene
           if no object is set).

    @return true, if at least one of the cached settings (color, font, style,
            size, effect) differs from the current draw settings, false
            otherwise.
*/
bool CWdgtGraphObjTextStyleProperties::hasChanges() const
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

    if (m_textColor != drawSettings.textColor()) {
        bHasChanges = true;
    }
    else if (m_font != drawSettings.textFont()) {
        bHasChanges = true;
    }
    else if (m_textStyle != drawSettings.textStyle()) {
        bHasChanges = true;
    }
    else if (m_textSize != drawSettings.textSize()) {
        bHasChanges = true;
    }
    else if (m_textEffect != drawSettings.textEffect()) {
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
void CWdgtGraphObjTextStyleProperties::applySettings(bool i_bImmediatelyApplySettings)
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
        if (pGraphObj == nullptr) {
            m_pDrawingScene->setTextColor(m_textColor, false);
            m_pDrawingScene->setTextFont(m_font, false);
            m_pDrawingScene->setTextSize(m_textSize, false);
            m_pDrawingScene->setTextStyle(m_textStyle, false);
            m_pDrawingScene->setTextEffect(m_textEffect, false);
            if (i_bImmediatelyApplySettings) {
                m_pDrawingScene->updateDrawSettings();
            }
        }
        else {
            pGraphObj->setTextColor(m_textColor, false);
            pGraphObj->setFont(m_font, false);
            pGraphObj->setTextSize(m_textSize, false);
            pGraphObj->setTextStyle(m_textStyle, false);
            pGraphObj->setTextEffect(m_textEffect, false);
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
void CWdgtGraphObjTextStyleProperties::fillEditControls()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "fillEditControls",
        /* strAddInfo   */ "" );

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

    m_textColor = drawSettings.textColor();
    m_font = drawSettings.textFont();
    m_textSize = drawSettings.textSize();
    m_textStyle = drawSettings.textStyle();
    m_textEffect = drawSettings.textEffect();

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    updateCmbFont(m_font);
    updateCmbTextSize(m_textSize);
    updateBtnTextColor(m_textColor);
    updateBtnFontStyleBold(m_textStyle);
    updateBtnFontStyleItalic(m_textStyle);
    updateBtnTextEffectUnderline(m_textEffect);
    updateBtnTextEffectStrikeout(m_textEffect);

    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

/*==============================================================================
protected slots: // overridables of base class CWdgtGraphObjPropertiesAbstract
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::onDrawingSceneDrawSettingsChanged(const CDrawSettings& i_drawSettings)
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

    CGraphObj* pGraphObj = nullptr;
    if ((m_pTreeEntry != nullptr) && !m_pTreeEntry->isRoot()) {
        pGraphObj = dynamic_cast<CGraphObj*>(m_pTreeEntry);
    }

    if (pGraphObj == nullptr) {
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
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::onBtnCollapseClicked(bool /*i_bChecked*/)
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onBtnCollapseClicked",
        /* strAddInfo   */ "" );

    if (m_pWdgtTextStyleSettings->isHidden()) {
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
void CWdgtGraphObjTextStyleProperties::onCmbFontCurrentFontChanged(const QFont& i_font)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_font.family();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbFontCurrentFontChanged",
        /* strAddInfo   */ strMthInArgs );
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        m_font = i_font;
        emit_contentChanged();
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::onCmbFontSizeCurrentIndexChanged(int i_idx)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = QString::number(i_idx);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onCmbFontSizeCurrentIndexChanged",
        /* strAddInfo   */ strMthInArgs );
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    if (m_iContentChangedSignalBlockedCounter > 0) {
        m_bContentChanged = true;
    }
    else {
        m_textSize = (static_cast<ETextSize>(i_idx));
        emit_contentChanged();
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::onBtnTextColorClicked(bool /*i_bChecked*/)
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onBtnTextColorClicked",
        /* strAddInfo   */ "" );

    QColor clr = QColorDialog::getColor(
        /* clrInitial  */ m_textColor,
        /* pWdgtParent */ m_pBtnTextColor,
        /* strTitle    */ "Colors",
        /* options     */ QColorDialog::ShowAlphaChannel );
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    if (clr.isValid()) {
        if (m_textColor != clr) {
            updateBtnTextColor(clr);
            if (m_iContentChangedSignalBlockedCounter > 0) {
                m_bContentChanged = true;
                m_textColor = clr;
            }
            else {
                m_textColor = clr;
                emit_contentChanged();
            }
        }
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::onBtnFontStyleBoldToggled(bool i_bChecked)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onBtnFontStyleBoldToggled",
        /* strAddInfo   */ strMthInArgs );
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    CEnumTextStyle textStyle = ETextStyle::Normal;
    if (m_pBtnFontStyleItalic->isChecked() && m_pBtnFontStyleBold->isChecked()) {
        textStyle = ETextStyle::BoldItalic;
    }
    else if (m_pBtnFontStyleItalic->isChecked()) {
        textStyle = ETextStyle::Italic;
    }
    else if (m_pBtnFontStyleBold->isChecked()) {
        textStyle = ETextStyle::Bold;
    }
    if (m_textStyle != textStyle) {
        updateBtnFontStyleBold(textStyle);
        if (m_iContentChangedSignalBlockedCounter > 0) {
            m_bContentChanged = true;
            m_textStyle = textStyle;
        }
        else {
            m_textStyle = textStyle;
            emit_contentChanged();
        }
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::onBtnFontStyleItalicToggled(bool i_bChecked)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onBtnFontStyleItalicToggled",
        /* strAddInfo   */ strMthInArgs );
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    CEnumTextStyle textStyle = ETextStyle::Normal;
    if (m_pBtnFontStyleItalic->isChecked() && m_pBtnFontStyleBold->isChecked()) {
        textStyle = ETextStyle::BoldItalic;
    }
    else if (m_pBtnFontStyleItalic->isChecked()) {
        textStyle = ETextStyle::Italic;
    }
    else if (m_pBtnFontStyleBold->isChecked()) {
        textStyle = ETextStyle::Bold;
    }
    if (m_textStyle != textStyle) {
        updateBtnFontStyleItalic(textStyle);
        if (m_iContentChangedSignalBlockedCounter > 0) {
            m_bContentChanged = true;
            m_textStyle = textStyle;
        }
        else {
            m_textStyle = textStyle;
            emit_contentChanged();
        }
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::onBtnTextEffectUnderlineToggled(bool i_bChecked)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onBtnTextEffectUnderlineToggled",
        /* strAddInfo   */ strMthInArgs );
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    CEnumTextEffect textEffect = ETextEffect::None;
    if (m_pBtnTextEffectUnderline->isChecked() && m_pBtnTextEffectStrikeout->isChecked()) {
        textEffect = ETextEffect::StrikeoutUnderline;
    }
    else if (m_pBtnTextEffectUnderline->isChecked()) {
        textEffect = ETextEffect::Underline;
    }
    else if (m_pBtnTextEffectStrikeout->isChecked()) {
        textEffect = ETextEffect::Strikeout;
    }
    if (m_textEffect != textEffect) {
        updateBtnTextEffectUnderline(textEffect);
        if (m_iContentChangedSignalBlockedCounter > 0) {
            m_bContentChanged = true;
            m_textEffect = textEffect;
        }
        else {
            m_textEffect = textEffect;
            emit_contentChanged();
        }
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::onBtnTextEffectStrikeoutToggled(bool i_bChecked)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = bool2Str(i_bChecked);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onBtnTextEffectStrikeoutToggled",
        /* strAddInfo   */ strMthInArgs );
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Enter);
    }

    CEnumTextEffect textEffect = ETextEffect::None;
    if (m_pBtnTextEffectUnderline->isChecked() && m_pBtnTextEffectStrikeout->isChecked()) {
        textEffect = ETextEffect::StrikeoutUnderline;
    }
    else if (m_pBtnTextEffectUnderline->isChecked()) {
        textEffect = ETextEffect::Underline;
    }
    else if (m_pBtnTextEffectStrikeout->isChecked()) {
        textEffect = ETextEffect::Strikeout;
    }
    if (m_textEffect != textEffect) {
        updateBtnTextEffectStrikeout(textEffect);
        if (m_iContentChangedSignalBlockedCounter > 0) {
            m_bContentChanged = true;
            m_textEffect = textEffect;
        }
        else {
            m_textEffect = textEffect;
            emit_contentChanged();
        }
    }
    if( mthTracer.isRuntimeInfoActive(ELogDetailLevel::DebugDetailed) ) {
        traceValues(mthTracer, EMethodDir::Leave);
    }
}

/*==============================================================================
private: // auxiliary instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::updateCmbFont(const QFont& i_font)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_font.family();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateCmbFont",
        /* strAddInfo   */ strMthInArgs );

    m_pCmbFont->setCurrentFont(i_font);
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::updateCmbTextSize(ETextSize i_textSize)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = textSize2Str(i_textSize);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateCmbTextSize",
        /* strAddInfo   */ strMthInArgs );

    m_pCmbFontSize->setCurrentIndex(i_textSize);
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::updateBtnTextColor(const QColor& i_clr)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = qColor2Str(i_clr);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateBtnTextColor",
        /* strAddInfo   */ strMthInArgs );

    QSize sizePxm = m_pPxmBtnTextColor->size();
    QPainter painter(m_pPxmBtnTextColor);
    painter.setPen(i_clr);
    painter.setBrush(Qt::NoBrush);
    painter.drawLine(QPoint(sizePxm.height() - 3, 5), QPoint(sizePxm.height() - 3, sizePxm.width() - 5));
    painter.drawLine(QPoint(sizePxm.height() - 2, 6), QPoint(sizePxm.height() - 2, sizePxm.width() - 6));
    painter.drawLine(QPoint(sizePxm.height() - 1, 7), QPoint(sizePxm.height() - 1, sizePxm.width() - 7));
    painter.setPen(Qt::NoPen);
    painter.setBrush(i_clr);
    painter.drawRect(QRect(0, sizePxm.height() - 5, sizePxm.width(), 5));
    m_pBtnTextColor->setIcon(*m_pPxmBtnTextColor);
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::updateBtnFontStyleBold(const CEnumTextStyle& i_textStyle)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_textStyle.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateBtnFontStyleBold",
        /* strAddInfo   */ strMthInArgs );

    QPixmap pxmCheckmark(":/ZS/App/Checkmark.png");
    if (isTextStyleBold(i_textStyle.enumerator())) {
        m_pBtnFontStyleBold->setChecked(true);
        m_pBtnFontStyleBold->setIcon(pxmCheckmark);
    } else {
        m_pBtnFontStyleBold->setChecked(false);
        m_pBtnFontStyleBold->setIcon(QIcon());
    }
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::updateBtnFontStyleItalic(const CEnumTextStyle& i_textStyle)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_textStyle.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateBtnFontStyleItalic",
        /* strAddInfo   */ strMthInArgs );

    QPixmap pxmCheckmark(":/ZS/App/Checkmark.png");
    if (isTextStyleItalic(i_textStyle.enumerator())) {
        m_pBtnFontStyleItalic->setChecked(true);
        m_pBtnFontStyleItalic->setIcon(pxmCheckmark);
    } else {
        m_pBtnFontStyleItalic->setChecked(false);
        m_pBtnFontStyleItalic->setIcon(QIcon());
    }
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::updateBtnTextEffectUnderline(const CEnumTextEffect& i_textEffect)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_textEffect.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateBtnTextEffectUnderline",
        /* strAddInfo   */ strMthInArgs );

    QPixmap pxmCheckmark(":/ZS/App/Checkmark.png");
    if (isTextEffectUnderline(i_textEffect.enumerator())) {
        m_pBtnTextEffectUnderline->setChecked(true);
        m_pBtnTextEffectUnderline->setIcon(pxmCheckmark);
    } else {
        m_pBtnTextEffectUnderline->setChecked(false);
        m_pBtnTextEffectUnderline->setIcon(QIcon());
    }
}

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::updateBtnTextEffectStrikeout(const CEnumTextEffect& i_textEffect)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = i_textEffect.toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "updateBtnTextEffectStrikeout",
        /* strAddInfo   */ strMthInArgs );

    QPixmap pxmCheckmark(":/ZS/App/Checkmark.png");
    if (isTextEffectStrikeout(i_textEffect.enumerator())) {
        m_pBtnTextEffectStrikeout->setChecked(true);
        m_pBtnTextEffectStrikeout->setIcon(pxmCheckmark);
    } else {
        m_pBtnTextEffectStrikeout->setChecked(false);
        m_pBtnTextEffectStrikeout->setIcon(QIcon());
    }
}

/*==============================================================================
protected: // instance methods (method tracing)
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtGraphObjTextStyleProperties::traceValues(
    CMethodTracer& i_mthTracer, EMethodDir i_methodDir, const QString& i_strFilter) const
//------------------------------------------------------------------------------
{
    QString strMthLog = QString(i_methodDir == EMethodDir::Enter ? "-+ " : "+- ")
        + "ContentChanged {" + bool2Str(m_bContentChanged)
            + ", SignalBlockCounter: " + QString::number(m_iContentChangedSignalBlockedCounter) + "}";
    i_mthTracer.trace(strMthLog);
    strMthLog = QString(i_methodDir == EMethodDir::Enter ? "-+ " : "+- ")
        + "DrawSettings {"
            "Text {"
                + "Color: " + m_textColor.name()
                + ", Font: " + m_font.family()
                + ", Size: " + textSize2Str(m_textSize)
                + ", Style: " + m_textStyle.toString()
                + ", Effect: " + m_textEffect.toString()
            + "}"
        + "}";
    i_mthTracer.trace(strMthLog);
}
