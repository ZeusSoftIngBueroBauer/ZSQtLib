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

#ifndef ZSDraw_DrawGraphObjGroupPropertiesWdgt_h
#define ZSDraw_DrawGraphObjGroupPropertiesWdgt_h

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.h"

namespace ZS::Draw
{
class CDrawingScene;
class CGraphObjGroup;
class CWdgtGraphObjGroupGeometryProperties;
class CWdgtGraphObjFillStyleProperties;
class CWdgtGraphObjGridStyleProperties;
class CWdgtGraphObjLineStyleProperties;
class CWdgtGraphObjLabelsProperties;
class CWdgtGraphObjStackingOrderProperties;

//******************************************************************************
/*! @brief Widget used to view and modify all properties of a group graphical
           object (stacking order, labels, geometry, line style, fill style
           and grid style).

    The widget combines several sub widgets (CWdgtGraphObjStackingOrderProperties,
    CWdgtGraphObjLabelsProperties, CWdgtGraphObjGroupGeometryProperties,
    CWdgtGraphObjLineStyleProperties, CWdgtGraphObjFillStyleProperties and
    CWdgtGraphObjGridStyleProperties), each responsible for editing a distinct
    group of properties of the group graphical object. Changes made in any of
    the sub widgets are forwarded via the contentChanged signal and can either
    be applied immediately or explicitly via Apply/Reset buttons.
*/
class ZSDRAWDLL_API CWdgtGraphObjGroupProperties : public CWdgtGraphObjPropertiesAbstract
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Draw"; }
    static QString ClassName() { return "CWdgtGraphObjGroupProperties"; }
    enum class EWidget {
        StackingOrder,
        Labels,
        Geometry,
        LineStyle,
        FillStyle,
        GridStyle
    };
    static QString widgetName(EWidget i_widget);
public: // ctors and dtor
    CWdgtGraphObjGroupProperties(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strObjName,
        bool i_bAddApplyResetButtons,
        QWidget* i_pWdgtParent = nullptr);
    virtual ~CWdgtGraphObjGroupProperties();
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
    void onWdgtGridStyleContentChanged();
protected: // instance members
    /*! Widget containing the headline showing the path of the graphical object. */
    QWidget* m_pWdgtHeadLine = nullptr;
    /*! Horizontal layout arranging the controls within the headline widget. */
    QHBoxLayout* m_pLytHeadLine = nullptr;
    /*! Label showing the path of the graphical object as headline text. */
    QLabel* m_pLblHeadLine = nullptr;
    /*!< Sub widget used to edit the stacking order of the object. */
    CWdgtGraphObjStackingOrderProperties* m_pWdgtStackingOrder = nullptr;
    /*! Sub widget used to edit the labels of the graphical object. */
    CWdgtGraphObjLabelsProperties* m_pWdgtLabels = nullptr;
    /*! Sub widget used to edit the geometry (bounding rectangle) of the group. */
    CWdgtGraphObjGroupGeometryProperties* m_pWdgtGeometry = nullptr;
    /*! Sub widget used to edit the line style draw settings of the graphical object. */
    CWdgtGraphObjLineStyleProperties* m_pWdgtLineStyle = nullptr;
    /*! Sub widget used to edit the fill style draw settings of the graphical object. */
    CWdgtGraphObjFillStyleProperties* m_pWdgtFillStyle = nullptr;
    /*! Sub widget used to edit the grid style draw settings of the graphical object. */
    CWdgtGraphObjGridStyleProperties* m_pWdgtGridStyle = nullptr;

}; // class CWdgtGraphObjGroupProperties

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_DrawGraphObjGroupPropertiesWdgt_h
