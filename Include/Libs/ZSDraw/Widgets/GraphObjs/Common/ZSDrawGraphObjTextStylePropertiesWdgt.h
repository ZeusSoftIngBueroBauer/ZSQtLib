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

#ifndef ZSDraw_DrawGraphObjTextStylePropertiesWdgt_h
#define ZSDraw_DrawGraphObjTextStylePropertiesWdgt_h

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.h"

class QFont;

namespace ZS::Draw
{
//******************************************************************************
/*! @brief Properties widget used to show and edit the text style draw
           settings (font, font size, text color, bold/italic, underline/
           strikeout) of a graphical object or, if no object is set, of the
           drawing scene itself.

    The widget consists of a collapsible headline (showing an icon, the
    caption "Text Style" and a separator line with a collapse/expand button)
    followed by a grid of edit controls to select the font, font size, text
    color and text effects (bold, italic, underline, strikeout). The expanded/
    collapsed state is shared across instances via the static base class
    member `s_bWdgtTextStyleVisible`.

    The current settings are cached in the instance members `m_textColor`,
    `m_font`, `m_textSize`, `m_textStyle` and `m_textEffect` and compared
    against the current draw settings of the graphical object (or drawing
    scene) to determine whether there are unapplied changes (`hasChanges`).
    `applySettings` applies the cached settings to the graphical object or
    drawing scene.
*/
class ZSDRAWDLL_API CWdgtGraphObjTextStyleProperties : public CWdgtGraphObjPropertiesAbstract
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::Draw"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CWdgtGraphObjTextStyleProperties"; }
public: // ctors and dtor
    CWdgtGraphObjTextStyleProperties(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strNameSpace,
        const QString& i_strGraphObjType,
        const QString& i_strObjName,
        QWidget* i_pWdgtParent = nullptr);
    virtual ~CWdgtGraphObjTextStyleProperties();
public: // instance methods
    void expand(bool i_bExpand);
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
    bool hasChanges() const override;
    void applySettings(bool i_bImmediatelyApplySettings = true) override;
protected: // overridables of base class CWdgtGraphObjPropertiesAbstract
    void fillEditControls() override;
protected slots: // overridables of base class CWdgtGraphObjPropertiesAbstract
    void onDrawingSceneDrawSettingsChanged(const CDrawSettings& i_drawingSettings) override;
protected slots:
    void onBtnCollapseClicked(bool i_bChecked = false);
protected slots:
    void onCmbFontCurrentFontChanged(const QFont& i_fnt);
    void onCmbFontSizeCurrentIndexChanged(int i_idx);
    void onBtnTextColorClicked(bool i_bChecked = false);
    void onBtnFontStyleBoldToggled(bool i_bChecked);
    void onBtnFontStyleItalicToggled(bool i_bChecked);
    void onBtnTextEffectUnderlineToggled(bool i_bChecked);
    void onBtnTextEffectStrikeoutToggled(bool i_bChecked);
private: // auxiliary instance methods
    void updateCmbFont(const QFont& i_font);
    void updateCmbTextSize(ETextSize i_textSize);
    void updateBtnTextColor(const QColor& i_clr);
    void updateBtnFontStyleBold(const CEnumTextStyle& i_textStyle);
    void updateBtnFontStyleItalic(const CEnumTextStyle& i_textStyle);
    void updateBtnTextEffectUnderline(const CEnumTextEffect& i_textEffect);
    void updateBtnTextEffectStrikeout(const CEnumTextEffect& i_textEffect);
protected: // instance methods (method tracing)
    void traceValues(ZS::System::CMethodTracer& i_mthTracer, ZS::System::EMethodDir i_mthDir, const QString& i_strFilter = "Common") const override;
private: // instance members
    /*!< Cached text color of the graphical object (or drawing scene) as
         currently shown in the edit controls. */
    QColor m_textColor = Qt::black;
    /*!< Cached text font of the graphical object (or drawing scene) as
         currently shown in the edit controls. */
    QFont m_font;
    /*!< Cached text size of the graphical object (or drawing scene) as
         currently shown in the edit controls. */
    ETextSize m_textSize = ETextSize11;
    /*!< Cached text style (bold/italic) of the graphical object (or drawing
         scene) as currently shown in the edit controls. */
    CEnumTextStyle m_textStyle = ETextStyle::Normal;
    /*!< Cached text effect (underline/strikeout) of the graphical object (or
         drawing scene) as currently shown in the edit controls. */
    CEnumTextEffect m_textEffect = ETextEffect::None;
    /*!< Widget containing the collapsible headline (icon, caption, separator
         line and collapse/expand button). */
    QWidget* m_pWdgtHeadline = nullptr;
    /*!< Horizontal layout of m_pWdgtHeadline. */
    QHBoxLayout* m_pLytWdgtHeadline = nullptr;
    /*!< Icon shown on m_pBtnCollapse while the settings widget is collapsed. */
    QPixmap m_pxmBtnDown;
    /*!< Icon shown on m_pBtnCollapse while the settings widget is expanded. */
    QPixmap m_pxmBtnUp;
    /*!< Button used to collapse or expand m_pWdgtTextStyleSettings. */
    QPushButton* m_pBtnCollapse = nullptr;
    /*!< Label within the headline showing the text style icon. */
    QLabel* m_pLblHeadlineIcon = nullptr;
    /*!< Label within the headline showing the caption "Text Style". */
    QLabel* m_pLblHeadline = nullptr;
    /*!< Separator line within the headline. */
    ZS::System::GUI::CSepLine* m_pSepHeadline = nullptr;
    /*!< Widget containing the grid of edit controls for the text style
         settings. May be hidden/shown via `expand`. */
    QWidget* m_pWdgtTextStyleSettings = nullptr;
    /*!< Grid layout of m_pWdgtTextStyleSettings. */
    QGridLayout* m_pLytWdgtTextStyleSettings = nullptr;
    // Text Style
    /*!< Label captioned "Font:". */
    QLabel* m_pLblFont = nullptr;
    /*!< Combo box used to select the font family. */
    QFontComboBox* m_pCmbFont = nullptr;
    /*!< Combo box used to select the font size. */
    QComboBox* m_pCmbFontSize = nullptr;
    /*!< Pixmap used to draw the current text color onto m_pBtnTextColor's icon. */
    QPixmap* m_pPxmBtnTextColor = nullptr;
    /*!< Button used to open the color dialog to select the text color. */
    QPushButton* m_pBtnTextColor = nullptr;
    /*!< Label captioned "Effects:". */
    QLabel* m_pLblEffects = nullptr;
    /*!< Checkable button used to toggle the bold font style. */
    QPushButton* m_pBtnFontStyleBold = nullptr;
    /*!< Checkable button used to toggle the italic font style. */
    QPushButton* m_pBtnFontStyleItalic = nullptr;
    /*!< Checkable button used to toggle the underline text effect. */
    QPushButton* m_pBtnTextEffectUnderline = nullptr;
    /*!< Checkable button used to toggle the strikeout text effect. */
    QPushButton* m_pBtnTextEffectStrikeout = nullptr;

}; // class CWdgtGraphObjTextStyleProperties

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_DrawGraphObjTextStylePropertiesWdgt_h
