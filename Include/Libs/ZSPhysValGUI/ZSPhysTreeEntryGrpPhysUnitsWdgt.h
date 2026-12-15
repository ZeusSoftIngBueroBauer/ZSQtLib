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

#ifndef ZSPhysValGUI_PhysTreeEntryGrpPhysUnitsWdgt_h
#define ZSPhysValGUI_PhysTreeEntryGrpPhysUnitsWdgt_h

#include "ZSPhysValGUI/ZSPhysTreeEntryAbstractWdgt.h"

class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QSplitter;
class QTableView;
class QHBoxLayout;
class QVBoxLayout;

namespace ZS::PhysVal::GUI
{
class CModelPhysUnitsGrp;
class CModelUnitFctConvertRefVals;

//******************************************************************************
class ZSPHYSVALGUIDLL_API CWdgtPhysUnitsGrp : public CWdgtAbstractTreeEntry
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::PhysVal::GUI"; }
    static QString ClassName() { return "CWdgtPhysUnitsGrp"; }
public: // ctors and dtor
    CWdgtPhysUnitsGrp(QWidget* i_pWdgtParent = nullptr);
    virtual ~CWdgtPhysUnitsGrp();
public: // overridables of base class CWdgtAbstractTreeEntry
    virtual void setKeyInTreeOfRootEntry( const QString& i_strKeyInTree ) override;
    virtual void resizeToContents() override;
protected slots:
    void onBtnTableViewRefValsResizeToContentsClicked( bool i_bChecked );
    void onBtnTableViewUnitsGrpResizeToContentsClicked( bool i_bChecked );
    void onCmbViewModeCurrentIndexChanged( int i_idx );
protected: // instance methods
    void updateTableView();
protected: // instance members
    QSize m_szBtns;
    QVBoxLayout* m_pLyt = nullptr;
    QHBoxLayout* m_pLytSIUnit = nullptr;
    QLabel* m_pLblSIUnit = nullptr;
    QLineEdit* m_pEdtSIUnit = nullptr;
    QHBoxLayout* m_pLytFormulaSymbol = nullptr;
    QLabel* m_pLblFormulaSymbol = nullptr;
    QLineEdit* m_pEdtFormulaSymbol = nullptr;
    QHBoxLayout* m_pLytIsPowerRelated = nullptr;
    QLabel* m_pLblIsPowerRelated = nullptr;
    QCheckBox* m_pChkIsPowerRelated = nullptr;
    // Table views
    QSplitter* m_pSplTableViews = nullptr;
    // Table view with reference values
    QWidget* m_pWdgtTableViewRefVals = nullptr;
    QVBoxLayout* m_pLytTableViewRefVals = nullptr;
    QHBoxLayout* m_pLytHeadlineRefVals = nullptr;
    QLabel* m_pLblHeadlineRefVals = nullptr;
    QPushButton* m_pBtnTableViewRefValsResizeToContents = nullptr;
    CModelUnitFctConvertRefVals* m_pModelRefVals = nullptr;
    QTableView* m_pTableViewRefVals = nullptr;
    // Table view with the units of the units group
    QWidget* m_pWdgtTableViewUnitsGrp = nullptr;
    QVBoxLayout* m_pLytTableViewUnitsGrp = nullptr;
    QHBoxLayout* m_pLytHeadlineUnitsGrp = nullptr;
    QLabel* m_pLblHeadlineUnitsGrp = nullptr;
    QLabel* m_pLblViewModeUnitsGrp = nullptr;
    QComboBox* m_pCmbViewModeUnitsGrp = nullptr;
    QPushButton* m_pBtnTableViewUnitsGrpResizeToContents = nullptr;
    CModelPhysUnitsGrp* m_pModelUnitsGrp = nullptr;
    QTableView* m_pTableViewUnitsGrp = nullptr;

}; // class CWdgtPhysUnitsGrp

} // namespace ZS::System::GUI

#endif // #ifndef ZSPhysValGUI_PhysTreeEntryGrpPhysUnitsWdgt_h
