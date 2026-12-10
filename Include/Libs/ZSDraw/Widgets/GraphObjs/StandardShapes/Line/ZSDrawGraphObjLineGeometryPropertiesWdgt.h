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

#ifndef ZSDraw_DrawGraphObjLineGeometryPropertiesWdgt_h
#define ZSDraw_DrawGraphObjLineGeometryPropertiesWdgt_h

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.h"

namespace ZS::System::GUI
{
class CTableView;
}

namespace ZS::PhysVal::GUI
{
class CEditPhysValtemDelegate;
}

namespace ZS::Draw
{
class CModelGraphObjLineGeometry;

//******************************************************************************
class ZSDRAWDLL_API CWdgtGraphObjLineGeometryProperties : public CWdgtGraphObjPropertiesAbstract
//******************************************************************************
{
    Q_OBJECT
public: // type definitions and constants
    static const QString c_strCoorPoint1;
    static const QString c_strCoorPoint2;
    static const QString c_strCoorCenter;
    static const QString c_strCoorWidth;
    static const QString c_strCoorHeight;
    static const QString c_strCoorLength;
    static const QString c_strCoorAngle;
    static const QString c_strCoorX;
    static const QString c_strCoorY;
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::Draw"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CWdgtGraphObjLineGeometryProperties"; }
public: // ctors and dtor
    CWdgtGraphObjLineGeometryProperties(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strNameSpace,
        const QString& i_strObjName);
    virtual ~CWdgtGraphObjLineGeometryProperties();
public: // instance methods
    void expand(bool i_bExpand);
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
    void setTreeEntry(ZS::System::CIdxTreeEntry* i_pTreeEntry) override;
public: // overridables of base class CWdgtGraphObjPropertiesAbstract
    bool hasErrors() const override;
    bool hasChanges() const override;
    void acceptChanges() override;
    void rejectChanges() override;
protected slots:
    void onBtnCollapseClicked(bool i_bChecked = false);
    void onBtnResizeRowsAndColumnsToContentsClicked(bool i_bChecked = false);
protected slots:
    void onModelGeometryContentChanged();
    //void onDlgEditPropertyDestroyed(QObject* i_pObj = nullptr);
private: // auxiliary instance methods
    //void registerEditPropertyDialog(ZS::PhysVal::GUI::CWdgtEditPhysVal* i_pEdtWidget);
protected: // overridables of base class QObject
    //bool eventFilter(QObject* i_pObjWatched, QEvent* i_pEv) override;
private: // instance members
    /*!< Headline with collapse button. */
    QWidget* m_pWdgtHeadline = nullptr;
    QHBoxLayout* m_pLytWdgtHeadline = nullptr;
    QPixmap m_pxmBtnDown;
    QPixmap m_pxmBtnUp;
    QPushButton* m_pBtnCollapse = nullptr;
    QLabel* m_pLblHeadlineIcon = nullptr;
    QLabel* m_pLblHeadline = nullptr;
    ZS::System::GUI::CSepLine* m_pSepHeadline = nullptr;
    /*!< Table View Widget. */
    QWidget* m_pWdgtGeometry = nullptr;
    QVBoxLayout* m_pLytWdgtGeometry = nullptr;
    QHBoxLayout* m_pLytLineTableViewButtons = nullptr;
    QPushButton* m_pBtnResizeRowsAndColumnsToContents = nullptr;
    QVBoxLayout* m_pLytGeometryTableView = nullptr;
    ZS::System::GUI::CTableView* m_pTableViewGeometry = nullptr;
    ZS::PhysVal::GUI::CEditPhysValtemDelegate* m_pEdtPhysValDelegateXVal = nullptr;
    ZS::PhysVal::GUI::CEditPhysValtemDelegate* m_pEdtPhysValDelegateYVal = nullptr;
    CModelGraphObjLineGeometry* m_pModelGeometry = nullptr;

}; // class CWdgtGraphObjLineGeometryProperties

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_DrawGraphObjLineGeometryPropertiesWdgt_h
