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

#ifndef ZSApps_TestIdxTree_App_h
#define ZSApps_TestIdxTree_App_h

#include <QtCore/qglobal.h>

#include "Test.h"

#include "ZSSysGUI/ZSSysGUIApp.h"
#include "ZSIpcTrace/ZSIpcTrcServer.h"

class QSettings;

namespace ZS::System
{
class CErrLog;
}

namespace ZS::Apps::Test::IdxTree
{
class CMainWindow;

//******************************************************************************
class CApplication : public ZS::System::GUI::CGUIApp
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "Apps::Test::IdxTree"; }
    static QString ClassName() { return "CApplication"; }
public: // class methods
    static CApplication* GetInstance();
public: // ctors and dtor
    CApplication(
        int&           i_argc,
        char*          i_argv[],
        const QString& i_strOrganizationName,
        const QString& i_strOrganizationDomain,
        const QString& i_strAppName,
        const QString& i_strWindowTitle );
    ~CApplication();
public: // instance methods
    CTest* getTest() { return m_pTest; }
    ZS::Trace::CIpcTrcServer* getTraceServer() { return m_pTrcServer; }
    CMainWindow* getMainWindow() { return m_pMainWindow; }
protected slots:
    void onLastWindowClosed();
protected slots:
    void onTestFinished( const ZS::Test::CEnumTestResult& i_result );
private: // instance members
    ZS::System::CErrLog*           m_pErrLog;
    bool                           m_bReqExecTreeGarbageCollectorEnabled;
    double                         m_fReqExecTreeGarbageCollectorInterval_s;
    double                         m_fReqExecTreeGarbageCollectorElapsed_s;
    ZS::System::CRequestExecTree*  m_pReqExecTree;
    ZS::Ipc::SServerHostSettings   m_trcServerHostSettings;
    ZS::System::STrcServerSettings m_trcServerSettings;
    ZS::Trace::CIpcTrcServer*      m_pTrcServer;
    CTest*                         m_pTest;
    CMainWindow*                   m_pMainWindow;
    bool                           m_bAutoStartTest;

}; // class CApplication

} // namespace ZS::Apps::Test::IdxTree

#endif // #ifndef ZSApps_TestIdxTree_App_h
