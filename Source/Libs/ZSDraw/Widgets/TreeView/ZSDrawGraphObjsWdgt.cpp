/*******************************************************************************

Copyright 2004 - 2022 by ZeusSoft, Ing. Buero Bauer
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

#include "ZSDraw/Widgets/TreeView/ZSDrawGraphObjsWdgt.h"
#include "ZSDraw/Widgets/TreeView/ZSDrawGraphObjsTreeView.h"
#include "ZSDraw/Widgets/TreeView/ZSDrawGraphObjsTreeWdgt.h"
#include "ZSDraw/Widgets/GraphObjs/Common/ZSDrawGraphObjsPropertiesWdgtStack.h"
#include "ZSDraw/Widgets/Drawing/ZSDrawingView.h"
#include "ZSSysGUI/ZSSysIdxTreeModelEntry.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtCore/qsettings.h>
#include <QtCore/qtimer.h>

#if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
#include <QtGui/qlayout.h>
#include <QtGui/qlineedit.h>
#include <QtGui/qpushbutton.h>
#include <QtGui/qsplitter.h>
#else
#include <QtWidgets/qlayout.h>
#include <QtWidgets/qlineedit.h>
#include <QtWidgets/qpushbutton.h>
#include <QtWidgets/qsplitter.h>
#endif

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;
using namespace ZS::Draw;


/*******************************************************************************
class CWdgtGraphObjs : public QWidget
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Constructs the widget showing the tree view of graphical objects
           together with the stacked properties widget for the given drawing view.

    @param i_pDrawingView [in]
        Drawing view whose graphical objects are shown in the tree view.
    @param i_pWdgtParent [in]
        Parent widget (may be nullptr).
    @param i_wflags [in]
        Window flags passed on to the base class QWidget.
*/
CWdgtGraphObjs::CWdgtGraphObjs(
    CDrawingView* i_pDrawingView,
    QWidget* i_pWdgtParent,
    Qt::WindowFlags i_wflags ) :
//------------------------------------------------------------------------------
    QWidget(i_pWdgtParent,i_wflags),
    m_pDrawingView(i_pDrawingView)
{
    setObjectName(i_pDrawingView->objectName());

    m_pTrcAdminObj = CTrcServer::GetTraceAdminObj(
        NameSpace() + "::Widgets::TreeView", ClassName(), objectName());

    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs =  QString(i_pDrawingView->objectName());
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "ctor",
        /* strAddInfo   */ strMthInArgs);

    m_pLytMain = new QVBoxLayout;
    setLayout(m_pLytMain);

    m_pSplitter = new QSplitter(Qt::Horizontal);
    m_pLytMain->addWidget(m_pSplitter, 1);

    m_pWdgtTreeView = new CWdgtGraphObjsTree(m_pDrawingView);
    m_pWdgtTreeView->setMinimumWidth(180);
    m_pSplitter->addWidget(m_pWdgtTreeView);
    m_pSplitter->setChildrenCollapsible(false);

    QObject::connect(
        m_pWdgtTreeView, &CWdgtGraphObjsTree::viewModeChanged,
        this, &CWdgtGraphObjs::onWdgtTreeViewModeChanged );
    QObject::connect(
        m_pWdgtTreeView, &CWdgtGraphObjsTree::currentRowChanged,
        this, &CWdgtGraphObjs::onWdgtTreeViewCurrentRowChanged );

    m_pWdgtStackGraphObjsProperties = new CWdgtStackGraphObjsProperties(m_pDrawingView);
    m_pWdgtStackGraphObjsProperties->setMinimumWidth(180);
    m_pSplitter->addWidget(m_pWdgtStackGraphObjsProperties);

    CWdgtGraphObjsTree::EViewMode viewMode = m_pWdgtTreeView->viewMode();

    if (viewMode == CWdgtGraphObjsTree::EViewMode::NavPanelOnly) {
        m_pWdgtStackGraphObjsProperties->hide();
    }
}

//------------------------------------------------------------------------------
/*! @brief Destroys the widget and releases the trace admin object.
*/
CWdgtGraphObjs::~CWdgtGraphObjs()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "dtor",
        /* strAddInfo   */ "" );

    mthTracer.onAdminObjAboutToBeReleased();
    CTrcServer::ReleaseTraceAdminObj(m_pTrcAdminObj);
    m_pTrcAdminObj = nullptr;
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Saves the state of the widget (splitter sizes and tree view state)
           to the given settings object.

    @param i_settings [in]
        Settings object the state is stored in.
*/
void CWdgtGraphObjs::saveState(QSettings& i_settings) const
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "saveState",
        /* strAddInfo   */ "");

    if (m_pSplitter != nullptr) {
        QList<int> listSizes = m_pSplitter->sizes();
        for( int idx = 0; idx < listSizes.count(); idx++ ) {
            i_settings.setValue(
                ClassName() + "/" + objectName() + "/SplitterHeight" + QString::number(idx), listSizes[idx]);
        }
    }
    m_pWdgtTreeView->saveState(i_settings);
}

//------------------------------------------------------------------------------
/*! @brief Restores the state of the widget (splitter sizes and tree view state)
           from the given settings object.

    @param i_settings [in]
        Settings object the state is restored from.
*/
void CWdgtGraphObjs::restoreState(const QSettings& i_settings)
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "restoreState",
        /* strAddInfo   */ "");

    m_pWdgtTreeView->restoreState(i_settings);

    if (m_pSplitter != nullptr) {
        QList<int> listSizes = m_pSplitter->sizes();
        for( int idx = 0; idx < listSizes.count(); idx++ ) {
            listSizes[idx] = i_settings.value(
                ClassName() + "/" + objectName() + "/SplitterHeight" + QString::number(idx), 50).toInt();
        }
        m_pSplitter->setSizes(listSizes);
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the view mode of the tree view has changed.

    Shows or hides the stacked properties widget depending on the new view mode.

    @param i_strViewMode [in]
        String representation of the new view mode of the tree view.
*/
void CWdgtGraphObjs::onWdgtTreeViewModeChanged( const QString& i_strViewMode )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ViewMode: " + i_strViewMode;
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onWdgtTreeViewModeChanged",
        /* strMthInArgs */ strMthInArgs );

    CWdgtGraphObjsTree::EViewMode viewMode =
        CWdgtGraphObjsTree::str2ViewMode(i_strViewMode);
    if (viewMode == CWdgtGraphObjsTree::EViewMode::NavPanelAndNodeContent) {
        m_pWdgtTreeView->setMinimumWidth(180);
        m_pWdgtStackGraphObjsProperties->show();
    }
    else {
        m_pWdgtTreeView->setMinimumWidth(180);
        m_pWdgtStackGraphObjsProperties->hide();
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked when the current row selected in the tree view has changed.

    Updates the stacked properties widget to show the properties page of the
    newly selected graphical object. If the stacked properties widget rejects
    switching to the new graphical object (e.g. due to pending unsaved changes),
    the previous selection is restored via a queued call to selectModelIdxPrev().

    @param i_modelIdxCurr [in]
        Model index of the newly selected row.
    @param i_modelIdxPrev [in]
        Model index of the previously selected row.
*/
void CWdgtGraphObjs::onWdgtTreeViewCurrentRowChanged(
    const QModelIndex& i_modelIdxCurr,
    const QModelIndex& i_modelIdxPrev )
//------------------------------------------------------------------------------
{
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Curr {" + CModelIdxTreeGraphObjs::modelIdx2Str(i_modelIdxCurr) + "}" +
                       ", Prev {" + CModelIdxTreeGraphObjs::modelIdx2Str(i_modelIdxPrev) + "}";
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "onWdgtTreeViewCurrentRowChanged",
        /* strMthInArgs */ strMthInArgs );

    if (i_modelIdxCurr.isValid()) {
        CModelIdxTreeEntry* pModelTreeEntryCurr = static_cast<CModelIdxTreeEntry*>(i_modelIdxCurr.internalPointer());
        CModelIdxTreeEntry* pModelTreeEntryPrev = static_cast<CModelIdxTreeEntry*>(i_modelIdxPrev.internalPointer());
        bool bObjectChanged = false;
        if (pModelTreeEntryCurr != nullptr) {
            bObjectChanged = m_pWdgtStackGraphObjsProperties->setGraphObj(pModelTreeEntryCurr->keyInTree());
        }
        else {
            bObjectChanged = m_pWdgtStackGraphObjsProperties->setGraphObj("");
        }
        if (!bObjectChanged) {
            // Bug in Qt or just impossible to change the current index recursively while
            // processing the signal here. Resetting the model index to the previously
            // selected index works using a queued event with a single shot timer.
            //m_pWdgtTreeView->treeView()->setCurrentIndex(i_modelIdxPrev);
            m_modelIdxPrev = i_modelIdxPrev;
            QTimer::singleShot(0, this, SLOT(selectModelIdxPrev()));
        }
    }
}

//------------------------------------------------------------------------------
/*! @brief Slot invoked via a queued single shot timer to restore the previously
           selected row in the tree view after the stacked properties widget
           rejected switching to the newly selected graphical object.
*/
void CWdgtGraphObjs::selectModelIdxPrev()
//------------------------------------------------------------------------------
{
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "selectModelIdxPrev",
        /* strMthInArgs */ "" );

    if (m_modelIdxPrev.isValid()) {
        m_pWdgtTreeView->treeView()->setCurrentIndex(m_modelIdxPrev);
    }
    m_modelIdxPrev = QModelIndex();
}
