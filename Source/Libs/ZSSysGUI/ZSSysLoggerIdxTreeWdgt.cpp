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

#include "ZSSysGUI/ZSSysLoggerIdxTreeWdgt.h"
#include "ZSSysGUI/ZSSysLoggerIdxTreeModel.h"
#include "ZSSysGUI/ZSSysLoggerIdxTreeView.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysLoggerIdxTree.h"

#include <QtWidgets/qlayout.h>
#include <QtWidgets/qpushbutton.h>

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::System;
using namespace ZS::System::GUI;


/*******************************************************************************
class CWdgtIdxTreeLoggers : public QWidget
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CWdgtIdxTreeLoggers::CWdgtIdxTreeLoggers(
    CIdxTreeLoggers* i_pIdxTree, QWidget* i_pWdgtParent ) :
//------------------------------------------------------------------------------
    QWidget(i_pWdgtParent),
    m_szBtns(24, 24),
    m_pIdxTree(i_pIdxTree)
{
    setObjectName( i_pIdxTree == nullptr ? "IdxTreeLoggers" : i_pIdxTree->objectName() );

    m_pLytMain = new QVBoxLayout();
    m_pLytMain->setContentsMargins(0,0,0,0);

    setLayout(m_pLytMain);

    // Line with controls to modify optic of tree view
    //================================================

    m_pLytHeadLine = new QHBoxLayout();
    m_pLytMain->addLayout(m_pLytHeadLine);

    // <Button> Resize Columns To Contents
    //------------------------------------

    QPixmap pxmResizeToContents(":/ZS/TreeView/TreeViewResizeToContents.png");

    m_pBtnTreeViewResizeRowsAndColumnsToContents = new QPushButton();
    m_pBtnTreeViewResizeRowsAndColumnsToContents->setIcon(pxmResizeToContents);
    m_pBtnTreeViewResizeRowsAndColumnsToContents->setFixedSize(m_szBtns);
    m_pBtnTreeViewResizeRowsAndColumnsToContents->setToolTip("Press to resize the columns to their contents");
    m_pLytHeadLine->addWidget(m_pBtnTreeViewResizeRowsAndColumnsToContents);

    QObject::connect(
        m_pBtnTreeViewResizeRowsAndColumnsToContents, &QPushButton::clicked,
        this, &CWdgtIdxTreeLoggers::onBtnTreeViewResizeRowsAndColumnsToContentsClicked);

    m_pLytHeadLine->addSpacing(10);

    // <Button> Expand All
    //--------------------

    QPixmap pxmExpandAll(":/ZS/TreeView/TreeViewExpandAll.png");

    m_pBtnTreeViewExpandAll = new QPushButton();
    m_pBtnTreeViewExpandAll->setIcon(pxmExpandAll);
    m_pBtnTreeViewExpandAll->setFixedSize(m_szBtns);
    m_pBtnTreeViewExpandAll->setToolTip("Press to expand all branches of the tree");
    m_pLytHeadLine->addWidget(m_pBtnTreeViewExpandAll);

    QObject::connect(
        m_pBtnTreeViewExpandAll, &QPushButton::clicked,
        this, &CWdgtIdxTreeLoggers::onBtnTreeViewExpandAllClicked);

    m_pLytHeadLine->addSpacing(10);

    // <Button> Collapse All
    //----------------------

    QPixmap pxmCollapseAll(":/ZS/TreeView/TreeViewCollapseAll.png");

    m_pBtnTreeViewCollapseAll = new QPushButton();
    m_pBtnTreeViewCollapseAll->setIcon(pxmCollapseAll);
    m_pBtnTreeViewCollapseAll->setFixedSize(m_szBtns);
    m_pBtnTreeViewCollapseAll->setToolTip("Press to collapse all branches of the tree");
    m_pLytHeadLine->addWidget(m_pBtnTreeViewCollapseAll);

    QObject::connect(
        m_pBtnTreeViewCollapseAll, &QPushButton::clicked,
        this, &CWdgtIdxTreeLoggers::onBtnTreeViewCollapseAllClicked);

    m_pLytHeadLine->addStretch();

    // <TreeView> Loggers
    //===================

    m_pModel = new CModelIdxTreeLoggers(nullptr);
    m_pModel->setIdxTree(m_pIdxTree);
    m_pTreeView = new CTreeViewIdxTreeLoggers(m_pModel, nullptr);
    m_pLytMain->addWidget(m_pTreeView, 1);

    // Connect to the signals of the tree view
    //----------------------------------------

    if (m_pTreeView != nullptr) {
        QObject::connect(
            m_pTreeView, &QTreeView::expanded,
            this, &CWdgtIdxTreeLoggers::onTreeViewExpanded);
    }

    // <Line> Buttons
    //===============

    if (m_pTreeView != nullptr) {
        m_pTreeView->resizeColumnToContents(CIdxTreeModel::EColumnTreeEntryName);
    }
}

//------------------------------------------------------------------------------
CWdgtIdxTreeLoggers::~CWdgtIdxTreeLoggers()
//------------------------------------------------------------------------------
{
    try {
        delete m_pModel;
    }
    catch (...) {
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtIdxTreeLoggers::onTreeViewExpanded( const QModelIndex& i_modelIdx )
//------------------------------------------------------------------------------
{
    if (i_modelIdx.isValid()) {
        m_pTreeView->resizeColumnToContents(i_modelIdx.column());
    }
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtIdxTreeLoggers::onBtnTreeViewResizeRowsAndColumnsToContentsClicked( bool i_bChecked )
//------------------------------------------------------------------------------
{
    if (m_pTreeView != nullptr) {
        for (int idxClm = 0; idxClm < m_pModel->columnCount(); idxClm++) {
            m_pTreeView->resizeColumnToContents(idxClm);
        }
    }
}

//------------------------------------------------------------------------------
void CWdgtIdxTreeLoggers::onBtnTreeViewExpandAllClicked( bool i_bChecked )
//------------------------------------------------------------------------------
{
    if (m_pTreeView != nullptr) {
        QObject::disconnect(
            m_pTreeView, &QTreeView::expanded,
            this, &CWdgtIdxTreeLoggers::onTreeViewExpanded);
        m_pTreeView->expandAll();
        for (int idxClm = 0; idxClm < m_pModel->columnCount(); idxClm++) {
            m_pTreeView->resizeColumnToContents(idxClm);
        }
        QObject::connect(
            m_pTreeView, &QTreeView::expanded,
            this, &CWdgtIdxTreeLoggers::onTreeViewExpanded);
    }
}

//------------------------------------------------------------------------------
void CWdgtIdxTreeLoggers::onBtnTreeViewCollapseAllClicked( bool i_bChecked )
//------------------------------------------------------------------------------
{
    if (m_pTreeView != nullptr) {
        m_pTreeView->collapseAll();
    }
}
