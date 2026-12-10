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

#ifndef ZSDraw_DrawGraphObjConnectionPointGeometryPropertiesWdgt_h
#define ZSDraw_DrawGraphObjConnectionPointGeometryPropertiesWdgt_h

#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjPropertiesAbstractWdgt.h"

namespace ZS
{
namespace System
{
namespace GUI
{
class CTableView;
}
}
namespace PhysVal
{
namespace GUI
{
class CEditPhysValtemDelegate;
}
}
namespace Draw
{
class CModelGraphObjConnectionPointGeometry;

//******************************************************************************
class ZSDRAWDLL_API CWdgtGraphObjConnectionPointGeometryProperties : public CWdgtGraphObjPropertiesAbstract
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::Draw"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CWdgtGraphObjConnectionPointGeometryProperties"; }
public: // ctors and dtor
    CWdgtGraphObjConnectionPointGeometryProperties(
        CDrawingScene* i_pDrawingScene,
        const QString& i_strNameSpace,
        const QString& i_strObjName);
    virtual ~CWdgtGraphObjConnectionPointGeometryProperties();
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
    CModelGraphObjConnectionPointGeometry* m_pModelGeometry = nullptr;

}; // class CWdgtGraphObjConnectionPointGeometryProperties

} // namespace Draw

} // namespace ZS

#endif // #ifndef ZSDraw_DrawGraphObjConnectionPointGeometryPropertiesWdgt_h
