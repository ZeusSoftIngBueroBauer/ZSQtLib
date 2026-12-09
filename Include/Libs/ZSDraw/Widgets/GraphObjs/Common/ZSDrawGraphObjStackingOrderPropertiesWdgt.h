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

#ifndef ZSDraw_DrawGraphObjStackingOrderPropertiesWdgt_h
#define ZSDraw_DrawGraphObjStackingOrderPropertiesWdgt_h

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.h"

class QFont;

namespace ZS::System::GUI
{
class CComboBoxIconOnly;
}

namespace ZS::Draw
{
//******************************************************************************
class ZSDRAWDLL_API CWdgtGraphObjStackingOrderProperties : public CWdgtGraphObjPropertiesAbstract
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::Draw"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CWdgtGraphObjStackingOrderProperties"; }
public: // ctors and dtor
    CWdgtGraphObjStackingOrderProperties(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strNameSpace,
        const QString& i_strGraphObjType,
        const QString& i_strObjName,
        QWidget* i_pWdgtParent = nullptr);
    virtual ~CWdgtGraphObjStackingOrderProperties();
public: // instance methods
    void expand(bool i_bExpand);
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
    bool hasChanges() const override;
    void applySettings(bool i_bImmediatelyApplySettings = true) override;
protected: // overridables of base class CWdgtGraphObjPropertiesAbstract
    void fillEditControls() override;
protected slots:
    void onBtnCollapseClicked(bool i_bChecked = false);
protected slots:
    void onEdtStackingOrderZValueChanged(double i_fZValue);
    void onCmbStackingOrderMoveToFrontActivated(int i_idx);
    void onCmbStackingOrderMoveToBackActivated(int i_idx);
private: // auxiliary instance methods
    void updateEditStackingOrderZValue(double i_fZValue);
    void updateEditStackingOrderPredecessor(const QString& i_strPath);
    void updateEditStackingOrderSuccessor(const QString& i_strPath);
    void updateEditIndexInParentBranch(int i_idx);
protected: // instance methods (method tracing)
    void traceValues(ZS::System::CMethodTracer& i_mthTracer, ZS::System::EMethodDir i_mthDir, const QString& i_strFilter = "Common") const override;
private: // instance members
    int m_idxInParentBranch = -1;
    /*! Stacking order value of the item.
        All items are drawn in a defined, stable order, and this same order decides which items will
        receive mouse input first when you click on the scene. 
        An item's children are stacked on top of the parent, and sibling items are stacked by insertion
        order (i.e., in the same order that they were either added to the scene, or added to the same parent).
        If you add item A, and then B, then B will be on top of A. If you then add C, the items' stacking
        order will be A, then B, then C.
        For the graphical objects added both to the graphics scene and to the index tree of grahical objects,
        the stacking order value correspondens to the tree items index in the parent branch.
        When changing the stacking order for the item, not just the items got to be moved by invoking
        "QGraphicsItem::stackBefore" but also the tree item got to be moved correspondingly. */
    double m_fStackingOrderZValue = 0.0;
    QString m_strGraphObjPredecessor;
    QString m_strGraphObjSuccessor;
    /*! Widget containing the collapsible headline (icon, caption, separator
        line and collapse/expand button). */
    QWidget* m_pWdgtHeadline = nullptr;
    /*! Horizontal layout of m_pWdgtHeadline. */
    QHBoxLayout* m_pLytWdgtHeadline = nullptr;
    /*! Icon shown on m_pBtnCollapse while the settings widget is collapsed. */
    QPixmap m_pxmBtnDown;
    /*! Icon shown on m_pBtnCollapse while the settings widget is expanded. */
    QPixmap m_pxmBtnUp;
    /*! Button used to collapse or expand m_pWdgtTextStyleSettings. */
    QPushButton* m_pBtnCollapse = nullptr;
    /*! Label within the headline showing the text style icon. */
    QLabel* m_pLblHeadlineIcon = nullptr;
    /*! Label within the headline showing the caption "Text Style". */
    QLabel* m_pLblHeadline = nullptr;
    /*! Separator line within the headline. */
    ZS::System::GUI::CSepLine* m_pSepHeadline = nullptr;
    /*! Widget containing the grid of edit controls for the text style
        settings. May be hidden/shown via `expand`. */
    QWidget* m_pWdgtStackingOrderSettings = nullptr;
    /*! Grid layout arranging the labels and edit controls. */
    QGridLayout* m_pLytWdgtStackingOrderSettings = nullptr;
    /*! Label for ZValue. */
    QLabel* m_pLblStackingOrderZValue = nullptr;
    /*! Field to indicate and edit the ZValue. */
    QDoubleSpinBox* m_pEdtStackingOrderZValue = nullptr;
    /*! Actions combined in a combobox to move the selected item one item to front or on top of all items. */
    ZS::System::GUI::CComboBoxIconOnly* m_pCmbStackingOrderMoveToFront = nullptr;
    /*! Label for predecessor in stacking order of the items */
    QLabel* m_pLblStackingOrderPredecessor = nullptr;
    /*! Field to indicate the predecessor in stacking order of the item. */
    QLabel* m_pEdtStackingOrderPredecessor = nullptr;
    /*! Label for successor in stacking order of the items */
    QLabel* m_pLblStackingOrderSuccessor = nullptr;
    /*! Field to indicate the successor in stacking order of the item. */
    QLabel* m_pEdtStackingOrderSuccessor = nullptr;
    /*! Actions combined in a combobox to move the selected item one item to back or behind all items. */
    ZS::System::GUI::CComboBoxIconOnly* m_pCmbStackingOrderMoveToBack = nullptr;
    /*! Label for IndexInParentBranch. */
    QLabel* m_pLblIndexInParentBranch = nullptr;
    /*! Field to indicate the index of the item in its parent branch. */
    QLabel* m_pEdtIndexInParentBranch = nullptr;

}; // class CWdgtGraphObjStackingOrderProperties

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_DrawGraphObjStackingOrderPropertiesWdgt_h
