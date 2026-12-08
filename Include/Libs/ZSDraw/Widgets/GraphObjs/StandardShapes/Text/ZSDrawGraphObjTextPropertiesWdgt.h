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

#ifndef ZSDraw_DrawGraphObjTextPropertiesWdgt_h
#define ZSDraw_DrawGraphObjTextPropertiesWdgt_h

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.h"

namespace ZS::Draw
{
class CDrawingScene;
class CGraphObjText;
class CWdgtGraphObjFillStyleProperties;
class CWdgtGraphObjLabelsProperties;
class CWdgtGraphObjLineStyleProperties;
class CWdgtGraphObjStackingOrderProperties;
class CWdgtGraphObjTextGeometryProperties;
class CWdgtGraphObjTextStyleProperties;

//******************************************************************************
/*! @brief Properties widget used to show and edit the properties of a text
           graphical object (CGraphObjText).

    The widget combines several sub widgets, each responsible for editing a
    specific aspect of the text object:
    - Labels (CWdgtGraphObjLabelsProperties)
    - Geometry (CWdgtGraphObjTextGeometryProperties)
    - Line style (CWdgtGraphObjLineStyleProperties)
    - Fill style (CWdgtGraphObjFillStyleProperties)
    - Text style (CWdgtGraphObjTextStyleProperties)

    Each sub widget may be expanded or collapsed individually (see `expand`).
    Changes made in the sub widgets are forwarded via their `contentChanged`
    signals to this widget, which in turn emits its own `contentChanged`
    signal and updates the enabled state of the Apply and Reset buttons
    (if present). `hasErrors`, `hasChanges`, `acceptChanges` and
    `rejectChanges` delegate to the corresponding methods of the sub widgets.

    A headline label above the sub widgets shows the path of the currently
    edited graphical object and is kept up to date when the object is
    renamed.
*/
class ZSDRAWDLL_API CWdgtGraphObjTextProperties : public CWdgtGraphObjPropertiesAbstract
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Draw"; }
    static QString ClassName() { return "CWdgtGraphObjTextProperties"; }
    enum class EWidget {
        StackingOrder,
        Labels,
        Geometry,
        LineStyle,
        FillStyle,
        TextStyle
    };
    static QString widgetName(EWidget i_widget);
public: // ctors and dtor
    CWdgtGraphObjTextProperties(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strObjName,
        bool i_bAddApplyResetButtons,
        QWidget* i_pWdgtParent = nullptr);
    virtual ~CWdgtGraphObjTextProperties();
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
    void onWdgtTextStyleContentChanged();
protected: // instance members
    /*!< Widget containing the headline label showing the path of the
         currently edited graphical object. */
    QWidget* m_pWdgtHeadLine = nullptr;
    /*!< Horizontal layout of m_pWdgtHeadLine. */
    QHBoxLayout* m_pLytHeadLine = nullptr;
    /*!< Label within m_pWdgtHeadLine showing the path of the currently
         edited graphical object (or "---" if no object is set). */
    QLabel* m_pLblHeadLine = nullptr;
    /*!< Sub widget used to edit the stacking order of the object. */
    CWdgtGraphObjStackingOrderProperties* m_pWdgtStackingOrder = nullptr;
    /*!< Sub widget used to edit the labels of the text object. */
    CWdgtGraphObjLabelsProperties* m_pWdgtLabels = nullptr;
    /*!< Sub widget used to edit the geometry of the text object. */
    CWdgtGraphObjTextGeometryProperties* m_pWdgtGeometry = nullptr;
    /*!< Sub widget used to edit the line style of the text object. */
    CWdgtGraphObjLineStyleProperties* m_pWdgtLineStyle = nullptr;
    /*!< Sub widget used to edit the fill style of the text object. */
    CWdgtGraphObjFillStyleProperties* m_pWdgtFillStyle = nullptr;
    /*!< Sub widget used to edit the text style of the text object. */
    CWdgtGraphObjTextStyleProperties* m_pWdgtTextStyle = nullptr;

}; // class CWdgtGraphObjTextProperties

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_DrawGraphObjTextPropertiesWdgt_h
