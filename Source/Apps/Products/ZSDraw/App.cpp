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

#include "App.h"
#include "MainWindow.h"
#include "Test/Test.h"
#include "ZSDrawPluginInterface.h"

#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactories.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryConnectionLine.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryConnectionPoint.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryEllipse.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryGroup.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryLine.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryPixmap.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryPolygon.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryPolyline.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryRect.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactoryText.h"
#include "ZSIpcTrace/ZSIpcTrcServer.h"
#include "ZSSysGUI/ZSSysErrLogModel.h"
#include "ZSSys/ZSSysApp.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysErrLog.h"
#include "ZSSys/ZSSysErrResult.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysMath.h"
#include "ZSSys/ZSSysMsg.h"
#include "ZSSys/ZSSysRequestExecTree.h"
#include "ZSSys/ZSSysTime.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"

#include <QtCore/qdir.h>
#include <QtCore/qpluginloader.h>
#include <QtWidgets/qstyle.h>
#include <QtWidgets/qstylefactory.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;
using namespace ZS::Ipc;
using namespace ZS::Apps::Products::Draw;


/*******************************************************************************
class CApplication : public ZS::System::GUI::CGUIApp
*******************************************************************************/

/*==============================================================================
public: // class methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns the singleton instance of the application.

    @return Pointer to the application instance or nullptr if no instance
            exists or the instance is not of type CApplication.
*/
CApplication* CApplication::GetInstance()
//------------------------------------------------------------------------------
{
    return dynamic_cast<CApplication*>(QApplication::instance());
}

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Creates the application instance.

    Sets up organization and application names, the window icon, the error log
    and the trace server. Parses the command line arguments ("Test" creates the
    test instance, "Style" selects the Qt widget style, default is "Fusion") and
    registers the graphical object factories.

    @param [in] i_argc
        Number of command line arguments.
    @param [in] i_argv
        Array with the command line arguments.
    @param [in] i_strOrganizationName
        Name of the organization (used e.g. for the settings).
    @param [in] i_strOrganizationDomain
        Domain of the organization.
    @param [in] i_strAppName
        Name of the application.
*/
CApplication::CApplication(
    int i_argc,
    char* i_argv[],
    const QString& i_strOrganizationName,
    const QString& i_strOrganizationDomain,
    const QString& i_strAppName ) :
//------------------------------------------------------------------------------
    CGUIApp(i_argc,i_argv)
{
    setObjectName("theApp");
    if (thread()->objectName().isEmpty()) {
        thread()->setObjectName("GUIMain");
    }

    QCoreApplication::setOrganizationName(i_strOrganizationName);
    QCoreApplication::setOrganizationDomain(i_strOrganizationDomain);
    QCoreApplication::setApplicationName(i_strAppName);
    // On some desktop platforms (including Windows and Unix), the application name
    // (from QGuiApplication::applicationDisplayName) is added at the end of the
    // window title, if set. This is done by the QPA plugin, so it is shown to the user,
    // but isn't part of the windowTitle string. !! This is not desired !!
    //QGuiApplication::setApplicationDisplayName(i_strWindowTitle);

    QIcon iconApp;
    iconApp.addPixmap(QPixmap(":/ZS/App/ZeusSoft_32x32.png"));
    iconApp.addPixmap(QPixmap(":/ZS/App/ZeusSoft_48x48.png"));
    iconApp.addPixmap(QPixmap(":/ZS/App/ZeusSoft_64x64.png"));
    QApplication::setWindowIcon(iconApp);

    CErrLog::CreateInstance();

    m_pTrcServer = ZS::Trace::CIpcTrcServer::CreateInstance();
    m_pTrcServer->setCacheTrcDataIfNotConnected(true);
    m_pTrcServer->setCacheTrcDataMaxArrLen(1000);
    m_pTrcServer->recallAdminObjs();
    m_pTrcServer->startup();

    m_pTrcAdminObj = CTrcServer::GetTraceAdminObj("ZS::Apps::Products::Draw", "CApplication", objectName());

    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "ctor",
        /* strAddInfo   */ "" );

    QStringList strlstArgsPar;
    QStringList strlstArgsVal;
    ZS::System::parseAppArgs(i_argc, i_argv, strlstArgsPar, strlstArgsVal);

    QString strDesiredStyle = "Fusion";
    #if QT_VERSION >= 0x040501
    for (int idxArg = 0; idxArg < strlstArgsPar.length() && idxArg < strlstArgsVal.length(); idxArg++)
    #else
    for (int idxArg = 0; idxArg < strListArgsPar.size() && idxArg < strListArgsVal.size(); idxArg++)
    #endif
    {
        QString strArg = strlstArgsPar[idxArg];
        QString strVal = strlstArgsVal[idxArg];
        if (strArg.compare("Test",Qt::CaseInsensitive) == 0) {
            if (m_pTest == nullptr) m_pTest = new CTest();
        }
        else if (strArg.compare("Style",Qt::CaseInsensitive) == 0) {
            strDesiredStyle = strVal;
        }
    }

    QStringList strlstStyles = QStyleFactory::keys();
    QString strCurrentStyle;
    QStyle* pStyle = style();
    if (pStyle != nullptr) {
        strCurrentStyle = pStyle->name();
    }
    if (strCurrentStyle != strDesiredStyle) {
        if (strlstStyles.contains(strDesiredStyle, Qt::CaseInsensitive)) {
            QApplication::setStyle(QStyleFactory::create(strDesiredStyle));
        }
        else {
            QString strAddErrInfo = "Desired style '" + strDesiredStyle + "' is not available. "
                "Current style '" + strCurrentStyle + "' is used. "
                "Available styles are (" + strlstStyles.join(", ") + ")";
            SErrResultInfo errResultInfo(
                /* strNameSpace  */ NameSpace(),
                /* strClassName  */ ClassName(),
                /* strObjName    */ objectName(),
                /* strMthName    */ "ctor",
                /* result        */ EResult::EResultArgOutOfRange,
                /* severity      */ EResultSeverityError,
                /* strAddErrInfo */ strAddErrInfo);
            CErrLog::GetInstance()->addEntry(errResultInfo);
        }
    }
    //setStyleSheet(
    //    "QDoubleSpinBox:read-only { "
    //        "color: #7070F0;"
    //        "background-color: #F8F8F8; }"
    //    "QSpinBox:read-only { "
    //        "color: #7070F0;"
    //        "background-color: #F8F8F8; }"
    //    "QLineEdit:read-only { "
    //        "color: #7070F0;"
    //        "background-color: #F8F8F8; }");

    m_pDrawObjFactories = ZS::Draw::CObjFactories::createInstance();

    registerObjectFactories();
}

//------------------------------------------------------------------------------
/*! @brief Destroys the application instance.

    Saves the trace admin objects, destroys the object factories, unloads the
    plugins, deletes the main window and the test instance and finally releases
    the trace server and the error log.
*/
CApplication::~CApplication()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "dtor",
        /* strAddInfo   */ "" );

    m_pTrcServer->saveAdminObjs();

    ZS::Draw::CObjFactories::destroyInstance(m_pDrawObjFactories);

    //ZS::Draw::CObjFactories::releaseAllObjFactories();

    for (QPluginLoader* pPluginLoader : m_arpPluginLoaders) {
        pPluginLoader->unload();
        try {
            delete pPluginLoader;
        }
        catch (...) {
        }
        pPluginLoader = nullptr;
    }
    m_arpPluginLoaders.clear();

    try {
        delete m_pMainWindow;
    }
    catch (...) {
    }
    m_pMainWindow = nullptr;

    try {
        delete m_pTest;
    }
    catch (...) {
    }
    m_pTest = nullptr;

    // Please note that the trace server must be deleted after the application has been
    // destroyed and the main event loop has been quit. There might still be events (messages)
    // pending while the application is quit whose dtor will be called. If the message dtor
    // wants to output traces the server must still be alive. Otherwise the trace admin
    // objects referenced by the message dtor would have already been destroyed before the dtor
    // of the event (message) is called.

    mthTracer.onAdminObjAboutToBeReleased();
    CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObj);
    m_pTrcServer->saveAdminObjs();

    try {
        ZS::System::CTrcServer::ReleaseInstance();
    }
    catch (...) {
    }
    m_pTrcServer = nullptr;

    CErrLog::ReleaseInstance();
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! Registers (adds) the graphical object factories used in the application.

    Registers the standard shapes (line, rect, ellipse, polyline, polygon, text,
    pixmap, group) and the connection factories (connection point and line).
    Afterwards the plugins found in the directory "plugins/zsdraw" below the
    application directory are loaded and get the chance to register their own
    object factories. Plugins which cannot be loaded or which do not implement
    the draw plugin interface are reported to the error log and skipped.
*/
void CApplication::registerObjectFactories()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "registerObjectFactories",
        /* strAddInfo   */ "" );

    // Standard Shapes
    //----------------

    QPixmap pxmDrawStandardShapesLine16x16(":/ZS/Draw/GraphObjLine16x16.png");
    ZS::Draw::CObjFactories::addObjFactory(new ZS::Draw::CObjFactoryLine(pxmDrawStandardShapesLine16x16));
    QPixmap pxmDrawStandardShapesRect16x16(":/ZS/Draw/GraphObjRect16x16.png");
    ZS::Draw::CObjFactories::addObjFactory(new ZS::Draw::CObjFactoryRect(pxmDrawStandardShapesRect16x16));
    QPixmap pxmDrawStandardShapesEllipse16x16(":/ZS/Draw/GraphObjEllipse16x16.png");
    ZS::Draw::CObjFactories::addObjFactory(new ZS::Draw::CObjFactoryEllipse(pxmDrawStandardShapesEllipse16x16));
    QPixmap pxmDrawStandardShapesPolyline16x16(":/ZS/Draw/GraphObjPolyline16x16.png");
    ZS::Draw::CObjFactories::addObjFactory(new ZS::Draw::CObjFactoryPolyline(pxmDrawStandardShapesPolyline16x16));
    QPixmap pxmDrawStandardShapesPolygon16x16(":/ZS/Draw/GraphObjPolygon16x16.png");
    ZS::Draw::CObjFactories::addObjFactory(new ZS::Draw::CObjFactoryPolygon(pxmDrawStandardShapesPolygon16x16));
    QPixmap pxmDrawStandardShapesText16x16(":/ZS/Draw/GraphObjText16x16.png");
    ZS::Draw::CObjFactories::addObjFactory(new ZS::Draw::CObjFactoryText(pxmDrawStandardShapesText16x16));
    QPixmap pxmDrawGraphicsPixmap16x16(":/ZS/Draw/GraphObjPixmap16x16.png");
    ZS::Draw::CObjFactories::addObjFactory(new ZS::Draw::CObjFactoryPixmap(pxmDrawGraphicsPixmap16x16));
    QPixmap pxmEditGroup16x16(":/ZS/Draw/EditGroup16x16.png");
    ZS::Draw::CObjFactories::addObjFactory(new ZS::Draw::CObjFactoryGroup(pxmEditGroup16x16));

    // Connections
    //------------

    QPixmap pxmDrawConnectionPoint16x16(":/ZS/Draw/GraphObjConnectionPoint16x16.png");
    ZS::Draw::CObjFactories::addObjFactory(new ZS::Draw::CObjFactoryConnectionPoint(pxmDrawConnectionPoint16x16));
    QPixmap pxmDrawConnectionLine16x16(":/ZS/Draw/GraphObjConnectionLine16x16.png");
    ZS::Draw::CObjFactories::addObjFactory(new ZS::Draw::CObjFactoryConnectionLine(pxmDrawConnectionLine16x16));

    // Plugins
    //--------

    QDir dirPlugins(qApp->applicationDirPath() + "/plugins/zsdraw");
    QStringList strlstPlugins = dirPlugins.entryList(QDir::Files);

    for (const QString &strPluginFileName : strlstPlugins) {
        QString strAbsFilePath = dirPlugins.absoluteFilePath(strPluginFileName);
        QPluginLoader* pPluginLoader = new QPluginLoader(strAbsFilePath);
        QObject* pObjPluginLoader = pPluginLoader->instance();
        if (pObjPluginLoader == nullptr) {
            QString strAddErrInfo = "Plugin '" + strPluginFileName + "'could not be loaded. "
                + pPluginLoader->errorString();
            SErrResultInfo errResultInfo(
                /* strNameSpace  */ NameSpace(),
                /* strClassName  */ ClassName(),
                /* strObjName    */ objectName(),
                /* strMthName    */ "createObjFactories",
                /* result        */ EResult::EResultFileReadContent,
                /* severity      */ EResultSeverityWarning,
                /* strAddErrInfo */ strAddErrInfo);
            CErrLog::GetInstance()->addEntry(errResultInfo);
        }
        else {
            ZS::Draw::Plugins::IDrawPluginInterface* pDrawPluingInterface =
                qobject_cast<ZS::Draw::Plugins::IDrawPluginInterface*>(pObjPluginLoader);
            if (pDrawPluingInterface == nullptr) {
                QString strAddErrInfo = "Invalid plugin '" + strPluginFileName + "'. "
                    + "DrawPluginInterface not implemented.";
                SErrResultInfo errResultInfo(
                    /* strNameSpace  */ NameSpace(),
                    /* strClassName  */ ClassName(),
                    /* strObjName    */ objectName(),
                    /* strMthName    */ "createObjFactories",
                    /* result        */ EResult::EResultFileReadContent,
                    /* severity      */ EResultSeverityWarning,
                    /* strAddErrInfo */ strAddErrInfo);
                CErrLog::GetInstance()->addEntry(errResultInfo);
                pPluginLoader->unload();
                delete pPluginLoader;
                pPluginLoader = nullptr;
            }
            else {
                pDrawPluingInterface->createObjFactories();
                m_arpPluginLoaders.append(pPluginLoader);
            }
        }
    }
}

//------------------------------------------------------------------------------
/*! @brief Creates and shows the main window.

    If a test instance exists the main window is passed to the test and the
    test is started. Otherwise the given file is opened or, if the file name is
    empty, the page setup dialog is shown.

    The application is not quit automatically when the last window is closed.
    Instead onLastWindowClosed() is called.

    @param [in] i_strMainWindowTitle
        Title of the main window.
    @param [in] i_strFileName
        Name of the drawing file to be opened. May be empty.
*/
void CApplication::createAndShowMainWindow(
    const QString& i_strMainWindowTitle, const QString& i_strFileName)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "MainWindowTitle: " + i_strMainWindowTitle + ", FileName: " + i_strFileName;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "createAndShowMainWindow",
        /* strAddInfo   */ strMthInArgs );

    setQuitOnLastWindowClosed(false);

    QObject::connect(
        this, &CApplication::lastWindowClosed,
        this, &CApplication::onLastWindowClosed);

    m_pMainWindow = new CMainWindow(i_strMainWindowTitle, m_pTest);
    m_pMainWindow->show();

    if (m_pTest == nullptr) {
        if (i_strFileName.isEmpty()) {
            m_pMainWindow->showFilePageSetupDialog(true);
        }
        else {
            m_pMainWindow->setCurrentUsedFile(i_strFileName);
        }
    }
    else {
        m_pTest->setMainWindow(m_pMainWindow);
        m_pMainWindow->onActionDebugTestTriggered(false);
    }
}

//------------------------------------------------------------------------------
/*! @brief Loads a drawing from an XML file and saves it as PNG image.

    @param [in] i_strXmlFileName
        Name of the XML file containing the drawing.
    @param [in] i_strPngFileName
        Name of the PNG file to be created.

    @return Error result info. If loading the drawing or saving the image
            failed, the result is an error result.
*/
SErrResultInfo CApplication::convertXmlToPng(const QString& i_strXmlFileName, const QString& i_strPngFileName)
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "XmlFileName: " + i_strXmlFileName + ", PngFileName: " + i_strPngFileName;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "convertXmlToPng",
        /* strAddInfo   */ strMthInArgs );

    ZS::Draw::CDrawingScene drawingScene("DrawingScene");
    SErrResultInfo errResultInfo = drawingScene.load(i_strXmlFileName);
    if (!errResultInfo.isErrorResult()) {
        const ZS::Draw::CDrawingSize& drawingSize = drawingScene.drawingSize();
        QImage img(
            drawingSize.imageSizeInPixels().width(),
            drawingSize.imageSizeInPixels().height(),
            QImage::Format_ARGB32_Premultiplied);
        //img.fill(Qt::transparent);
        img.fill(Qt::white);
        QPainter painter(&img);
        drawingScene.render(&painter);
        painter.end();
        if (!img.save(i_strPngFileName)) {
            errResultInfo = ErrResultInfoError(
                "save", EResultFileWriteContent, "Could not save image to file " + i_strPngFileName);
        }
    }
    return errResultInfo;
}

/*==============================================================================
protected slots: // instance methods of system shutdown
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot called when the last window of the application has been closed.

    Quits the application by terminating the main event loop.
*/
void CApplication::onLastWindowClosed()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onLastWindowClosed",
        /* strAddInfo   */ "" );

    // Quit the application (terminate main event loop)
    quit();
}
