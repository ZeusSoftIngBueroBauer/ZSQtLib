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

#ifndef ZSDraw_GraphObjPropertiesAbstractWdgt_h
#define ZSDraw_GraphObjPropertiesAbstractWdgt_h

#include "ZSDraw/Common/ZSDrawingSize.h"
#include "ZSDraw/Common/ZSDrawPhysValRect.h"
#include "ZSDraw/Common/ZSDrawSettings.h"

#include <QtWidgets/qwidget.h>

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QFontComboBox;
class QGroupBox;
class QLabel;
class QLineEdit;
class QListView;
class QPushButton;
class QSettings;
class QSpinBox;
class QStandardItemModel;
class QGridLayout;
class QHBoxLayout;
class QVBoxLayout;

namespace ZS::System
{
class CTrcAdminObj;
}

namespace ZS::System::GUI
{
class CSepLine; // as often used forward declaration here in base widget
}

namespace ZS::PhysVal
{
class CPhysVal;
}

namespace ZS::PhysVal::GUI
{
class CWdgtEditPhysVal;
}

namespace ZS::Draw
{
class CDrawingScene;
class CGraphObj;

//******************************************************************************
/*! @brief Abstract base class for widgets showing and editing the properties
           of a graphical object (or the drawing view itself) managed within
           a drawing scene.

    Derived classes implement the editing controls specific to the respective
    graphical object type (e.g. lines, rectangles, ellipses, text, groups,
    connection points or connection lines) while this base class provides the
    common infrastructure such as:
    - Tracking the graphical object to be edited via its unique key in the index tree.
    - Applying ("Apply") or discarding ("Reset") pending changes made to the
      edit controls (`acceptChanges`, `rejectChanges`, `hasChanges`,
      `hasErrors`).
    - Reacting to changes of the drawing scene's drawing size or draw
      settings as well as to changes of the edited graphical object itself
      (type, selection state, geometry, draw settings) and updating the edit
      controls accordingly.
    - Emitting the `contentChanged` signal whenever the edited content
      changes.

    The visibility state of several optional sub widgets (labels, geometry,
    line style, fill style, text style) is remembered across changes of the
    edited object's type by means of static class members, so that the user's
    choice of expanded/collapsed sections is preserved.
*/
class ZSDRAWDLL_API CWdgtGraphObjPropertiesAbstract : public QWidget
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Draw"; }
    static QString ClassName() { return "CWdgtGraphObjPropertiesAbstract"; }
public: // ctors and dtor
    CWdgtGraphObjPropertiesAbstract(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strNameSpace,
        const QString& i_strGraphObjType,
        const QString& i_strClassName,
        const QString& i_strObjName,
        QWidget* i_pWdgtParent = nullptr);
    virtual ~CWdgtGraphObjPropertiesAbstract();
protected: // ctor auxiliary methods
    QWidget* createButtonsLineWidget();
signals:
    /*! This signal is emitted if the indicated content has been changed. */
    void contentChanged();
public: // overridables
    virtual void setGraphObj(const QString& i_strKeyInTree);
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
    virtual bool hasErrors() const;
    virtual bool hasChanges() const;
    virtual void acceptChanges();
    virtual void rejectChanges();
    virtual void applySettings(bool i_bImmediatelyApplySettings = true);
protected slots: // overridables
    virtual void onBtnApplyClicked(bool i_bChecked = false);
    virtual void onBtnResetClicked(bool i_bChecked = false);
protected: // overridables
    virtual void fillEditControls();
    virtual void updateButtonsEnabled();
protected slots: // overridables
    virtual void onDrawingSceneDrawingSizeChanged(const CDrawingSize& i_drawingSize);
    virtual void onDrawingSceneDrawSettingsChanged(const CDrawSettings& i_drawSettings);
protected slots: // overridables
    virtual void onGraphObjAboutToBeDestroyed(CGraphObj* i_pGraphObj);
    virtual void onGraphObjNameChanged(CGraphObj* i_pGraphObj, const QString& i_strNameNew, const QString& i_strNameOld);
    virtual void onGraphObjKeyInTreeChanged(CGraphObj* i_pGraphObj, const QString& i_strKeyInTreeNew, const QString& i_strKeyInTreeOld);
    virtual void onGraphObjIndexInParentBranchChanged(CGraphObj* i_pGraphObj, int i_idxNew, int i_idxOld);
    virtual void onGraphObjStackingOrderZValueChanged(CGraphObj* i_pGraphObj, double i_fZValue);
    virtual void onGraphObjStackingOrderChanged(CGraphObj* i_pGraphObj, CGraphObj* i_pGraphObjPredecessor, CGraphObj* i_pGraphObjSuccessor);
    virtual void onGraphObjTypeChanged(CGraphObj* i_pGraphObj, EGraphObjType i_graphObjType);
    virtual void onGraphObjSelectedChanged(CGraphObj* i_pGraphObj, bool i_bIsSelected);
    virtual void onGraphObjGeometryOnSceneChanged(CGraphObj* i_pGraphObj, bool i_bParentOfParentChanged = false);
    virtual void onGraphObjDrawSettingsChanged(CGraphObj* i_pGraphObj);
protected: // instance methods (method tracing)
    void emit_contentChanged();
    virtual void traceValues(ZS::System::CMethodTracer& i_mthTracer, ZS::System::EMethodDir i_mthDir, const QString& i_strFilter = "Common") const;
protected: // class members
    /*!< Class variable to store the current state of the stacking order widget.
         Used to restore the widget state after changing node types. */
    static bool s_bWdgtStackingOrderVisible;
    /*!< Class variable to store the current state of the labels widget.
         Used to restore the widget state after changing node types. */
    static bool s_bWdgtLabelsVisible;
    /*!< Class variable to store the current state of the geometry widget.
         Used to restore the widget state after changing node types. */
    static bool s_bWdgtGeometryVisible;
    /*!< Class variable to store the current state of the line style widget.
         Used to restore the widget state after changing node types. */
    static bool s_bWdgtLineStyleVisible;
    /*!< Class variable to store the current state of the fill style widget.
         Used to restore the widget state after changing node types. */
    static bool s_bWdgtFillStyleVisible;
    /*!< Class variable to store the current state of the text style widget.
         Used to restore the widget state after changing node types. */
    static bool s_bWdgtTextStyleVisible;
protected: // instance members
    /*!< Pointer to drawing scene. */
    CDrawingScene* m_pDrawingScene = nullptr;
    /*!< Unique key of the graphical to be edited. Stored and set as key string to also
         support changing geometry of CDrawingView. */
    QString m_strKeyInTree;
    /*!< If the unique key is set the drawing scene is queried to get the pointer to
         graphical object which should be edited. */
    CGraphObj* m_pGraphObj = nullptr;
    /*!< Current graphical object type of the edited object. This member together with
         m_graphObjTypePrev may be used by derived classed to decide whether the current
         object type has also been changed when the object to be edited is changed.
         Not all of the edit controls need to be filled with new settings if the type does
         not change. E.g. the combo box with the different possible anchor types for labels
         don't need to refilled with new items if the type does not changed. */
    EGraphObjType m_graphObjTypeCurr = EGraphObjTypeUndefined;
    /*!< This member together with m_graphObjTypeCurr may be used by derived classed to
         decide whether the current object type has also been changed when the object to be
         edited is changed. After fillEditControls has been called the member
         m_graphObjTypePrev is set to m_graphObjTypeCurr. */
    EGraphObjType m_graphObjTypePrev = EGraphObjTypeUndefined;
    /*!< Flag to filter the indicated properties to the selected state of the graphical object.
         This flag is set to false as default. If the property widget has to react on
         "selectedChanged" signal the flag has to be set in the constructor of the derived class.
         If set to true the widget connects to the "selectedChanged" signal of the graphical object. */
    bool m_bContentUpdateOnSelectedChanged = false;
    /*!< Flag to filter the indicated properties to the geometry of the graphical object.
         This flag is set to false as default. If the property widget has to react on
         "selectedChanged" signal the flag has to be set in the constructor of the derived class.
         If set to true the widget connects to the "geometryOnSceneChanged" signal of the graphical object. */
    bool m_bContentUpdateOnGeometryChanged = false;
    /*!< Flag to filter the indicated properties to the draw settings of the graphical object.
         This flag is set to false as default. If the property widget has to react on
         "drawSettingsChanged" signal the flag has to be set in the constructor of the derived class.
         If set to true the widget connects to the "drawSettingsChanged" signal of the graphical object. */
    bool m_bContentUpdateOnDrawSettingsChanged = false;
    /*!< Flag to indicate that the content of an edit control has been changed while the "contentChanged"
         signal was blocked by the "contentChanged" counter. */
    bool m_bContentChanged = false;
    /*!< Counts how ofter the "contentChanged" signal has been blocked. A value greater than 0
         for the counter means that the signal "contentChanged" should not be emitted. Instead
         the flag m_bContentChanged should be set to true.
         If the counter is decremented and reaches 0 the flag "m_bContentChanged" is checked and
         the signal "contentChanged" is emitted if the flag is set. */
    int m_iContentChangedSignalBlockedCounter = 0;
    /*!< Flag to indicate whether the widget is connected to the drawingSizeChanged signal of
         the drawing scene to avoid multiple connections or disconnections if not connected. */
    bool m_bDrawingSceneDrawingSizeChangedSignalConnected = false;
    /*!< Flag to indicate whether the widget is connected to the drawSettingsChanged signal of
         the drawing scene to avoid multiple connections or disconnections if not connected. */
    bool m_bDrawingSceneDrawSettingsChangedSignalConnected = false;
    /*!< Main Layout for the Edit Controls. */
    QVBoxLayout* m_pLyt = nullptr;
    /*!<  As several property widgets may be combined in a parent widget (the GraphObjLine
          property widget contains property widgets to modify Labels, Geometry and LineStyle)
          those widgets should be organized in a grid layout with equal column widths.
          The columns should have the same spacing which is defined here. */
    int m_cxSpacing = 5;
    /*!<  As several property widgets may be combined in a parent widget (the GraphObjLine
          property widget contains property widgets to modify Labels, Geometry and LineStyle)
          those widgets should be organized in a grid layout with equal column widths.
          The columns should have the same size or at least the columns should be aligned.
          For this the following member contains a list with predefined column widths which
          may be used by the derived property widgets.
          To apply the layout to the grid layout use the following code in the constructor
          of the derived classes:

            for (int idxClm = 0; idxClm < m_ariClmWidths.size(); ++idxClm) {
                m_pGridLayout->setColumnMinimumWidth(idxClm, m_ariClmWidths[idxClm]);
            }
            m_pGridLayout->setColumnStretch(m_ariClmWidths.size(), 1);

          Example of the grid Layout used by the TextStyle widget:
             |     0    |1| 2 |3|  4  |5| 6    |7| 8    |9|  10   | 
           --+----------+-+---+-+-----+-+------+-+------+-+-------+----
           0 |Font:     | |   | |Font          | |Size  | |Color  |<-->
           1 |Effects:  | |   | |Bold | |Kursiv| |UnderL| |StrikeT|<--> */
    QVector<int> m_ariClmWidths;
    /*!< Widget containing the buttons. */
    QWidget* m_pWdgtButtons = nullptr;
    /*!< Layout for the widget containing the buttons. */
    QHBoxLayout* m_pLytWdgtButtons = nullptr;
    /*!< Apply button. */
    QPushButton* m_pBtnApply = nullptr;
    /*!< Reset button. */
    QPushButton* m_pBtnReset = nullptr;
    /*!< Trace admin object for method tracing. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CWdgtGraphObjPropertiesAbstract

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjPropertiesAbstractWdgt_h
