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

#ifndef ZSDraw_GraphObjsTreeView_h
#define ZSDraw_GraphObjsTreeView_h

#include "ZSDraw/Widgets/TreeView/ZSDrawGraphObjsTreeModel.h"

#include <QtWidgets/qstyleditemdelegate.h>
#include <QtWidgets/qtreeview.h>

class QLineEdit;

namespace ZS::System
{
class CTrcAdminObj;
}

namespace ZS::Draw
{
class CGraphObj;
class CModelIdxTreeGraphObjs;

//******************************************************************************
/*! @brief Item delegate used by CTreeViewGraphObjs to edit the name column of
           graphical objects shown in the tree view.

    The delegate creates a QLineEdit editor for the name column (overriding
    createEditor()) and keeps track of the currently created name editor so
    that it can be accessed from outside (e.g. for test purposes) via
    nameColumnEditor(). The editor instance is reset to nullptr once it gets
    destroyed (see onEdtNameDestroyed()).
*/
class ZSDRAWDLL_API CDelegateGraphObjsTreeView : public QStyledItemDelegate
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Draw"; }
    static QString ClassName() { return "CDelegateGraphObjsTreeView"; }
public: // ctors and dtor
    CDelegateGraphObjsTreeView( QObject* i_pObjParent = nullptr );
    virtual ~CDelegateGraphObjsTreeView();
public: // instance methods
    QLineEdit* nameColumnEditor();
public: // overridables of base class QStyledItemDelegate
    QWidget* createEditor(
        QWidget* i_pWdgtParent,
        const QStyleOptionViewItem& i_option,
        const QModelIndex& i_modelIdx ) const override;
    void setEditorData(
        QWidget* i_pWdgtEditor,
        const QModelIndex& i_modelIdx ) const override;
    void setModelData(
        QWidget* i_pWdgtEditor,
        QAbstractItemModel* i_pModel,
        const QModelIndex&  i_modelIdx ) const override;
    void updateEditorGeometry(
        QWidget* i_pWdgtEditor,
        const QStyleOptionViewItem& i_option,
        const QModelIndex& i_modelIdx ) const override;
protected slots:
    void onEdtNameDestroyed( QObject* i_pWdgtEditor );
private: // copy ctor not implemented
    CDelegateGraphObjsTreeView( const CDelegateGraphObjsTreeView& );
private: // assignment operator not implemented
    CDelegateGraphObjsTreeView& operator = ( const CDelegateGraphObjsTreeView& );
private: // instance members
    /*! Line edit widget currently used to edit the name column of a
        graphical object. Set by createEditor() and reset to nullptr once
        the editor gets destroyed (see onEdtNameDestroyed()). */
    QLineEdit* m_pEdtName = nullptr;
    /*! Flag indicating whether the destroyed() signal of m_pEdtName has
        already been connected to onEdtNameDestroyed(), avoiding multiple
        connections if createEditor() is called several times. */
    bool m_bEdtNameDestroyedSignalConnected = false;
    /*! Trace admin object to control trace outputs of the class. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;

}; // class CDelegateGraphObjsTreeView


//******************************************************************************
/*! @brief Tree view showing the graphical objects of a drawing scene in a
           hierarchical (index tree based) view.

    The tree view uses a CModelIdxTreeGraphObjs model built upon the given
    drawing scene's index tree of graphical objects and a
    CDelegateGraphObjsTreeView item delegate to allow editing the name of
    graphical objects.

    The tree view keeps the selection of graphical objects on the drawing
    scene and the selection of rows within the tree view synchronized: selecting
    an item in the tree view selects the corresponding graphical object on the
    drawing scene (see selectionChanged()) and selecting a graphical object on
    the drawing scene selects the corresponding row in the tree view (see
    onDrawingSceneSelectionChanged()). A reference counter
    (m_iSelectionChangedBlockedCounter) is used to prevent infinite recursion
    between those two directions of synchronization.

    A context menu is provided (via mouse press/release events) offering
    actions to expand, collapse or delete the graphical object(s) currently
    selected in the tree view.
*/
class ZSDRAWDLL_API CTreeViewGraphObjs : public QTreeView
//******************************************************************************
{
    Q_OBJECT
public: // class methods
    static QString NameSpace() { return "ZS::Draw"; }
    static QString ClassName() { return "CTreeViewGraphObjs"; }
public: // ctors and dtor
    CTreeViewGraphObjs(CDrawingScene* i_pDrawingScene, QWidget* i_pWdgtParent = nullptr );
    virtual ~CTreeViewGraphObjs();
public: // instance methods
    void setSortOrder( ZS::System::GUI::EIdxTreeSortOrder i_sortOrder );
    ZS::System::GUI::EIdxTreeSortOrder sortOrder() const;
public: // instance methods
    void setSilentlyExecuteDeleteRequests( bool i_bExecuteSilently );
    bool silentlyExecuteDeleteRequests() const { return m_bSilentlyExecuteDeleteRequests; }
public: // instance methods (hiding not overridable methods with same name in QTreeView)
    virtual void expandAll();
    virtual void collapseAll();
public: // overridables
    virtual void expandRecursive( const QModelIndex& i_modelIdx );      // to distinguish from QTreeView method "expand".
    virtual void collapseRecursive( const QModelIndex& i_modelIdx );    // to distinguish from QTreeView method "collapse".
public: // slots (hiding not overridable slots with same name in QTreeView)
    virtual void expand( const QModelIndex& i_modelIdx );
    virtual void collapse( const QModelIndex& i_modelIdx );
public: // overridables of base class QTreeView (access from protect to public for test)
    QModelIndexList selectedIndexes() const override { return QTreeView::selectedIndexes(); }
protected slots:
    void onCollapsed( const QModelIndex& i_modelIdx );
    void onExpanded( const QModelIndex& i_modelIdx );
protected slots:
    void onDrawingSceneSelectionChanged();
protected: // overridables of base class QTreeView
    virtual bool event( QEvent* i_pEv ) override;
protected: // overridables of base class QTreeView
    virtual void keyPressEvent( QKeyEvent* i_pEv ) override;
protected: // overridables of base class QTreeView
    virtual void mousePressEvent( QMouseEvent* i_pEv ) override;
    virtual void mouseReleaseEvent( QMouseEvent* i_pEv ) override;
    virtual void mouseDoubleClickEvent( QMouseEvent* i_pEv ) override;
    virtual void mouseMoveEvent( QMouseEvent* i_pEv ) override;
protected: // overridables of base class QTreeView
    virtual void selectionChanged( const QItemSelection& i_selected, const QItemSelection& i_deselected ) override;
protected slots:
    void onActionGraphObjExpandTriggered( bool i_bChecked );
    void onActionGraphObjCollapseTriggered( bool i_bChecked );
    void onActionGraphObjDeleteTriggered( bool i_bChecked );
protected: // instance members
    /*! Drawing scene whose graphical objects are shown in the tree view. */
    CDrawingScene* m_pDrawingScene = nullptr;
    /*! Item delegate used to edit the name column of graphical objects. */
    CDelegateGraphObjsTreeView* m_pDelegate = nullptr;
    /*! Index tree model built upon the drawing scene's index tree of
        graphical objects and set as the tree view's model. */
    ZS::Draw::CModelIdxTreeGraphObjs* m_pModelIdxTreeGraphObjs = nullptr;
    /*! Context menu shown on a mouse right-click on a graphical object
        within the tree view. */
    QMenu* m_pMenuGraphObjContext = nullptr;
    /*! Disabled action at the top of the context menu showing the title
        (e.g. name) of the graphical object the context menu applies to. */
    QAction* m_pActionGraphObjTitle = nullptr;
    /*! Context menu action to expand the selected graphical object(s). */
    QAction* m_pActionGraphObjExpand = nullptr;
    /*! Context menu action to collapse the selected graphical object(s). */
    QAction* m_pActionGraphObjCollapse = nullptr;
    /*! Context menu action to delete the selected graphical object(s). */
    QAction* m_pActionGraphObjDelete = nullptr;
    /*! Model index of the item that was selected when the mouse press
        event occurred. Used to detect and handle selection changes caused
        by mouse interaction (e.g. for the context menu). */
    QModelIndex m_modelIdxSelectedOnMousePressEvent;
    /*! Model index of the item that was selected when the mouse release
        event occurred. Used to detect and handle selection changes caused
        by mouse interaction (e.g. for the context menu). */
    QModelIndex m_modelIdxSelectedOnMouseReleaseEvent;
    /*! Flag indicating whether delete requests triggered via the context
        menu action m_pActionGraphObjDelete are executed without showing a
        confirmation dialog beforehand. */
    bool m_bSilentlyExecuteDeleteRequests = false;
    /*! Reference counter to avoid recursive calls of "onDrawingSceneSelectionChanged" and "selectionChanged".
        "selectionChanged" is called if the selection state of items on the drawing scene are changed and also,
        if the user clicked on an item in the tree view whereupon the selection state of the graphics item
        may be changed and "onDrawingSceneSelectionChanged" is called and ....
        This recursion will be interrupted by the reference counter using CRefCountGuard. */
    int m_iSelectionChangedBlockedCounter = 0;
    /*! Trace admin object to control trace outputs of the class. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObj = nullptr;
    /*! Trace admin object to control trace outputs of events processed by
         the overridden event() method. */
    ZS::System::CTrcAdminObj* m_pTrcAdminObjEvent = nullptr;

}; // class CTreeViewGraphObjs

} // namespace ZS::Draw

#endif // #ifndef ZSDraw_GraphObjsTreeView_h
