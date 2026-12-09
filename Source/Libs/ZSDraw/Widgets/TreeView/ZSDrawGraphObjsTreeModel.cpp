/*******************************************************************************

Copyright 2004 - 2022 by ZeusSoft, Ing. Buero Bauer
                         Gewerbepark 28
                         D-83670 Bad Heilbrunn
                         Tel: 0049 8046 9488
                         www.zeussoft.de
                         E-Mail: mailbox@zeussoft.de

--------------------------------------------------------------------------------

Content: This file is part of the ZSQtLib.

*******************************************************************************/

#include "ZSDraw/Widgets/TreeView/ZSDrawGraphObjsTreeModel.h"
#include "ZSDraw/Drawing/GraphObjs/ZSDrawGraphObj.h"
#include "ZSDraw/Drawing/ZSDrawingScene.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactories.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactory.h"
#include "ZSSysGUI/ZSSysIdxTreeModelEntry.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtGui/QBitmap>
#include <QtGui/QPainter>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;
using namespace ZS::Draw;


/*******************************************************************************
class ZSDRAWDLL_API CModelIdxTreeGraphObjs : public ZS::System::GUI::CModelIdxTree
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Constructs the index tree model for the graphical objects of the
           given drawing scene.

    Initializes the icons used to decorate the root entry, selection point
    entries, label entries, branch entries and leave entries of the tree view.

    @param i_pDrawingScene [in]
        Drawing scene whose index tree of graphical objects (CIdxTree) should
        be presented by this model. Must not be nullptr.
    @param i_pObjParent [in]
        Parent object (default nullptr).
*/
CModelIdxTreeGraphObjs::CModelIdxTreeGraphObjs(
    CDrawingScene* i_pDrawingScene, QObject* i_pObjParent ) :
//------------------------------------------------------------------------------
    CModelIdxTree(
        i_pDrawingScene->getGraphObjsIdxTree(),
        true, (Qt::CopyAction | Qt::MoveAction),
        i_pObjParent, NameSpace() + "::Widgets::TreeView", ClassName())
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "ctor",
        /* strAddInfo   */ "" );
    #endif

    QPixmap pxmRootEntryNormalOff(":/ZS/TreeView/FileExplorer/TreeViewFileExplorerBranchEntryNormalOff.png");
    QPixmap pxmRootEntryNormalOn(":/ZS/TreeView/FileExplorer/TreeViewFileExplorerBranchEntryNormalOn.png");
    QPixmap pxmRootEntryDisabledOff(":/ZS/TreeView/FileExplorer/TreeViewFileExplorerBranchEntryDisabledOff.png");
    QPixmap pxmRootEntryDisabledOn(":/ZS/TreeView/FileExplorer/TreeViewFileExplorerBranchEntryDisabledOn.png");
    QPixmap pxmRootEntryActiveOff(":/ZS/TreeView/FileExplorer/TreeViewFileExplorerBranchEntryActiveOff.png");
    QPixmap pxmRootEntryActiveOn(":/ZS/TreeView/FileExplorer/TreeViewFileExplorerBranchEntryActiveOn.png");
    QPixmap pxmRootEntrySelectedOff(":/ZS/TreeView/FileExplorer/TreeViewFileExplorerBranchEntrySelectedOff.png");
    QPixmap pxmRootEntrySelectedOn(":/ZS/TreeView/FileExplorer/TreeViewFileExplorerBranchEntrySelectedOn.png");

    m_iconRootEntry.addPixmap(pxmRootEntryNormalOff, QIcon::Normal, QIcon::Off);
    m_iconRootEntry.addPixmap(pxmRootEntryNormalOn, QIcon::Normal, QIcon::On);
    m_iconRootEntry.addPixmap(pxmRootEntryActiveOff, QIcon::Active, QIcon::Off);
    m_iconRootEntry.addPixmap(pxmRootEntryActiveOn, QIcon::Active, QIcon::On);
    m_iconRootEntry.addPixmap(pxmRootEntryDisabledOff, QIcon::Disabled, QIcon::Off);
    m_iconRootEntry.addPixmap(pxmRootEntryDisabledOn, QIcon::Disabled, QIcon::On);
    m_iconRootEntry.addPixmap(pxmRootEntrySelectedOff, QIcon::Selected, QIcon::Off);
    m_iconRootEntry.addPixmap(pxmRootEntrySelectedOn, QIcon::Selected, QIcon::On);

    QPixmap pxmSelectionPointNormalOff(":/ZS/Draw/GraphObjSelectionPoint16x16.png");
    QPixmap pxmSelectionPointEntrySelectedOff(":/ZS/Draw/GraphObjSelectionPoint16x16.png");
    m_iconSelectionPointEntry.addPixmap(pxmSelectionPointNormalOff, QIcon::Normal, QIcon::Off);
    m_iconSelectionPointEntry.addPixmap(pxmSelectionPointEntrySelectedOff, QIcon::Selected, QIcon::Off);

    QPixmap pxmLabelNormalOff(":/ZS/Draw/GraphObjLabel16x16.png");
    QPixmap pxmLabelEntrySelectedOff(":/ZS/Draw/GraphObjLabel16x16.png");
    m_iconLabelEntry.addPixmap(pxmLabelNormalOff, QIcon::Normal, QIcon::Off);
    m_iconLabelEntry.addPixmap(pxmLabelEntrySelectedOff, QIcon::Selected, QIcon::Off);

    QPixmap pxmBranchNormalOff(":/ZS/TreeView/TreeViewBranchEntry.png");
    QPixmap pxmBranchEntrySelectedOff(":/ZS/TreeView/TreeViewBranchEntry.png");
    m_iconBranchEntry.addPixmap(pxmBranchNormalOff, QIcon::Normal, QIcon::Off);
    m_iconBranchEntry.addPixmap(pxmBranchEntrySelectedOff, QIcon::Selected, QIcon::Off);

    QPixmap pxmLeaveNormalOff(":/ZS/TreeView/TreeViewLeaveEntry.png");
    QPixmap pxmLeaveEntrySelectedOff(":/ZS/TreeView/TreeViewLeaveEntry.png");
    m_iconLeaveEntry.addPixmap(pxmLeaveNormalOff, QIcon::Normal, QIcon::Off);
    m_iconLeaveEntry.addPixmap(pxmLeaveEntrySelectedOff, QIcon::Selected, QIcon::Off);
}

//------------------------------------------------------------------------------
/*! @brief Destroys the index tree model.
*/
CModelIdxTreeGraphObjs::~CModelIdxTreeGraphObjs()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "dtor",
        /* strAddInfo   */ "" );
    #endif
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CModelIdxTreeGraphObjs::setGraphObjSortOrder(EGraphObjSortOrder i_sortOrder)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = CEnumGraphObjSortOrder(i_sortOrder).toString();
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObj,
        /* iDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "setSortOrder",
        /* strAddInfo   */ strMthInArgs );
    #endif

    if (m_graphObjSortOrder != i_sortOrder) {
        m_graphObjSortOrder = i_sortOrder;
    }
}

//------------------------------------------------------------------------------
EGraphObjSortOrder CModelIdxTreeGraphObjs::graphObjSortOrder() const
//------------------------------------------------------------------------------
{
    return m_graphObjSortOrder;
}

/*==============================================================================
public: // must overridables of base class QAbstractItemModel
==============================================================================*/

//------------------------------------------------------------------------------
/*! @brief Returns the data stored under the given role for the item referred
           to by the given model index.

    For the name column the entry's name is returned for the display and edit
    roles and the corresponding icon (root, graphical object tool icon,
    selection point, label, branch or leave icon) is returned for the
    decoration role. The tool icon of graphical objects is decorated with a
    small red/white selection marker if the graphics item is currently
    selected. For all other columns the base class implementation is used.

    @param i_modelIdx [in]
        Model index of the item for which data is requested.
    @param i_iRole [in]
        Data role (e.g. Qt::DisplayRole, Qt::EditRole, Qt::DecorationRole).

    @return The requested data as QVariant or an invalid QVariant if no data
            is available for the given index and role.
*/
QVariant CModelIdxTreeGraphObjs::data( const QModelIndex& i_modelIdx, int i_iRole ) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObjNoisyMethods, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + modelIdx2Str(i_modelIdx) + "}" + ", Role: " + qItemDataRole2Str(i_iRole);
    }
    CMethodTracer mthTracer(
        /* pAdminObj    */ m_pTrcAdminObjNoisyMethods,
        /* iFilterLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod    */ "data",
        /* strAddInfo   */ strMthInArgs );
    #endif

    QVariant varData;
    CModelIdxTreeEntry* pModelTreeEntry = nullptr;
    if (i_modelIdx.isValid()) {
        pModelTreeEntry = static_cast<CModelIdxTreeEntry*>(i_modelIdx.internalPointer());
    }

    CIdxTreeEntry* pIdxTreeEntry = nullptr;
    if (pModelTreeEntry != nullptr) {
        pIdxTreeEntry = m_pIdxTree->findEntry(pModelTreeEntry->keyInTree());
    }

    if (pIdxTreeEntry != nullptr) {
        QGraphicsItem* pGraphicsItem = dynamic_cast<QGraphicsItem*>(pIdxTreeEntry);
        CGraphObj* pGraphObj = dynamic_cast<CGraphObj*>(pIdxTreeEntry);

        if (i_modelIdx.column() == EColumnTreeEntryName) {
            if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                varData = pIdxTreeEntry->name();
            }
            else if (i_iRole == Qt::DecorationRole) {
                if (pIdxTreeEntry->isRoot()) {
                    varData = m_iconRootEntry;
                }
                else if (pGraphObj != nullptr && pGraphicsItem != nullptr) {
                    CObjFactory* pObjFactory = CObjFactories::getObjFactory(
                        pGraphObj->factoryGroupName(), pGraphObj->typeAsString());
                    if (pObjFactory != nullptr) {
                        QPixmap pxm = pObjFactory->toolIconPixmap();
                        if (pGraphicsItem->isSelected()) {
                            QPainter painter(&pxm);
                            painter.setPen(Qt::red);
                            painter.setBrush(Qt::white);
                            QSize size = pxm.size();
                            painter.drawEllipse(0, size.height()/2-3, 6, 6);
                        }
                        varData = pxm;
                    }
                    else if (pGraphObj->isSelectionPoint()) {
                        varData = m_iconSelectionPointEntry;
                    }
                    else if (pGraphObj->isLabel()) {
                        varData = m_iconLabelEntry;
                    }
                    else if (pIdxTreeEntry->isBranch()) {
                        varData = m_iconBranchEntry;
                    }
                    else {
                        varData = m_iconLeaveEntry;
                    }
                    #pragma message(__TODO__"Small icons for states")
                    if (pGraphicsItem->isActive()) {
                    }
                    if ( pGraphicsItem->isEnabled()) {
                    }
                    if (pGraphicsItem->isSelected()) {
                    }
                }
            }
        }
        else {
            varData = CModelIdxTree::data(i_modelIdx, i_iRole);
        }
    }
    return varData;
}
