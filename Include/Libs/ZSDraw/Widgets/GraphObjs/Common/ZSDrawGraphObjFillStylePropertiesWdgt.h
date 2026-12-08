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

#ifndef ZSDraw_DrawGraphObjFillStylePropertiesWdgt_h
#define ZSDraw_DrawGraphObjFillStylePropertiesWdgt_h

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.h"

namespace ZS
{
namespace Draw
{
//******************************************************************************
/*! @brief Widget used to view and modify the fill style draw settings (fill
           color and fill style/brush pattern) either of the drawing scene
           itself or of a selected graphical object.

    The widget is composed of a collapsible headline section and a grid of
    edit controls (a combo box for the fill style/brush pattern and a color
    button) used to modify the fill related draw attributes.
*/
class ZSDRAWDLL_API CWdgtGraphObjFillStyleProperties : public CWdgtGraphObjPropertiesAbstract
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::Draw"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CWdgtGraphObjFillStyleProperties"; }
public: // ctors and dtor
    CWdgtGraphObjFillStyleProperties(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strNameSpace,
        const QString& i_strGraphObjType,
        const QString& i_strObjName,
        QWidget* i_pWdgtParent = nullptr);
    virtual ~CWdgtGraphObjFillStyleProperties();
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
    void onCmbFillStyleCurrentIndexChanged(int i_idx);
    void onBtnFillColorClicked(bool i_bChecked = false);
private: // auxiliary instance methods
    QSize fillFillStylesModel();
private: // auxiliary instance methods
    void updateCmbFillStyle(const CEnumFillStyle& i_fillStyle);
    void updateBtnFillColor(const QColor& i_clr);
protected: // instance methods (method tracing)
    void traceValues(ZS::System::CMethodTracer& i_mthTracer, ZS::System::EMethodDir i_mthDir, const QString& i_strFilter = "Common") const override;
private: // instance members
    /*! Current fill color used to fill the graphical object. */
    QColor m_fillColor = Qt::white;
    /*! Current fill style (e.g. no fill, solid pattern, hatch patterns, texture pattern) of the graphical object. */
    CEnumFillStyle m_fillStyle = EFillStyle::NoFill;
    /*!< Edit controls. */
    /*! Widget containing the collapsible headline (icon, title, separator line and collapse button). */
    QWidget* m_pWdgtHeadline = nullptr;
    /*! Horizontal layout arranging the controls within the headline widget. */
    QHBoxLayout* m_pLytWdgtHeadline = nullptr;
    /*! Pixmap used for the collapse button icon indicating the collapsed state (pointing down). */
    QPixmap m_pxmBtnDown;
    /*! Pixmap used for the collapse button icon indicating the expanded state (pointing up). */
    QPixmap m_pxmBtnUp;
    /*! Button used to collapse or expand the fill style settings widget. */
    QPushButton* m_pBtnCollapse = nullptr;
    /*! Label showing the headline icon. */
    QLabel* m_pLblHeadlineIcon = nullptr;
    /*! Label showing the headline text ("Fill Style"). */
    QLabel* m_pLblHeadline = nullptr;
    /*! Separator line shown within the headline next to the headline text. */
    ZS::System::GUI::CSepLine* m_pSepHeadline = nullptr;
    /*! Widget containing the grid layout with all fill style edit controls. */
    QWidget* m_pWdgtFillStyleSettings = nullptr;
    /*! Grid layout arranging the fill style edit controls (fill style combo box and color button). */
    QGridLayout* m_pLytWdgtFillStyleSettings = nullptr;
    /*! Label captioning the fill style combo box ("Brush:"). */
    QLabel* m_pLblFillStyle = nullptr;
    /*! Model holding the available fill styles (no fill, solid pattern, hatch patterns, ...) together with preview icons. */
    QStandardItemModel* m_pModelFillStyles = nullptr;
    /*! Combo box used to select the fill style. */
    QComboBox* m_pCmbFillStyle = nullptr;
    /*! Pixmap used as icon for the fill color button, dynamically updated to reflect the current fill color. */
    QPixmap* m_pPxmBtnFillColor = nullptr;
    /*! Button used to open the color dialog to select the fill color. */
    QPushButton* m_pBtnFillColor = nullptr;

}; // class CWdgtGraphObjFillStyleProperties

} // namespace Draw

} // namespace ZS

#endif // #ifndef ZSDraw_DrawGraphObjFillStylePropertiesWdgt_h
