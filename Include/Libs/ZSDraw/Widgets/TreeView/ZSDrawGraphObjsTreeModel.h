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

#ifndef ZSDraw_GraphObjsTreeModel_h
#define ZSDraw_GraphObjsTreeModel_h

#include "ZSDraw/Common/ZSDrawCommon.h"
#include "ZSSysGUI/ZSSysIdxTreeModel.h"

namespace ZS::Draw
{
class CDrawingScene;

//******************************************************************************
/*! @brief Index tree model used to present the graphical objects of a drawing
           scene (ZS::Draw::CDrawingScene) within a Qt tree view.

    The model wraps the index tree of graphical objects (CIdxTree) managed by
    the given drawing scene and provides the data (names, icons) required by
    QAbstractItemModel to display the hierarchy of graphical objects, their
    labels and selection points within a QTreeView.
*/
class ZSDRAWDLL_API CModelIdxTreeGraphObjs : public ZS::System::GUI::CModelIdxTree
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    /*! Returns the namespace the class belongs to. */
    static QString NameSpace() { return "ZS::Draw"; }
    /*! Returns the class name. */
    static QString ClassName() { return "CModelIdxTreeGraphObjs"; }
public: // ctors and dtor
    CModelIdxTreeGraphObjs( CDrawingScene* i_pDrawingScene, QObject* i_pObjParent = nullptr );
    virtual ~CModelIdxTreeGraphObjs();
public: // instance methods
    CDrawingScene* drawingScene() { return m_pDrawingScene; }
public: // instance methods
    void setGraphObjSortOrder(EGraphObjSortOrder i_sortOrder);
    EGraphObjSortOrder graphObjSortOrder() const;
public: // overridables of base class QAbstractItemModel
    virtual QVariant data( const QModelIndex& i_modelIdx, int i_iRole = Qt::DisplayRole ) const;
protected: // instance members
    /*! Drawing scene whose graphical objects index tree is presented by this model. */
    CDrawingScene* m_pDrawingScene = nullptr;
    /*! Icon used for the root entry of the tree (normal, active, disabled, selected states). */
    QIcon m_iconRootEntry;
    /*! Icon used for tree entries representing selection points of graphical objects. */
    QIcon m_iconSelectionPointEntry;
    /*! Icon used for tree entries representing labels of graphical objects. */
    QIcon m_iconLabelEntry;
    /*! Icon used for tree entries representing branch nodes (graphical objects with children). */
    QIcon m_iconBranchEntry;
    /*! Icon used for tree entries representing leave nodes (graphical objects without children). */
    QIcon m_iconLeaveEntry;
    /*!< Sort order in which the entries should be indicated by the tree view. */
    EGraphObjSortOrder m_graphObjSortOrder = EGraphObjSortOrder::StackingOrderAscending;

}; // class CModelIdxTreeGraphObjs

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjsTreeModel_h
