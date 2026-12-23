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

#include "ZSSysGUI/ZSSysTrcAdminObjIdxTreeModel.h"
#include "ZSSysGUI/ZSSysComboBoxItemDelegate.h"
#include "ZSSys/ZSSysAux.h"
#include "ZSSys/ZSSysTrcAdminObjIdxTree.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysErrResult.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysMutex.h"
#include "ZSSys/ZSSysTrcMethod.h"
#include "ZSSys/ZSSysTrcServer.h"

#include <QtCore/qmutex.h>
#include <QtCore/qfile.h>
#include <QtCore/qthread.h>
#include <QtCore/qtextstream.h>
#include <QtGui/qbitmap.h>
#include <QtGui/qicon.h>

#include "ZSSys/ZSSysMemLeakDump.h"

using namespace ZS::System;
using namespace ZS::System::GUI;


/*******************************************************************************
class CTrcAdminObjsIdxTreeModel : public ZS::System::GUI::CIdxTreeModel
*******************************************************************************/

/*==============================================================================
protected: // class members (hiding class members of base class CIdxTreeModel)
==============================================================================*/

bool CTrcAdminObjsIdxTreeModel::s_bIconsCreated = false;

QPixmap* CTrcAdminObjsIdxTreeModel::s_pPxmBranchEntryNormalOff = nullptr;
QPixmap* CTrcAdminObjsIdxTreeModel::s_pPxmBranchEntrySelectedOff = nullptr;
QPixmap* CTrcAdminObjsIdxTreeModel::s_pPxmLeaveEntryNormalOff = nullptr;
QPixmap* CTrcAdminObjsIdxTreeModel::s_pPxmLeaveEntrySelectedOff = nullptr;
QIcon* CTrcAdminObjsIdxTreeModel::s_pIconRoot = nullptr;
QIcon* CTrcAdminObjsIdxTreeModel::s_pIconBranch = nullptr;
QIcon* CTrcAdminObjsIdxTreeModel::s_pIconLeave = nullptr;

/*==============================================================================
public: // class methods
==============================================================================*/

//------------------------------------------------------------------------------
QIcon CTrcAdminObjsIdxTreeModel::GetIcon(const QString& i_strEntryType)
//------------------------------------------------------------------------------
{
    QIcon icon;
    if (!s_bIconsCreated) {
        #ifdef _WINDOWS
        #pragma push_macro("_ZSSYS_DBGNEW_CLIENT_BLOCK_SUBTYPE")
        #pragma warning( disable : 4005 )
        #define _ZSSYS_DBGNEW_CLIENT_BLOCK_SUBTYPE 0
        #endif

        s_pPxmBranchEntryNormalOff = new QPixmap(":/ZS/TreeView/TrcAdminObjs/TreeViewTrcAdminObjsBranchEntryNormalOff.png");
        s_pPxmBranchEntrySelectedOff = new QPixmap(":/ZS/TreeView/TrcAdminObjs/TreeViewTrcAdminObjsBranchEntrySelectedOff.png");
        s_pPxmLeaveEntryNormalOff = new QPixmap(":/ZS/TreeView/TrcAdminObjs/TreeViewTrcAdminObjsLeaveEntryNormalOff.png");
        s_pPxmLeaveEntrySelectedOff = new QPixmap(":/ZS/TreeView/TrcAdminObjs/TreeViewTrcAdminObjsLeaveEntrySelectedOff.png");

        s_pIconRoot = new QIcon();

        s_pIconRoot->addPixmap(*s_pPxmBranchEntryNormalOff,   QIcon::Normal,   QIcon::Off);
        s_pIconRoot->addPixmap(*s_pPxmBranchEntrySelectedOff, QIcon::Selected, QIcon::Off);
        s_pIconRoot->addPixmap(*s_pPxmBranchEntryNormalOff,   QIcon::Normal,   QIcon::On);
        s_pIconRoot->addPixmap(*s_pPxmBranchEntrySelectedOff, QIcon::Selected, QIcon::On);

        s_pIconBranch = new QIcon();

        s_pIconBranch->addPixmap(*s_pPxmBranchEntryNormalOff,   QIcon::Normal,   QIcon::Off);
        s_pIconBranch->addPixmap(*s_pPxmBranchEntrySelectedOff, QIcon::Selected, QIcon::Off);
        s_pIconBranch->addPixmap(*s_pPxmBranchEntryNormalOff,   QIcon::Normal,   QIcon::On);
        s_pIconBranch->addPixmap(*s_pPxmBranchEntrySelectedOff, QIcon::Selected, QIcon::On);

        s_pIconLeave = new QIcon();

        s_pIconLeave->addPixmap(*s_pPxmLeaveEntryNormalOff,   QIcon::Normal,   QIcon::Off);
        s_pIconLeave->addPixmap(*s_pPxmLeaveEntrySelectedOff, QIcon::Selected, QIcon::Off);
        s_pIconLeave->addPixmap(*s_pPxmLeaveEntryNormalOff,   QIcon::Normal,   QIcon::On);
        s_pIconLeave->addPixmap(*s_pPxmLeaveEntrySelectedOff, QIcon::Selected, QIcon::On);

        #ifdef _WINDOWS
        #pragma warning( default : 4005 )
        #pragma pop_macro("_ZSSYS_DBGNEW_CLIENT_BLOCK_SUBTYPE")
        #endif

        s_bIconsCreated = true;
    }

    if (i_strEntryType.startsWith("R")) {
        if (s_pIconRoot != nullptr) {
            icon = *s_pIconBranch;
        }
    }
    else if (i_strEntryType.startsWith("B")) {
        if (s_pIconBranch != nullptr) {
            icon = *s_pIconBranch;
        }
    }
    else if (i_strEntryType.startsWith("L")) {
        if (s_pIconLeave != nullptr) {
            icon = *s_pIconLeave;
        }
    }
    return icon;
}

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CTrcAdminObjsIdxTreeModel::CTrcAdminObjsIdxTreeModel(QObject* i_pObjParent) :
//------------------------------------------------------------------------------
    CIdxTreeModel(
        /* strName              */ "TrcAdminObjs",
        /* bNamesAreEditable    */ true,
        /* supportedDropActions */ Qt::IgnoreAction,
        /* pObjParent           */ i_pObjParent,
        /* strNameSpace         */ NameSpace(),
        /* strClassName         */ ClassName())
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "ctor",
        /* strMethodInArgs    */ "" );
    #endif
}

//------------------------------------------------------------------------------
CTrcAdminObjsIdxTreeModel::~CTrcAdminObjsIdxTreeModel()
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "dtor",
        /* strMethodInArgs    */ "" );
    #endif

    // Please note that instance counter will be decremented by the base class CIdxTreeModel.
    // If the instance counter is 1 it will be decremented to 0.
    if (s_iInstCount == 1) {
        delete s_pIconRoot;
        s_pIconRoot = nullptr;
        delete s_pIconBranch;
        s_pIconBranch = nullptr;
        delete s_pIconLeave;
        s_pIconLeave = nullptr;

        delete s_pPxmBranchEntryNormalOff;
        s_pPxmBranchEntryNormalOff = nullptr;
        delete s_pPxmBranchEntrySelectedOff;
        s_pPxmBranchEntrySelectedOff = nullptr;
        delete s_pPxmLeaveEntryNormalOff;
        s_pPxmLeaveEntryNormalOff = nullptr;
        delete s_pPxmLeaveEntrySelectedOff;
        s_pPxmLeaveEntrySelectedOff = nullptr;

        s_bIconsCreated = false;
    }
}

/*==============================================================================
public: // instance methods
==============================================================================*/

//------------------------------------------------------------------------------
void CTrcAdminObjsIdxTreeModel::setEnabled(
    CIdxTreeEntry* i_pTreeEntry, EEnabled i_enabled)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TreeEntry: " + QString(i_pTreeEntry == nullptr ? "null" : i_pTreeEntry->keyInTree()) +
            ", Enabled: " + CEnumEnabled(i_enabled).toString();
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setEnabled",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    if (m_pIdxTreeOrig != nullptr) {
        CIdxTreeEntry* pTreeEntry = m_pIdxTreeOrig->findEntry(i_pTreeEntry->keyInTree());
        CTrcAdminObj* pTrcAdminObj = dynamic_cast<CTrcAdminObj*>(pTreeEntry);
        if (pTrcAdminObj != nullptr) {
            pTrcAdminObj->setEnabled(i_enabled);
        }
    }
}

//------------------------------------------------------------------------------
void CTrcAdminObjsIdxTreeModel::setMethodCallsTraceDetailLevel(
    CIdxTreeEntry* i_pTreeEntry, EMethodTraceDetailLevel i_detailLevel)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TreeEntry: " + QString(i_pTreeEntry == nullptr ? "null" : i_pTreeEntry->keyInTree()) +
            ", DetailLevel: " + CEnumMethodTraceDetailLevel(i_detailLevel).toString();
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setMethodCallsTraceDetailLevel",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    if (m_pIdxTreeOrig != nullptr) {
        CIdxTreeEntry* pTreeEntry = m_pIdxTreeOrig->findEntry(i_pTreeEntry->keyInTree());
        CTrcAdminObj* pTrcAdminObj = dynamic_cast<CTrcAdminObj*>(pTreeEntry);
        if (pTrcAdminObj != nullptr) {
            pTrcAdminObj->setMethodCallsTraceDetailLevel(i_detailLevel);
        }
    }
}

//------------------------------------------------------------------------------
void CTrcAdminObjsIdxTreeModel::setRuntimeInfoTraceDetailLevel(
    CIdxTreeEntry* i_pTreeEntry, ELogDetailLevel i_detailLevel)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TreeEntry: " + QString(i_pTreeEntry == nullptr ? "null" : i_pTreeEntry->keyInTree()) +
            ", DetailLevel: " + CEnumLogDetailLevel(i_detailLevel).toString();
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setRuntimeInfoTraceDetailLevel",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    if (m_pIdxTreeOrig != nullptr) {
        CIdxTreeEntry* pTreeEntry = m_pIdxTreeOrig->findEntry(i_pTreeEntry->keyInTree());
        CTrcAdminObj* pTrcAdminObj = dynamic_cast<CTrcAdminObj*>(pTreeEntry);
        if (pTrcAdminObj != nullptr) {
            pTrcAdminObj->setRuntimeInfoTraceDetailLevel(i_detailLevel);
        }
    }
}

//------------------------------------------------------------------------------
void CTrcAdminObjsIdxTreeModel::setObjectNameFilter(
    CIdxTreeEntry* i_pTreeEntry, const QString& i_strFilter)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TreeEntry: " + QString(i_pTreeEntry == nullptr ? "null" : i_pTreeEntry->keyInTree()) +
            ", Filter: " + i_strFilter;
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setObjectNameFilter",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    if (m_pIdxTreeOrig != nullptr) {
        CIdxTreeEntry* pTreeEntry = m_pIdxTreeOrig->findEntry(i_pTreeEntry->keyInTree());
        CTrcAdminObj* pTrcAdminObj = dynamic_cast<CTrcAdminObj*>(pTreeEntry);
        if (pTrcAdminObj != nullptr) {
            pTrcAdminObj->setObjectNameFilter(i_strFilter);
        }
    }
}

//------------------------------------------------------------------------------
void CTrcAdminObjsIdxTreeModel::setMethodNameFilter(
    CIdxTreeEntry* i_pTreeEntry, const QString& i_strFilter)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TreeEntry: " + QString(i_pTreeEntry == nullptr ? "null" : i_pTreeEntry->keyInTree()) +
            ", Filter: " + i_strFilter;
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setMethodNameFilter",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    if (m_pIdxTreeOrig != nullptr) {
        CIdxTreeEntry* pTreeEntry = m_pIdxTreeOrig->findEntry(i_pTreeEntry->keyInTree());
        CTrcAdminObj* pTrcAdminObj = dynamic_cast<CTrcAdminObj*>(pTreeEntry);
        if (pTrcAdminObj != nullptr) {
            pTrcAdminObj->setMethodNameFilter(i_strFilter);
        }
    }
}

//------------------------------------------------------------------------------
void CTrcAdminObjsIdxTreeModel::setTraceDataFilter(
    CIdxTreeEntry* i_pTreeEntry, const QString& i_strFilter)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TreeEntry: " + QString(i_pTreeEntry == nullptr ? "null" : i_pTreeEntry->keyInTree()) +
            ", Filter: " + i_strFilter;
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setTraceDataFilter",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    if (m_pIdxTreeOrig != nullptr) {
        CIdxTreeEntry* pTreeEntry = m_pIdxTreeOrig->findEntry(i_pTreeEntry->keyInTree());
        CTrcAdminObj* pTrcAdminObj = dynamic_cast<CTrcAdminObj*>(pTreeEntry);
        if (pTrcAdminObj != nullptr) {
            pTrcAdminObj->setTraceDataFilter(i_strFilter);
        }
    }
}

/*==============================================================================
protected slots: // overridables of base class CIdxTreeModel
==============================================================================*/

//------------------------------------------------------------------------------
void CTrcAdminObjsIdxTreeModel::onIdxTreeEntryChanged(const QString& i_strKeyInTree)
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "TreeEntry: " + i_strKeyInTree;
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "onIdxTreeEntryChanged",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
    CIdxTreeEntry* pTreeEntryOrig = nullptr;
    if (m_pIdxTreeOrig != nullptr) {
        pTreeEntryOrig = m_pIdxTreeOrig->findEntry(i_strKeyInTree);
        CIdxTreeEntry* pTreeEntry = findEntry(i_strKeyInTree);
        if ((pTreeEntryOrig != nullptr) && (pTreeEntry != nullptr)) {
            if (pTreeEntryOrig != pTreeEntry) {
                CTrcAdminObj* pTrcAdminObjOrig = dynamic_cast<CTrcAdminObj*>(pTreeEntryOrig);
                CTrcAdminObj* pTrcAdminObj = dynamic_cast<CTrcAdminObj*>(pTreeEntry);
                if ((pTrcAdminObjOrig != nullptr) && (pTrcAdminObj != nullptr)) {
                    pTrcAdminObj->setEnabled(pTrcAdminObjOrig->getEnabled());
                    pTrcAdminObj->setMethodCallsTraceDetailLevel(pTrcAdminObjOrig->getMethodCallsTraceDetailLevel());
                    pTrcAdminObj->setRuntimeInfoTraceDetailLevel(pTrcAdminObjOrig->getRuntimeInfoTraceDetailLevel());
                    pTrcAdminObj->setObjectNameFilter(pTrcAdminObjOrig->getObjectNameFilter());
                    pTrcAdminObj->setMethodNameFilter(pTrcAdminObjOrig->getMethodNameFilter());
                    pTrcAdminObj->setTraceDataFilter(pTrcAdminObjOrig->getTraceDataFilter());
                }
            }
            QModelIndex modelIdxTL = index(i_strKeyInTree, 0);
            QModelIndex modelIdxBR = index(i_strKeyInTree, columnCount()-1);
            emit_dataChanged(modelIdxTL, modelIdxBR);
        }
    }
}

/*==============================================================================
public: // overridables of base class QAbstractItemModel
==============================================================================*/

//------------------------------------------------------------------------------
int CTrcAdminObjsIdxTreeModel::columnCount( const QModelIndex& i_modelIdxParent ) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdxParent {" + modelIdx2Str(i_modelIdxParent) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "columnCount",
        /* strMethodInArgs    */ strMthInArgs );
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(EColumnCount);
    }
    #endif
    return EColumnCount;
}

//------------------------------------------------------------------------------
QVariant CTrcAdminObjsIdxTreeModel::headerData(
    int i_iSection, Qt::Orientation i_orientation, int i_iRole ) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "Section: " + QString::number(i_iSection) +
            ", Orientation: " + qOrientation2Str(i_orientation) +
            ", Role: " + qItemDataRole2Str(i_iRole);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "headerData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QVariant varData;

    if (i_orientation == Qt::Horizontal) {
        if (i_iSection >= 0 && i_iSection < CIdxTreeModel::EColumnCount) {
            varData = CIdxTreeModel::headerData(i_iSection, i_orientation, i_iRole);
        }
        else if (i_iSection >= CIdxTreeModel::EColumnCount) {
            switch (i_iSection) {
                case EColumnRefCount: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "RefCount";
                    }
                    break;
                }
                case EColumnEnabled: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "Enabled";
                    }
                    break;
                }
                case EColumnMethodCallsDetailLevel: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "MethodCallsLevel";
                    }
                    break;
                }
                case EColumnRuntimeInfoDetailLevel: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "RuntimeInfoLevel";
                    }
                    break;
                }
                case EColumnObjNameFilter: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "Filter\nObject Names";
                    }
                    break;
                }
                case EColumnMethodNameFilter: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "Filter\nMethods";
                    }
                    break;
                }
                case EColumnDataFilter: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "Filter\nData";
                    }
                    break;
                }
                case EColumnNameSpace: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "NameSpace";
                    }
                    break;
                }
                case EColumnClassName: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "ClassName";
                    }
                    break;
                }
                case EColumnObjName: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "ObjName";
                    }
                    break;
                }
                case EColumnObjThreadName: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "Thread";
                    }
                    break;
                }
                case EColumnObjAddress: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "ObjAddress";
                    }
                    break;
                }
                default: {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = "?";
                    }
                    else if (i_iRole == Qt::SizeHintRole) {
                        //varData = QSize(10,16);
                    }
                    break;
                }
            }
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(varData.toString());
    }
    #endif
    return varData;
}

//------------------------------------------------------------------------------
Qt::ItemFlags CTrcAdminObjsIdxTreeModel::flags(const QModelIndex& i_modelIdx) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs = "ModelIdx {" + modelIdx2Str(i_modelIdx) + "}";
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "flags",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    Qt::ItemFlags uFlags = QAbstractItemModel::flags(i_modelIdx);
    if (i_modelIdx.isValid()) {
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
        CTrcAdminObj* pTrcAdminObj = nullptr;
        if (pTreeEntry != nullptr && pTreeEntry->isLeave()) {
            pTrcAdminObj = dynamic_cast<CTrcAdminObj*>(pTreeEntry);
        }
        if (pTrcAdminObj != nullptr) {
            if (i_modelIdx.column() == EColumnEnabled) {
                uFlags |= Qt::ItemIsUserCheckable;
            }
            else if ((i_modelIdx.column() == EColumnMethodCallsDetailLevel)
                  || (i_modelIdx.column() == EColumnRuntimeInfoDetailLevel)) {
                uFlags |= Qt::ItemIsEditable;
            }
        }
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(qItemFlags2Str(uFlags));
    }
    #endif
    return uFlags;
}

//------------------------------------------------------------------------------
QVariant CTrcAdminObjsIdxTreeModel::data( const QModelIndex& i_modelIdx, int i_iRole ) const
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs  = "ModelIdx {" + modelIdx2Str(i_modelIdx, i_iRole) + "}" +
            ", Role: " + CIdxTreeModel::role2Str(i_iRole);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "data",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    QVariant varData;
    CIdxTreeEntry* pTreeEntry = nullptr;
    if (!i_modelIdx.isValid()) {
        pTreeEntry = idxTree() == nullptr ? nullptr : idxTree()->root();
    }
    else {
        pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
    }
    if (pTreeEntry != nullptr) {
        CTrcAdminObj* pTrcAdminObj = nullptr;
        if (pTreeEntry->isLeave()) {
            pTrcAdminObj = dynamic_cast<CTrcAdminObj*>(pTreeEntry);
        }
        switch (i_modelIdx.column()) {
            case CIdxTreeModel::EColumnTreeEntryName: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole || i_iRole == Qt::ToolTipRole || i_iRole == Qt::ForegroundRole) {
                    QString strKeyInTree = pTreeEntry->keyInTree();
                    if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                        varData = pTreeEntry->name();
                    }
                    else if (i_iRole == Qt::ToolTipRole) {
                        QString strData;
                        strData  = "KeyInTree: " + strKeyInTree +
                            "\nKeyInParentBranch: " + pTreeEntry->keyInParentBranch() +
                            "\nIdxInTree: " + QString::number(pTreeEntry->indexInTree()) +
                            "\nIdxInParentBranch: " + QString::number(pTreeEntry->indexInParentBranch());
                        varData = strData;
                    }
                }
                else if (i_iRole == Qt::DecorationRole) {
                    varData = GetIcon(pTreeEntry->entryTypeSymbol());
                }
                break;
            }
            case CIdxTreeModel::EColumnInternalId: {
                if (i_iRole == Qt::DisplayRole) {
                    varData = QString::number(i_modelIdx.internalId()) + " (" + pointer2Str(i_modelIdx.internalPointer()) + ")";
                }
                break;
            }
            case CIdxTreeModel::EColumnTreeEntryType: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                    varData = pTreeEntry->entryType2Str();
                }
                break;
            }
            case CIdxTreeModel::EColumnIdxInTree: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                    varData = pTreeEntry->indexInTree();
                }
                break;
            }
            case CIdxTreeModel::EColumnIdxInParentBranch: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                    varData = pTreeEntry->indexInParentBranch();
                }
                break;
            }
            case CIdxTreeModel::EColumnKeyInTree: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                    varData = pTreeEntry->keyInTree();
                }
                break;
            }
            case CIdxTreeModel::EColumnKeyInParentBranch: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                    varData = pTreeEntry->keyInParentBranch();
                }
                break;
            }
            case EColumnRefCount: {
                if (i_iRole == Qt::DisplayRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = QString::number(pTrcAdminObj->getRefCount());
                    }
                }
                break;
            }
            case EColumnEnabled: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = pTrcAdminObj->isEnabled();
                    }
                }
                else if (i_iRole == Qt::CheckStateRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = pTrcAdminObj->isEnabled() ? Qt::Checked : Qt::Unchecked;
                    }
                }
                else if (i_iRole == Qt::TextAlignmentRole) {
                    varData = static_cast<int>(Qt::AlignHCenter | Qt::AlignVCenter);
                }
                break;
            }
            case EColumnMethodCallsDetailLevel: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = CEnumMethodTraceDetailLevel(pTrcAdminObj->getMethodCallsTraceDetailLevel()).toString();
                    }
                }
                else if (i_iRole == Qt::AccessibleTextRole) {
                    QList<SComboBoxItem> arItems;
                    for (CEnumMethodTraceDetailLevel eDetailLevel = 0; eDetailLevel < CEnumMethodTraceDetailLevel::count(); ++eDetailLevel) {
                        arItems.append(SComboBoxItem(eDetailLevel.toString()));
                    }
                    varData.setValue(arItems);
                }
                break;
            }
            case EColumnRuntimeInfoDetailLevel: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = CEnumLogDetailLevel(pTrcAdminObj->getRuntimeInfoTraceDetailLevel()).toString();
                    }
                }
                else if (i_iRole == Qt::AccessibleTextRole) {
                    QList<SComboBoxItem> arItems;
                    for (CEnumLogDetailLevel eDetailLevel = 0; eDetailLevel < CEnumLogDetailLevel::count(); ++eDetailLevel) {
                        arItems.append(SComboBoxItem(eDetailLevel.toString()));
                    }
                    varData.setValue(arItems);
                }
                break;
            }
            case EColumnObjNameFilter: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = pTrcAdminObj->getObjectNameFilter();
                    }
                }
                break;
            }
            case EColumnMethodNameFilter: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = pTrcAdminObj->getMethodNameFilter();
                    }
                }
                break;
            }
            case EColumnDataFilter: {
                if (i_iRole == Qt::DisplayRole || i_iRole == Qt::EditRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = pTrcAdminObj->getTraceDataFilter();
                    }
                }
                break;
            }
            case EColumnNameSpace: {
                if (i_iRole == Qt::DisplayRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = pTrcAdminObj->getNameSpace();
                    }
                }
                break;
            }
            case EColumnClassName: {
                if (i_iRole == Qt::DisplayRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = pTrcAdminObj->getClassName();
                    }
                }
                break;
            }
            case EColumnObjName: {
                if (i_iRole == Qt::DisplayRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = pTrcAdminObj->getObjectName();
                    }
                }
                break;
            }
            case EColumnObjThreadName: {
                if (i_iRole == Qt::DisplayRole) {
                    if (pTrcAdminObj != nullptr) {
                        varData = pTrcAdminObj->getObjectThreadName();
                    }
                }
                break;
            }
            case EColumnObjAddress: {
                if (i_iRole == Qt::DisplayRole) {
                    if (pTrcAdminObj != nullptr) {
                        if (sizeof(pTrcAdminObj) == sizeof(quint32)) { // 32 bit machines
                            quint32 ulAddr;
                            quint32* pulAddr = &ulAddr;
                            memcpy( pulAddr, &pTrcAdminObj, sizeof(pTrcAdminObj) );
                            varData = "0x" + QString::number(ulAddr,16);
                        }
                        else if (sizeof(pTrcAdminObj) == sizeof(quint64)) { // 64 bit machines
                            quint64 ulAddr;
                            quint64* pulAddr = &ulAddr;
                            memcpy( pulAddr, &pTrcAdminObj, sizeof(pTrcAdminObj) );
                            varData = "0x" + QString::number(ulAddr,16);
                        }
                    }
                }
                break;
            }
            default: {
                break;
            }
        }
    }

    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(varData.toString());
    }
    #endif

    return varData;
}

//------------------------------------------------------------------------------
bool CTrcAdminObjsIdxTreeModel::setData( const QModelIndex& i_modelIdx, const QVariant& i_varData, int i_iRole )
//------------------------------------------------------------------------------
{
    #ifdef ZS_TRACE_GUI_MODELS
    QString strMthInArgs;
    if (areMethodCallsActive(m_pTrcAdminObj, EMethodTraceDetailLevel::ArgsNormal)) {
        strMthInArgs  = "ModelIdx {" + modelIdx2Str(i_modelIdx, i_iRole) + "}" +
            ", Data: " + i_varData.toString() +
            ", Role: " + CIdxTreeModel::role2Str(i_iRole);
    }
    CMethodTracer mthTracer(
        /* pTrcAdminObj       */ m_pTrcAdminObj,
        /* eFilterDetailLevel */ EMethodTraceDetailLevel::EnterLeave,
        /* strMethod          */ "setData",
        /* strMethodInArgs    */ strMthInArgs );
    #endif

    bool bOk = false;

    if (i_iRole == Qt::EditRole && i_varData.isValid() && i_modelIdx.isValid()) {
        CIdxTreeEntry* pTreeEntry = nullptr;
        if (i_modelIdx.isValid()) {
            pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
        }

        // The trace admin object of the original index tree got to be modified.
        // If object data is changed, the model is informed with the dataChanged signal
        // and updates the data in the model used for the tree view.
        if (pTreeEntry != nullptr) {
            CIdxTreeLocker idxTreeLocker(m_pIdxTreeOrig);
            CTrcAdminObj* pTrcAdminObj = nullptr;
            if (pTreeEntry->isLeave()) {
                pTrcAdminObj = dynamic_cast<CTrcAdminObj*>(m_pIdxTreeOrig->findEntry(pTreeEntry->keyInTree()));
            }
            switch (i_modelIdx.column()) {
                case EColumnEnabled: {
                    if( pTrcAdminObj != nullptr ) {
                        try {
                            CEnumEnabled enabled = static_cast<EEnabled>(i_varData.toBool());
                            pTrcAdminObj->setEnabled(enabled.enumerator());
                        }
                        catch (CException&) {
                        }
                    }
                    break;
                }
                case EColumnMethodCallsDetailLevel: {
                    if( pTrcAdminObj != nullptr ) {
                        QString strData = i_varData.toString();
                        bool bOk = false;
                        CEnumMethodTraceDetailLevel eDetailLevel = CEnumMethodTraceDetailLevel::fromString(strData, &bOk);
                        if (bOk) {
                            pTrcAdminObj->setMethodCallsTraceDetailLevel(eDetailLevel.enumerator());
                        }
                    }
                    break;
                }
                case EColumnRuntimeInfoDetailLevel: {
                    if( pTrcAdminObj != nullptr ) {
                        QString strData = i_varData.toString();
                        bool bOk = false;
                        CEnumLogDetailLevel eDetailLevel = CEnumLogDetailLevel::fromString(strData, &bOk);
                        if (bOk) {
                            pTrcAdminObj->setRuntimeInfoTraceDetailLevel(eDetailLevel.enumerator());
                        }
                    }
                    break;
                }
                case EColumnObjNameFilter: {
                    if( pTrcAdminObj != nullptr ) {
                        pTrcAdminObj->setObjectNameFilter(i_varData.toString());
                    }
                    break;
                }
                case EColumnMethodNameFilter: {
                    if( pTrcAdminObj != nullptr ) {
                        pTrcAdminObj->setMethodNameFilter(i_varData.toString());
                    }
                    break;
                }
                case EColumnDataFilter: {
                    if( pTrcAdminObj != nullptr ) {
                        pTrcAdminObj->setTraceDataFilter(i_varData.toString());
                    }
                    break;
                }
                default: {
                    break;
                }
            }
        }
        bOk = true;
    }
    if (bOk) {
        // Please note that if the name has been changed there is no need to emit the
        // dataChanged signal here. The index tree will change the name of the node and
        // will emit the signals in the following order:
        // - treeEntryAboutToBeRenamed
        // - treeEntryKeyInTreeChanged
        // - treeEntryRenamed
        // This model is connected to the "treeEntryKeyInTreeChanged" signal
        // and emits the dataChanged signal for the changed tree node.
        // Please note that the index tree may be changed by anyone else
        // and not just be this model so this is the way it has to be.
        // But emitting the signal in case any other attribute has been changed
        // (e.g. the selection state) the data changed signal must be emitted.
        // So we do it here for all attributes.
        emit dataChanged(i_modelIdx, i_modelIdx);
    }
    #ifdef ZS_TRACE_GUI_MODELS
    if (mthTracer.areMethodCallsActive(EMethodTraceDetailLevel::ArgsNormal)) {
        mthTracer.setMethodReturn(bool2Str(bOk));
    }
    #endif
    return bOk;
}
