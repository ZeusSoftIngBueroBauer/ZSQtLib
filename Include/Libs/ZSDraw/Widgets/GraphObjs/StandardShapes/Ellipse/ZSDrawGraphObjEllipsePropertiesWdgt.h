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

#ifndef ZSDraw_DrawGraphObjEllipsePropertiesWdgt_h
#define ZSDraw_DrawGraphObjEllipsePropertiesWdgt_h

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.h"

namespace ZS::Draw
{
class CDrawingScene;
class CGraphObjEllipse;
class CWdgtGraphObjEllipseGeometryProperties;
class CWdgtGraphObjFillStyleProperties;
class CWdgtGraphObjLineStyleProperties;
class CWdgtGraphObjLabelsProperties;
class CWdgtGraphObjStackingOrderProperties;

//******************************************************************************
/*! @brief Composite properties widget used to view and edit the properties of
           an ellipse graphical object (CGraphObjEllipse).

    The widget aggregates several sub widgets, each responsible for editing a
    specific aspect of the ellipse's properties:
    - Stacking order (z-value within the drawing scene)
    - Labels (name, description, etc.)
    - Geometry (position and size of the ellipse)
    - Line style (pen color, width, line style)
    - Fill style (fill color, brush pattern)

    Each sub widget emits a contentChanged signal whenever its content is
    modified by the user. This composite widget forwards those changes by
    emitting its own contentChanged signal and keeps the enabled state of the
    Apply and Reset buttons up to date.
*/
class ZSDRAWDLL_API CWdgtGraphObjEllipseProperties : public CWdgtGraphObjPropertiesAbstract
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Draw"; }
    static QString ClassName() { return "CWdgtGraphObjEllipseProperties"; }
    enum class EWidget {
        StackingOrder,
        Labels,
        Geometry,
        LineStyle,
        FillStyle
    };
    static QString widgetName(EWidget i_widget);
public: // ctors and dtor
    CWdgtGraphObjEllipseProperties(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strObjName,
        bool i_bAddApplyResetButtons,
        QWidget* i_pWdgtParent = nullptr);
    virtual ~CWdgtGraphObjEllipseProperties();
public: // instance methods
    void expand(EWidget i_widget, bool i_bExpand);
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
    void setGraphObj(const QString& i_strKeyInTree) override;
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
    bool hasErrors() const override;
    bool hasChanges() const override;
    void acceptChanges() override;
    void rejectChanges() override;
protected: // overridables of base class CWdgtGraphObjPropertiesAbstract
    void onGraphObjNameChanged(CGraphObj* i_pGraphObj, const QString& i_strNameNew, const QString& i_strNameOld) override;
protected slots:
    void onWdgtStackingOrderContentChanged();
    void onWdgtLabelsContentChanged();
    void onWdgtGeometryContentChanged();
    void onWdgtLineStyleContentChanged();
    void onWdgtFillStyleContentChanged();
protected: // instance members
    /*!< Head line widget containing the label showing the path of the graphical object. */
    QWidget* m_pWdgtHeadLine = nullptr;
    /*!< Layout of the head line widget. */
    QHBoxLayout* m_pLytHeadLine = nullptr;
    /*!< Label within the head line widget showing the path of the graphical object. */
    QLabel* m_pLblHeadLine = nullptr;
    /*!< Sub widget used to edit the stacking order of the object. */
    CWdgtGraphObjStackingOrderProperties* m_pWdgtStackingOrder = nullptr;
    /*!< Sub widget used to edit the labels (name, description, ...) of the object. */
    CWdgtGraphObjLabelsProperties* m_pWdgtLabels = nullptr;
    /*!< Sub widget used to edit the geometry (position and size) of the ellipse. */
    CWdgtGraphObjEllipseGeometryProperties* m_pWdgtGeometry = nullptr;
    /*!< Sub widget used to edit the line style (pen color, width, line style) of the object. */
    CWdgtGraphObjLineStyleProperties* m_pWdgtLineStyle = nullptr;
    /*!< Sub widget used to edit the fill style (fill color, brush pattern) of the object. */
    CWdgtGraphObjFillStyleProperties* m_pWdgtFillStyle = nullptr;

}; // class CWdgtGraphObjEllipseProperties

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_DrawGraphObjEllipsePropertiesWdgt_h
