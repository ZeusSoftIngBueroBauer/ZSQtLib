/*******************************************************************************

Copyright 2004 - 2023 by ZeusSoft, Ing. Buero Bauer, Germany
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

#ifndef ZSApps_TestIdxTree_MainWindow_h
#define ZSApps_TestIdxTree_MainWindow_h

#include "ZSSys/ZSSysDllMain.h"

#include <QtCore/qhash.h>
#include <QtWidgets/qmainwindow.h>

class QAction;
class QDockWidget;
class QFileDialog;
class QLabel;
class QMenu;
class QSettings;
class QStatusBar;
class QToolBar;

namespace ZS::System
{
class CIdxTree;
struct SErrResultInfo;
}

namespace ZS::System::GUI
{
class CWdgtIdxTree;
}

namespace ZS::Apps::Test::IdxTree
{
class CWidgetCentral;

//******************************************************************************
class CMainWindow : public QMainWindow
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static CMainWindow* GetInstance() { return s_pThis; } // singleton class
public: // ctors and dtor
    CMainWindow(
        const QString& i_strWindowTitle,
        QWidget* i_pWdgtParent = nullptr,
        Qt::WindowFlags i_wflags = Qt::WindowFlags());
    ~CMainWindow();
public: // instance methods
    ZS::System::GUI::CWdgtIdxTree* idxTreeWidget() { return m_pWdgtIdxTree; }
protected: // overridables of base class QWidget
    virtual void closeEvent( QCloseEvent* i_pEv ) override;
protected: // overridables of base class QObject
    virtual bool eventFilter( QObject* i_pObjWatched, QEvent* i_pEv ) override;
protected slots:
    void onActFileOpenTriggered();
    void onActFileSaveTriggered();
protected slots:
    void onActDebugErrLogTriggered();
    void onActDebugTrcServerTriggered();
    void onActDebugTrcAdminObjIdxTreeTriggered();
protected slots:
    void onTestIdxTreeAdded( ZS::System::CIdxTree* i_pIdxTree );
    void onTestIdxTreeDestroyed( QObject* i_pIdxTree );
protected slots:
    void onErrLogEntryAdded( const ZS::System::SErrResultInfo& i_errResultInfo );
    void onErrLogEntryChanged( const ZS::System::SErrResultInfo& i_errResultInfo );
    void onErrLogEntryRemoved( const ZS::System::SErrResultInfo& i_errResultInfo );
protected: // instance methods
    void updateErrorsStatus();
protected: // class members
    static CMainWindow* s_pThis; // singleton class
protected: // instance members
    QSettings* m_pSettingsFile = nullptr;
    QMenu* m_pMnuFile = nullptr;
    QToolBar* m_pToolBarFile = nullptr;
    QAction* m_pActFileOpen = nullptr;
    QAction* m_pActFileSave = nullptr;
    QAction* m_pActFileQuit = nullptr;
    QMenu* m_pMnuView = nullptr;
    QAction* m_pActViewDockWdgtTrcAdmObjTree = nullptr;
    QMenu* m_pMnuDebug = nullptr;
    QAction* m_pActDebugErrLog = nullptr;
    QAction* m_pActDebugTrcServer = nullptr;
    QAction* m_pActDebugTrcAdminObjIdxTree = nullptr;
    QMenu* m_pMnuInfo = nullptr;
    QAction* m_pActInfoVersion = nullptr;
    QStatusBar* m_pStatusBar = nullptr;
    QLabel* m_pLblErrors = nullptr;
    CWidgetCentral* m_pWdgtCentral = nullptr;
    QDockWidget* m_pDockWdgtIdxTree = nullptr;
    ZS::System::GUI::CWdgtIdxTree* m_pWdgtIdxTree = nullptr;
    QFileDialog* m_pDlgFile = nullptr;

}; // class CMainWindow

} // namespace ZS::Apps::Test::IdxTree

#endif // #ifndef ZSApps_TestIdxTree_MainWindow_h
