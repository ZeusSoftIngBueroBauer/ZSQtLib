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

#include "ZSDraw/Widgets/ObjFactories/ZSDrawObjFactoriesModel.h"
#include "ZSDraw/Drawing/ObjFactories/ZSDrawObjFactory.h"
#include "ZSSys/ZSSysErrResult.h"
#include "ZSSys/ZSSysException.h"
#include "ZSSys/ZSSysTrcAdminObj.h"
#include "ZSSys/ZSSysTrcMethod.h"

#include <QtCore/qmimedata.h>
#include <QtCore/qmutex.h>
#include <QtCore/qfile.h>
#include <QtCore/qthread.h>
#include <QtXml/qdom.h>

#include "ZSSys/ZSSysMemLeakDump.h"


using namespace ZS::System;
using namespace ZS::System::GUI;
using namespace ZS::Draw;


/*******************************************************************************
class CObjFactoriesModel : ZS::System::GUI::CIdxTreeModel
*******************************************************************************/

/*==============================================================================
public: // ctors and dtor
==============================================================================*/

//------------------------------------------------------------------------------
CObjFactoriesModel::CObjFactoriesModel(
    CIdxTree* i_pIdxTree, QObject* i_pObjParent ) :
//------------------------------------------------------------------------------
    ZS::System::GUI::CIdxTreeModel(
        /* strName        */ "ObjFactories",
        /* bNamesEditable */ false,
        /* dropActions    */ Qt::IgnoreAction,
        /* pObjParent     */ i_pObjParent,
        /* strNameSpace   */ NameSpace(),
        /* strClassName   */ ClassName())
{
    setIdxTree(i_pIdxTree);
}

//------------------------------------------------------------------------------
CObjFactoriesModel::~CObjFactoriesModel()
//------------------------------------------------------------------------------
{
}

/*==============================================================================
public: // overridables of base class QAbstractItemModel, overriding implementation in class CIdxTreeModel
==============================================================================*/

//------------------------------------------------------------------------------
int CObjFactoriesModel::columnCount( const QModelIndex& /*i_modelIdxParent*/ ) const
//------------------------------------------------------------------------------
{
    return EColumnCount;
}

//------------------------------------------------------------------------------
QVariant CObjFactoriesModel::data( const QModelIndex& i_modelIdx, int i_iRole ) const
//------------------------------------------------------------------------------
{
    QVariant varData;
    if (i_modelIdx.isValid()) {
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
        if (pTreeEntry != nullptr) {
            CObjFactory* pObjFactory = CObjFactory::findObjFactory(pTreeEntry->keyInTree());
            switch (i_modelIdx.column()) {
                case EColumnNodeName:
                {
                    if (i_iRole == Qt::DisplayRole) {
                        varData = pTreeEntry->name();
                    }
                    else if (i_iRole == Qt::DecorationRole) {
                        if (pObjFactory == nullptr) {
                            varData = ZS::System::GUI::CIdxTreeModel::getIcon(
                                pTreeEntry->entryTypeSymbol());
                        }
                        else {
                            varData = pObjFactory->toolIconPixmap();
                        }
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }
    return varData;
}

//------------------------------------------------------------------------------
Qt::ItemFlags CObjFactoriesModel::flags( const QModelIndex& i_modelIdx ) const
//------------------------------------------------------------------------------
{
    Qt::ItemFlags flags = QAbstractItemModel::flags(i_modelIdx);
    if (i_modelIdx.isValid()) {
        CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(i_modelIdx.internalPointer());
        if (pTreeEntry != nullptr) {
            CObjFactory* pObjFactory = CObjFactory::findObjFactory(pTreeEntry->keyInTree());
            if (pObjFactory != nullptr) {
                flags |= Qt::ItemIsDragEnabled;
            }
        }
    }
    return flags;
}

//------------------------------------------------------------------------------
QVariant CObjFactoriesModel::headerData(
    int i_iSection,
    Qt::Orientation i_orientation,
    int i_iRole ) const
//------------------------------------------------------------------------------
{
    QVariant varData;
    if (i_orientation == Qt::Horizontal) {
        switch (i_iSection) {
            case EColumnNodeName:
            {
                if (i_iRole == Qt::DisplayRole) {
                    varData = "Name";
                }
                break;
            }
            default:
            {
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
    return varData;
}

/*==============================================================================
public: // overridables of base class QAbstractItemModel
==============================================================================*/

//------------------------------------------------------------------------------
QStringList CObjFactoriesModel::mimeTypes() const
//------------------------------------------------------------------------------
{
    QStringList strlstTypes;
    strlstTypes << "application/vnd.text.list";
    return strlstTypes;
}

//------------------------------------------------------------------------------
QMimeData* CObjFactoriesModel::mimeData( const QModelIndexList& i_modelIdxList ) const
//------------------------------------------------------------------------------
{
    QMimeData* pMimeData = new QMimeData();
    QStringList strlstMimeData;
    for (int idx = 0; idx < i_modelIdxList.size(); idx++) {
        QModelIndex modelIdx = i_modelIdxList[idx];
        if (modelIdx.isValid()) {
            CIdxTreeEntry* pTreeEntry = static_cast<CIdxTreeEntry*>(modelIdx.internalPointer());
            if (pTreeEntry != nullptr) {
                CObjFactory* pObjFactory = CObjFactory::findObjFactory(pTreeEntry->keyInTree());
                if (pObjFactory != nullptr) {
                    QString strObjFactoryGroupName = pObjFactory->groupName();
                    QString strObjFactoryGraphObjType = pObjFactory->graphObjTypeAsString();
                    QString strMimeData = "ObjFactory::";
                    if (strObjFactoryGroupName.isEmpty()) {
                        strMimeData += strObjFactoryGraphObjType;
                    }
                    else {
                        strMimeData += strObjFactoryGroupName + "::"+ strObjFactoryGraphObjType;
                    }
                    strlstMimeData.append(strMimeData);
                }
            }
        }
    }
    pMimeData->setText( strlstMimeData.join("; ") );
    return pMimeData;
}
