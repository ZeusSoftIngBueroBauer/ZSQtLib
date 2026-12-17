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

#include "ZSPhysValGUI/ZSPhysUnitsWdgt.h"
#include "ZSPhysValGUI/ZSPhysUnitsTreeWdgt.h"
#include "ZSPhysValGUI/ZSPhysTreeEntriesWdgt.h"
#include "ZSPhysVal/ZSPhysUnitsIdxTree.h"

#include <QtCore/qabstractitemmodel.h>
#include <QtCore/qsettings.h>
#include <QtWidgets/qlayout.h>
#include <QtWidgets/qpushbutton.h>
#include <QtWidgets/qsplitter.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::PhysVal;
using namespace ZS::PhysVal::GUI;


/*******************************************************************************
class CWdgtUnits : public QWidget
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CWdgtUnits::CWdgtUnits(
    QWidget* i_pWdgtParent, Qt::WindowFlags i_wflags ) :
//------------------------------------------------------------------------------
    QWidget(i_pWdgtParent, i_wflags)
{
    setObjectName( CIdxTreeUnits::GetInstance()->objectName() );

    m_pLytMain = new QVBoxLayout();
    setLayout(m_pLytMain);

    // Split View with Tree View and Branch Content Widget
    //====================================================

    m_pSplitter = new QSplitter(Qt::Horizontal);
    m_pLytMain->addWidget(m_pSplitter, 1);

    // <TreeView>
    //-----------

    m_pWdgtTreeView = new CWdgtUnitsTree();
    m_pWdgtTreeView->setMinimumWidth(50);
    m_pSplitter->addWidget(m_pWdgtTreeView);

    QObject::connect(
        m_pWdgtTreeView, &CWdgtUnitsTree::currentRowChanged,
        this, &CWdgtUnits::onTreeViewCurrentRowChanged );

    // <TableView>
    //------------

    m_pWdgtTreeEntries = new CWdgtTreeEntries();
    m_pSplitter->addWidget(m_pWdgtTreeEntries);

    // <Geometry>
    //===================

    QSettings settings;
    restoreGeometry( settings.value(ClassName() + "/" + objectName() + "/Geometry").toByteArray() );
    QList<int> listSizes = m_pSplitter->sizes();
    for (int idx = 0; idx < listSizes.count(); idx++) {
        listSizes[idx] = settings.value( ClassName() + "/" + objectName() + "/SplitterHeight" + QString::number(idx), 50 ).toInt();
    }
    m_pSplitter->setSizes(listSizes);
}

//------------------------------------------------------------------------------
CWdgtUnits::~CWdgtUnits()
//------------------------------------------------------------------------------
{
    QSettings settings;
    QList<int> listSizes = m_pSplitter->sizes();
    for (int idx = 0; idx < listSizes.count(); idx++) {
        settings.setValue( ClassName() + "/" + objectName() + "/SplitterHeight" + QString::number(idx), listSizes[idx] );
    }
    settings.setValue( ClassName() + "/" + objectName() + "/Geometry", saveGeometry());
    QObject::disconnect(
        m_pWdgtTreeView, &CWdgtUnitsTree::currentRowChanged,
        this, &CWdgtUnits::onTreeViewCurrentRowChanged );
}

/*==============================================================================
protected slots:
==============================================================================*/

//------------------------------------------------------------------------------
void CWdgtUnits::onTreeViewCurrentRowChanged(
    const QModelIndex& i_modelIdxCurr, const QModelIndex& i_modelIdxPrev )
//------------------------------------------------------------------------------
{
    if (i_modelIdxCurr.isValid()) {
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdxCurr.internalPointer());
        if (pTreeEntry != nullptr) {
            m_pWdgtTreeEntries->setKeyInTreeOfRootEntry(pTreeEntry->keyInTree());
        }
        else {
            m_pWdgtTreeEntries->setKeyInTreeOfRootEntry("");
        }
    }
}
