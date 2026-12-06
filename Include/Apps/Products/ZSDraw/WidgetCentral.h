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

#ifndef ZSApps_Draw_WidgetCentral_h
#define ZSApps_Draw_WidgetCentral_h

#include <QtCore/qglobal.h>
#include <QtCore/qhash.h>

#if QT_VERSION < 0x050000
#include <QtGui/qmainwindow.h>
#else
#include <QtWidgets/qmainwindow.h>
#endif

class QVBoxLayout;

namespace ZS::System
{
class CTrcAdminObj;
}
namespace ZS::Draw
{
class CDrawingScene;
class CDrawingView;
class CWdgtDrawing;
}

namespace ZS::Apps::Products::Draw
{
//******************************************************************************
/*! @brief Central widget of the main window of the ZS Draw application.

    The widget is set as the central widget of CMainWindow. It contains the
    drawing widget (ZS::Draw::CWdgtDrawing), which in turn holds the drawing view
    and the drawing scene. The widget gives the main window access to these
    objects through drawingWidget(), drawingView() and drawingScene().

    The class is a singleton. Creating a second instance throws an exception.
    The one and only instance can be accessed by GetInstance().
*/
class CWidgetCentral : public QWidget
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Apps::Products::Draw"; }
    static QString ClassName() { return "CWidgetCentral"; }
    static CWidgetCentral* GetInstance(); // singleton class
public: // ctors and dtor
    CWidgetCentral(
        QWidget* i_pWdgtParent = nullptr,
        Qt::WindowFlags i_wflags = Qt::WindowFlags());
    virtual ~CWidgetCentral();
public: // instance methods
    ZS::Draw::CWdgtDrawing* drawingWidget();
    ZS::Draw::CDrawingView* drawingView();
    ZS::Draw::CDrawingScene* drawingScene();
protected: // overridables of base class QWidget
    void closeEvent(QCloseEvent* i_pEv) override;
protected: // class members
    static CWidgetCentral* s_pThis; // singleton class
protected: // instance members
    /*! Vertical layout of the central widget. Contains the drawing widget. */
    QVBoxLayout* m_pLyt = nullptr;
    /*! Widget containing the drawing view and the drawing scene.
        Created in the ctor and accessible by drawingWidget(), drawingView()
        and drawingScene(). */
    ZS::Draw::CWdgtDrawing* m_pWdgtDrawing = nullptr;
    /*! Trace admin object used to trace the method calls of the central widget.
        Released in the dtor. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CWidgetCentral

} // namespace ZS::Apps::Products::Draw

#endif // #ifndef ZSApps_Draw_WidgetCentral_h
