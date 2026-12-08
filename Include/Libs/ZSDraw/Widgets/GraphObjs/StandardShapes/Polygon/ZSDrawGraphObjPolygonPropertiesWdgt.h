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

#ifndef ZSDraw_DrawGraphObjPolygonPropertiesWdgt_h
#define ZSDraw_DrawGraphObjPolygonPropertiesWdgt_h

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.h"

namespace ZS::Draw
{
class CDrawingScene;
class CGraphObjPolygon;
class CWdgtGraphObjPolygonGeometryProperties;
class CWdgtGraphObjFillStyleProperties;
class CWdgtGraphObjLineStyleProperties;
class CWdgtGraphObjLabelsProperties;
class CWdgtGraphObjStackingOrderProperties;

//******************************************************************************
/*! @brief Widget used to view and modify all properties of a polygon or
           polyline graphical object (stacking order, labels, geometry, line
           style and, for polygons, also the fill style).

    The widget combines several sub widgets (CWdgtGraphObjStackingOrderProperties,
    CWdgtGraphObjLabelsProperties, CWdgtGraphObjPolygonGeometryProperties,
    CWdgtGraphObjLineStyleProperties and CWdgtGraphObjFillStyleProperties) and
    a combo box to switch the graphical object's type between polyline and
    polygon. Depending on the selected type the fill style sub widget is shown
    or hidden as a polyline does not use a fill style.
*/
class ZSDRAWDLL_API CWdgtGraphObjPolygonProperties : public CWdgtGraphObjPropertiesAbstract
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Draw"; }
    static QString ClassName() { return "CWdgtGraphObjPolygonProperties"; }
    enum class EWidget {
        StackingOrder,
        Labels,
        Geometry,
        LineStyle,
        FillStyle
    };
    static QString widgetName(EWidget i_widget);
public: // ctors and dtor
    CWdgtGraphObjPolygonProperties(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strObjName,
        bool i_bAddApplyResetButtons,
        QWidget* i_pWdgtParent = nullptr);
    virtual ~CWdgtGraphObjPolygonProperties();
public: // instance methods
    void expand(EWidget i_widget, bool i_bExpand);
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
    void setGraphObj(const QString& i_strKeyInTree) override;
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
    bool hasErrors() const override;
    bool hasChanges() const override;
    void acceptChanges() override;
    void rejectChanges() override;
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
    void fillEditControls() override;
protected: // overridables of base class CWdgtGraphObjPropertiesAbstract
    void onGraphObjNameChanged(CGraphObj* i_pGraphObj, const QString& i_strNameNew, const QString& i_strNameOld) override;
protected slots:
    void onWdgtStackingOrderContentChanged();
    void onCmbGraphObjTypeCurrentIndexChanged(int i_idx);
    void onWdgtLabelsContentChanged();
    void onWdgtGeometryContentChanged();
    void onWdgtLineStyleContentChanged();
    void onWdgtFillStyleContentChanged();
protected: // instance members
    /*! Widget containing the headline showing the path of the graphical object. */
    QWidget* m_pWdgtHeadLine = nullptr;
    /*! Horizontal layout arranging the controls within the headline widget. */
    QHBoxLayout* m_pLytHeadLine = nullptr;
    /*! Label showing the path of the graphical object as headline text. */
    QLabel* m_pLblHeadLine = nullptr;
    /*! Widget containing the graphical object type label and combo box. */
    QWidget* m_pWdgtGraphObjType = nullptr;
    /*! Horizontal layout arranging the controls within the graphical object type widget. */
    QHBoxLayout* m_pLytWdgtGraphObjType = nullptr;
    /*! Label captioning the graphical object type combo box ("Type:"). */
    QLabel* m_pLblGraphObjType = nullptr;
    /*! Combo box used to switch the graphical object's type between polyline and polygon. */
    QComboBox* m_pCmbGraphObjType = nullptr;
    /*!< Sub widget used to edit the stacking order of the object. */
    CWdgtGraphObjStackingOrderProperties* m_pWdgtStackingOrder = nullptr;
    /*! Sub widget used to edit the labels of the graphical object. */
    CWdgtGraphObjLabelsProperties* m_pWdgtLabels = nullptr;
    /*! Sub widget used to edit the geometry (points) of the polygon/polyline. */
    CWdgtGraphObjPolygonGeometryProperties* m_pWdgtGeometry = nullptr;
    /*! Sub widget used to edit the line style draw settings of the graphical object. */
    CWdgtGraphObjLineStyleProperties* m_pWdgtLineStyle = nullptr;
    /*! Sub widget used to edit the fill style draw settings of the graphical object (only used if the type is Polygon). */
    CWdgtGraphObjFillStyleProperties* m_pWdgtFillStyle = nullptr;

}; // class CWdgtGraphObjPolygonProperties

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_DrawGraphObjPolygonPropertiesWdgt_h
