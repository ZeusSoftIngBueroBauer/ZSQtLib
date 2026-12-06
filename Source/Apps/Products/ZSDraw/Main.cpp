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

#include "ZSSys/ZSSysApp.h"
#include "ZSSys/ZSSysTrcServer.h"
#include "ZSSys/ZSSysVersion.h"
#include "ZSSysGUI/ZSSysLastUsedFileDlg.h"

#include <QtCore/qfileinfo.h>

#include "ZSSys/ZSSysMemLeakDump.h"


/*******************************************************************************
Entry point for the DLL application.
*******************************************************************************/

//------------------------------------------------------------------------------
/*! @brief Entry point of the ZS Draw application.

    Parses the command line arguments and either converts a drawing from XML to
    PNG (without showing a GUI) or starts the interactive drawing application.

    Supported command line arguments:
    - `Test`:
        Starts the application in test mode. The dialog to open the most recently
        used files is skipped.
    - `ConvertXmlToPng`:
        Converts the drawing given by `XmlFile` into a PNG image and exits.
        Requires `XmlFile`.
    - `XmlFile=<XmlFileName>`:
        Name of the XML file to be converted. The extension ".xml" is appended
        if missing.
    - `PngFile=<PngFileName>`:
        Name of the PNG file to be created. If omitted, the name of the XML file
        is used. The extension ".png" is appended if missing.

    Without `ConvertXmlToPng` and `Test` the dialog to open the most recently
    used files is shown before the main window is created.

    @param [in] i_argc
        Number of command line arguments.
    @param [in] i_argv
        Array with the command line arguments.

    @return Exit code of the application.
        - 0: Application (or conversion) finished successfully.
        - -1: Invalid arguments, the application could not be created or the
              conversion failed.
        - Otherwise: the result of the Qt event loop (`QApplication::exec`).
*/
int main( int i_argc, char* i_argv[] )
//------------------------------------------------------------------------------
{
    int iAppResult = 0;

    // Parse command arguments
    //------------------------

    QStringList strlstArgsPar;
    QStringList strlstArgsVal;
    ZS::System::parseAppArgs(i_argc, i_argv, strlstArgsPar, strlstArgsVal);

    bool bTest = false;
    bool bConvertXmlToPng = false;
    QString strXmlFileName;
    QString strPngFileName;
    for (int idxArg = 0; idxArg < strlstArgsPar.size(); idxArg++) {
        QString strArg = strlstArgsPar[idxArg];
        QString strVal = strlstArgsVal[idxArg];
        if (strArg.compare("Test",Qt::CaseInsensitive) == 0) {
            bTest = true;
        }
        else if (strArg.compare("ConvertXmlToPng",Qt::CaseInsensitive) == 0) {
            bConvertXmlToPng = true;
        }
        else if (strArg.compare("XmlFile",Qt::CaseInsensitive) == 0) {
            strXmlFileName = strVal;
        }
        else if (strArg.compare("PngFile",Qt::CaseInsensitive) == 0) {
            strPngFileName = strVal;
        }
    }

    // Check the command arguments
    //----------------------------

    if (bConvertXmlToPng) {
        if (strXmlFileName.isEmpty()) {
            fprintf(stderr, "Error: Argument \"ConvertXmlToPng\" requires the argument \"XmlFile\" to be specified.\n");
            fprintf(stderr, "Usage: ConvertXmlToPng XmlFile=<XmlFileName> [PngFile=<PngFileName>]\n");
            return -1;
        }
        if (strPngFileName.isEmpty()) {
            strPngFileName = strXmlFileName;
        }
        if (!strXmlFileName.endsWith(".xml", Qt::CaseInsensitive)) {
            strXmlFileName += ".xml";
        }
        if (strPngFileName.endsWith(".xml", Qt::CaseInsensitive)) {
            strPngFileName.remove(strPngFileName.length() - 4, 4);
        }
        if (!strPngFileName.endsWith(".png", Qt::CaseInsensitive)) {
            strPngFileName += ".png";
        }
        QFileInfo fileInfoXml(strXmlFileName);
        if (!fileInfoXml.exists() || !fileInfoXml.isFile()) {
            fprintf(stderr, "Error: XmlFile \"%s\" does not exist.\n", qPrintable(fileInfoXml.absoluteFilePath()));
            return -1;
        }
    }

    // Create and start application
    //-----------------------------

    ZS::Apps::Products::Draw::CApplication* pApp;

    try {
        pApp = new ZS::Apps::Products::Draw::CApplication(
            /* argc                  */ i_argc,
            /* argv                  */ i_argv,
            /* strOrganizationName   */ "ZeusSoft",
            /* strOrganizationDomain */ "ZeusSoft.de",
            /* strAppName            */ "ZSAppDraw" );
    }
    catch (...) {
        return -1;
    }

    if (bConvertXmlToPng) {
        ZS::System::SErrResultInfo errResultInfo = pApp->convertXmlToPng(strXmlFileName, strPngFileName);
        delete pApp;
        pApp = nullptr;
        if (errResultInfo.isErrorResult()) {
            fprintf(stderr, "Error: %s", + qPrintable(errResultInfo.toString()));
        }
        return errResultInfo.isErrorResult() ? -1 : 0;
    }

    // Open most recently used files
    //------------------------------

    QString strMainWindowTitle = "ZS Draw";

    ZS::System::SLastUsedFile lastUsedFile;
    int iDlgOpenLastUsedFileResult = QDialog::Rejected;

    if (!bTest) {
        ZS::System::GUI::CDlgOpenLastUsedFile* pDlg =
            ZS::System::GUI::CDlgOpenLastUsedFile::CreateInstance(strMainWindowTitle);
        pDlg->setAttribute(Qt::WA_DeleteOnClose, true);
        pDlg->adjustSize();
        iDlgOpenLastUsedFileResult = pDlg->exec();
        pDlg = nullptr; // When leaving the exec function the dialog has already been destroyed by the Qt framework.

        if (iDlgOpenLastUsedFileResult == QDialog::Accepted) {
            lastUsedFile = ZS::System::GUI::CDlgOpenLastUsedFile::getSelectedFile();
        }
    }
    pApp->createAndShowMainWindow(strMainWindowTitle, lastUsedFile.m_strAbsFilePath);
    iAppResult = pApp->exec();
    delete pApp;
    pApp = nullptr;

    #ifdef _WINDOWS
    #ifdef _DEBUG
    _CrtDoForAllClientObjects( ZS::dumpClientHook, nullptr );
    #endif
    #endif

    return iAppResult;
}
