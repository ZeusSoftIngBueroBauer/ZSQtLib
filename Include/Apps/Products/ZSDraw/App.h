/*******************************************************************************

Copyright 2004 - 2020 by ZeusSoft, Ing. Buero Bauer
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

#ifndef ZSApps_Draw_App_h
#define ZSApps_Draw_App_h

#include <QtCore/qglobal.h>

#include "ZSSysGUI/ZSSysGUIApp.h"
#include "ZSIpcTrace/ZSIpcTrcServer.h"
#include "ZSIpc/ZSIpcSrvCltMsg.h"
#include "ZSSys/ZSSysRequestQueue.h"

class QPluginLoader;

namespace ZS::System
{
class CTrcAdminObj;
class CIpcTrcServer;
}
namespace ZS::Draw
{
class CObjFactories;
}

namespace ZS::Apps::Products::Draw
{
class CMainWindow;
class CTest;

//******************************************************************************
/*! @brief Main application class of the ZS Draw product.

    The class is derived from ZS::System::GUI::CGUIApp and is the central
    instance of the ZS Draw application. It is responsible for:

    - Initializing the application (organization and application name, window
      icon, Qt widget style) and creating the error log and the trace server.
    - Creating the drawing object factories and registering the standard shapes,
      the connection objects and the factories provided by the plugins found in
      the directory "plugins/zsdraw".
    - Creating and showing the main window and, if requested, the test instance.
    - Converting a drawing stored in an XML file to a PNG image without showing
      a GUI.
    - Terminating the application when the last window has been closed and
      releasing all resources on shutdown.

    The one and only instance of the class can be accessed by GetInstance().
*/
class CApplication : public ZS::System::GUI::CGUIApp
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "Apps::Products::Draw"; }
    static QString ClassName() { return "CApplication"; }
public: // class methods
    static CApplication* GetInstance();
public: // ctors and dtor
    CApplication(
        int i_argc,
        char* i_argv[],
        const QString& i_strOrganizationName,
        const QString& i_strOrganizationDomain,
        const QString& i_strAppName );
    ~CApplication();
public: // instance methods
    void registerObjectFactories();
    void createAndShowMainWindow(
        const QString& i_strMainWindowTitle,
        const QString& i_strFileName);
    ZS::System::SErrResultInfo convertXmlToPng(const QString& i_strXmlFileName, const QString& i_strPngFileName);
protected slots: // instance methods of system shutdown
    void onLastWindowClosed();
protected: // instance members
    /*! Trace server used to trace method calls and to provide the trace admin objects.
        Created in the ctor and released in the dtor. */
    ZS::Trace::CIpcTrcServer* m_pTrcServer = nullptr;
    /*! Test instance. Only created if the application is started with the argument "Test",
        otherwise nullptr. Owned by the application. */
    CTest* m_pTest = nullptr;
    /*! Instance of the draw object factories, which manages the factories for
        creating graphical objects. Created in the ctor and destroyed in the dtor. */
    ZS::Draw::CObjFactories* m_pDrawObjFactories = nullptr;
    /*! List of the plugin loaders for the plugins found in "plugins/zsdraw".
        The plugins are unloaded and the loaders deleted in the dtor. */
    QList<QPluginLoader*> m_arpPluginLoaders;
    /*! Main window of the application. Created by createAndShowMainWindow()
        and owned by the application. */
    CMainWindow* m_pMainWindow = nullptr;
    /*! Trace admin object used to trace the method calls of the application.
        Released in the dtor. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CApplication

} // namespace ZS::Apps::Products::Draw

#endif // #ifndef ZSApps_Draw_App_h
