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

#ifndef ZSDraw_DrawGraphObjLineStylePropertiesWdgt_h
#define ZSDraw_DrawGraphObjLineStylePropertiesWdgt_h

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.h"

namespace ZS::Draw
{
//******************************************************************************
/*! @brief Widget used to view and modify the line style draw settings (pen color,
           pen width, line style, line end styles and arrow head properties for
           the start and end point of a line) either of the drawing scene itself
           or of a selected graphical object.

    The widget is composed of a collapsible headline section and a grid of edit
    controls (combo boxes, spin box and a color button) used to modify the line
    related draw attributes. Depending on which draw attributes are used by the
    drawing scene or the selected graphical object the corresponding edit
    controls are shown or hidden.
*/
class ZSDRAWDLL_API CWdgtGraphObjLineStyleProperties : public CWdgtGraphObjPropertiesAbstract
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::Draw"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CWdgtGraphObjLineStyleProperties"; }
protected: // type definitions and constants
    enum class EItemDataRoleModelLineEndStyle {
        Id = Qt::UserRole+1,
        LineEndStyle,
        ArrowHeadFillStyle,
        ArrowHeadBaseLineType
    };
public: // ctors and dtor
    CWdgtGraphObjLineStyleProperties(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strNameSpace,
        const QString& i_strGraphObjType,
        const QString& i_strObjName,
        QWidget* i_pWdgtParent = nullptr);
    virtual ~CWdgtGraphObjLineStyleProperties();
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
    void onCmbLineStyleCurrentIndexChanged(int i_idx);
    void onEdtLineWidthValueChanged(int i_iVal);
    void onBtnPenColorClicked(bool i_bChecked = false);
    void onCmbP1LineEndStyleCurrentIndexChanged(int i_idx);
    void onCmbP1ArrowHeadWidthClicked(int i_idx);
    void onCmbP1ArrowHeadLengthClicked(int i_idx);
    void onCmbP2LineEndStyleCurrentIndexChanged(int i_idx);
    void onCmbP2ArrowHeadWidthClicked(int i_idx);
    void onCmbP2ArrowHeadLengthClicked(int i_idx);
private: // auxiliary instance methods
    QSize fillLineStylesModel();
    QSize fillLineEndStylesModel(const CEnumLinePoint& i_linePoint);
    void fillArrowHeadWidthModel(const CEnumLinePoint& i_linePoint);
    void fillArrowHeadLengthModel(const CEnumLinePoint& i_linePoint);
private: // auxiliary instance methods
    void updateCmbLineStyle(const CEnumLineStyle& i_lineStyle);
    void updateBtnPenColor(const QColor& i_clr);
    void updateCmbLineEndStyle(
        const CEnumLinePoint& i_linePoint,
        const CEnumLineEndStyle& i_lineEndStyle,
        const CEnumArrowHeadFillStyle& i_arrowHeadFillStyle,
        const CEnumArrowHeadBaseLineType& i_arrowHeadBaseLineType);
    void updateCmbArrowHeadWidth(
        const CEnumLinePoint& i_linePoint,
        const CEnumArrowHeadWidth& i_lineEndWidth);
    void updateCmbArrowHeadLength(
        const CEnumLinePoint& i_linePoint,
        const CEnumArrowHeadLength& i_lineEndLength);
protected: // instance methods (method tracing)
    void traceValues(ZS::System::CMethodTracer& i_mthTracer, ZS::System::EMethodDir i_mthDir, const QString& i_strFilter = "Common") const override;
private: // instance members
    /*! Current pen color used to draw the line. */
    QColor m_penColor;
    /*! Current pen width (in pixels) used to draw the line. */
    int m_iPenWidth = 1;
    /*! Current line style (e.g. solid, dashed, dotted) of the line. */
    CEnumLineStyle m_lineStyle = ELineStyle::SolidLine;
    /*! Current line record type (e.g. normal, polyline) of the line. */
    CEnumLineRecordType m_lineRecordType = ELineRecordType::Normal;
    /*! Current line extent (e.g. used for polylines with several line segments). */
    int m_iLineExtent = 1;
    /*! Current line end style (e.g. normal, arrow head) of the start point (P1). */
    CEnumLineEndStyle m_lineEndStyleP1 = ELineEndStyle::Normal;
    /*! Current arrow head base line type (e.g. no line, normal, indented) of the start point (P1). */
    CEnumArrowHeadBaseLineType m_arrowHeadBaseLineTypeP1 = EArrowHeadBaseLineType::NoLine;
    /*! Current arrow head fill style (e.g. no fill, solid pattern) of the start point (P1). */
    CEnumArrowHeadFillStyle m_arrowHeadFillStyleP1 = EArrowHeadFillStyle::NoFill;
    /*! Current arrow head width (e.g. small, medium, large) of the start point (P1). */
    CEnumArrowHeadWidth m_arrowHeadWidthP1 = EArrowHeadWidth::Medium;
    /*! Current arrow head length (e.g. small, medium, large) of the start point (P1). */
    CEnumArrowHeadLength m_arrowHeadLengthP1 = EArrowHeadLength::Medium;
    /*! Current line end style (e.g. normal, arrow head) of the end point (P2). */
    CEnumLineEndStyle m_lineEndStyleP2 = ELineEndStyle::Normal;
    /*! Current arrow head base line type (e.g. no line, normal, indented) of the end point (P2). */
    CEnumArrowHeadBaseLineType m_arrowHeadBaseLineTypeP2 = EArrowHeadBaseLineType::NoLine;
    /*! Current arrow head fill style (e.g. no fill, solid pattern) of the end point (P2). */
    CEnumArrowHeadFillStyle m_arrowHeadFillStyleP2 = EArrowHeadFillStyle::NoFill;
    /*! Current arrow head width (e.g. small, medium, large) of the end point (P2). */
    CEnumArrowHeadWidth m_arrowHeadWidthP2 = EArrowHeadWidth::Medium;
    /*! Current arrow head length (e.g. small, medium, large) of the end point (P2). */
    CEnumArrowHeadLength m_arrowHeadLengthP2 = EArrowHeadLength::Medium;
    /*! Widget containing the collapsible headline (icon, title, separator line and collapse button). */
    QWidget* m_pWdgtHeadline = nullptr;
    /*! Horizontal layout arranging the controls within the headline widget. */
    QHBoxLayout* m_pLytWdgtHeadline = nullptr;
    /*! Pixmap used for the collapse button icon indicating the collapsed state (pointing down). */
    QPixmap m_pxmBtnDown;
    /*! Pixmap used for the collapse button icon indicating the expanded state (pointing up). */
    QPixmap m_pxmBtnUp;
    /*! Button used to collapse or expand the line style settings widget. */
    QPushButton* m_pBtnCollapse = nullptr;
    /*! Label showing the headline icon. */
    QLabel* m_pLblHeadlineIcon = nullptr;
    /*! Label showing the headline text ("Line Style"). */
    QLabel* m_pLblHeadline = nullptr;
    /*! Separator line shown within the headline next to the headline text. */
    ZS::System::GUI::CSepLine* m_pSepHeadline = nullptr;
    /*! Widget containing the grid layout with all line style edit controls. */
    QWidget* m_pWdgtLineStyleSettings = nullptr;
    /*! Grid layout arranging the line style edit controls (line style, width, color, end styles). */
    QGridLayout* m_pLytWdgtLineStyleSettings = nullptr;
    /*! Label captioning the line style combo box ("Line Style:"). */
    QLabel* m_pLblLineStyle = nullptr;
    /*! Model holding the available line styles (solid, dashed, dotted, ...) together with preview icons. */
    QStandardItemModel* m_pModelLineStyles = nullptr;
    /*! Combo box used to select the line style. */
    QComboBox* m_pCmbLineStyle = nullptr;
    /*! Spin box used to enter the pen width (in pixels). */
    QSpinBox* m_pEdtLineWidth = nullptr;
    /*! Pixmap used as icon for the pen color button, dynamically updated to reflect the current pen color. */
    QPixmap* m_pPxmBtnLineColor = nullptr;
    /*! Button used to open the color dialog to select the pen color. */
    QPushButton* m_pBtnLineColor = nullptr;
    /*! Label captioning the end point line end style section ("End Points"). */
    QLabel* m_pLblLineEndStyles = nullptr;
    /*! Label captioning the start point (P1) line end style controls ("P1:"). */
    QLabel* m_pLblP1LineEndStyles = nullptr;
    /*! Model holding the available line end styles (normal, arrow head variants) for the start point (P1). */
    QStandardItemModel* m_pModelP1LineEndStyles = nullptr;
    /*! Combo box used to select the line end style of the start point (P1). */
    QComboBox* m_pCmbP1LineEndStyle = nullptr;
    /*! Model holding the available arrow head widths for the start point (P1). */
    QStandardItemModel* m_pModelP1ArrowHeadWidth = nullptr;
    /*! Combo box used to select the arrow head width of the start point (P1). */
    QComboBox* m_pCmbP1ArrowHeadWidth = nullptr;
    /*! Model holding the available arrow head lengths for the start point (P1). */
    QStandardItemModel* m_pModelP1ArrowHeadLength = nullptr;
    /*! Combo box used to select the arrow head length of the start point (P1). */
    QComboBox* m_pCmbP1ArrowHeadLength = nullptr;
    /*! Label captioning the end point (P2) line end style controls ("P2:"). */
    QLabel* m_pLblP2LineEndStyles = nullptr;
    /*! Model holding the available line end styles (normal, arrow head variants) for the end point (P2). */
    QStandardItemModel* m_pModelP2LineEndStyles = nullptr;
    /*! Combo box used to select the line end style of the end point (P2). */
    QComboBox* m_pCmbP2LineEndStyle = nullptr;
    /*! Model holding the available arrow head widths for the end point (P2). */
    QStandardItemModel* m_pModelP2ArrowHeadWidth = nullptr;
    /*! Combo box used to select the arrow head width of the end point (P2). */
    QComboBox* m_pCmbP2ArrowHeadWidth = nullptr;
    /*! Model holding the available arrow head lengths for the end point (P2). */
    QStandardItemModel* m_pModelP2ArrowHeadLength = nullptr;
    /*! Combo box used to select the arrow head length of the end point (P2). */
    QComboBox* m_pCmbP2ArrowHeadLength = nullptr;

}; // class CWdgtGraphObjLineStyleProperties

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_DrawGraphObjLineStylePropertiesWdgt_h
