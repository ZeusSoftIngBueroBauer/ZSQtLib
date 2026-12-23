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

#ifndef ZSTestGUI_TestStepIdxTreeWdgt_h
#define ZSTestGUI_TestStepIdxTreeWdgt_h

#include "ZSTestGUI/ZSTestGUIDllMain.h"
#include "ZSTest/ZSTest.h"
#include <QtWidgets/qwidget.h>

class QGroupBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QSplitter;
class QTreeView;
class QHBoxLayout;
class QVBoxLayout;

namespace ZS::System
{
class CIdxTreeEntry;
}

namespace ZS::Test
{
class CTestStep;
}

namespace ZS::Test::GUI
{
class CTestStepsIdxTreeModel;
class CWdgtTestStep;

//******************************************************************************
class ZSTESTGUIDLL_API CWdgtIdxTreeTestSteps : public QWidget
//******************************************************************************
{
    Q_OBJECT
public: // type definitions and constants
    enum class EViewMode {
        NavPanelOnly            = 0,
        NavPanelAndLeaveContent = 1,
        Count,
        Undefined
    };
    static QString viewMode2Str( EViewMode i_eVal, int i_alias = ZS::System::EEnumEntryAliasStrName );
    static QPixmap viewMode2Pixmap( EViewMode i_eVal, const QSize& i_sz = QSize(24,24));
public: // ctors and dtor
    CWdgtIdxTreeTestSteps(
        CTest* i_pTest,
        QWidget* i_pWdgtParent = nullptr,
        Qt::WindowFlags i_wflags = Qt::WindowFlags());
    virtual ~CWdgtIdxTreeTestSteps();
public: // instance methods
    QTreeView* treeView() { return m_pTreeViewTestSteps; }
public: // instance methods
    void setViewMode( EViewMode i_viewMode );
    EViewMode viewMode() const { return m_viewMode; }
protected slots:
    void onBtnStartClicked( bool i_bChecked = true );
    void onBtnStepClicked( bool i_bChecked = true );
    void onBtnPauseClicked( bool i_bChecked = true );
    void onBtnStopClicked( bool i_bChecked = true );
protected slots:
    void onBtnViewModeClicked( bool i_bChecked );
    void onBtnTreeViewResizeRowsAndColumnsToContentsClicked( bool i_bChecked );
    void onBtnTreeViewExpandAllClicked( bool i_bChecked );
    void onBtnTreeViewCollapseAllClicked( bool i_bChecked );
protected slots:
    void onEdtTestStepIntervalEditingFinished();
protected slots:
    void onTestStateChanged( const ZS::Test::CEnumTestState& i_state );
    void onTestRunModeChanged( const ZS::System::CEnumRunMode& i_runMode );
    void onCurrentTestStepChanged( ZS::Test::CTestStep* i_pTestStep );
    void onTestStepIntervalChanged( int i_iInterval_ms );
protected slots:
    void onTreeViewTestStepsExpanded( const QModelIndex& i_iModelIdx );
    void onTreeViewTestStepsSelectionModelCurrentRowChanged( const QModelIndex& i_modelIdxCurr, const QModelIndex& i_modelIdxPrev );
private: // auxiliary methods
    CTestStep* getSelectedTestStep() const;
protected: // instance members
    QString m_strSettingsKey;
    CTest* m_pTest = nullptr;
    EViewMode m_viewMode = EViewMode::NavPanelOnly;
    QSize m_szBtns;
    QVBoxLayout* m_pLytMain = nullptr;
    QHBoxLayout* m_pLytHeadLine = nullptr;
    QPushButton* m_pBtnStart = nullptr;
    QPushButton* m_pBtnStep = nullptr;
    QPushButton* m_pBtnPause = nullptr;
    QPushButton* m_pBtnStop = nullptr;
    QPushButton* m_pBtnViewMode = nullptr;
    QPushButton* m_pBtnTreeViewResizeRowsAndColumnsToContents = nullptr;
    QPushButton* m_pBtnTreeViewExpandAll = nullptr;
    QPushButton* m_pBtnTreeViewCollapseAll = nullptr;
    QLabel* m_pLblTestStepIntervalInMs = nullptr;
    QLineEdit* m_pEdtTestStepIntervalInMs = nullptr;
    QLabel* m_pLblTestStepCurr = nullptr;
    QLineEdit* m_pEdtTestStepCurr = nullptr;
    CTestStepsIdxTreeModel* m_pTestStepsModel = nullptr;
    QSplitter* m_pSplitter = nullptr;
    QTreeView* m_pTreeViewTestSteps = nullptr;
    QGroupBox* m_pGrpWdgtTestStep = nullptr;
    QVBoxLayout* m_pLytGrpWdgtTestStep = nullptr;
    CWdgtTestStep* m_pWdgtTestStep = nullptr;

}; // class CWdgtIdxTreeTestSteps

} // namespace ZS::Test::GUI

#endif // #ifndef ZSTestGUI_TestStepIdxTreeWdgt_h
