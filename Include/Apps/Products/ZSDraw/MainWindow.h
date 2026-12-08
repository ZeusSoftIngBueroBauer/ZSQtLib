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

#ifndef ZSApps_Draw_MainWindow_h
#define ZSApps_Draw_MainWindow_h

#include "ZSSys/ZSSysApp.h"
#include "ZSSys/ZSSysCommon.h"

#include <QtWidgets/qmainwindow.h>

class QAction;
class QComboBox;
class QDockWidget;
class QDoubleSpinBox;
class QGraphicsItem;
class QLabel;
class QModelIndex;
class QPushButton;
class QSpinBox;
class QTreeView;
class QHBoxLayout;
class QVBoxLayout;

namespace ZS::System
{
struct SErrResultInfo;
class CTrcAdminObj;
}

namespace ZS::System::GUI
{
class CComboBoxIconOnly;
class CDlgErrLog;
}


namespace ZS::System::Trace::GUI
{
class CDlgTrcServer;
}

namespace ZS::Test
{
class CTest;
}

namespace ZS::Test::GUI
{
class CDlgTest;
}

namespace ZS::Draw
{
class CDrawGridSettings;
class CDrawingScene;
class CDrawingSize;
class CDrawingView;
class CDrawSettings;
class CGraphObj;
class CObjFactoriesModel;
class CObjFactory;
class CObjFactoryEllipse;
class CObjFactoryPixmap;
class CObjFactoryLine;
class CObjFactoryPolygon;
class CObjFactoryPolyline;
class CObjFactoryRect;
class CObjFactoryText;
class CObjFactoryConnectionPoint;
class CObjFactoryConnectionLine;
class CObjFactoryGroup;
class CWdgtGraphObjs;
}

namespace ZS::Apps::Products::Draw
{
class CWidgetCentral;

//******************************************************************************
class CMainWindow : public QMainWindow
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Apps::Products::Draw"; }
    static QString ClassName() { return "CMainWindow"; }
public: // class methods
    static CMainWindow* GetInstance(); // singleton class
public: // class members
    static const QString c_strMenuNameFile;
    static const QString c_strMenuNameFileOpenLastUsed;
    static const QString c_strMenuNameDraw;
    static const QString c_strMenuNameDrawSettings;
    static const QString c_strMenuNameDrawStandardShapes;
    static const QString c_strMenuNameDrawGraphics;
    static const QString c_strMenuNameDrawConnections;
    static const QString c_strMenuNameEdit;
    static const QString c_strMenuNameEditRotate;
    static const QString c_strMenuNameEditMirror;
    static const QString c_strMenuNameView;
    static const QString c_strMenuNameDebug;
    static const QString c_strMenuNameInfo;
    static const QString c_strActionNameFileNew;
    static const QString c_strActionNameFileOpen;
    static const QString c_strActionNameFileSave;
    static const QString c_strActionNameFileSaveAs;
    static const QString c_strActionNameFilePageSetup;
    static const QString c_strActionNameFileQuit;
    static const QString c_strActionNameDrawSettingsLine;
    static const QString c_strActionNameDrawSettingsFill;
    static const QString c_strActionNameDrawSettingsText;
    static const QString c_strActionNameDrawStandardShapeLine;
    static const QString c_strActionNameDrawStandardShapeRect;
    static const QString c_strActionNameDrawStandardShapeEllipse;
    static const QString c_strActionNameDrawStandardShapePolyline;
    static const QString c_strActionNameDrawStandardShapePolygon;
    static const QString c_strActionNameDrawStandardShapeText;
    static const QString c_strActionNameDrawGraphicsPixmap;
    static const QString c_strActionNameDrawConnectionPoint;
    static const QString c_strActionNameDrawConnectionLine;
    static const QString c_strActionNameEditSelect;
    static const QString c_strActionNameEditRotateLeft;
    static const QString c_strActionNameEditRotateRight;
    static const QString c_strActionNameEditMirrorVertical;
    static const QString c_strActionNameEditMirrorHorizontal;
    static const QString c_strActionNameEditGroup;
    static const QString c_strActionNameEditUngroup;
    static const QString c_strActionNameViewZoomIn;
    static const QString c_strActionNameViewZoomOut;
    static const QString c_strActionNameViewZoom;
    static const QString c_strActionNameDebugErrLog;
    static const QString c_strActionNameDebugUnits;
    static const QString c_strActionNameDebugTraceServer;
    static const QString c_strActionNameDebugTraceAdminObjs;
    static const QString c_strActionNameInfoVersion;
public: // ctors and dtor
    CMainWindow(
        const QString& i_strWindowTitleAppName,
        ZS::Test::CTest* i_pTest,
        QWidget* i_pWdgtParent = nullptr,
        Qt::WindowFlags i_wflags = Qt::WindowFlags());
    virtual ~CMainWindow();
protected: // overridables of base class QWidget
    virtual void closeEvent( QCloseEvent* i_pEv );
protected: // instance methods
    void updateWindowTitle();
protected: // instance methods (for ctor)
    void createObjFactories();
    void createActions();
    void createMenus();
    void createStatusBar();
    void createToolBars();
    void createDockWidgets();
    void destroyDockWidgets();
protected: // overridables of base class QWidget
    virtual bool eventFilter( QObject* i_pObjWatched, QEvent* i_pEv ) override;
public: // instance methods
    void showFilePageSetupDialog(bool i_bModal);
    void setCurrentUsedFile( const QString& i_strAbsFilePath );
public slots: // Menu - File
    void onActionFileNewTriggered(bool i_bChecked = false);
    void onActionFileOpenTriggered(bool i_bChecked = false);
    void onActionFileSaveTriggered(bool i_bChecked = false);
    void onActionFileSaveAsTriggered(bool i_bChecked = false);
    void onActionFilePageSetupTriggered(bool i_bChecked = false);
    void onActionFileLastUsedFilesTriggered(bool i_bChecked = false);
    void onActionFileQuitTriggered(bool i_bChecked = false);
public slots: // Menu - Draw - Settings
    void onActionDrawSettingsLineTriggered(bool i_bChecked = false);
    void onActionDrawSettingsFillTriggered(bool i_bChecked = false);
    void onActionDrawSettingsTextTriggered(bool i_bChecked = false);
public slots: // Menu - Draw - Standard Shapes
    void onActionDrawStandardShapeLineToggled(bool i_bChecked = false);
    void onActionDrawStandardShapeRectToggled(bool i_bChecked = false);
    void onActionDrawStandardShapeEllipseToggled(bool i_bChecked = false);
    void onActionDrawStandardShapePolylineToggled(bool i_bChecked = false);
    void onActionDrawStandardShapePolygonToggled(bool i_bChecked = false);
    void onActionDrawStandardShapeTextToggled(bool i_bChecked = false);
public slots: // Menu - Draw - Graphics
    void onActionDrawGraphicsPixmapTriggered(bool i_bChecked = false);
public slots: // Menu - Edit - Select/RotateFree
    void onActionEditSelectToggled(bool i_bChecked = false);
public slots: // Menu - Edit - Group
    void onActionEditGroupTriggered(bool i_bChecked = false);
    void onActionEditUngroupTriggered(bool i_bChecked = false);
public slots: // Menu - Edit - Rotate
    void onActionEditRotateLeftTriggered(bool i_bChecked = false);
    void onActionEditRotateRightTriggered(bool i_bChecked = false);
public slots: // Menu - Edit - Mirror
    void onActionEditMirrorVerticalTriggered(bool i_bChecked = false);
    void onActionEditMirrorHorizontalTriggered(bool i_bChecked = false);
public slots: // Menu - Edit - MoveToFront/Back
    void onActionEditMoveToFrontCurrentIndexChanged(int i_idx);
    void onActionEditMoveToBackCurrentIndexChanged(int i_idx);
public slots: // Menu - Draw - Connections
    void onActionDrawConnectionPointToggled(bool i_bChecked = false);
    void onActionDrawConnectionLineToggled(bool i_bChecked = false);
public slots: // Menu - View - Zoom
    void onActionViewZoomInTriggered(bool i_bChecked = false);
    void onActionViewZoomOutTriggered(bool i_bChecked = false);
    void onEdtViewZoomFactorEditingFinished();
public slots: // Menu - Trace
    void onActionDebugErrLogTriggered(bool i_bChecked = false);
    void onActionDebugUnitsTriggered(bool i_bChecked = false);
    void onActionDebugTraceServerTriggered(bool i_bChecked = false);
    void onActionDebugTraceAdminObjsTriggered(bool i_bChecked = false);
    void onActionDebugTestTriggered(bool i_bChecked = false);
public slots: // Drawing Scene
    void onDrawingSceneSizeChanged( const ZS::Draw::CDrawingSize& i_drawingSize);
    void onDrawingSceneGridSettingsChanged( const ZS::Draw::CDrawGridSettings& i_gridSettings );
    void onDrawingSceneChanged( const QList<QRectF>& i_region );
    void onDrawingSceneFocusItemChanged( QGraphicsItem* i_pNewFocusItem, QGraphicsItem* i_pOldFocusItem, Qt::FocusReason reason );
    void onDrawingSceneSelectionChanged();
    void onDrawingSceneMousePosChanged( const QPointF& i_ptMousePos );
    void onDrawingSceneModeChanged(const ZS::System::CEnumMode& i_eMode);
    void onDrawingSceneDrawingToolChanged(const QString& i_strFactoryGrpName, const QString& i_strGraphObjType);
    void onDrawingSceneDrawSettingsChanged( const ZS::Draw::CDrawSettings& i_drawSettings );
protected slots: // Drawing View
    void onDrawingViewMousePosChanged( const QPointF& i_ptMousePos );
    void onDrawingViewContentAreaChanged();
protected slots: // Tree View Object Factories (ToolBox)
    void onTreeViewObjFactoriesExpanded( const QModelIndex& i_modelIdx );
    void onTreeViewObjFactoriesCurrentChanged( const QModelIndex& i_modelIdxCurr, const QModelIndex& i_modelIdxPrev );
public: // instance methods
    void selectTreeViewObjFactoryNode( ZS::Draw::CObjFactory* i_pObjFactory );
protected: // overridables of base class QWidget
    virtual void resizeEvent( QResizeEvent* i_pEv ) override;
    virtual void showEvent( QShowEvent* i_pEv ) override;
protected: // instance methods
    void updateStatusBar();
    void updateActions();
    void updateActionsLastUsedFiles();
protected: // instance methods
    void updateCurrentUsedFile( const QString& i_strAbsFilePath );
protected slots:
    void onErrLogEntryAdded( const ZS::System::SErrResultInfo& i_errResultInfo );
    void onErrLogEntryChanged( const ZS::System::SErrResultInfo& i_errResultInfo );
    void onErrLogEntryRemoved( const ZS::System::SErrResultInfo& i_errResultInfo );
protected: // instance methods
    void updateErrorsStatus();
protected: // type definitions and constants
    const int c_iLastUsedFilesCountMax = 10;
protected: // class members
    static CMainWindow* s_pThis; // singleton class
protected: // instance members
    /*! Name of the application used as part of the window title. */
    QString m_strWindowTitleAppName;
    /*! Test instance (nullptr if the application is not started in test mode). Not owned by the main window. */
    ZS::Test::CTest* m_pTest = nullptr;
    /*! Menu bar of the main window. */
    QMenuBar* m_pMenuBar = nullptr;
    /*! Menu "File". */
    QMenu* m_pMenuFile = nullptr;
    /*! Submenu of the file menu listing the most recently used files. */
    QMenu* m_pMenuLastUsedFiles = nullptr;
    /*! Tool bar with the file actions. */
    QToolBar* m_pToolBarFile = nullptr;
    /*! Action to create a new drawing. */
    QAction* m_pActFileNew = nullptr;
    /*! Action to open a drawing from a file. */
    QAction* m_pActFileOpen = nullptr;
    /*! Action to save the drawing. */
    QAction* m_pActFileSave = nullptr;
    /*! Action to save the drawing under a new file name. */
    QAction* m_pActFileSaveAs = nullptr;
    /*! Action to open the page setup dialog (drawing size and grid settings). */
    QAction* m_pActFilePageSetup = nullptr;
    /*! List of the most recently used files. */
    QList<ZS::System::SLastUsedFile> m_arLastUsedFiles;
    /*! Actions in the "last used files" menu. One action for each entry in m_arLastUsedFiles. */
    QList<QAction*> m_arpActsLastUsedFiles;
    /*! true if the drawing has been changed since it was saved the last time. */
    bool m_bDrawingChangedSinceLastSave = false;
    /*! Absolute file path of the currently used drawing file. Empty if the drawing has not been saved yet. */
    QString m_strCurrentFileAbsFilePath;
    /*! Date and time the currently used file was last used. */
    QDateTime m_dtCurrentFileLastUsed;
    /*! Action to quit the application. */
    QAction* m_pActFileQuit = nullptr;
    /*! Menu "Draw". */
    QMenu* m_pMenuDraw = nullptr;
    /*! Currently active (checked) draw action. */
    QAction* m_pActDrawChecked = nullptr;
    /*! Submenu "Settings" of the draw menu. */
    QMenu* m_pMenuDrawSettings = nullptr;
    /*! Tool bar with the draw settings actions. */
    QToolBar* m_pToolBarDrawSettings = nullptr;
    /*! Action to edit the line settings (pen) used for drawing. */
    QAction* m_pActDrawSettingsLine = nullptr;
    /*! Action to edit the fill settings (brush) used for drawing. */
    QAction* m_pActDrawSettingsFill = nullptr;
    /*! Action to edit the text settings (font, color) used for drawing. */
    QAction* m_pActDrawSettingsText = nullptr;
    /*! Submenu "Standard Shapes" of the draw menu. */
    QMenu* m_pMenuDrawStandardShapes = nullptr;
    /*! Tool bar with the standard shape actions. */
    QToolBar* m_pToolBarDrawStandardShapes = nullptr;
    /*! Action to draw lines. */
    QAction* m_pActDrawStandardShapeLine = nullptr;
    /*! Action to draw rectangles. */
    QAction* m_pActDrawStandardShapeRect = nullptr;
    /*! Action to draw ellipses. */
    QAction* m_pActDrawStandardShapeEllipse = nullptr;
    /*! Action to draw polylines. */
    QAction* m_pActDrawStandardShapePolyline = nullptr;
    /*! Action to draw polygons. */
    QAction* m_pActDrawStandardShapePolygon = nullptr;
    /*! Action to draw texts. */
    QAction* m_pActDrawStandardShapeText = nullptr;
    /*! Submenu "Graphics" of the draw menu. */
    QMenu* m_pMenuDrawGraphics = nullptr;
    /*! Tool bar with the graphics actions. */
    QToolBar* m_pToolBarDrawGraphics = nullptr;
    /*! Action to insert a pixmap (image). */
    QAction* m_pActDrawGraphicsPixmap = nullptr;
    /*! Submenu "Connections" of the draw menu. */
    QMenu* m_pMenuDrawConnections = nullptr;
    /*! Tool bar with the connection actions. */
    QToolBar* m_pToolBarDrawConnections = nullptr;
    /*! Action to draw connection points. */
    QAction* m_pActDrawConnectionPoint = nullptr;
    /*! Action to draw connection lines. */
    QAction* m_pActDrawConnectionLine = nullptr;
    /*! Menu "Edit". */
    QMenu* m_pMenuEdit = nullptr;
    /*! Tool bar with the select action. */
    QToolBar* m_pToolBarEditSelect = nullptr;
    /*! Action to switch to selection mode (select, move, resize and rotate objects). */
    QAction* m_pActEditSelect = nullptr;
    /*! Tool bar with the group actions. */
    QToolBar* m_pToolBarEditGroup = nullptr;
    /*! Action to group the selected objects. */
    QAction* m_pActEditGroup = nullptr;
    /*! Action to ungroup the selected group. */
    QAction* m_pActEditUngroup = nullptr;
    /*! Tool bar with the rotate and mirror actions. */
    QToolBar* m_pToolBarEditRotateAndMirror = nullptr;
    /*! Submenu "Rotate" of the edit menu. */
    QMenu* m_pMenuEditRotate = nullptr;
    /*! Action to rotate the selected objects to the left. */
    QAction* m_pActEditRotateLeft = nullptr;
    /*! Action to rotate the selected objects to the right. */
    QAction* m_pActEditRotateRight = nullptr;
    /*! Edit field for the angle by which objects are rotated. */
    QDoubleSpinBox* m_pEdtEditRotateAngle = nullptr;
    /*! Submenu "Mirror" of the edit menu. */
    QMenu* m_pMenuEditMirror = nullptr;
    /*! Action to mirror the selected objects vertically. */
    QAction* m_pActEditMirrorVertical = nullptr;
    /*! Action to mirror the selected objects horizontally. */
    QAction* m_pActEditMirrorHorizontal = nullptr;
    /*! Tool bar with the bring to front and back actions. */
    QToolBar* m_pToolBarEditChangeStackingOrder = nullptr;
    /*! Actions combined in a combobox to move the selected item one item to front or on top of all items. */
    ZS::System::GUI::CComboBoxIconOnly* m_pCmbEditMoveToFront = nullptr;
    /*! Actions combined in a combobox to move the selected item one item to back or behind all items. */
    ZS::System::GUI::CComboBoxIconOnly* m_pCmbEditMoveToBack = nullptr;
    /*! Menu "View". */
    QMenu* m_pMenuView = nullptr;
    /*! Tool bar with the view (zoom) actions. */
    QToolBar* m_pToolBarView = nullptr;
    /*! Action to zoom in. */
    QAction* m_pActViewZoomIn = nullptr;
    /*! Action to zoom out. */
    QAction* m_pActViewZoomOut = nullptr;
    /*! Edit field to enter the zoom factor in percent. */
    QSpinBox* m_pEdtViewZoomFactor_perCent = nullptr;
    /*! Current zoom factor of the drawing view in percent. */
    int m_iViewZoomFactor_perCent = 100;
    /*! Menu "Debug". */
    QMenu* m_pMenuDebug = nullptr;
    /*! Action to show the error log dialog. */
    QAction* m_pActDebugErrLog = nullptr;
    /*! Action to show the units dialog. */
    QAction* m_pActDebugUnits = nullptr;
    /*! Action to show the trace server dialog. */
    QAction* m_pActDebugTraceServer = nullptr;
    /*! Action to show the trace admin objects. */
    QAction* m_pActDebugTraceAdminObjs = nullptr;
    /*! Action to show the test dialog. */
    QAction* m_pActDebugTest = nullptr;
    /*! Menu "Info". */
    QMenu* m_pMenuInfo = nullptr;
    /*! Action to show the version information. */
    QAction* m_pActInfoVersion = nullptr;
    /*! Action to show the location of the settings file. */
    QAction* m_pActInfoSettingsFile = nullptr;
    /*! Dock widget containing the tool box with the object factories. */
    QDockWidget* m_pDockWdgtObjFactories = nullptr;
    /*! Tree view listing the object factories (tool box). */
    QTreeView* m_pTreeViewObjFactories = nullptr;
    /*! Model providing the data for the object factories tree view. */
    ZS::Draw::CObjFactoriesModel* m_pModelObjFactories = nullptr;
    /*! Dock widget containing the widget listing the graphical objects of the drawing. */
    QDockWidget* m_pDockWdgtGraphObjs = nullptr;
    /*! Widget listing the graphical objects of the drawing. */
    ZS::Draw::CWdgtGraphObjs* m_pWdgtGraphObjs = nullptr;
    /*! Dialog to control the test (only created in test mode). */
    ZS::Test::GUI::CDlgTest* m_pDlgTest = nullptr;
    /*! Status bar label showing the size of the main window. */
    QLabel* m_pLblStatusBarMainWindowSize = nullptr;
    /*! Status bar label showing the rectangle of the drawing scene. */
    QLabel* m_pLblStatusBarDrawingSceneRect = nullptr;
    /*! Status bar label showing the size of the drawing. */
    QLabel* m_pLblStatusBarDrawingSize = nullptr;
    /*! Last known mouse cursor position in scene coordinates. */
    QPointF m_ptDrawingSceneMouseCursorPos;
    /*! Status bar label showing the mouse cursor position in the scene in pixels. */
    QLabel* m_pLblStatusBarDrawingSceneMouseCursorPos_px = nullptr;
    /*! Status bar label showing the mouse cursor position in the scene in metric units. */
    QLabel* m_pLblStatusBarDrawingSceneMouseCursorPos_metric = nullptr;
    /*! Status bar label showing the mouse cursor position in the drawing view. */
    QLabel* m_pLblStatusBarDrawingViewMouseCursorPos = nullptr;
    /*! Status bar label showing the currently selected drawing tool. */
    QLabel* m_pLblStatusBarDrawingSceneEditTool = nullptr;
    /*! Status bar label showing the current edit mode of the drawing scene. */
    QLabel* m_pLblStatusBarDrawingSceneEditMode = nullptr;
    /*! Status bar label showing additional information on the graphical object being edited. */
    QLabel* m_pLblStatusBarDrawingSceneGraphObjEditInfo = nullptr;
    /*! Status bar label indicating pending entries in the error log. */
    QLabel* m_pLblErrors = nullptr;
    /*! Central widget containing the drawing view. */
    CWidgetCentral* m_pWdgtCentral = nullptr;
    /*! Trace admin object used to trace the method calls of the main window. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;
    /*! Trace admin object used to trace mouse events. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObjMouseEvents = nullptr;

}; // class CMainWindow

} // namespace ZS::Apps::Products::Draw

#endif // #ifndef ZSApps_Draw_MainWindow_h
