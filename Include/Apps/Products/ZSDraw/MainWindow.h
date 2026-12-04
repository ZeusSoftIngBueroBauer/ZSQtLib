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

#if QT_VERSION < 0x050000
#include <QtGui/qmainwindow.h>
#else
#include <QtWidgets/qmainwindow.h>
#endif

class QAction;
class QDockWidget;
class QDoubleSpinBox;
class QGraphicsItem;
class QLabel;
class QModelIndex;
class QPluginLoader;
class QPushButton;
class QSpinBox;
class QTreeView;
class QHBoxLayout;
class QVBoxLayout;

namespace ZS
{
namespace System
{
struct SErrResultInfo;
class CTrcAdminObj;

namespace GUI
{
class CDlgErrLog;
}
}

namespace Trace
{
namespace GUI
{
class CDlgTrcServer;
}
}

namespace Test
{
class CTest;

namespace GUI
{
class CDlgTest;
}
}

namespace Draw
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

namespace QtWidgets
{
class CObjFactoryWdgtCheckBox;
class CObjFactoryWdgtComboBox;
class CObjFactoryWdgtGroupBox;
class CObjFactoryWdgtLabel;
class CObjFactoryWdgtLineEdit;
class CObjFactoryWdgtPushButton;
}

namespace Electricity
{
class CObjFactoryCapacitor;
class CObjFactoryDiode;
class CObjFactoryInductor;
class CObjFactoryResistor;
class CObjFactorySwitch;
class CObjFactoryTransistor;
class CObjFactoryVoltageSource;
}

} // namespace Draw

namespace Apps
{
namespace Products
{
namespace Draw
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
    //static const QString c_strMenuNameMode;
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
    //static const QString c_strActionNameFileOpenLastUsed;
    static const QString c_strActionNameFilePageSetup;
    static const QString c_strActionNameFileQuit;
    //static const QString c_strActionNameModeEdit;
    //static const QString c_strActionNameModeView;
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
//public: // instance methods
//    void setCheckedActionModeEdit(bool i_bChecked);
//    void setCheckedActionModeView(bool i_bChecked);
//public: // instance methods
//    void setCheckedActionDrawStandardShapeLine(bool i_bChecked);
//    void setCheckedActionDrawStandardShapeRect(bool i_bChecked);
//    void setCheckedActionDrawStandardShapeEllipse(bool i_bChecked);
//    void setCheckedActionDrawStandardShapePolyline(bool i_bChecked);
//    void setCheckedActionDrawStandardShapePolygon(bool i_bChecked);
//    void setCheckedActionDrawStandardShapeText(bool i_bChecked);
//    void triggerActionDrawGraphicsPixmap();
//    void setCheckedActionDrawConnectionPoint(bool i_bChecked);
//    void setCheckedActionDrawConnectionLine(bool i_bChecked);
//public: // instance methods
//    void setCheckedActionEditSelect(bool i_bChecked);
//    void triggerActionEditRotateLeft();
//    void triggerActionEditRotateRight();
//    void triggerActionEditMirrorVertical();
//    void triggerActionEditMirrorHorizontal();
//    void triggerActionEditGroup();
//    void triggerActionEditUngroup();
public slots: // Menu - File
    void onActionFileNewTriggered(bool i_bChecked = false);
    void onActionFileOpenTriggered(bool i_bChecked = false);
    void onActionFileSaveTriggered(bool i_bChecked = false);
    void onActionFileSaveAsTriggered(bool i_bChecked = false);
    void onActionFilePageSetupTriggered(bool i_bChecked = false);
    void onActionFileLastUsedFilesTriggered(bool i_bChecked = false);
    void onActionFileQuitTriggered(bool i_bChecked = false);
public slots: // Menu - Mode
    //void onActionModeEditToggled(bool i_bChecked = false);
    //void onActionModeViewToggled(bool i_bChecked = false);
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
    QString m_strWindowTitleAppName;
    ZS::Test::CTest* m_pTest = nullptr;
    QList<QPluginLoader*> m_arpPluginLoaders;
    // Menus and Actions
    QMenuBar* m_pMenuBar = nullptr;
    // Menu - File
    QMenu* m_pMenuFile = nullptr;
    QMenu* m_pMenuLastUsedFiles = nullptr;
    QToolBar* m_pToolBarFile = nullptr;
    QAction* m_pActFileNew = nullptr;
    QAction* m_pActFileOpen = nullptr;
    QAction* m_pActFileSave = nullptr;
    QAction* m_pActFileSaveAs = nullptr;
    QAction* m_pActFilePageSetup = nullptr;
    QList<ZS::System::SLastUsedFile> m_arLastUsedFiles;
    QList<QAction*> m_arpActsLastUsedFiles;
    bool m_bDrawingChangedSinceLastSave = false;
    QString m_strCurrentFileAbsFilePath;
    QDateTime m_dtCurrentFileLastUsed;
    QAction* m_pActFileQuit = nullptr;
    // Menu - Draw
    QMenu* m_pMenuDraw = nullptr;
    /*!< Currently active (checked) draw action */
    QAction* m_pActDrawChecked = nullptr;
    // Menu - Draw - Settings
    QMenu* m_pMenuDrawSettings = nullptr;
    QToolBar* m_pToolBarDrawSettings = nullptr;
    QAction* m_pActDrawSettingsLine = nullptr;
    QAction* m_pActDrawSettingsFill = nullptr;
    QAction* m_pActDrawSettingsText = nullptr;
    // Menu - Draw - Standard Shapes
    QMenu* m_pMenuDrawStandardShapes = nullptr;
    QToolBar* m_pToolBarDrawStandardShapes = nullptr;
    QAction* m_pActDrawStandardShapeLine = nullptr;
    QAction* m_pActDrawStandardShapeRect = nullptr;
    QAction* m_pActDrawStandardShapeEllipse = nullptr;
    QAction* m_pActDrawStandardShapePolyline = nullptr;
    QAction* m_pActDrawStandardShapePolygon = nullptr;
    QAction* m_pActDrawStandardShapeText = nullptr;
    // Menu - Draw - Graphics
    QMenu* m_pMenuDrawGraphics = nullptr;
    QToolBar* m_pToolBarDrawGraphics = nullptr;
    QAction* m_pActDrawGraphicsPixmap = nullptr;
    // Menu - Draw - Connections
    QMenu* m_pMenuDrawConnections = nullptr;
    QToolBar* m_pToolBarDrawConnections = nullptr;
    QAction* m_pActDrawConnectionPoint = nullptr;
    QAction* m_pActDrawConnectionLine = nullptr;
    // Menu - Edit
    QMenu* m_pMenuEdit = nullptr;
    // Menu - Edit - Select
    QToolBar* m_pToolBarEditSelect = nullptr;
    QAction* m_pActEditSelect = nullptr;
    // Menu - Edit - Group
    QToolBar* m_pToolBarEditGroup = nullptr;
    QAction* m_pActEditGroup = nullptr;
    QAction* m_pActEditUngroup = nullptr;
    // Menu - Edit - Rotate and Mirror
    QToolBar* m_pToolBarEditRotateAndMirror = nullptr;
    // Menu - Edit - Rotate
    QMenu* m_pMenuEditRotate = nullptr;
    QAction* m_pActEditRotateLeft = nullptr;
    QAction* m_pActEditRotateRight = nullptr;
    QDoubleSpinBox* m_pEdtEditRotateAngle = nullptr;
    // Menu - Edit - Mirror
    QMenu* m_pMenuEditMirror = nullptr;
    QAction* m_pActEditMirrorVertical = nullptr;
    QAction* m_pActEditMirrorHorizontal = nullptr;
    // Menu - View
    QMenu* m_pMenuView = nullptr;
    QToolBar* m_pToolBarView = nullptr;
    QAction* m_pActViewZoomIn = nullptr;
    QAction* m_pActViewZoomOut = nullptr;
    QSpinBox* m_pEdtViewZoomFactor_perCent = nullptr;
    int m_iViewZoomFactor_perCent = 100;
    // Menu - Debug
    QMenu* m_pMenuDebug = nullptr;
    QAction* m_pActDebugErrLog = nullptr;
    QAction* m_pActDebugUnits = nullptr;
    QAction* m_pActDebugTraceServer = nullptr;
    QAction* m_pActDebugTraceAdminObjs = nullptr;
    QAction* m_pActDebugTest = nullptr;
    // Menu - Info
    QMenu* m_pMenuInfo = nullptr;
    QAction* m_pActInfoVersion = nullptr;
    QAction* m_pActInfoSettingsFile = nullptr;
    // Dock Widgets
    // Dock Widget - Object Factories
    QDockWidget* m_pDockWdgtObjFactories = nullptr;
    QTreeView* m_pTreeViewObjFactories = nullptr;
    ZS::Draw::CObjFactoriesModel* m_pModelObjFactories = nullptr;
    // Dock Widget - GraphObjs
    QDockWidget* m_pDockWdgtGraphObjs = nullptr;
    ZS::Draw::CWdgtGraphObjs* m_pWdgtGraphObjs = nullptr;
    // Dialogs
    ZS::Test::GUI::CDlgTest* m_pDlgTest = nullptr;
    // Status Bar
    QLabel* m_pLblStatusBarMainWindowSize = nullptr;
    QLabel* m_pLblStatusBarDrawingSceneRect = nullptr;
    QLabel* m_pLblStatusBarDrawingSize = nullptr;
    QPointF m_ptDrawingSceneMouseCursorPos;
    QLabel* m_pLblStatusBarDrawingSceneMouseCursorPos_px = nullptr;
    QLabel* m_pLblStatusBarDrawingSceneMouseCursorPos_metric = nullptr;
    QLabel* m_pLblStatusBarDrawingViewMouseCursorPos = nullptr;
    QLabel* m_pLblStatusBarDrawingSceneEditTool = nullptr;
    QLabel* m_pLblStatusBarDrawingSceneEditMode = nullptr;
    QLabel* m_pLblStatusBarDrawingSceneGraphObjEditInfo = nullptr;
    QLabel* m_pLblErrors = nullptr;
    // Central Widget with Drawing
    CWidgetCentral* m_pWdgtCentral;
    // Trace
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;
    ZS::System::CTrcAdminObj* m_pTrcAdminObjMouseEvents = nullptr;

}; // class CMainWindow

} // namespace Draw

} // namespace Products

} // namespace Apps

} // namespace ZS

#endif // #ifndef ZSApps_Draw_MainWindow_h
